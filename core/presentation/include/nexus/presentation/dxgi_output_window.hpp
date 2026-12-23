#pragma once

#include "nexus/capture/frame_policy.hpp"
#include "nexus/common/logger.hpp"
#include "nexus/common/result.hpp"

#include <Windows.h>
#include <d3d11.h>
#include <dxgi1_2.h>
#include <wrl/client.h>

#include <cstdint>

namespace nexus::presentation {

class DxgiOutputWindow {
 public:
  DxgiOutputWindow() = default;
  ~DxgiOutputWindow();

  DxgiOutputWindow(const DxgiOutputWindow&) = delete;
  DxgiOutputWindow& operator=(const DxgiOutputWindow&) = delete;

  [[nodiscard]] common::Result<void> Initialize(ID3D11Device* device,
                                                IDXGIFactory2* dxgi_factory,
                                                uint32_t width,
                                                uint32_t height,
                                                bool vsync,
                                                bool tearing_supported,
                                                common::Logger& logger);

  // Waits for either Win32 window messages or the WGC frame arrival event (no busy-wait).
  // Returns false when the window is closing / WM_QUIT received.
  [[nodiscard]] bool WaitAndPumpMessages(HANDLE frame_event, uint32_t timeout_ms);

  // Applies any pending WM_SIZE resize before rendering.
  [[nodiscard]] common::Result<bool> ApplyPendingResize(ID3D11Device* device,
                                                        common::Logger& logger);

  [[nodiscard]] common::Result<void> Present(common::Logger& logger);

  void Shutdown() noexcept;

  [[nodiscard]] HWND WindowHandle() const noexcept { return hwnd_; }
  [[nodiscard]] uint64_t WindowHandleValue() const noexcept {
    return static_cast<uint64_t>(reinterpret_cast<uintptr_t>(hwnd_));
  }
  [[nodiscard]] ID3D11RenderTargetView* BackBufferRtv() const noexcept { return rtv_.Get(); }
  [[nodiscard]] capture::FrameDimensions ClientSize() const noexcept { return client_size_; }
  [[nodiscard]] bool IsMinimized() const noexcept { return minimized_; }
  [[nodiscard]] bool ShouldClose() const noexcept { return close_requested_; }

 private:
  [[nodiscard]] common::Result<void> CreateBackBufferRtv(ID3D11Device* device);
  static LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam);

  HWND hwnd_ = nullptr;
  Microsoft::WRL::ComPtr<IDXGISwapChain1> swap_chain_;
  Microsoft::WRL::ComPtr<ID3D11RenderTargetView> rtv_;

  capture::FrameDimensions client_size_{};
  capture::FrameDimensions pending_size_{};
  bool resize_pending_ = false;
  bool minimized_ = false;
  bool close_requested_ = false;
  bool vsync_ = true;
  bool tearing_supported_ = false;
};

}  // namespace nexus::presentation
