#pragma once

#include <functional>
#include <mutex>
#include <string>
#include <string_view>

namespace nexus::common {

enum class LogLevel {
  Debug = 0,
  Info = 1,
  Warn = 2,
  Error = 3
};

[[nodiscard]] const char* LogLevelToString(LogLevel level) noexcept;

class Logger {
 public:
  using SinkCallback = std::function<void(LogLevel, std::string_view formatted_line)>;

  Logger() = default;
  ~Logger();

  Logger(const Logger&) = delete;
  Logger& operator=(const Logger&) = delete;

  void SetMinLevel(LogLevel level) noexcept;
  [[nodiscard]] LogLevel GetMinLevel() const noexcept;

  bool SetLogFile(const std::string& path);
  void ClearLogFile();

  void SetSink(SinkCallback sink);
  void SetConsoleEnabled(bool enabled) noexcept;

  void Log(LogLevel level, std::string_view component, std::string_view message);

  void Debug(std::string_view component, std::string_view message);
  void Info(std::string_view component, std::string_view message);
  void Warn(std::string_view component, std::string_view message);
  void Error(std::string_view component, std::string_view message);

 private:
  mutable std::mutex mutex_;
  LogLevel min_level_ = LogLevel::Info;
  bool console_enabled_ = true;
  std::string log_file_path_;
  SinkCallback sink_;
  void* file_handle_ = nullptr;
};

}  // namespace nexus::common
