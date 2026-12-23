#include "nexus/presentation/dxgi_output_window.hpp"
#include "nexus/graphics/d3d11_device.hpp"

#include <dxgi1_5.h>

#include <algorithm>

namespace nexus::presentation {

namespace {

constexpr wchar_t kWindowClassName[] = L"NexusScalingV01OutputWindow";

#ifndef WDA_EXCLUDEFROMCAPTURE
#define WDA_EXCLUDEFROMCAPTURE 0x00000011
#endif

}  // namespace

DxgiOutputWindow::~DxgiOutputWindow() { Shutdown(); }

common::Result<void> DxgiOutputWindow::Initialize(ID3D11Device* device,
                                                  IDXGIFactory2* dxgi_factory,
                                                  uint32_t width,
                                                  uint32_t height,
                                                  bool vsync,
                                                  bool tearing_supported,
                                                  common::Logger& logger) {
  if (device == nullptr || dxgi_factory == nullptr) {
    return common::Result<void>::Err(common::ErrorCode::InvalidArgument,
                                     "DxgiOutputWindow::Initialize received null D3D11/DXGI ptr");
  }

  vsync_ = vsync;
  tearing_supported_ = tearing_supported;

  HINSTANCE hinst = GetModuleHandleW(nullptr);
  WNDCLASSEXW wc{};
  wc.cbSize = sizeof(wc);
  wc.style = CS_HREDRAW | CS_VREDRAW;
  wc.lpfnWndProc = &DxgiOutputWindow::WindowProc;
  wc.hInstance = hinst;
  wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
  wc.hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
  wc.lpszClassName = kWindowClassName;

  if (RegisterClassExW(&wc) == 0) {
    const DWORD err = GetLastError();
    if (err != ERROR_CLASS_ALREADY_EXISTS) {
      return common::Result<void>::Err(common::ErrorCode::SwapChainFailed,
                                       "RegisterClassExW failed");
    }
  }

  RECT rect{0, 0, static_cast<LONG>(width), static_cast<LONG>(height)};
  AdjustWindowRectEx(&rect, WS_OVERLAPPEDWINDOW, FALSE, 0);

  hwnd_ = CreateWindowExW(
      0, kWindowClassName, L"NEXUS SCALING V0.1 — Output (ESC to exit)", WS_OVERLAPPEDWINDOW,
      CW_USEDEFAULT, CW_USEDEFAULT, rect.right - rect.left, rect.bottom - rect.top, nullptr,
      nullptr, hinst, this);
  if (hwnd_ == nullptr) {
    return common::Result<void>::Err(common::ErrorCode::SwapChainFailed,
                                     "CreateWindowExW failed for output window");
  }

  // Exclude output window from WGC capture to prevent self-capture loops.
  if (SetWindowDisplayAffinity(hwnd_, WDA_EXCLUDEFROMCAPTURE) == FALSE) {
    logger.Warn("Presentation",
                "SetWindowDisplayAffinity(WDA_EXCLUDEFROMCAPTURE) failed; relying on HWND filter.");
  } else {
    logger.Info("Presentation",
                "Output window marked with WDA_EXCLUDEFROMCAPTURE to prevent capture loop.");
  }

  client_size_ = {width, height};
  pending_size_ = client_size_;

  DXGI_SWAP_CHAIN_DESC1 sc_desc{};
  sc_desc.Width = width;
  sc_desc.Height = height;
  sc_desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
  sc_desc.SampleDesc.Count = 1;
  sc_desc.SampleDesc.Quality = 0;
  sc_desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
  sc_desc.BufferCount = 2;
  sc_desc.Scaling = DXGI_SCALING_STRETCH;
  sc_desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
  sc_desc.AlphaMode = DXGI_ALPHA_MODE_IGNORE;
  sc_desc.Flags = (!vsync_ && tearing_supported_) ? DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING : 0;

  HRESULT hr = dxgi_factory->CreateSwapChainForHwnd(device, hwnd_, &sc_desc, nullptr, nullptr,
                                                    swap_chain_.ReleaseAndGetAddressOf());
  if (FAILED(hr) || !swap_chain_) {
    Shutdown();
    return common::Result<void>::Err(
        common::ErrorCode::SwapChainFailed,
        "CreateSwapChainForHwnd (DXGI Flip Model) failed: " + graphics::FormatHResult(hr),
        static_cast<int32_t>(hr));
  }

  dxgi_factory->MakeWindowAssociation(hwnd_, DXGI_MWA_NO_ALT_ENTER);

  auto rtv_res = CreateBackBufferRtv(device);
  if (!rtv_res) {
    Shutdown();
    return rtv_res.error();
  }

  ShowWindow(hwnd_, SW_SHOW);
  UpdateWindow(hwnd_);

  logger.Info("Presentation", "Created DXGI Flip Model SwapChain (" + std::to_string(width) +
                                  "x" + std::to_string(height) +
                                  ", vsync=" + (vsync_ ? "on" : "off") + ")");
  return common::Result<void>::Ok();
}

common::Result<void> DxgiOutputWindow::CreateBackBufferRtv(ID3D11Device* device) {
  rtv_.Reset();
  Microsoft::WRL::ComPtr<ID3D11Texture2D> back_buffer;
  HRESULT hr = swap_chain_->GetBuffer(0, IID_PPV_ARGS(back_buffer.GetAddressOf()));
  if (FAILED(hr) || !back_buffer) {
    return common::Result<void>::Err(
        common::ErrorCode::SwapChainFailed,
        "IDXGISwapChain1::GetBuffer failed: " + graphics::FormatHResult(hr),
        static_cast<int32_t>(hr));
  }

  hr = device->CreateRenderTargetView(back_buffer.Get(), nullptr, rtv_.GetAddressOf());
  if (FAILED(hr) || !rtv_) {
    return common::Result<void>::Err(
        common::ErrorCode::SwapChainFailed,
        "CreateRenderTargetView for back buffer failed: " + graphics::FormatHResult(hr),
        static_cast<int32_t>(hr));
  }
  return common::Result<void>::Ok();
}

bool DxgiOutputWindow::WaitAndPumpMessages(HANDLE frame_event, uint32_t timeout_ms) {
  MSG msg{};
  while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE) != FALSE) {
    if (msg.message == WM_QUIT) {
      close_requested_ = true;
      return false;
    }
    TranslateMessage(&msg);
    DispatchMessageW(&msg);
  }

  if (close_requested_) {
    return false;
  }

  if (frame_event != nullptr) {
    MsgWaitForMultipleObjects(1, &frame_event, FALSE, timeout_ms, QS_ALLINPUT);
  } else {
    MsgWaitForMultipleObjects(0, nullptr, FALSE, timeout_ms, QS_ALLINPUT);
  }

  while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE) != FALSE) {
    if (msg.message == WM_QUIT) {
      close_requested_ = true;
      return false;
    }
    TranslateMessage(&msg);
    DispatchMessageW(&msg);
  }

  return !close_requested_;
}

common::Result<bool> DxgiOutputWindow::ApplyPendingResize(ID3D11Device* device,
                                                            common::Logger& logger) {
  if (!resize_pending_ || minimized_) {
    return common::Result<bool>::Ok(false);
  }
  resize_pending_ = false;

  if (!capture::IsValidDimensions(pending_size_)) {
    return common::Result<bool>::Ok(false);
  }
  if (pending_size_ == client_size_) {
    return common::Result<bool>::Ok(false);
  }

  rtv_.Reset();
  const UINT flags = (!vsync_ && tearing_supported_) ? DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING : 0;
  const HRESULT hr = swap_chain_->ResizeBuffers(0, pending_size_.width, pending_size_.height,
                                                DXGI_FORMAT_UNKNOWN, flags);
  if (FAILED(hr)) {
    if (hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET) {
      return common::Result<bool>::Err(
          common::ErrorCode::DeviceLost,
          "Device lost during ResizeBuffers: " + graphics::FormatHResult(hr),
          static_cast<int32_t>(hr));
    }
    return common::Result<bool>::Err(
        common::ErrorCode::SwapChainFailed,
        "ResizeBuffers failed: " + graphics::FormatHResult(hr), static_cast<int32_t>(hr));
  }

  auto rtv_res = CreateBackBufferRtv(device);
  if (!rtv_res) {
    return rtv_res.error();
  }

  client_size_ = pending_size_;
  logger.Info("Presentation", "Resized SwapChain to " + std::to_string(client_size_.width) + "x" +
                                  std::to_string(client_size_.height));
  return common::Result<bool>::Ok(true);
}

common::Result<void> DxgiOutputWindow::Present(common::Logger& logger) {
  if (!swap_chain_) {
    return common::Result<void>::Err(common::ErrorCode::SwapChainFailed,
                                     "Present called with null SwapChain");
  }

  const UINT sync_interval = vsync_ ? 1U : 0U;
  const UINT flags = (!vsync_ && tearing_supported_) ? DXGI_PRESENT_ALLOW_TEARING : 0U;
  const HRESULT hr = swap_chain_->Present(sync_interval, flags);
  if (FAILED(hr)) {
    if (hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET) {
      return common::Result<void>::Err(
          common::ErrorCode::DeviceLost,
          "Device lost during Present: " + graphics::FormatHResult(hr), static_cast<int32_t>(hr));
    }
    logger.Warn("Presentation", "IDXGISwapChain1::Present returned " + graphics::FormatHResult(hr));
    return common::Result<void>::Err(common::ErrorCode::SwapChainFailed,
                                     "Present failed: " + graphics::FormatHResult(hr),
                                     static_cast<int32_t>(hr));
  }
  return common::Result<void>::Ok();
}

void DxgiOutputWindow::Shutdown() noexcept {
  rtv_.Reset();
  swap_chain_.Reset();
  if (hwnd_ != nullptr) {
    DestroyWindow(hwnd_);
    hwnd_ = nullptr;
  }
}

LRESULT CALLBACK DxgiOutputWindow::WindowProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {
  DxgiOutputWindow* self = nullptr;
  if (msg == WM_NCCREATE) {
    auto* cs = reinterpret_cast<CREATESTRUCTW*>(lparam);
    self = static_cast<DxgiOutputWindow*>(cs->lpCreateParams);
    SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
  } else {
    self = reinterpret_cast<DxgiOutputWindow*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
  }

  if (self != nullptr) {
    switch (msg) {
      case WM_SIZE: {
        const uint32_t w = LOWORD(lparam);
        const uint32_t h = HIWORD(lparam);
        if (wparam == SIZE_MINIMIZED || w == 0 || h == 0) {
          self->minimized_ = true;
        } else {
          self->minimized_ = false;
          self->pending_size_ = {w, h};
          self->resize_pending_ = true;
        }
        return 0;
      }
      case WM_KEYDOWN:
        if (wparam == VK_ESCAPE) {
          self->close_requested_ = true;
          PostMessageW(hwnd, WM_CLOSE, 0, 0);
          return 0;
        }
        break;
      case WM_CLOSE:
        self->close_requested_ = true;
        DestroyWindow(hwnd);
        return 0;
      case WM_DESTROY:
        self->close_requested_ = true;
        self->hwnd_ = nullptr;
        PostQuitMessage(0);
        return 0;
      default:
        break;
    }
  }

  return DefWindowProcW(hwnd, msg, wparam, lparam);
}

}  // namespace nexus::presentation
