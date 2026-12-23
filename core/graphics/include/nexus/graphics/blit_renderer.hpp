#pragma once

#include "nexus/capture/frame_policy.hpp"
#include "nexus/common/logger.hpp"
#include "nexus/common/result.hpp"

#include <d3d11.h>
#include <wrl/client.h>

#include <cstdint>

namespace nexus::graphics {

class BlitRenderer {
 public:
  BlitRenderer() = default;
  ~BlitRenderer() = default;

  BlitRenderer(const BlitRenderer&) = delete;
  BlitRenderer& operator=(const BlitRenderer&) = delete;

  [[nodiscard]] common::Result<void> Initialize(ID3D11Device* device, common::Logger& logger);

  [[nodiscard]] common::Result<void> RenderFrame(ID3D11Device* device,
                                                 ID3D11DeviceContext* context,
                                                 ID3D11Texture2D* source_texture,
                                                 capture::FrameDimensions source_size,
                                                 ID3D11RenderTargetView* target_rtv,
                                                 capture::FrameDimensions target_size,
                                                 common::Logger& logger);

 private:
  [[nodiscard]] common::Result<ID3D11ShaderResourceView*> ObtainSourceSrv(
      ID3D11Device* device,
      ID3D11DeviceContext* context,
      ID3D11Texture2D* source_texture,
      capture::FrameDimensions source_size,
      common::Logger& logger);

  Microsoft::WRL::ComPtr<ID3D11VertexShader> vertex_shader_;
  Microsoft::WRL::ComPtr<ID3D11PixelShader> pixel_shader_;
  Microsoft::WRL::ComPtr<ID3D11SamplerState> sampler_state_;
  Microsoft::WRL::ComPtr<ID3D11RasterizerState> rasterizer_state_;
  Microsoft::WRL::ComPtr<ID3D11BlendState> blend_state_;

  // Transient SRV when WGC surface directly supports BIND_SHADER_RESOURCE.
  Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> transient_direct_srv_;

  // Reusable GPU-only copy texture when WGC surface lacks BIND_SHADER_RESOURCE or size differs.
  Microsoft::WRL::ComPtr<ID3D11Texture2D> gpu_copy_texture_;
  Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> gpu_copy_srv_;
  uint32_t gpu_copy_width_ = 0;
  uint32_t gpu_copy_height_ = 0;
  DXGI_FORMAT gpu_copy_format_ = DXGI_FORMAT_UNKNOWN;
};

}  // namespace nexus::graphics
