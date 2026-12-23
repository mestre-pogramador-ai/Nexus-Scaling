#include "nexus/v01_pipeline.hpp"

#include "nexus/capture/wgc_capture_session.hpp"
#include "nexus/diagnostics/metrics.hpp"
#include "nexus/graphics/blit_renderer.hpp"
#include "nexus/graphics/d3d11_device.hpp"
#include "nexus/presentation/dxgi_output_window.hpp"
#include "nexus/window_discovery/win32_window_enumerator.hpp"

#include <winrt/Windows.Foundation.h>
#include <winrt/base.h>

#include <chrono>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace nexus {

namespace {

uint64_t NowMicroseconds() {
  using namespace std::chrono;
  return static_cast<uint64_t>(
      duration_cast<microseconds>(steady_clock::now().time_since_epoch()).count());
}

void PrintEligibleWindows(const std::vector<window_discovery::WindowCandidate>& windows) {
  std::cout << "Eligible windows (" << windows.size() << "):\n";
  for (size_t i = 0; i < windows.size(); ++i) {
    const auto& w = windows[i];
    std::cout << "  [" << i << "] HWND=0x" << std::hex << std::uppercase << w.hwnd_value
              << std::dec << " PID=" << w.process_id;
    if (!w.process_name.empty()) {
      std::cout << " (" << w.process_name << ")";
    }
    std::cout << " \"" << w.title << "\"";
    if (w.is_minimized) {
      std::cout << " [minimized]";
    }
    std::cout << "\n";
  }
}

}  // namespace

int RunV01Prototype(const common::CliOptions& options, common::Logger& logger) {
  winrt::init_apartment(winrt::apartment_type::multi_threaded);

  if (options.list_windows) {
    const auto windows = window_discovery::EnumerateEligibleWindows(0);
    PrintEligibleWindows(windows);
    return 0;
  }

  if (!capture::WgcCaptureSession::IsSupported()) {
    logger.Error("V0.1", "Windows Graphics Capture is not supported in this environment.");
    return 1;
  }

  graphics::D3D11Device d3d;
  if (auto res = d3d.Initialize(logger); !res) {
    logger.Error("V0.1", res.error().message);
    return 1;
  }

  graphics::BlitRenderer renderer;
  if (auto res = renderer.Initialize(d3d.Device(), logger); !res) {
    logger.Error("V0.1", res.error().message);
    return 1;
  }

  presentation::DxgiOutputWindow output_window;
  if (auto res = output_window.Initialize(d3d.Device(), d3d.DxgiFactory(), options.output_width,
                                          options.output_height, options.vsync,
                                          d3d.GetAdapterInfo().tearing_supported, logger);
      !res) {
    logger.Error("V0.1", res.error().message);
    return 1;
  }

  const uint64_t excluded_output_hwnd = output_window.WindowHandleValue();
  capture::WgcCaptureSession capture;

  auto pump_for_picker = [&output_window]() -> bool {
    return output_window.WaitAndPumpMessages(nullptr, 0);
  };

  if (options.use_picker) {
    if (auto res = capture.StartWithPicker(output_window.WindowHandle(), d3d.WinrtDevice(), logger,
                                           pump_for_picker);
        !res) {
      logger.Error("V0.1", res.error().message);
      output_window.Shutdown();
      return 1;
    }
  } else {
    uint64_t target_hwnd = 0;
    if (options.window_hwnd.has_value()) {
      target_hwnd = options.window_hwnd.value();
    } else if (options.window_title.has_value()) {
      const auto windows = window_discovery::EnumerateEligibleWindows(excluded_output_hwnd);
      const auto match = window_discovery::FindBestTitleMatch(windows, options.window_title.value(),
                                                              excluded_output_hwnd);
      if (!match.has_value()) {
        logger.Error("V0.1",
                     "No eligible window matched title: \"" + options.window_title.value() + "\"");
        PrintEligibleWindows(windows);
        output_window.Shutdown();
        return 1;
      }
      target_hwnd = match->hwnd_value;
    } else {
      // Interactive fallback on console or picker prompt
      const auto windows = window_discovery::EnumerateEligibleWindows(excluded_output_hwnd);
      if (windows.empty()) {
        logger.Error("V0.1", "No eligible windows found to capture.");
        output_window.Shutdown();
        return 1;
      }
      PrintEligibleWindows(windows);
      std::cout << "Select window index (or 'p' for Windows picker): ";
      std::string choice;
      std::getline(std::cin, choice);
      if (choice == "p" || choice == "P") {
        if (auto res = capture.StartWithPicker(output_window.WindowHandle(), d3d.WinrtDevice(),
                                               logger, pump_for_picker);
            !res) {
          logger.Error("V0.1", res.error().message);
          output_window.Shutdown();
          return 1;
        }
      } else {
        try {
          const size_t idx = std::stoull(choice);
          if (idx >= windows.size()) {
            logger.Error("V0.1", "Window index out of range.");
            output_window.Shutdown();
            return 1;
          }
          target_hwnd = windows[idx].hwnd_value;
        } catch (...) {
          logger.Error("V0.1", "Invalid selection input.");
          output_window.Shutdown();
          return 1;
        }
      }
    }

    if (target_hwnd != 0) {
      auto valid = window_discovery::ValidateTargetWindow(target_hwnd, excluded_output_hwnd, logger);
      if (!valid) {
        logger.Error("V0.1", valid.error().message);
        output_window.Shutdown();
        return 1;
      }
      if (auto res = capture.StartForHwnd(target_hwnd, excluded_output_hwnd, d3d.WinrtDevice(),
                                          logger);
          !res) {
        logger.Error("V0.1", res.error().message);
        output_window.Shutdown();
        return 1;
      }
    }
  }

  diagnostics::PipelineMetrics metrics;
  metrics.Reset(NowMicroseconds());
  uint64_t last_log_us = NowMicroseconds();
  constexpr uint64_t kStatsLogIntervalUs = 2'000'000ULL;

  int exit_code = 0;
  while (output_window.WaitAndPumpMessages(capture.FrameArrivedEvent(), 100)) {
    if (d3d.CheckDeviceRemoved(logger)) {
      exit_code = 2;
      break;
    }

    auto resize_res = output_window.ApplyPendingResize(d3d.Device(), logger);
    if (!resize_res) {
      logger.Error("V0.1", resize_res.error().message);
      exit_code = 2;
      break;
    }
    if (resize_res.value()) {
      const auto out_sz = output_window.ClientSize();
      metrics.RecordSwapChainResize(out_sz.width, out_sz.height);
    }

    auto frame_res = capture.ConsumeLatestFrame(logger);
    if (!frame_res) {
      if (frame_res.error().code == common::ErrorCode::WindowClosed) {
        logger.Info("V0.1", "Target window closed; exiting cleanly.");
        break;
      }
      metrics.RecordInvalidFrame();
      logger.Warn("V0.1", frame_res.error().message);
      continue;
    }

    auto frame = std::move(frame_res.value());
    if (frame.dropped_stale_frames > 0) {
      metrics.RecordFrameDropped(frame.dropped_stale_frames);
    }
    if (frame.pool_recreated) {
      metrics.RecordPoolRecreation();
    }

    if (!frame.texture) {
      continue;
    }

    const uint64_t rx_now = NowMicroseconds();
    metrics.RecordFrameReceived(frame.content_size.width, frame.content_size.height, rx_now);

    if (output_window.IsMinimized() || output_window.BackBufferRtv() == nullptr) {
      frame.winrt_frame.Close();
      continue;
    }

    const uint64_t render_start_us = NowMicroseconds();
    const auto out_sz = output_window.ClientSize();
    auto render_res = renderer.RenderFrame(d3d.Device(), d3d.Context(), frame.texture.Get(),
                                           frame.content_size, output_window.BackBufferRtv(),
                                           out_sz, logger);
    frame.winrt_frame.Close();

    if (!render_res) {
      logger.Warn("V0.1", render_res.error().message);
      continue;
    }

    auto present_res = output_window.Present(logger);
    if (!present_res) {
      if (present_res.error().code == common::ErrorCode::DeviceLost) {
        logger.Error("V0.1", present_res.error().message);
        exit_code = 2;
        break;
      }
      continue;
    }

    const uint64_t render_end_us = NowMicroseconds();
    metrics.RecordFramePresented(out_sz.width, out_sz.height, render_end_us - render_start_us,
                                 render_end_us);

    if (render_end_us - last_log_us >= kStatsLogIntervalUs) {
      logger.Info("Metrics", metrics.FormatSummary());
      last_log_us = render_end_us;
    }
  }

  logger.Info("V0.1", "Shutting down capture and output window. Final metrics: " +
                          metrics.FormatSummary());
  capture.Stop();
  output_window.Shutdown();
  return exit_code;
}

}  // namespace nexus
