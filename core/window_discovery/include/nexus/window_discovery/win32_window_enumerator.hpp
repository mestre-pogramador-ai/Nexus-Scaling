#pragma once

#include "nexus/common/logger.hpp"
#include "nexus/common/result.hpp"
#include "nexus/window_discovery/window_filter.hpp"

#include <Windows.h>

#include <cstdint>
#include <vector>

namespace nexus::window_discovery {

[[nodiscard]] std::vector<WindowCandidate> EnumerateEligibleWindows(
    uint64_t excluded_output_hwnd);

[[nodiscard]] common::Result<WindowCandidate> ValidateTargetWindow(
    uint64_t target_hwnd,
    uint64_t excluded_output_hwnd,
    common::Logger& logger);

}  // namespace nexus::window_discovery
