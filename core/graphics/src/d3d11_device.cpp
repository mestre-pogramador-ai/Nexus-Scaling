#include "nexus/graphics/d3d11_device.hpp"

#include <d3d11_4.h>
#include <windows.graphics.directx.direct3d11.interop.h>

#include <array>
#include <iomanip>
#include <sstream>

namespace nexus::graphics {

namespace {

std::string WideToUtf8(const wchar_t* wide) {
  if (wide == nullptr || wide[0] == L'\0') {
    return {};
  }
  const int size_needed = WideCharToMultiByte(CP_UTF8, 0, wide, -1, nullptr, 0, nullptr, nullptr);
  if (size_needed <= 1) {
    return {};
  }
  std::string result(static_cast<size_t>(size_needed - 1), '\0');
  WideCharToMultiByte(CP_UTF8, 0, wide, -1, result.data(), size_needed, nullptr, nullptr);
  return result;
}

}  // namespace

std::string FormatHResult(HRESULT hr) {
  std::ostringstream oss;
  oss << "0x" << std::hex << std::uppercase << std::setw(8) << std::setfill('0')
      << static_cast<uint32_t>(hr);
  return oss.str();
}

common::Result<void> D3D11Device::Initialize(common::Logger& logger) {
  const std::array<D3D_FEATURE_LEVEL, 2> feature_levels = {
      D3D_FEATURE_LEVEL_11_1,
      D3D_FEATURE_LEVEL_11_0,
  };

  UINT base_flags = D3D11_CREATE_DEVICE_BGRA_SUPPORT;
#ifdef _DEBUG
  UINT debug_flags = base_flags | D3D11_CREATE_DEVICE_DEBUG;
#else
  UINT debug_flags = base_flags;
#endif

  D3D_FEATURE_LEVEL chosen_level = D3D_FEATURE_LEVEL_11_0;
  HRESULT hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, debug_flags,
                                 feature_levels.data(), static_cast<UINT>(feature_levels.size()),
                                 D3D11_SDK_VERSION, device_.ReleaseAndGetAddressOf(),
                                 &chosen_level, context_.ReleaseAndGetAddressOf());

#ifdef _DEBUG
  if (FAILED(hr) && debug_flags != base_flags) {
    logger.Warn("D3D11", "D3D11 debug layer unavailable; retrying without debug flag.");
    hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, base_flags,
                           feature_levels.data(), static_cast<UINT>(feature_levels.size()),
                           D3D11_SDK_VERSION, device_.ReleaseAndGetAddressOf(),
                           &chosen_level, context_.ReleaseAndGetAddressOf());
  }
#endif

  if (FAILED(hr) || !device_ || !context_) {
    return common::Result<void>::Err(
        common::ErrorCode::DeviceCreationFailed,
        "D3D11CreateDevice failed with HRESULT " + FormatHResult(hr), static_cast<int32_t>(hr));
  }

  Microsoft::WRL::ComPtr<ID3D11Multithread> multithread;
  if (SUCCEEDED(device_.As(&multithread)) && multithread) {
    multithread->SetMultithreadProtected(TRUE);
  }

  Microsoft::WRL::ComPtr<IDXGIDevice> dxgi_device;
  hr = device_.As(&dxgi_device);
  if (FAILED(hr) || !dxgi_device) {
    return common::Result<void>::Err(common::ErrorCode::DeviceCreationFailed,
                                     "Failed to query IDXGIDevice: " + FormatHResult(hr),
                                     static_cast<int32_t>(hr));
  }

  Microsoft::WRL::ComPtr<IDXGIAdapter> adapter;
  hr = dxgi_device->GetAdapter(adapter.GetAddressOf());
  if (FAILED(hr) || !adapter) {
    return common::Result<void>::Err(common::ErrorCode::DeviceCreationFailed,
                                     "Failed to query IDXGIAdapter: " + FormatHResult(hr),
                                     static_cast<int32_t>(hr));
  }

  Microsoft::WRL::ComPtr<IDXGIAdapter1> adapter1;
  if (SUCCEEDED(adapter.As(&adapter1)) && adapter1) {
    DXGI_ADAPTER_DESC1 desc{};
    if (SUCCEEDED(adapter1->GetDesc1(&desc))) {
      adapter_info_.description = WideToUtf8(desc.Description);
      adapter_info_.vendor_id = desc.VendorId;
      adapter_info_.device_id = desc.DeviceId;
      adapter_info_.dedicated_video_memory_mb =
          static_cast<uint64_t>(desc.DedicatedVideoMemory) / (1024ULL * 1024ULL);
    }
  }

  hr = adapter->GetParent(IID_PPV_ARGS(dxgi_factory_.ReleaseAndGetAddressOf()));
  if (FAILED(hr) || !dxgi_factory_) {
    return common::Result<void>::Err(common::ErrorCode::DeviceCreationFailed,
                                     "Failed to obtain IDXGIFactory2: " + FormatHResult(hr),
                                     static_cast<int32_t>(hr));
  }

  Microsoft::WRL::ComPtr<IDXGIFactory5> factory5;
  if (SUCCEEDED(dxgi_factory_.As(&factory5)) && factory5) {
    BOOL allow_tearing = FALSE;
    if (SUCCEEDED(factory5->CheckFeatureSupport(DXGI_FEATURE_PRESENT_ALLOW_TEARING,
                                                &allow_tearing, sizeof(allow_tearing)))) {
      adapter_info_.tearing_supported = (allow_tearing == TRUE);
    }
  }

  winrt::com_ptr<::IInspectable> inspectable_device;
  hr = CreateDirect3D11DeviceFromDXGIDevice(dxgi_device.Get(), inspectable_device.put());
  if (FAILED(hr) || !inspectable_device) {
    return common::Result<void>::Err(
        common::ErrorCode::DeviceCreationFailed,
        "CreateDirect3D11DeviceFromDXGIDevice failed: " + FormatHResult(hr),
        static_cast<int32_t>(hr));
  }
  winrt_device_ =
      inspectable_device.as<winrt::Windows::Graphics::DirectX::Direct3D11::IDirect3DDevice>();

  std::ostringstream info;
  info << "Initialized D3D11 on adapter=\"" << adapter_info_.description << "\" vendor=0x"
       << std::hex << adapter_info_.vendor_id << " device=0x" << adapter_info_.device_id
       << std::dec << " vram_mb=" << adapter_info_.dedicated_video_memory_mb
       << " tearing=" << (adapter_info_.tearing_supported ? "yes" : "no");
  logger.Info("D3D11", info.str());

  return common::Result<void>::Ok();
}

bool D3D11Device::CheckDeviceRemoved(common::Logger& logger) const {
  if (!device_) {
    return true;
  }
  const HRESULT reason = device_->GetDeviceRemovedReason();
  if (reason != S_OK) {
    logger.Error("D3D11", "D3D11 device removed/reset. Reason=" + FormatHResult(reason));
    return true;
  }
  return false;
}

}  // namespace nexus::graphics
