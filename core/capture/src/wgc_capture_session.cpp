#include "nexus/capture/wgc_capture_session.hpp"
#include "nexus/window_discovery/window_filter.hpp"

#include <Shobjidl.h>
#include <windows.graphics.capture.interop.h>
#include <windows.graphics.directx.direct3d11.interop.h>

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Metadata.h>
#include <winrt/Windows.Graphics.DirectX.h>
#include <winrt/Windows.Graphics.h>

#include <algorithm>
#include <sstream>

namespace nexus::capture {

namespace {

std::string WinrtHStringToUtf8(const winrt::hstring& text) {
  if (text.empty()) {
    return {};
  }
  const int size_needed = WideCharToMultiByte(CP_UTF8, 0, text.c_str(),
                                              static_cast<int>(text.size()), nullptr, 0, nullptr,
                                              nullptr);
  if (size_needed <= 0) {
    return {};
  }
  std::string out(static_cast<size_t>(size_needed), '\0');
  WideCharToMultiByte(CP_UTF8, 0, text.c_str(), static_cast<int>(text.size()), out.data(),
                      size_needed, nullptr, nullptr);
  return out;
}

}  // namespace

WgcCaptureSession::~WgcCaptureSession() { Stop(); }

bool WgcCaptureSession::IsSupported() {
  try {
    return winrt::Windows::Graphics::Capture::GraphicsCaptureSession::IsSupported();
  } catch (...) {
    return false;
  }
}

common::Result<void> WgcCaptureSession::StartForHwnd(
    uint64_t target_hwnd,
    uint64_t excluded_output_hwnd,
    const winrt::Windows::Graphics::DirectX::Direct3D11::IDirect3DDevice& winrt_device,
    common::Logger& logger) {
  if (window_discovery::IsSelfOrExcludedWindow(target_hwnd, excluded_output_hwnd)) {
    return common::Result<void>::Err(
        common::ErrorCode::WindowExcluded,
        "Blocked attempt to start WGC on null or self output window");
  }
  if (!IsSupported()) {
    return common::Result<void>::Err(
        common::ErrorCode::NotSupported,
        "Windows Graphics Capture is not supported on this Windows version/session");
  }

  try {
    auto interop = winrt::get_activation_factory<
        winrt::Windows::Graphics::Capture::GraphicsCaptureItem, IGraphicsCaptureItemInterop>();

    winrt::Windows::Graphics::Capture::GraphicsCaptureItem item{nullptr};
    HWND hwnd = reinterpret_cast<HWND>(static_cast<uintptr_t>(target_hwnd));
    const HRESULT hr = interop->CreateForWindow(
        hwnd, winrt::guid_of<winrt::Windows::Graphics::Capture::GraphicsCaptureItem>(),
        winrt::put_abi(item));
    if (FAILED(hr) || !item) {
      std::ostringstream oss;
      oss << "IGraphicsCaptureItemInterop::CreateForWindow failed (HRESULT=0x" << std::hex
          << static_cast<uint32_t>(hr) << ")";
      return common::Result<void>::Err(common::ErrorCode::CaptureInitFailed, oss.str(),
                                       static_cast<int32_t>(hr));
    }

    return InitializeSessionFromItem(std::move(item), winrt_device, logger);
  } catch (const winrt::hresult_error& ex) {
    return common::Result<void>::Err(
        common::ErrorCode::CaptureInitFailed,
        "WinRT error starting WGC for HWND: " + WinrtHStringToUtf8(ex.message()),
        ex.code().value);
  }
}

common::Result<void> WgcCaptureSession::StartWithPicker(
    HWND owner_hwnd,
    const winrt::Windows::Graphics::DirectX::Direct3D11::IDirect3DDevice& winrt_device,
    common::Logger& logger,
    const std::function<bool()>& pump_messages) {
  if (!IsSupported()) {
    return common::Result<void>::Err(
        common::ErrorCode::NotSupported,
        "Windows Graphics Capture is not supported on this Windows version/session");
  }

  try {
    winrt::Windows::Graphics::Capture::GraphicsCapturePicker picker;
    if (owner_hwnd != nullptr) {
      auto init_with_window = picker.as<IInitializeWithWindow>();
      init_with_window->Initialize(owner_hwnd);
    }

    logger.Info("WGC", "Opening Windows GraphicsCapturePicker...");
    auto op = picker.PickSingleItemAsync();
    if (pump_messages) {
      struct EventGuard {
        HANDLE handle = nullptr;
        ~EventGuard() {
          if (handle != nullptr) {
            CloseHandle(handle);
          }
        }
      } done_event{CreateEventW(nullptr, TRUE, FALSE, nullptr)};

      HANDLE raw_event = done_event.handle;
      op.Completed([raw_event](const auto&, const auto&) {
        if (raw_event != nullptr) {
          SetEvent(raw_event);
        }
      });
      while (op.Status() == winrt::Windows::Foundation::AsyncStatus::Started) {
        if (raw_event != nullptr) {
          MsgWaitForMultipleObjects(1, &raw_event, FALSE, 50, QS_ALLINPUT);
        }
        if (!pump_messages()) {
          op.Cancel();
          break;
        }
      }
      auto item = op.get();
      if (!item) {
        return common::Result<void>::Err(common::ErrorCode::NotFound,
                                         "User cancelled GraphicsCapturePicker");
      }
      return InitializeSessionFromItem(std::move(item), winrt_device, logger);
    }

    auto item = op.get();
    if (!item) {
      return common::Result<void>::Err(common::ErrorCode::NotFound,
                                       "User cancelled GraphicsCapturePicker");
    }

    return InitializeSessionFromItem(std::move(item), winrt_device, logger);
  } catch (const winrt::hresult_error& ex) {
    return common::Result<void>::Err(
        common::ErrorCode::CaptureInitFailed,
        "WinRT error in GraphicsCapturePicker: " + WinrtHStringToUtf8(ex.message()),
        ex.code().value);
  }
}

common::Result<void> WgcCaptureSession::InitializeSessionFromItem(
    winrt::Windows::Graphics::Capture::GraphicsCaptureItem item,
    const winrt::Windows::Graphics::DirectX::Direct3D11::IDirect3DDevice& winrt_device,
    common::Logger& logger) {
  Stop();

  if (!winrt_device) {
    return common::Result<void>::Err(common::ErrorCode::InvalidArgument,
                                     "Null IDirect3DDevice passed to WgcCaptureSession");
  }

  const auto size = item.Size();
  const FrameDimensions initial_dims{
      static_cast<uint32_t>(std::max<int32_t>(1, size.Width)),
      static_cast<uint32_t>(std::max<int32_t>(1, size.Height)),
  };
  if (!IsValidDimensions(initial_dims)) {
    return common::Result<void>::Err(common::ErrorCode::InvalidFrame,
                                     "Invalid initial WGC item dimensions");
  }

  frame_event_ = CreateEventW(nullptr, FALSE, FALSE, nullptr);
  if (frame_event_ == nullptr) {
    return common::Result<void>::Err(common::ErrorCode::CaptureInitFailed,
                                     "Failed to create Win32 frame arrival event");
  }

  try {
    std::lock_guard<std::mutex> lock(mutex_);
    winrt_device_ = winrt_device;
    item_ = std::move(item);
    pool_size_ = initial_dims;
    item_closed_.store(false);
    target_display_name_ = WinrtHStringToUtf8(item_.DisplayName());

    frame_pool_ =
        winrt::Windows::Graphics::Capture::Direct3D11CaptureFramePool::CreateFreeThreaded(
            winrt_device_,
            winrt::Windows::Graphics::DirectX::DirectXPixelFormat::B8G8R8A8UIntNormalized, 2,
            winrt::Windows::Graphics::SizeInt32{static_cast<int32_t>(pool_size_.width),
                                                static_cast<int32_t>(pool_size_.height)});

    session_ = frame_pool_.CreateCaptureSession(item_);

    if (winrt::Windows::Foundation::Metadata::ApiInformation::IsPropertyPresent(
            L"Windows.Graphics.Capture.GraphicsCaptureSession", L"IsCursorCaptureEnabled")) {
      session_.IsCursorCaptureEnabled(true);
    }

    frame_arrived_token_ = frame_pool_.FrameArrived({this, &WgcCaptureSession::OnFrameArrived});
    item_closed_token_ = item_.Closed({this, &WgcCaptureSession::OnItemClosed});

    active_.store(true);
    session_.StartCapture();

    logger.Info("WGC", "Started WGC capture for \"" + target_display_name_ + "\" (" +
                           std::to_string(pool_size_.width) + "x" +
                           std::to_string(pool_size_.height) + ")");
    return common::Result<void>::Ok();
  } catch (const winrt::hresult_error& ex) {
    active_.store(false);
    StopLocked();
    return common::Result<void>::Err(
        common::ErrorCode::CaptureInitFailed,
        "Failed to start WGC capture session: " + WinrtHStringToUtf8(ex.message()),
        ex.code().value);
  }
}

void WgcCaptureSession::OnFrameArrived(
    const winrt::Windows::Graphics::Capture::Direct3D11CaptureFramePool&,
    const winrt::Windows::Foundation::IInspectable&) {
  if (active_.load() && frame_event_ != nullptr) {
    SetEvent(frame_event_);
  }
}

void WgcCaptureSession::OnItemClosed(
    const winrt::Windows::Graphics::Capture::GraphicsCaptureItem&,
    const winrt::Windows::Foundation::IInspectable&) {
  item_closed_.store(true);
  if (frame_event_ != nullptr) {
    SetEvent(frame_event_);
  }
}

common::Result<CapturedFrame> WgcCaptureSession::ConsumeLatestFrame(common::Logger& logger) {
  std::lock_guard<std::mutex> lock(mutex_);
  if (!active_.load() || !frame_pool_) {
    return common::Result<CapturedFrame>::Ok(CapturedFrame{});
  }
  if (item_closed_.load()) {
    return common::Result<CapturedFrame>::Err(common::ErrorCode::WindowClosed,
                                              "Captured target window was closed");
  }

  CapturedFrame output{};
  try {
    winrt::Windows::Graphics::Capture::Direct3D11CaptureFrame latest{nullptr};
    while (auto next = frame_pool_.TryGetNextFrame()) {
      if (latest) {
        latest.Close();
        ++output.dropped_stale_frames;
      }
      latest = std::move(next);
    }

    if (!latest) {
      return common::Result<CapturedFrame>::Ok(std::move(output));
    }

    const auto content_sz = latest.ContentSize();
    if (content_sz.Width <= 0 || content_sz.Height <= 0) {
      latest.Close();
      return common::Result<CapturedFrame>::Err(common::ErrorCode::InvalidFrame,
                                                "Received WGC frame with non-positive ContentSize");
    }

    const FrameDimensions dims{static_cast<uint32_t>(content_sz.Width),
                               static_cast<uint32_t>(content_sz.Height)};
    if (!IsValidDimensions(dims)) {
      latest.Close();
      return common::Result<CapturedFrame>::Err(common::ErrorCode::InvalidFrame,
                                                "Received WGC frame exceeding supported dimensions");
    }

    if (NeedsPoolRecreate(pool_size_, dims)) {
      frame_pool_.Recreate(
          winrt_device_,
          winrt::Windows::Graphics::DirectX::DirectXPixelFormat::B8G8R8A8UIntNormalized, 2,
          content_sz);
      pool_size_ = dims;
      output.pool_recreated = true;
      logger.Info("WGC", "Recreated capture frame pool to " + std::to_string(dims.width) + "x" +
                             std::to_string(dims.height));
    }

    auto access =
        latest.Surface().as<Windows::Graphics::DirectX::Direct3D11::IDirect3DDxgiInterfaceAccess>();
    const HRESULT hr = access->GetInterface(
        __uuidof(ID3D11Texture2D),
        reinterpret_cast<void**>(output.texture.ReleaseAndGetAddressOf()));
    if (FAILED(hr) || !output.texture) {
      latest.Close();
      return common::Result<CapturedFrame>::Err(
          common::ErrorCode::InvalidFrame,
          "IDirect3DDxgiInterfaceAccess::GetInterface(ID3D11Texture2D) failed",
          static_cast<int32_t>(hr));
    }

    output.content_size = dims;
    output.winrt_frame = std::move(latest);
    return common::Result<CapturedFrame>::Ok(std::move(output));
  } catch (const winrt::hresult_error& ex) {
    return common::Result<CapturedFrame>::Err(
        common::ErrorCode::Unexpected,
        "WinRT error consuming WGC frame: " + WinrtHStringToUtf8(ex.message()),
        ex.code().value);
  }
}

void WgcCaptureSession::Stop() noexcept {
  active_.store(false);
  std::lock_guard<std::mutex> lock(mutex_);
  StopLocked();
}

void WgcCaptureSession::StopLocked() noexcept {
  try {
    if (frame_pool_ && frame_arrived_token_.value != 0) {
      frame_pool_.FrameArrived(frame_arrived_token_);
      frame_arrived_token_ = {};
    }
    if (item_ && item_closed_token_.value != 0) {
      item_.Closed(item_closed_token_);
      item_closed_token_ = {};
    }
    if (session_) {
      session_.Close();
      session_ = nullptr;
    }
    if (frame_pool_) {
      frame_pool_.Close();
      frame_pool_ = nullptr;
    }
    item_ = nullptr;
    winrt_device_ = nullptr;
  } catch (...) {
  }

  if (frame_event_ != nullptr) {
    CloseHandle(frame_event_);
    frame_event_ = nullptr;
  }
}

std::string WgcCaptureSession::TargetDisplayName() const {
  std::lock_guard<std::mutex> lock(mutex_);
  return target_display_name_;
}

FrameDimensions WgcCaptureSession::CurrentPoolSize() const noexcept {
  std::lock_guard<std::mutex> lock(mutex_);
  return pool_size_;
}

}  // namespace nexus::capture
