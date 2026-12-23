cmake_minimum_required(VERSION 3.24)

project(NexusScaling VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

option(NEXUS_BUILD_TESTS "Build Nexus Scaling unit tests" ON)
option(NEXUS_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)

function(nexus_configure_warnings target_name)
  if(MSVC)
    target_compile_options(${target_name} PRIVATE /W4 /permissive- /Zc:__cplusplus /utf-8)
    if(NEXUS_WARNINGS_AS_ERRORS)
      target_compile_options(${target_name} PRIVATE /WX)
    endif()
  else()
    target_compile_options(${target_name} PRIVATE -Wall -Wextra -Wpedantic)
    if(NEXUS_WARNINGS_AS_ERRORS)
      target_compile_options(${target_name} PRIVATE -Werror)
    endif()
  endif()
endfunction()

# Portable Core library (compiles and runs tests on Linux and Windows)
add_library(nexus_core_common STATIC
  core/common/src/logger.cpp
  core/common/src/cli_options.cpp
  core/diagnostics/src/metrics.cpp
  core/capture/src/frame_policy.cpp
  core/window_discovery/src/window_filter.cpp
)

target_include_directories(nexus_core_common
  PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/core/common/include
    ${CMAKE_CURRENT_SOURCE_DIR}/core/diagnostics/include
    ${CMAKE_CURRENT_SOURCE_DIR}/core/capture/include
    ${CMAKE_CURRENT_SOURCE_DIR}/core/window_discovery/include
)

nexus_configure_warnings(nexus_core_common)

if(WIN32)
  # Native Windows V0.1 Core (D3D11 + WGC + DXGI Flip Model + Win32)
  add_library(nexus_core_win32 STATIC
    core/graphics/src/d3d11_device.cpp
    core/graphics/src/blit_renderer.cpp
    core/window_discovery/src/win32_window_enumerator.cpp
    core/capture/src/wgc_capture_session.cpp
    core/presentation/src/dxgi_output_window.cpp
    core/src/v01_pipeline.cpp
  )

  target_include_directories(nexus_core_win32
    PUBLIC
      ${CMAKE_CURRENT_SOURCE_DIR}/core/include
      ${CMAKE_CURRENT_SOURCE_DIR}/core/graphics/include
      ${CMAKE_CURRENT_SOURCE_DIR}/core/presentation/include
      ${CMAKE_CURRENT_SOURCE_DIR}/core/capture/include
      ${CMAKE_CURRENT_SOURCE_DIR}/core/window_discovery/include
  )

  target_compile_definitions(nexus_core_win32
    PUBLIC
      NOMINMAX
      WIN32_LEAN_AND_MEAN
      UNICODE
      _UNICODE
      NEXUS_SHADER_DIR="${CMAKE_CURRENT_SOURCE_DIR}/core/graphics/shaders"
  )

  target_link_libraries(nexus_core_win32
    PUBLIC
      nexus_core_common
      d3d11
      dxgi
      d3dcompiler
      dwmapi
      windowsapp
  )

  nexus_configure_warnings(nexus_core_win32)

  # Minimal V0.1 capture & presentation executable
  add_executable(nexus_v01_capture
    apps/v01_capture/main.cpp
  )

  target_link_libraries(nexus_v01_capture
    PRIVATE
      nexus_core_win32
  )

  nexus_configure_warnings(nexus_v01_capture)

  # Copy HLSL shaders next to the binary for runtime loading
  add_custom_command(TARGET nexus_v01_capture POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:nexus_v01_capture>/shaders"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
      "${CMAKE_CURRENT_SOURCE_DIR}/core/graphics/shaders/passthrough.hlsl"
      "$<TARGET_FILE_DIR:nexus_v01_capture>/shaders/passthrough.hlsl"
  )
else()
  message(STATUS "Non-Windows host detected (${CMAKE_SYSTEM_NAME}): building portable Core library and unit tests only. Windows WGC/D3D11/DXGI targets require Windows SDK.")
endif()

if(NEXUS_BUILD_TESTS)
  add_executable(nexus_core_tests
    tests/test_main.cpp
    tests/test_cli_options.cpp
    tests/test_frame_policy.cpp
    tests/test_window_filter.cpp
    tests/test_metrics.cpp
    tests/test_logger.cpp
  )

  target_link_libraries(nexus_core_tests
    PRIVATE
      nexus_core_common
  )

  target_include_directories(nexus_core_tests
    PRIVATE
      ${CMAKE_CURRENT_SOURCE_DIR}/tests
  )

  nexus_configure_warnings(nexus_core_tests)

  add_test(NAME nexus_core_tests COMMAND nexus_core_tests)
endif()
