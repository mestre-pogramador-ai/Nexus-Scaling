#pragma once

#include "nexus/common/result.hpp"

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace nexus::common {

struct CliOptions {
  bool show_help = false;
  bool list_windows = false;
  bool use_picker = false;
  std::optional<std::string> window_title;
  std::optional<uint64_t> window_hwnd;
  uint32_t output_width = 1280;
  uint32_t output_height = 720;
  bool vsync = true;
  bool verbose = false;
  std::optional<std::string> log_file;
};

[[nodiscard]] Result<CliOptions> ParseCliOptions(const std::vector<std::string>& args);
[[nodiscard]] std::string FormatCliHelp();

}  // namespace nexus::common
