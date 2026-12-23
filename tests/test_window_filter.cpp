#include "test_harness.hpp"
#include "nexus/window_discovery/window_filter.hpp"

using nexus::window_discovery::FindBestTitleMatch;
using nexus::window_discovery::IsEligibleForCaptureList;
using nexus::window_discovery::IsSelfOrExcludedWindow;
using nexus::window_discovery::WindowCandidate;

NEXUS_TEST(SelfWindowExclusionPreventsCaptureLoop) {
  constexpr uint64_t kOutputHwnd = 0xDEAD0001ULL;
  EXPECT_TRUE(IsSelfOrExcludedWindow(0, kOutputHwnd));
  EXPECT_TRUE(IsSelfOrExcludedWindow(kOutputHwnd, kOutputHwnd));
  EXPECT_FALSE(IsSelfOrExcludedWindow(0xBEEF0002ULL, kOutputHwnd));

  WindowCandidate self_win{kOutputHwnd, 100, "NEXUS SCALING V0.1", "nexus.exe",
                           true, false, false, false, false};
  EXPECT_FALSE(IsEligibleForCaptureList(self_win, kOutputHwnd));
}

NEXUS_TEST(WindowEligibilityFiltersIneligibleWindows) {
  WindowCandidate good{10, 200, "Notepad", "notepad.exe", true, false, false, false, false};
  EXPECT_TRUE(IsEligibleForCaptureList(good, 999));

  WindowCandidate hidden = good;
  hidden.visible = false;
  EXPECT_FALSE(IsEligibleForCaptureList(hidden, 999));

  WindowCandidate cloaked = good;
  cloaked.is_cloaked = true;
  EXPECT_FALSE(IsEligibleForCaptureList(cloaked, 999));

  WindowCandidate tool = good;
  tool.is_tool_window = true;
  EXPECT_FALSE(IsEligibleForCaptureList(tool, 999));

  WindowCandidate empty_title = good;
  empty_title.title.clear();
  EXPECT_FALSE(IsEligibleForCaptureList(empty_title, 999));
}

NEXUS_TEST(TitleMatchPrefersExactThenPrefixThenSubstringAndSkipsSelf) {
  constexpr uint64_t kOutputHwnd = 500;
  std::vector<WindowCandidate> list{
      {kOutputHwnd, 1, "My Game", "nexus.exe", true, false, false, false, false},
      {101, 2, "Launcher for My Game", "launcher.exe", true, false, false, false, false},
      {102, 3, "My Game - DX11", "game.exe", true, false, false, false, false},
      {103, 4, "My Game", "exact.exe", true, false, false, false, false},
  };

  auto exact = FindBestTitleMatch(list, "my game", kOutputHwnd);
  EXPECT_TRUE(exact.has_value());
  EXPECT_EQ(exact->hwnd_value, 103ULL);

  auto prefix = FindBestTitleMatch(list, "my game -", kOutputHwnd);
  EXPECT_TRUE(prefix.has_value());
  EXPECT_EQ(prefix->hwnd_value, 102ULL);

  auto sub = FindBestTitleMatch(list, "launcher", kOutputHwnd);
  EXPECT_TRUE(sub.has_value());
  EXPECT_EQ(sub->hwnd_value, 101ULL);

  auto none = FindBestTitleMatch(list, "nonexistent", kOutputHwnd);
  EXPECT_FALSE(none.has_value());
}
