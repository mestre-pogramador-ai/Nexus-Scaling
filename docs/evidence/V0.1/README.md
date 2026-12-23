# Evidências V0.1 — Fundação gráfica

## 1. Ambiente desta entrega (VM Linux)

- **SO:** Ubuntu 24.04 (Linux x86_64)
- **Compiladores testados:**
  - GCC `13.3.0` (`g++`)
  - Clang `18.1.3` (`clang++`)
- **Build system:** CMake `3.28.3` + Ninja
- **Limitação explícita do ambiente:** Nesta VM Linux não há Windows SDK, Direct3D 11, DXGI, C++/WinRT nem GPU/sessão gráfica Windows. Portanto, os alvos nativos Windows (`nexus_core_win32`, `nexus_v01_capture`) foram implementados e revisados por inspeção de código, **mas ainda não foram compilados com MSVC nem executados em hardware Windows real**.

## 2. Testes automatizados executados (Core portável)

### Comando 1 — GCC 13.3.0 (`-Wall -Wextra -Wpedantic -Werror`)
```bash
cmake -S . -B build -G Ninja -DNEXUS_WARNINGS_AS_ERRORS=ON
cmake --build build
ctest --test-dir build --output-on-failure
./build/nexus_core_tests
```
**Resultado:** 0 warnings, 12/12 testes passaram (`100% tests passed, 0 tests failed out of 1` no `ctest`).

### Comando 2 — Clang 18.1.3 (`-Wall -Wextra -Wpedantic -Werror`)
```bash
cmake -S . -B build_clang -G Ninja -DCMAKE_CXX_COMPILER=clang++ -DNEXUS_WARNINGS_AS_ERRORS=ON
cmake --build build_clang
./build_clang/nexus_core_tests
```
**Resultado:** 0 warnings, 12/12 testes passaram:
- `CliDefaults`
- `CliParsesValidFlagsAndHexHwnd`
- `CliRejectsConflictingTargetFlags`
- `CliRejectsInvalidDimensionsAndUnknownFlags`
- `FrameDimensionsValidation`
- `PoolRecreatePolicy`
- `AspectFitViewportLetterboxAndPillarbox`
- `SelfWindowExclusionPreventsCaptureLoop`
- `WindowEligibilityFiltersIneligibleWindows`
- `TitleMatchPrefersExactThenPrefixThenSubstringAndSkipsSelf`
- `PipelineMetricsCountsAndFpsWindow`
- `LoggerFiltersByLevelAndInvokesSink`

## 3. Testes pendentes (obrigatórios em máquina Windows 10/11 x64)

### Build MSVC (Windows)
```powershell
cmake -S . -B build-win -G "Visual Studio 17 2022" -A x64 -DNEXUS_WARNINGS_AS_ERRORS=ON
cmake --build build-win --config Release
ctest --test-dir build-win -C Release --output-on-failure
```

### Checklist manual de aceite V0.1 em Windows real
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
