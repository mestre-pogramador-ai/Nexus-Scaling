#pragma once

#include "nexus/capture/frame_policy.hpp"
#include "nexus/common/logger.hpp"
#include "nexus/common/result.hpp"

#include <Windows.h>
#include <d3d11.h>
#include <wrl/client.h>

#include <winrt/Windows.Graphics.Capture.h>
#include <winrt/Windows.Graphics.DirectX.Direct3D11.h>

#include <atomic>
#include <cstdint>
#include <functional>
#include <mutex>
#include <string>

namespace nexus::capture {

struct CapturedFrame {
  Microsoft::WRL::ComPtr<ID3D11Texture2D> texture;
  FrameDimensions content_size{};
  uint64_t dropped_stale_frames = 0;
  bool pool_recreated = false;
  // Keeps the underlying WinRT capture frame alive until GPU rendering finishes.
  winrt::Windows::Graphics::Capture::Direct3D11CaptureFrame winrt_frame{nullptr};
};

class WgcCaptureSession {
 public:
  WgcCaptureSession() = default;
  ~WgcCaptureSession();

  WgcCaptureSession(const WgcCaptureSession&) = delete;
  WgcCaptureSession& operator=(const WgcCaptureSession&) = delete;

  [[nodiscard]] static bool IsSupported();

  [[nodiscard]] common::Result<void> StartForHwnd(
      uint64_t target_hwnd,
      uint64_t excluded_output_hwnd,
      const winrt::Windows::Graphics::DirectX::Direct3D11::IDirect3DDevice& winrt_device,
      common::Logger& logger);

  [[nodiscard]] common::Result<void> StartWithPicker(
      HWND owner_hwnd,
      const winrt::Windows::Graphics::DirectX::Direct3D11::IDirect3DDevice& winrt_device,
      common::Logger& logger,
      const std::function<bool()>& pump_messages = {});

  // Consumes the latest available frame (discarding stale queued frames).
  // Returns Ok(CapturedFrame with null texture) if no new frame is ready yet.
  [[nodiscard]] common::Result<CapturedFrame> ConsumeLatestFrame(common::Logger& logger);

  void Stop() noexcept;

  [[nodiscard]] bool IsClosed() const noexcept { return item_closed_.load(); }
  [[nodiscard]] HANDLE FrameArrivedEvent() const noexcept { return frame_event_; }
  [[nodiscard]] std::string TargetDisplayName() const;
  [[nodiscard]] FrameDimensions CurrentPoolSize() const noexcept;

 private:
  [[nodiscard]] common::Result<void> InitializeSessionFromItem(
      winrt::Windows::Graphics::Capture::GraphicsCaptureItem item,
      const winrt::Windows::Graphics::DirectX::Direct3D11::IDirect3DDevice& winrt_device,
      common::Logger& logger);

  void OnFrameArrived(
      const winrt::Windows::Graphics::Capture::Direct3D11CaptureFramePool& sender,
      const winrt::Windows::Foundation::IInspectable& args);

  void OnItemClosed(
      const winrt::Windows::Graphics::Capture::GraphicsCaptureItem& sender,
      const winrt::Windows::Foundation::IInspectable& args);

  void StopLocked() noexcept;

  mutable std::mutex mutex_;
  winrt::Windows::Graphics::DirectX::Direct3D11::IDirect3DDevice winrt_device_{nullptr};
  winrt::Windows::Graphics::Capture::GraphicsCaptureItem item_{nullptr};
  winrt::Windows::Graphics::Capture::Direct3D11CaptureFramePool frame_pool_{nullptr};
  winrt::Windows::Graphics::Capture::GraphicsCaptureSession session_{nullptr};
  winrt::event_token frame_arrived_token_{};
  winrt::event_token item_closed_token_{};

  HANDLE frame_event_ = nullptr;
  FrameDimensions pool_size_{};
  std::atomic<bool> item_closed_{false};
  std::atomic<bool> active_{false};
  std::string target_display_name_;
};

}  // namespace nexus::capture
