#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace nexus::window_discovery {

struct WindowCandidate {
  uint64_t hwnd_value = 0;
  uint32_t process_id = 0;
  std::string title;
  std::string process_name;
  bool visible = false;
  bool is_minimized = false;
  bool is_cloaked = false;
  bool is_tool_window = false;
  bool is_zero_area = false;
};

[[nodiscard]] bool IsSelfOrExcludedWindow(uint64_t candidate_hwnd,
                                          uint64_t excluded_output_hwnd) noexcept;

[[nodiscard]] bool IsEligibleForCaptureList(const WindowCandidate& candidate,
                                            uint64_t excluded_output_hwnd) noexcept;

[[nodiscard]] std::optional<WindowCandidate> FindBestTitleMatch(
    const std::vector<WindowCandidate>& candidates,
    std::string_view query,
    uint64_t excluded_output_hwnd);

}  // namespace nexus::window_discovery
