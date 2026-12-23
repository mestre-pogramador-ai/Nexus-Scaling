#include "nexus/common/cli_options.hpp"

#include <charconv>
#include <cstdlib>
#include <limits>

namespace nexus::common {

namespace {

Result<uint32_t> ParsePositiveUint32(const std::string& raw, const std::string& flag_name) {
  if (raw.empty()) {
    return Result<uint32_t>::Err(ErrorCode::InvalidArgument,
                                  "Missing numeric value for " + flag_name);
  }
  uint64_t value = 0;
  const auto* begin = raw.data();
  const auto* end = raw.data() + raw.size();
  const auto [ptr, ec] = std::from_chars(begin, end, value, 10);
  if (ec != std::errc() || ptr != end || value == 0 ||
      value > std::numeric_limits<uint32_t>::max()) {
    return Result<uint32_t>::Err(ErrorCode::InvalidArgument,
                                  "Invalid positive integer for " + flag_name + ": " + raw);
  }
  return Result<uint32_t>::Ok(static_cast<uint32_t>(value));
}

Result<uint64_t> ParseHwndValue(const std::string& raw) {
  if (raw.empty()) {
    return Result<uint64_t>::Err(ErrorCode::InvalidArgument, "Missing HWND value for --hwnd");
  }
  int base = 10;
  std::string_view view(raw);
  if (view.size() > 2 && view[0] == '0' && (view[1] == 'x' || view[1] == 'X')) {
    base = 16;
    view.remove_prefix(2);
  }
  if (view.empty()) {
    return Result<uint64_t>::Err(ErrorCode::InvalidArgument, "Invalid HWND value: " + raw);
  }
  uint64_t value = 0;
  const auto [ptr, ec] = std::from_chars(view.data(), view.data() + view.size(), value, base);
  if (ec != std::errc() || ptr != view.data() + view.size() || value == 0) {
    return Result<uint64_t>::Err(ErrorCode::InvalidArgument, "Invalid HWND value: " + raw);
  }
  return Result<uint64_t>::Ok(value);
}

}  // namespace

Result<CliOptions> ParseCliOptions(const std::vector<std::string>& args) {
  CliOptions opts;

  for (size_t i = 1; i < args.size(); ++i) {
    const std::string& arg = args[i];

    auto require_value = [&](const std::string& flag) -> Result<std::string> {
      if (i + 1 >= args.size()) {
        return Result<std::string>::Err(ErrorCode::InvalidArgument,
                                         "Missing value after " + flag);
      }
      ++i;
      return Result<std::string>::Ok(args[i]);
    };

    if (arg == "--help" || arg == "-h") {
      opts.show_help = true;
    } else if (arg == "--list") {
      opts.list_windows = true;
    } else if (arg == "--picker") {
      opts.use_picker = true;
    } else if (arg == "--vsync") {
      opts.vsync = true;
    } else if (arg == "--no-vsync") {
      opts.vsync = false;
    } else if (arg == "--verbose" || arg == "-v") {
      opts.verbose = true;
    } else if (arg == "--title") {
      auto val = require_value(arg);
      if (!val) {
        return val.error();
      }
      if (val.value().empty()) {
        return Result<CliOptions>::Err(ErrorCode::InvalidArgument,
                                       "Window title filter cannot be empty");
      }
      opts.window_title = val.value();
    } else if (arg == "--hwnd") {
      auto val = require_value(arg);
      if (!val) {
        return val.error();
      }
      auto parsed = ParseHwndValue(val.value());
      if (!parsed) {
        return parsed.error();
      }
      opts.window_hwnd = parsed.value();
    } else if (arg == "--width") {
      auto val = require_value(arg);
      if (!val) {
        return val.error();
      }
      auto parsed = ParsePositiveUint32(val.value(), "--width");
      if (!parsed) {
        return parsed.error();
      }
      if (parsed.value() > 16384U) {
        return Result<CliOptions>::Err(ErrorCode::InvalidArgument,
                                       "--width must be <= 16384");
      }
      opts.output_width = parsed.value();
    } else if (arg == "--height") {
      auto val = require_value(arg);
      if (!val) {
        return val.error();
      }
      auto parsed = ParsePositiveUint32(val.value(), "--height");
      if (!parsed) {
        return parsed.error();
      }
      if (parsed.value() > 16384U) {
        return Result<CliOptions>::Err(ErrorCode::InvalidArgument,
                                       "--height must be <= 16384");
      }
      opts.output_height = parsed.value();
    } else if (arg == "--log-file") {
      auto val = require_value(arg);
      if (!val) {
        return val.error();
      }
      if (val.value().empty()) {
        return Result<CliOptions>::Err(ErrorCode::InvalidArgument,
                                       "--log-file cannot be empty");
      }
      opts.log_file = val.value();
    } else {
      return Result<CliOptions>::Err(ErrorCode::InvalidArgument, "Unknown argument: " + arg);
    }
  }

  if (opts.window_title.has_value() && opts.window_hwnd.has_value()) {
    return Result<CliOptions>::Err(ErrorCode::InvalidArgument,
                                   "Specify either --title or --hwnd, not both");
  }
  if (opts.use_picker && (opts.window_title.has_value() || opts.window_hwnd.has_value())) {
    return Result<CliOptions>::Err(ErrorCode::InvalidArgument,
                                   "Cannot combine --picker with --title or --hwnd");
  }

  return Result<CliOptions>::Ok(std::move(opts));
}

std::string FormatCliHelp() {
  return "NEXUS SCALING V0.1 — Capture & Presentation Prototype\n"
         "Usage: nexus_v01_capture [options]\n\n"
         "Options:\n"
         "  --list                 List eligible windows and exit\n"
         "  --picker               Open Windows GraphicsCapturePicker UI\n"
         "  --title <text>         Capture first eligible window matching title\n"
         "  --hwnd <id>            Capture window by HWND (decimal or 0x hex)\n"
         "  --width <px>           Initial output window width (default: 1280)\n"
         "  --height <px>          Initial output window height (default: 720)\n"
         "  --vsync                Enable VSync presentation (default)\n"
         "  --no-vsync             Disable VSync (allows tearing if supported)\n"
         "  --log-file <path>      Write diagnostic logs to file\n"
         "  -v, --verbose          Enable debug logging\n"
         "  -h, --help             Show this help message\n";
}

}  // namespace nexus::common
