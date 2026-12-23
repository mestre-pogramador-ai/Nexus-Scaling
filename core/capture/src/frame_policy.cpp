#include "nexus/capture/frame_policy.hpp"

#include <algorithm>

namespace nexus::capture {

bool IsValidDimensions(FrameDimensions dims) noexcept {
  return dims.width > 0U && dims.height > 0U && dims.width <= kMaxSupportedDimension &&
         dims.height <= kMaxSupportedDimension;
}

bool NeedsPoolRecreate(FrameDimensions current_pool, FrameDimensions incoming_content) noexcept {
  if (!IsValidDimensions(incoming_content)) {
    return false;
  }
  return current_pool.width != incoming_content.width ||
         current_pool.height != incoming_content.height;
}

ViewportRect ComputeAspectFitViewport(FrameDimensions source, FrameDimensions output) noexcept {
  if (!IsValidDimensions(source) || !IsValidDimensions(output)) {
    return ViewportRect{};
  }

  const double src_w = static_cast<double>(source.width);
  const double src_h = static_cast<double>(source.height);
  const double dst_w = static_cast<double>(output.width);
  const double dst_h = static_cast<double>(output.height);

  const double scale = std::min(dst_w / src_w, dst_h / src_h);
  const float fit_w = static_cast<float>(src_w * scale);
  const float fit_h = static_cast<float>(src_h * scale);
  const float x = static_cast<float>((dst_w - static_cast<double>(fit_w)) * 0.5);
  const float y = static_cast<float>((dst_h - static_cast<double>(fit_h)) * 0.5);

  return ViewportRect{x, y, fit_w, fit_h};
}

}  // namespace nexus::capture
