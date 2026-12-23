# CURRENT_TASK — Tarefa ativa

- **Estado:** Em andamento (base C++20/CMake e módulos Windows implementados; pendente compilação MSVC e validação em Windows real).
- **Milestone:** V0.1 — Fundação gráfica.
- **Objetivo:** Provar o caminho mínimo de captura e apresentação de uma janela compatível usando WGC + Direct3D 11 + DXGI Flip Model.

## Escopo realizado

- Criada estrutura inicial do repositório e `CMakeLists.txt` (C++20, `nexus_core_common`, `nexus_core_win32`, `nexus_v01_capture`, `nexus_core_tests`) + `.gitignore`.
- Implementados módulos portáveis do Core:
  - `core/common/`: `Result<T>`, `ErrorCode`, `Logger` thread-safe com timestamp e arquivo opcional, `CliOptions` com parser e validação.
  - `core/diagnostics/`: `PipelineMetrics` (contadores de frames recebidos, apresentados, descartados, inválidos, recreações de pool, resizes e FPS).
  - `core/capture/`: `frame_policy` (validação de dimensões, política de `Recreate`, cálculo de viewport preservando proporção).
  - `core/window_discovery/`: `window_filter` (filtragem de elegibilidade, exclusão de auto-captura, busca por título).
- Implementados módulos nativos Windows (revisados por inspeção de código):
  - `core/graphics/`: `D3D11Device` (D3D11 hardware + `BGRA_SUPPORT` + `ID3D11Multithread` + interop WinRT + detecção de device lost), `BlitRenderer` e shader HLSL `passthrough.hlsl` (triângulo fullscreen na GPU com fallback GPU-to-GPU `CopySubresourceRegion`).
  - `core/window_discovery/`: `win32_window_enumerator` (`EnumWindows`, `DWMWA_CLOAKED`, `QueryFullProcessImageNameW`, validação de janela alvo e bloqueio da janela de saída).
  - `core/capture/`: `WgcCaptureSession` (`CreateFreeThreaded`, `CreateForWindow` e `GraphicsCapturePicker`, descarte de frames atrasados para priorizar o frame mais recente, `Recreate` em mudança de `ContentSize`, evento Win32 sem busy-wait).
  - `core/presentation/`: `DxgiOutputWindow` (DXGI Flip Model `FLIP_DISCARD`, `WDA_EXCLUDEFROMCAPTURE`, `MsgWaitForMultipleObjects` sem busy-wait, `ResizeBuffers` em `WM_SIZE`, `Present` com detecção de device lost).
  - `apps/v01_capture/main.cpp` e `core/src/v01_pipeline.cpp`.
- Adicionados 12 testes unitários em `tests/` cobrindo o Core portável.

## Escopo restante

- Compilar `nexus_core_win32` e `nexus_v01_capture` em ambiente Windows 10/11 x64 com MSVC e Windows SDK.
- Executar os testes manuais e de captura da V0.1 em hardware Windows real (conforme `docs/evidence/V0.1/README.md`).
- Registrar hardware, driver, build do Windows, logs e eventuais limitações reais em `docs/evidence/V0.1/`.

## Arquivos alterados

- `.gitignore`, `CMakeLists.txt`
- `core/common/`, `core/diagnostics/`, `core/capture/`, `core/window_discovery/`, `core/graphics/`, `core/presentation/`, `core/include/`, `core/src/`
- `apps/v01_capture/main.cpp`
- `tests/` (`test_harness.hpp`, `test_main.cpp`, `test_cli_options.cpp`, `test_frame_policy.cpp`, `test_window_filter.cpp`, `test_metrics.cpp`, `test_logger.cpp`)
- `docs/evidence/V0.1/README.md`, `STATUS_WORK.md`, `AI_SESSION_LOG.md`, `CHANGELOG.md`, `milestones/V0.1.md`, `CURRENT_TASK.md`

## Testes executados

- Linux Ubuntu 24.04 — GCC 13.3.0 (`-DNEXUS_WARNINGS_AS_ERRORS=ON`): `cmake --build build` e `ctest --test-dir build --output-on-failure` + `./build/nexus_core_tests` → **12/12 passaram, 0 warnings**.
- Linux Ubuntu 24.04 — Clang 18.1.3 (`-DNEXUS_WARNINGS_AS_ERRORS=ON`): `cmake --build build_clang` e `./build_clang/nexus_core_tests` → **12/12 passaram, 0 warnings**.
- Windows MSVC (`nexus_v01_capture.exe`): **não executado** (ambiente atual é Linux sem Windows SDK/GPU Windows).

## Bloqueios

- Ambiente remoto atual é Linux; compilação MSVC/WinRT/D3D11 e validação em hardware Windows real dependem de máquina Windows ou runner Windows CI.

## Próximo passo exato

1. Compilar o projeto em Windows 10/11 x64 com MSVC (`cmake -S . -B build-win -A x64 && cmake --build build-win --config Release`).
2. Executar `ctest` e validar o protótipo `nexus_v01_capture.exe` seguindo o checklist em `docs/evidence/V0.1/README.md`.
3. Registrar resultados, hardware/driver e eventuais correções em `docs/evidence/V0.1/` e concluir o aceite da V0.1.

## Aprovação necessária

- Nenhuma alteração de decisão arquitetural foi feita. Apenas validar em Windows real antes de encerrar a V0.1 ou autorizar push para o remoto se desejado.
