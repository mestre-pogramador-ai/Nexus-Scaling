#include "nexus/diagnostics/metrics.hpp"

#include <iomanip>
#include <sstream>

namespace nexus::diagnostics {

namespace {
constexpr uint64_t kFpsWindowUs = 1'000'000ULL;
}  // namespace

void PipelineMetrics::Reset(uint64_t now_us) noexcept {
  current_ = MetricsSnapshot{};
  window_start_us_ = now_us;
  window_received_ = 0;
  window_presented_ = 0;
}

void PipelineMetrics::UpdateWindowCounters(uint64_t now_us) noexcept {
  if (window_start_us_ == 0) {
    window_start_us_ = now_us;
    return;
  }
  if (now_us < window_start_us_) {
    window_start_us_ = now_us;
    window_received_ = 0;
    window_presented_ = 0;
    return;
  }
  const uint64_t elapsed_us = now_us - window_start_us_;
  if (elapsed_us >= kFpsWindowUs) {
    const double seconds = static_cast<double>(elapsed_us) / 1'000'000.0;
    current_.capture_fps = static_cast<double>(window_received_) / seconds;
    current_.present_fps = static_cast<double>(window_presented_) / seconds;
    window_start_us_ = now_us;
    window_received_ = 0;
    window_presented_ = 0;
  }
}

void PipelineMetrics::RecordFrameReceived(uint32_t width, uint32_t height,
                                          uint64_t now_us) noexcept {
  ++current_.frames_received;
  ++window_received_;
  current_.input_width = width;
  current_.input_height = height;
  UpdateWindowCounters(now_us);
}

void PipelineMetrics::RecordFramePresented(uint32_t out_width, uint32_t out_height,
                                           uint64_t cpu_duration_us, uint64_t now_us) noexcept {
  ++current_.frames_presented;
  ++window_presented_;
  current_.output_width = out_width;
  current_.output_height = out_height;
  current_.last_present_cpu_us = cpu_duration_us;
  UpdateWindowCounters(now_us);
}

void PipelineMetrics::RecordFrameDropped(uint64_t count) noexcept {
  current_.frames_dropped += count;
}

void PipelineMetrics::RecordInvalidFrame() noexcept { ++current_.invalid_frames; }

void PipelineMetrics::RecordPoolRecreation() noexcept { ++current_.pool_recreations; }

void PipelineMetrics::RecordSwapChainResize(uint32_t out_width, uint32_t out_height) noexcept {
  ++current_.swapchain_resizes;
  current_.output_width = out_width;
  current_.output_height = out_height;
}

MetricsSnapshot PipelineMetrics::Snapshot() const noexcept { return current_; }

std::string PipelineMetrics::FormatSummary() const {
  std::ostringstream oss;
  oss << std::fixed << std::setprecision(1)
      << "in=" << current_.input_width << "x" << current_.input_height
      << " out=" << current_.output_width << "x" << current_.output_height
      << " rx=" << current_.frames_received
      << " tx=" << current_.frames_presented
      << " drop=" << current_.frames_dropped
      << " invalid=" << current_.invalid_frames
      << " pool_recreate=" << current_.pool_recreations
      << " resize=" << current_.swapchain_resizes
      << " cap_fps=" << current_.capture_fps
      << " pres_fps=" << current_.present_fps
      << " cpu_us=" << current_.last_present_cpu_us;
  return oss.str();
}

}  // namespace nexus::diagnostics
