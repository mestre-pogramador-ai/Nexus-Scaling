#include "nexus/window_discovery/win32_window_enumerator.hpp"

#include <dwmapi.h>

#include <filesystem>

namespace nexus::window_discovery {

namespace {

std::string WideToUtf8(const std::wstring& wide) {
  if (wide.empty()) {
    return {};
  }
  const int size_needed = WideCharToMultiByte(CP_UTF8, 0, wide.data(),
                                              static_cast<int>(wide.size()), nullptr, 0, nullptr,
                                              nullptr);
  if (size_needed <= 0) {
    return {};
  }
  std::string result(static_cast<size_t>(size_needed), '\0');
  WideCharToMultiByte(CP_UTF8, 0, wide.data(), static_cast<int>(wide.size()), result.data(),
                      size_needed, nullptr, nullptr);
  return result;
}

std::string ReadWindowTitleUtf8(HWND hwnd) {
  const int len = GetWindowTextLengthW(hwnd);
  if (len <= 0) {
    return {};
  }
  std::wstring buf(static_cast<size_t>(len) + 1, L'\0');
  const int copied = GetWindowTextW(hwnd, buf.data(), len + 1);
  if (copied <= 0) {
    return {};
  }
  buf.resize(static_cast<size_t>(copied));
  return WideToUtf8(buf);
}

std::string ReadProcessBasenameUtf8(DWORD pid) {
  if (pid == 0) {
    return {};
  }
  HANDLE proc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
  if (proc == nullptr) {
    return {};
  }
  wchar_t path_buf[MAX_PATH * 2] = {};
  DWORD size = static_cast<DWORD>(std::size(path_buf));
  std::string out;
  if (QueryFullProcessImageNameW(proc, 0, path_buf, &size) != FALSE && size > 0) {
    const std::filesystem::path p(std::wstring(path_buf, size));
    out = WideToUtf8(p.filename().wstring());
  }
  CloseHandle(proc);
  return out;
}

WindowCandidate InspectWindow(HWND hwnd) {
  WindowCandidate candidate{};
  candidate.hwnd_value = static_cast<uint64_t>(reinterpret_cast<uintptr_t>(hwnd));
  DWORD pid = 0;
  GetWindowThreadProcessId(hwnd, &pid);
  candidate.process_id = static_cast<uint32_t>(pid);
  candidate.title = ReadWindowTitleUtf8(hwnd);
  candidate.process_name = ReadProcessBasenameUtf8(pid);
  candidate.visible = (IsWindowVisible(hwnd) != FALSE);
  candidate.is_minimized = (IsIconic(hwnd) != FALSE);

  BOOL cloaked = FALSE;
  if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked)))) {
    candidate.is_cloaked = (cloaked != FALSE);
  }

  const LONG_PTR ex_style = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
  candidate.is_tool_window = ((ex_style & WS_EX_TOOLWINDOW) != 0);

  RECT rect{};
  if (GetWindowRect(hwnd, &rect) != FALSE) {
    candidate.is_zero_area = ((rect.right - rect.left) <= 0 || (rect.bottom - rect.top) <= 0);
  } else {
    candidate.is_zero_area = true;
  }

  return candidate;
}

struct EnumContext {
  uint64_t excluded_output_hwnd = 0;
  std::vector<WindowCandidate>* results = nullptr;
};

BOOL CALLBACK EnumWindowsProc(HWND hwnd, LPARAM lparam) {
  auto* ctx = reinterpret_cast<EnumContext*>(lparam);
  if (ctx == nullptr || ctx->results == nullptr) {
    return FALSE;
  }
  const WindowCandidate candidate = InspectWindow(hwnd);
  if (IsEligibleForCaptureList(candidate, ctx->excluded_output_hwnd)) {
    ctx->results->push_back(candidate);
  }
  return TRUE;
}

}  // namespace

std::vector<WindowCandidate> EnumerateEligibleWindows(uint64_t excluded_output_hwnd) {
  std::vector<WindowCandidate> results;
  EnumContext ctx{excluded_output_hwnd, &results};
  EnumWindows(EnumWindowsProc, reinterpret_cast<LPARAM>(&ctx));
  return results;
}

common::Result<WindowCandidate> ValidateTargetWindow(uint64_t target_hwnd,
                                                     uint64_t excluded_output_hwnd,
                                                     common::Logger& logger) {
  if (IsSelfOrExcludedWindow(target_hwnd, excluded_output_hwnd)) {
    return common::Result<WindowCandidate>::Err(
        common::ErrorCode::WindowExcluded,
        "Refusing to capture null or self output window (anti-loop protection)");
  }

  HWND hwnd = reinterpret_cast<HWND>(static_cast<uintptr_t>(target_hwnd));
  if (IsWindow(hwnd) == FALSE) {
    return common::Result<WindowCandidate>::Err(common::ErrorCode::NotFound,
                                                "Target HWND does not exist or was closed");
  }

  const WindowCandidate info = InspectWindow(hwnd);
  if (!info.visible) {
    return common::Result<WindowCandidate>::Err(common::ErrorCode::InvalidArgument,
                                                "Target window is not visible");
  }
  if (info.is_minimized) {
    logger.Warn("WindowDiscovery",
                "Target window is currently minimized; WGC may pause frames until restored.");
  }
  if (info.is_cloaked) {
    logger.Warn("WindowDiscovery",
                "Target window is cloaked by DWM; capture frames may not arrive.");
  }

  return common::Result<WindowCandidate>::Ok(info);
}

}  // namespace nexus::window_discovery
