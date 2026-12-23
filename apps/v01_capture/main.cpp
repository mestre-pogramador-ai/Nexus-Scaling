#include "nexus/common/cli_options.hpp"
#include "nexus/common/logger.hpp"
#include "nexus/v01_pipeline.hpp"

#include <iostream>
#include <string>
#include <vector>

int main(int argc, char* argv[]) {
  std::vector<std::string> args;
  args.reserve(static_cast<size_t>(argc));
  for (int i = 0; i < argc; ++i) {
    args.emplace_back(argv[i]);
  }

  auto parsed = nexus::common::ParseCliOptions(args);
  if (!parsed) {
    std::cerr << "Argument error: " << parsed.error().message << "\n\n"
              << nexus::common::FormatCliHelp();
    return 1;
  }

  const auto& opts = parsed.value();
  if (opts.show_help) {
    std::cout << nexus::common::FormatCliHelp();
    return 0;
  }

  nexus::common::Logger logger;
  if (opts.verbose) {
    logger.SetMinLevel(nexus::common::LogLevel::Debug);
  }
  if (opts.log_file.has_value()) {
    if (!logger.SetLogFile(opts.log_file.value())) {
      std::cerr << "Warning: could not open log file: " << opts.log_file.value() << "\n";
    }
  }

  return nexus::RunV01Prototype(opts, logger);
}
