#include "test_harness.hpp"
#include "nexus/capture/frame_policy.hpp"

using nexus::capture::ComputeAspectFitViewport;
using nexus::capture::FrameDimensions;
using nexus::capture::IsValidDimensions;
using nexus::capture::NeedsPoolRecreate;

NEXUS_TEST(FrameDimensionsValidation) {
  EXPECT_FALSE(IsValidDimensions({0, 720}));
  EXPECT_FALSE(IsValidDimensions({1280, 0}));
  EXPECT_FALSE(IsValidDimensions({20000, 1080}));
  EXPECT_TRUE(IsValidDimensions({1280, 720}));
  EXPECT_TRUE(IsValidDimensions({16384, 16384}));
}

NEXUS_TEST(PoolRecreatePolicy) {
  EXPECT_FALSE(NeedsPoolRecreate({1280, 720}, {1280, 720}));
  EXPECT_TRUE(NeedsPoolRecreate({1280, 720}, {1920, 1080}));
  EXPECT_FALSE(NeedsPoolRecreate({1280, 720}, {0, 720}));
}

NEXUS_TEST(AspectFitViewportLetterboxAndPillarbox) {
  // 16:9 inside 16:9 -> exact full viewport
  auto exact = ComputeAspectFitViewport({1280, 720}, {1920, 1080});
  EXPECT_NEAR(exact.x, 0.0, 0.01);
  EXPECT_NEAR(exact.y, 0.0, 0.01);
  EXPECT_NEAR(exact.width, 1920.0, 0.01);
  EXPECT_NEAR(exact.height, 1080.0, 0.01);

  // 4:3 (800x600) inside 16:9 (1920x1080) -> pillarboxed (height=1080, width=1440, x=240)
  auto pillar = ComputeAspectFitViewport({800, 600}, {1920, 1080});
  EXPECT_NEAR(pillar.x, 240.0, 0.01);
  EXPECT_NEAR(pillar.y, 0.0, 0.01);
  EXPECT_NEAR(pillar.width, 1440.0, 0.01);
  EXPECT_NEAR(pillar.height, 1080.0, 0.01);

  // 21:9 (2520x1080) inside 16:9 (1920x1080) -> letterboxed (width=1920, height=822.857)
  auto letter = ComputeAspectFitViewport({2520, 1080}, {1920, 1080});
  EXPECT_NEAR(letter.x, 0.0, 0.01);
  EXPECT_NEAR(letter.width, 1920.0, 0.01);
  EXPECT_TRUE(letter.y > 120.0f && letter.y < 135.0f);
}
