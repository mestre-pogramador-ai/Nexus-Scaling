#pragma once

#include <cstdint>

namespace nexus::capture {

inline constexpr uint32_t kMaxSupportedDimension = 16384U;

struct FrameDimensions {
  uint32_t width = 0;
  uint32_t height = 0;

  [[nodiscard]] bool operator==(const FrameDimensions& other) const noexcept = default;
};

struct ViewportRect {
  float x = 0.0f;
  float y = 0.0f;
  float width = 0.0f;
  float height = 0.0f;
};

[[nodiscard]] bool IsValidDimensions(FrameDimensions dims) noexcept;

[[nodiscard]] bool NeedsPoolRecreate(FrameDimensions current_pool,
                                     FrameDimensions incoming_content) noexcept;

// Computes an aspect-preserving viewport centered inside the output surface.
// Returns zeroed viewport if either source or output has invalid dimensions.
[[nodiscard]] ViewportRect ComputeAspectFitViewport(FrameDimensions source,
                                                    FrameDimensions output) noexcept;

}  // namespace nexus::capture
