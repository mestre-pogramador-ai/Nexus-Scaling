#pragma once

#include <cstdint>
#include <string>

namespace nexus::diagnostics {

struct MetricsSnapshot {
  uint64_t frames_received = 0;
  uint64_t frames_presented = 0;
  uint64_t frames_dropped = 0;
  uint64_t invalid_frames = 0;
  uint64_t pool_recreations = 0;
  uint64_t swapchain_resizes = 0;
  uint32_t input_width = 0;
  uint32_t input_height = 0;
  uint32_t output_width = 0;
  uint32_t output_height = 0;
  double capture_fps = 0.0;
  double present_fps = 0.0;
  uint64_t last_present_cpu_us = 0;
};

class PipelineMetrics {
 public:
  void Reset(uint64_t now_us = 0) noexcept;

  void RecordFrameReceived(uint32_t width, uint32_t height, uint64_t now_us) noexcept;
  void RecordFramePresented(uint32_t out_width, uint32_t out_height, uint64_t cpu_duration_us,
                            uint64_t now_us) noexcept;
  void RecordFrameDropped(uint64_t count = 1) noexcept;
  void RecordInvalidFrame() noexcept;
  void RecordPoolRecreation() noexcept;
  void RecordSwapChainResize(uint32_t out_width, uint32_t out_height) noexcept;

  [[nodiscard]] MetricsSnapshot Snapshot() const noexcept;
  [[nodiscard]] std::string FormatSummary() const;

 private:
  void UpdateWindowCounters(uint64_t now_us) noexcept;

  MetricsSnapshot current_{};
  uint64_t window_start_us_ = 0;
  uint64_t window_received_ = 0;
  uint64_t window_presented_ = 0;
};

}  // namespace nexus::diagnostics
