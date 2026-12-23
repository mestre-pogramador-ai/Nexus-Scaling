#include "test_harness.hpp"
#include "nexus/common/cli_options.hpp"

using nexus::common::ErrorCode;
using nexus::common::ParseCliOptions;

NEXUS_TEST(CliDefaults) {
  auto res = ParseCliOptions({"nexus_v01_capture"});
  EXPECT_TRUE(res.ok());
  EXPECT_FALSE(res.value().show_help);
  EXPECT_FALSE(res.value().list_windows);
  EXPECT_FALSE(res.value().use_picker);
  EXPECT_EQ(res.value().output_width, 1280U);
  EXPECT_EQ(res.value().output_height, 720U);
  EXPECT_TRUE(res.value().vsync);
}

NEXUS_TEST(CliParsesValidFlagsAndHexHwnd) {
  auto res = ParseCliOptions({"nexus_v01_capture", "--hwnd", "0x1A2B", "--width", "1920",
                              "--height", "1080", "--no-vsync", "--verbose", "--log-file",
                              "v01.log"});
  EXPECT_TRUE(res.ok());
  EXPECT_TRUE(res.value().window_hwnd.has_value());
  EXPECT_EQ(res.value().window_hwnd.value(), 0x1A2BULL);
  EXPECT_EQ(res.value().output_width, 1920U);
  EXPECT_EQ(res.value().output_height, 1080U);
  EXPECT_FALSE(res.value().vsync);
  EXPECT_TRUE(res.value().verbose);
  EXPECT_EQ(res.value().log_file.value(), std::string("v01.log"));
}

NEXUS_TEST(CliRejectsConflictingTargetFlags) {
  auto res1 = ParseCliOptions({"nexus_v01_capture", "--title", "Game", "--hwnd", "1234"});
  EXPECT_FALSE(res1.ok());
  EXPECT_EQ(res1.error().code, ErrorCode::InvalidArgument);

  auto res2 = ParseCliOptions({"nexus_v01_capture", "--picker", "--title", "Game"});
  EXPECT_FALSE(res2.ok());
  EXPECT_EQ(res2.error().code, ErrorCode::InvalidArgument);
}

NEXUS_TEST(CliRejectsInvalidDimensionsAndUnknownFlags) {
  auto res_zero = ParseCliOptions({"nexus_v01_capture", "--width", "0"});
  EXPECT_FALSE(res_zero.ok());

  auto res_huge = ParseCliOptions({"nexus_v01_capture", "--height", "99999"});
  EXPECT_FALSE(res_huge.ok());

  auto res_unknown = ParseCliOptions({"nexus_v01_capture", "--unknown-flag"});
  EXPECT_FALSE(res_unknown.ok());

  auto res_missing = ParseCliOptions({"nexus_v01_capture", "--title"});
  EXPECT_FALSE(res_missing.ok());
}
