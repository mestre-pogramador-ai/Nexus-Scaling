#pragma once

#include "nexus/common/logger.hpp"
#include "nexus/common/result.hpp"

#include <d3d11.h>
#include <dxgi1_5.h>
#include <unknwn.h>
#include <wrl/client.h>

#include <winrt/Windows.Graphics.DirectX.Direct3D11.h>

#include <string>

namespace nexus::graphics {

struct AdapterInfo {
  std::string description;
  uint32_t vendor_id = 0;
  uint32_t device_id = 0;
  uint64_t dedicated_video_memory_mb = 0;
  bool tearing_supported = false;
};

class D3D11Device {
 public:
  D3D11Device() = default;
  ~D3D11Device() = default;

  D3D11Device(const D3D11Device&) = delete;
  D3D11Device& operator=(const D3D11Device&) = delete;

  [[nodiscard]] common::Result<void> Initialize(common::Logger& logger);

  [[nodiscard]] ID3D11Device* Device() const noexcept { return device_.Get(); }
  [[nodiscard]] ID3D11DeviceContext* Context() const noexcept { return context_.Get(); }
  [[nodiscard]] IDXGIFactory2* DxgiFactory() const noexcept { return dxgi_factory_.Get(); }
  [[nodiscard]] const AdapterInfo& GetAdapterInfo() const noexcept { return adapter_info_; }

  [[nodiscard]] const winrt::Windows::Graphics::DirectX::Direct3D11::IDirect3DDevice&
  WinrtDevice() const noexcept {
    return winrt_device_;
  }

  [[nodiscard]] bool CheckDeviceRemoved(common::Logger& logger) const;

 private:
  Microsoft::WRL::ComPtr<ID3D11Device> device_;
  Microsoft::WRL::ComPtr<ID3D11DeviceContext> context_;
  Microsoft::WRL::ComPtr<IDXGIFactory2> dxgi_factory_;
  winrt::Windows::Graphics::DirectX::Direct3D11::IDirect3DDevice winrt_device_{nullptr};
  AdapterInfo adapter_info_{};
};

[[nodiscard]] std::string FormatHResult(HRESULT hr);

}  // namespace nexus::graphics
