#include "nexus/graphics/blit_renderer.hpp"
#include "nexus/graphics/d3d11_device.hpp"

#include <d3dcompiler.h>

#include <algorithm>
#include <filesystem>
#include <string>
#include <vector>

namespace nexus::graphics {

namespace {

std::filesystem::path ResolveShaderPath() {
  wchar_t exe_path[MAX_PATH] = {};
  const DWORD len = GetModuleFileNameW(nullptr, exe_path, MAX_PATH);
  if (len > 0 && len < MAX_PATH) {
    const auto candidate =
        std::filesystem::path(exe_path).parent_path() / L"shaders" / L"passthrough.hlsl";
    if (std::filesystem::exists(candidate)) {
      return candidate;
    }
  }
#ifdef NEXUS_SHADER_DIR
  const auto fallback = std::filesystem::path(NEXUS_SHADER_DIR) / "passthrough.hlsl";
  if (std::filesystem::exists(fallback)) {
    return fallback;
  }
#endif
  return std::filesystem::path("shaders") / "passthrough.hlsl";
}

common::Result<Microsoft::WRL::ComPtr<ID3DBlob>> CompileShaderFromFile(
    const std::filesystem::path& path,
    const char* entry_point,
    const char* target) {
  UINT flags = D3DCOMPILE_ENABLE_STRICTNESS;
#ifdef _DEBUG
  flags |= D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION;
#else
  flags |= D3DCOMPILE_OPTIMIZATION_LEVEL3;
#endif

  Microsoft::WRL::ComPtr<ID3DBlob> code;
  Microsoft::WRL::ComPtr<ID3DBlob> errors;
  const HRESULT hr =
      D3DCompileFromFile(path.c_str(), nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE, entry_point,
                         target, flags, 0, code.GetAddressOf(), errors.GetAddressOf());
  if (FAILED(hr) || !code) {
    std::string err_msg = "D3DCompileFromFile failed for ";
    err_msg += entry_point;
    err_msg += " (" + FormatHResult(hr) + ")";
    if (errors && errors->GetBufferSize() > 0) {
      err_msg += ": ";
      err_msg.append(static_cast<const char*>(errors->GetBufferPointer()),
                     errors->GetBufferSize());
    }
    return common::Result<Microsoft::WRL::ComPtr<ID3DBlob>>::Err(
        common::ErrorCode::ShaderCompileFailed, std::move(err_msg), static_cast<int32_t>(hr));
  }

  return common::Result<Microsoft::WRL::ComPtr<ID3DBlob>>::Ok(std::move(code));
}

}  // namespace

common::Result<void> BlitRenderer::Initialize(ID3D11Device* device, common::Logger& logger) {
  if (device == nullptr) {
    return common::Result<void>::Err(common::ErrorCode::InvalidArgument,
                                     "BlitRenderer::Initialize received null ID3D11Device");
  }

  const auto shader_path = ResolveShaderPath();
  if (!std::filesystem::exists(shader_path)) {
    return common::Result<void>::Err(common::ErrorCode::ShaderCompileFailed,
                                     "Shader file not found: " + shader_path.string());
  }

  auto vs_blob = CompileShaderFromFile(shader_path, "VSMain", "vs_5_0");
  if (!vs_blob) {
    return vs_blob.error();
  }
  auto ps_blob = CompileShaderFromFile(shader_path, "PSMain", "ps_5_0");
  if (!ps_blob) {
    return ps_blob.error();
  }

  HRESULT hr = device->CreateVertexShader(vs_blob.value()->GetBufferPointer(),
                                          vs_blob.value()->GetBufferSize(), nullptr,
                                          vertex_shader_.ReleaseAndGetAddressOf());
  if (FAILED(hr)) {
    return common::Result<void>::Err(common::ErrorCode::ShaderCompileFailed,
                                     "CreateVertexShader failed: " + FormatHResult(hr),
                                     static_cast<int32_t>(hr));
  }

  hr = device->CreatePixelShader(ps_blob.value()->GetBufferPointer(),
                                 ps_blob.value()->GetBufferSize(), nullptr,
                                 pixel_shader_.ReleaseAndGetAddressOf());
  if (FAILED(hr)) {
    return common::Result<void>::Err(common::ErrorCode::ShaderCompileFailed,
                                     "CreatePixelShader failed: " + FormatHResult(hr),
                                     static_cast<int32_t>(hr));
  }

  D3D11_SAMPLER_DESC sampler_desc{};
  sampler_desc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
  sampler_desc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
  sampler_desc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
  sampler_desc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
  sampler_desc.ComparisonFunc = D3D11_COMPARISON_NEVER;
  sampler_desc.MaxLOD = D3D11_FLOAT32_MAX;
  hr = device->CreateSamplerState(&sampler_desc, sampler_state_.ReleaseAndGetAddressOf());
  if (FAILED(hr)) {
    return common::Result<void>::Err(common::ErrorCode::DeviceCreationFailed,
                                     "CreateSamplerState failed: " + FormatHResult(hr),
                                     static_cast<int32_t>(hr));
  }

  D3D11_RASTERIZER_DESC rast_desc{};
  rast_desc.FillMode = D3D11_FILL_SOLID;
  rast_desc.CullMode = D3D11_CULL_NONE;
  rast_desc.DepthClipEnable = TRUE;
  hr = device->CreateRasterizerState(&rast_desc, rasterizer_state_.ReleaseAndGetAddressOf());
  if (FAILED(hr)) {
    return common::Result<void>::Err(common::ErrorCode::DeviceCreationFailed,
                                     "CreateRasterizerState failed: " + FormatHResult(hr),
                                     static_cast<int32_t>(hr));
  }

  D3D11_BLEND_DESC blend_desc{};
  blend_desc.RenderTarget[0].BlendEnable = FALSE;
  blend_desc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
  hr = device->CreateBlendState(&blend_desc, blend_state_.ReleaseAndGetAddressOf());
  if (FAILED(hr)) {
    return common::Result<void>::Err(common::ErrorCode::DeviceCreationFailed,
                                     "CreateBlendState failed: " + FormatHResult(hr),
                                     static_cast<int32_t>(hr));
  }

  logger.Info("Renderer", "Compiled HLSL passthrough shader from: " + shader_path.string());
  return common::Result<void>::Ok();
}

common::Result<ID3D11ShaderResourceView*> BlitRenderer::ObtainSourceSrv(
    ID3D11Device* device,
    ID3D11DeviceContext* context,
    ID3D11Texture2D* source_texture,
    capture::FrameDimensions source_size,
    common::Logger& logger) {
  D3D11_TEXTURE2D_DESC desc{};
  source_texture->GetDesc(&desc);

  // If the WGC surface already has BIND_SHADER_RESOURCE and is a single-sample 2D texture,
  // avoid extra GPU copy by creating a transient SRV on the GPU texture.
  if ((desc.BindFlags & D3D11_BIND_SHADER_RESOURCE) != 0 && desc.SampleDesc.Count == 1 &&
      desc.Width >= source_size.width && desc.Height >= source_size.height) {
    // Wait: if content size is smaller than the texture allocation (common in WGC during resize),
    // CopySubresourceRegion into a matching-size texture guarantees exact UV [0..1] boundaries.
    if (desc.Width == source_size.width && desc.Height == source_size.height) {
      D3D11_SHADER_RESOURCE_VIEW_DESC srv_desc{};
      srv_desc.Format = desc.Format;
      srv_desc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
      srv_desc.Texture2D.MipLevels = 1;
      srv_desc.Texture2D.MostDetailedMip = 0;

      // Recreate SRV only if direct binding works; note: ComPtr managed per call here is light,
      // or we fall through to reusable GPU copy texture when dimensions differ.
      Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> direct_srv;
      const HRESULT hr =
          device->CreateShaderResourceView(source_texture, &srv_desc, direct_srv.GetAddressOf());
      if (SUCCEEDED(hr) && direct_srv) {
        transient_direct_srv_ = direct_srv;
        return common::Result<ID3D11ShaderResourceView*>::Ok(transient_direct_srv_.Get());
      }
    }
  }

  // Fallback / ContentSize crop path: GPU-to-GPU CopySubresourceRegion into reusable GPU texture.
  const DXGI_FORMAT copy_fmt =
      (desc.Format == DXGI_FORMAT_UNKNOWN) ? DXGI_FORMAT_B8G8R8A8_UNORM : desc.Format;
  if (!gpu_copy_texture_ || gpu_copy_width_ != source_size.width ||
      gpu_copy_height_ != source_size.height || gpu_copy_format_ != copy_fmt) {
    gpu_copy_texture_.Reset();
    gpu_copy_srv_.Reset();

    D3D11_TEXTURE2D_DESC copy_desc{};
    copy_desc.Width = source_size.width;
    copy_desc.Height = source_size.height;
    copy_desc.MipLevels = 1;
    copy_desc.ArraySize = 1;
    copy_desc.Format = copy_fmt;
    copy_desc.SampleDesc.Count = 1;
    copy_desc.Usage = D3D11_USAGE_DEFAULT;
    copy_desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;

    HRESULT hr = device->CreateTexture2D(&copy_desc, nullptr, gpu_copy_texture_.GetAddressOf());
    if (FAILED(hr) || !gpu_copy_texture_) {
      return common::Result<ID3D11ShaderResourceView*>::Err(
          common::ErrorCode::InvalidFrame,
          "Failed to create reusable GPU SRV texture: " + FormatHResult(hr),
          static_cast<int32_t>(hr));
    }

    D3D11_SHADER_RESOURCE_VIEW_DESC srv_desc{};
    srv_desc.Format = copy_fmt;
    srv_desc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
    srv_desc.Texture2D.MipLevels = 1;
    srv_desc.Texture2D.MostDetailedMip = 0;

    hr = device->CreateShaderResourceView(gpu_copy_texture_.Get(), &srv_desc,
                                          gpu_copy_srv_.GetAddressOf());
    if (FAILED(hr) || !gpu_copy_srv_) {
      gpu_copy_texture_.Reset();
      return common::Result<ID3D11ShaderResourceView*>::Err(
          common::ErrorCode::InvalidFrame,
          "Failed to create SRV for GPU copy texture: " + FormatHResult(hr),
          static_cast<int32_t>(hr));
    }

    gpu_copy_width_ = source_size.width;
    gpu_copy_height_ = source_size.height;
    gpu_copy_format_ = copy_fmt;
    logger.Debug("Renderer", "Allocated reusable GPU SRV copy texture (" +
                                 std::to_string(source_size.width) + "x" +
                                 std::to_string(source_size.height) + ")");
  }

  D3D11_BOX src_box{};
  src_box.left = 0;
  src_box.top = 0;
  src_box.front = 0;
  src_box.right = std::min(source_size.width, desc.Width);
  src_box.bottom = std::min(source_size.height, desc.Height);
  src_box.back = 1;

  context->CopySubresourceRegion(gpu_copy_texture_.Get(), 0, 0, 0, 0, source_texture, 0, &src_box);
  return common::Result<ID3D11ShaderResourceView*>::Ok(gpu_copy_srv_.Get());
}

common::Result<void> BlitRenderer::RenderFrame(ID3D11Device* device,
                                               ID3D11DeviceContext* context,
                                               ID3D11Texture2D* source_texture,
                                               capture::FrameDimensions source_size,
                                               ID3D11RenderTargetView* target_rtv,
                                               capture::FrameDimensions target_size,
                                               common::Logger& logger) {
  if (device == nullptr || context == nullptr || source_texture == nullptr ||
      target_rtv == nullptr) {
    return common::Result<void>::Err(common::ErrorCode::InvalidArgument,
                                     "RenderFrame received null D3D11 object");
  }
  if (!capture::IsValidDimensions(source_size) || !capture::IsValidDimensions(target_size)) {
    return common::Result<void>::Err(common::ErrorCode::InvalidFrame,
                                     "RenderFrame received invalid dimensions");
  }

  auto srv_res = ObtainSourceSrv(device, context, source_texture, source_size, logger);
  if (!srv_res) {
    return srv_res.error();
  }

  const float clear_color[4] = {0.0f, 0.0f, 0.0f, 1.0f};
  context->OMSetRenderTargets(1, &target_rtv, nullptr);
  context->ClearRenderTargetView(target_rtv, clear_color);

  const capture::ViewportRect fit = capture::ComputeAspectFitViewport(source_size, target_size);
  D3D11_VIEWPORT viewport{};
  viewport.TopLeftX = fit.x;
  viewport.TopLeftY = fit.y;
  viewport.Width = fit.width;
  viewport.Height = fit.height;
  viewport.MinDepth = 0.0f;
  viewport.MaxDepth = 1.0f;

  context->RSSetViewports(1, &viewport);
  context->RSSetState(rasterizer_state_.Get());
  context->OMSetBlendState(blend_state_.Get(), nullptr, 0xFFFFFFFF);
  context->IASetInputLayout(nullptr);
  context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

  context->VSSetShader(vertex_shader_.Get(), nullptr, 0);
  context->PSSetShader(pixel_shader_.Get(), nullptr, 0);
  ID3D11ShaderResourceView* srv = srv_res.value();
  context->PSSetShaderResources(0, 1, &srv);
  ID3D11SamplerState* sampler = sampler_state_.Get();
  context->PSSetSamplers(0, 1, &sampler);

  context->Draw(3, 0);

  // Unbind SRV and release transient direct SRV so WGC frame texture returns cleanly to pool.
  ID3D11ShaderResourceView* null_srv = nullptr;
  context->PSSetShaderResources(0, 1, &null_srv);
  transient_direct_srv_.Reset();

  return common::Result<void>::Ok();
}

}  // namespace nexus::graphics
