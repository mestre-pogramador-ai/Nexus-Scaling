#include "nexus/common/logger.hpp"

#include <chrono>
#include <cstdio>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace nexus::common {

namespace {

std::string CurrentUtcTimestamp() {
  using namespace std::chrono;
  const auto now = system_clock::now();
  const auto ms = duration_cast<milliseconds>(now.time_since_epoch()) % 1000;
  const std::time_t t = system_clock::to_time_t(now);
  std::tm tm_utc{};
#if defined(_WIN32)
  gmtime_s(&tm_utc, &t);
#else
  gmtime_r(&t, &tm_utc);
#endif
  std::ostringstream oss;
  oss << std::put_time(&tm_utc, "%Y-%m-%dT%H:%M:%S") << '.'
      << std::setw(3) << std::setfill('0') << ms.count() << 'Z';
  return oss.str();
}

}  // namespace

const char* LogLevelToString(LogLevel level) noexcept {
  switch (level) {
    case LogLevel::Debug:
      return "DEBUG";
    case LogLevel::Info:
      return "INFO";
    case LogLevel::Warn:
      return "WARN";
    case LogLevel::Error:
      return "ERROR";
  }
  return "INFO";
}

Logger::~Logger() { ClearLogFile(); }

void Logger::SetMinLevel(LogLevel level) noexcept {
  std::lock_guard<std::mutex> lock(mutex_);
  min_level_ = level;
}

LogLevel Logger::GetMinLevel() const noexcept {
  std::lock_guard<std::mutex> lock(mutex_);
  return min_level_;
}

bool Logger::SetLogFile(const std::string& path) {
  std::lock_guard<std::mutex> lock(mutex_);
  if (file_handle_ != nullptr) {
    std::fclose(static_cast<std::FILE*>(file_handle_));
    file_handle_ = nullptr;
  }
  if (path.empty()) {
    log_file_path_.clear();
    return false;
  }
#if defined(_WIN32)
  std::FILE* f = nullptr;
  if (fopen_s(&f, path.c_str(), "a") != 0) {
    f = nullptr;
  }
#else
  std::FILE* f = std::fopen(path.c_str(), "a");
#endif
  if (f == nullptr) {
    return false;
  }
  file_handle_ = f;
  log_file_path_ = path;
  return true;
}

void Logger::ClearLogFile() {
  std::lock_guard<std::mutex> lock(mutex_);
  if (file_handle_ != nullptr) {
    std::fclose(static_cast<std::FILE*>(file_handle_));
    file_handle_ = nullptr;
  }
  log_file_path_.clear();
}

void Logger::SetSink(SinkCallback sink) {
  std::lock_guard<std::mutex> lock(mutex_);
  sink_ = std::move(sink);
}

void Logger::SetConsoleEnabled(bool enabled) noexcept {
  std::lock_guard<std::mutex> lock(mutex_);
  console_enabled_ = enabled;
}

void Logger::Log(LogLevel level, std::string_view component, std::string_view message) {
  std::lock_guard<std::mutex> lock(mutex_);
  if (static_cast<int>(level) < static_cast<int>(min_level_)) {
    return;
  }

  std::ostringstream oss;
  oss << '[' << CurrentUtcTimestamp() << "] [" << LogLevelToString(level) << "] ["
      << component << "] " << message;
  const std::string line = oss.str();

  if (console_enabled_) {
    std::ostream& out = (level == LogLevel::Error || level == LogLevel::Warn) ? std::cerr : std::cout;
    out << line << '\n';
  }
  if (file_handle_ != nullptr) {
    auto* f = static_cast<std::FILE*>(file_handle_);
    std::fwrite(line.data(), 1, line.size(), f);
    std::fputc('\n', f);
    std::fflush(f);
  }
  if (sink_) {
    sink_(level, line);
  }
}

void Logger::Debug(std::string_view component, std::string_view message) {
  Log(LogLevel::Debug, component, message);
}

void Logger::Info(std::string_view component, std::string_view message) {
  Log(LogLevel::Info, component, message);
}

void Logger::Warn(std::string_view component, std::string_view message) {
  Log(LogLevel::Warn, component, message);
}

void Logger::Error(std::string_view component, std::string_view message) {
  Log(LogLevel::Error, component, message);
}

}  // namespace nexus::common
