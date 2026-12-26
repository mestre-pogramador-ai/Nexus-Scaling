# Evidências V0.1 — Fundação gráfica

Para a compilação local Windows de 2026-12-26, consulte
[`RELATORIO_COMPILACAO_WINDOWS.md`](RELATORIO_COMPILACAO_WINDOWS.md) e
[`TESTE_EXECUTAVEL_WINDOWS.md`](TESTE_EXECUTAVEL_WINDOWS.md).

## 1. Ambiente Linux (VM local)

- **SO:** Ubuntu 24.04 (Linux x86_64)
- **Compiladores testados:** GCC `13.3.0`, Clang `18.1.3`
- **Build system:** CMake `3.28.3` + Ninja (`-DNEXUS_WARNINGS_AS_ERRORS=ON`)

### Comandos e resultados (Linux)
```bash
cmake -S . -B build -G Ninja -DNEXUS_WARNINGS_AS_ERRORS=ON
cmake --build build
ctest --test-dir build --output-on-failure
./build/nexus_core_tests
```
**Resultado:** 0 warnings (GCC e Clang), 12/12 testes passaram:
- `CliDefaults`, `CliParsesValidFlagsAndHexHwnd`, `CliRejectsConflictingTargetFlags`, `CliRejectsInvalidDimensionsAndUnknownFlags`
- `FrameDimensionsValidation`, `PoolRecreatePolicy`, `AspectFitViewportLetterboxAndPillarbox`
- `SelfWindowExclusionPreventsCaptureLoop`, `WindowEligibilityFiltersIneligibleWindows`, `TitleMatchPrefersExactThenPrefixThenSubstringAndSkipsSelf`
- `PipelineMetricsCountsAndFpsWindow`, `LoggerFiltersByLevelAndInvokesSink`

## 2. Ambiente Windows MSVC (GitHub Actions `windows-latest`)

- **Run:** `#51247517267` (workflow `.github/workflows/ci.yml`)
- **Runner:** `windows-latest`
- **Compilador / SDK:** MSVC `14.52.37025` (Visual Studio 18.13.0 x64) + Windows SDK `10.0.26100.0`
- **Comandos executados:**
  ```powershell
  cmake -S . -B build-win -G Ninja -DCMAKE_BUILD_TYPE=Release -DNEXUS_WARNINGS_AS_ERRORS=ON
  cmake --build build-win
  ctest --test-dir build-win --output-on-failure
  ```
- **Resultado:**
  - `nexus_core_common.lib`, `nexus_core_win32.lib`, `nexus_v01_capture.exe` e `nexus_core_tests.exe` compilados com `/W4 /permissive- /Zc:__cplusplus /utf-8 /WX` (**0 erros e 0 warnings**).
  - `ctest` (`nexus_core_tests`) passou 100% no Windows.
- **Limitação explícita:** O runner CI não possui sessão interativa de GPU/desktop para executar testes manuais de captura WGC e apresentação DXGI Flip Model em janela real.

## 3. Checklist manual pendente (máquina Windows 10/11 com GPU real)

- [ ] Listar janelas elegíveis: `nexus_v01_capture.exe --list`
- [ ] Capturar janela compatível via `--title` / `--hwnd` e via `--picker`
- [ ] Confirmar apresentação contínua na janela de saída DXGI Flip Model
- [ ] Confirmar que a janela de saída não entra em loop de captura (`WDA_EXCLUDEFROMCAPTURE` + exclusão de HWND)
- [ ] Redimensionar janela de saída (preservação de proporção e `ResizeBuffers` sem crash)
- [ ] Redimensionar janela capturada (`FramePool.Recreate` por `ContentSize`)
- [ ] Minimizar e restaurar janela alvo e janela de saída
- [ ] Fechar janela alvo durante captura (encerramento limpo com código `WindowClosed`)
- [ ] Fechar janela de saída por botão X e tecla `ESC` sem crash
- [ ] Registrar GPU, CPU, driver, build do Windows e logs gerados nesta pasta
