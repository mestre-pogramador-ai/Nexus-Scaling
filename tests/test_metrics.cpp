#include "test_harness.hpp"
#include "nexus/diagnostics/metrics.hpp"

using nexus::diagnostics::PipelineMetrics;

NEXUS_TEST(PipelineMetricsCountsAndFpsWindow) {
  PipelineMetrics metrics;
  metrics.Reset(1'000'000ULL);

  for (int i = 0; i < 60; ++i) {
    const uint64_t t = 1'000'000ULL + static_cast<uint64_t>(i) * 16'666ULL;
    metrics.RecordFrameReceived(1280, 720, t);
    metrics.RecordFramePresented(1920, 1080, 420, t + 500ULL);
  }
  // Cross the 1-second boundary
  metrics.RecordFrameReceived(1280, 720, 2'000'000ULL);
  metrics.RecordFramePresented(1920, 1080, 400, 2'000'500ULL);
  metrics.RecordFrameDropped(3);
  metrics.RecordInvalidFrame();
  metrics.RecordPoolRecreation();
  metrics.RecordSwapChainResize(1920, 1080);

  const auto snap = metrics.Snapshot();
  EXPECT_EQ(snap.frames_received, 61ULL);
  EXPECT_EQ(snap.frames_presented, 61ULL);
  EXPECT_EQ(snap.frames_dropped, 3ULL);
  EXPECT_EQ(snap.invalid_frames, 1ULL);
  EXPECT_EQ(snap.pool_recreations, 1ULL);
  EXPECT_EQ(snap.swapchain_resizes, 1ULL);
  EXPECT_EQ(snap.input_width, 1280U);
  EXPECT_EQ(snap.output_width, 1920U);
  EXPECT_TRUE(snap.capture_fps > 55.0 && snap.capture_fps < 65.0);
  EXPECT_TRUE(snap.present_fps > 55.0 && snap.present_fps < 65.0);

  const auto summary = metrics.FormatSummary();
  EXPECT_TRUE(summary.find("1280x720") != std::string::npos);
  EXPECT_TRUE(summary.find("1920x1080") != std::string::npos);
}
