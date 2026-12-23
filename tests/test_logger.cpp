#include "test_harness.hpp"
#include "nexus/common/logger.hpp"

#include <string>
#include <vector>

using nexus::common::LogLevel;
using nexus::common::Logger;

NEXUS_TEST(LoggerFiltersByLevelAndInvokesSink) {
  Logger logger;
  logger.SetConsoleEnabled(false);
  logger.SetMinLevel(LogLevel::Warn);

  std::vector<std::string> lines;
  logger.SetSink([&lines](LogLevel, std::string_view line) {
    lines.emplace_back(line);
  });

  logger.Debug("Test", "ignored debug");
  logger.Info("Test", "ignored info");
  logger.Warn("Test", "kept warn");
  logger.Error("Test", "kept error");

  EXPECT_EQ(lines.size(), 2U);
  EXPECT_TRUE(lines[0].find("[WARN]") != std::string::npos);
  EXPECT_TRUE(lines[0].find("kept warn") != std::string::npos);
  EXPECT_TRUE(lines[1].find("[ERROR]") != std::string::npos);
}
