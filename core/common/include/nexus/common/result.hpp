#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <utility>

namespace nexus::common {

enum class ErrorCode {
  Ok = 0,
  InvalidArgument,
  NotSupported,
  NotFound,
  WindowClosed,
  WindowExcluded,
  DeviceLost,
  DeviceCreationFailed,
  CaptureInitFailed,
  ShaderCompileFailed,
  SwapChainFailed,
  InvalidFrame,
  Unexpected
};

struct ErrorInfo {
  ErrorCode code = ErrorCode::Ok;
  std::string message;
  int32_t native_code = 0;

  [[nodiscard]] bool ok() const noexcept { return code == ErrorCode::Ok; }
};

template <typename T>
class Result {
 public:
  Result(T value) : value_(std::move(value)) {}
  Result(ErrorInfo error) : error_(std::move(error)) {}

  static Result<T> Ok(T value) { return Result<T>(std::move(value)); }

  static Result<T> Err(ErrorCode code, std::string message, int32_t native_code = 0) {
    return Result<T>(ErrorInfo{code, std::move(message), native_code});
  }

  [[nodiscard]] bool ok() const noexcept { return value_.has_value(); }
  [[nodiscard]] explicit operator bool() const noexcept { return ok(); }

  [[nodiscard]] const T& value() const& { return *value_; }
  [[nodiscard]] T& value() & { return *value_; }
  [[nodiscard]] T&& value() && { return std::move(*value_); }

  [[nodiscard]] const ErrorInfo& error() const noexcept { return error_; }

 private:
  std::optional<T> value_;
  ErrorInfo error_{};
};

template <>
class Result<void> {
 public:
  Result() = default;
  Result(ErrorInfo error) : error_(std::move(error)) {}

  static Result<void> Ok() { return Result<void>(); }

  static Result<void> Err(ErrorCode code, std::string message, int32_t native_code = 0) {
    return Result<void>(ErrorInfo{code, std::move(message), native_code});
  }

  [[nodiscard]] bool ok() const noexcept { return error_.ok(); }
  [[nodiscard]] explicit operator bool() const noexcept { return ok(); }
  [[nodiscard]] const ErrorInfo& error() const noexcept { return error_; }

 private:
  ErrorInfo error_{};
};

[[nodiscard]] inline const char* ErrorCodeToString(ErrorCode code) noexcept {
  switch (code) {
    case ErrorCode::Ok:
      return "Ok";
    case ErrorCode::InvalidArgument:
      return "InvalidArgument";
    case ErrorCode::NotSupported:
      return "NotSupported";
    case ErrorCode::NotFound:
      return "NotFound";
    case ErrorCode::WindowClosed:
      return "WindowClosed";
    case ErrorCode::WindowExcluded:
      return "WindowExcluded";
    case ErrorCode::DeviceLost:
      return "DeviceLost";
    case ErrorCode::DeviceCreationFailed:
      return "DeviceCreationFailed";
    case ErrorCode::CaptureInitFailed:
      return "CaptureInitFailed";
    case ErrorCode::ShaderCompileFailed:
      return "ShaderCompileFailed";
    case ErrorCode::SwapChainFailed:
      return "SwapChainFailed";
    case ErrorCode::InvalidFrame:
      return "InvalidFrame";
    case ErrorCode::Unexpected:
      return "Unexpected";
  }
  return "Unknown";
}

}  // namespace nexus::common
