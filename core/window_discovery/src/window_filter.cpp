#include "nexus/window_discovery/window_filter.hpp"

#include <algorithm>
#include <cctype>

namespace nexus::window_discovery {

namespace {

std::string ToLowerAscii(std::string_view text) {
  std::string out;
  out.reserve(text.size());
  for (unsigned char c : text) {
    out.push_back(static_cast<char>(std::tolower(c)));
  }
  return out;
}

}  // namespace

bool IsSelfOrExcludedWindow(uint64_t candidate_hwnd, uint64_t excluded_output_hwnd) noexcept {
  if (candidate_hwnd == 0) {
    return true;
  }
  if (excluded_output_hwnd != 0 && candidate_hwnd == excluded_output_hwnd) {
    return true;
  }
  return false;
}

bool IsEligibleForCaptureList(const WindowCandidate& candidate,
                              uint64_t excluded_output_hwnd) noexcept {
  if (IsSelfOrExcludedWindow(candidate.hwnd_value, excluded_output_hwnd)) {
    return false;
  }
  if (!candidate.visible || candidate.is_cloaked || candidate.is_tool_window ||
      candidate.is_zero_area) {
    return false;
  }
  if (candidate.title.empty()) {
    return false;
  }
  return true;
}

std::optional<WindowCandidate> FindBestTitleMatch(const std::vector<WindowCandidate>& candidates,
                                                std::string_view query,
                                                uint64_t excluded_output_hwnd) {
  if (query.empty()) {
    return std::nullopt;
  }
  const std::string needle = ToLowerAscii(query);

  std::optional<WindowCandidate> prefix_match;
  std::optional<WindowCandidate> substring_match;

  for (const auto& candidate : candidates) {
    if (!IsEligibleForCaptureList(candidate, excluded_output_hwnd)) {
      continue;
    }
    const std::string hay = ToLowerAscii(candidate.title);
    if (hay == needle) {
      return candidate;
    }
    if (!prefix_match.has_value() && hay.rfind(needle, 0) == 0) {
      prefix_match = candidate;
    }
    if (!substring_match.has_value() && hay.find(needle) != std::string::npos) {
      substring_match = candidate;
    }
  }

  if (prefix_match.has_value()) {
    return prefix_match;
  }
  return substring_match;
}

}  // namespace nexus::window_discovery
