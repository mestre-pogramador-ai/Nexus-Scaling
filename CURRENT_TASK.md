# CURRENT_TASK — Tarefa ativa

- **Estado:** Em andamento (compilação Linux + Windows MSVC `/W4 /WX` e CTest aprovados em CI; pendente validação manual em hardware Windows real).
- **Milestone:** V0.1 — Fundação gráfica.
- **Objetivo:** Provar o caminho mínimo de captura e apresentação de uma janela compatível usando WGC + Direct3D 11 + DXGI Flip Model.

## Escopo realizado

- Estrutura inicial do repositório, `.gitignore`, `CMakeLists.txt` e `.github/workflows/ci.yml`.
- Núcleo portável `nexus_core_common` (`Result<T>`, `Logger`, `CliOptions`, `PipelineMetrics`, `frame_policy`, `window_filter`) com 12/12 testes unitários passando em Linux (GCC/Clang) e Windows (MSVC).
- Módulos nativos Windows `nexus_core_win32` + `nexus_v01_capture.exe`:
  - `D3D11Device`, `BlitRenderer` + `passthrough.hlsl`, `win32_window_enumerator`, `WgcCaptureSession`, `DxgiOutputWindow`, `v01_pipeline`.
  - Compilação completa validada no CI `windows-latest` (MSVC `14.52.37025`, Windows SDK `10.0.26100.0`, `/W4 /WX`, 0 warnings).

## Escopo restante

- Executar o protótipo `nexus_v01_capture.exe` em máquina Windows 10/11 x64 real com GPU/monitor.
- Validar o checklist manual completo em `docs/evidence/V0.1/README.md` (captura WGC, apresentação DXGI Flip Model, resize, minimização, fechamento do alvo, exclusão anti-loop).
- Registrar hardware, driver, build do Windows e logs reais em `docs/evidence/V0.1/` para concluir o aceite da V0.1.

## Arquivos alterados

- `.gitignore`, `.github/workflows/ci.yml`, `CMakeLists.txt`
- `core/` (`common`, `diagnostics`, `capture`, `window_discovery`, `graphics`, `presentation`, `include`, `src`)
- `apps/v01_capture/main.cpp`
- `tests/` (7 arquivos)
- `docs/evidence/V0.1/README.md`, `STATUS_WORK.md`, `AI_SESSION_LOG.md`, `CHANGELOG.md`, `milestones/V0.1.md`, `CURRENT_TASK.md`

## Testes executados

- **Linux Ubuntu 24.04 (GCC 13.3.0 & Clang 18.1.3, `-DNEXUS_WARNINGS_AS_ERRORS=ON`):** `ctest` / `nexus_core_tests` → **12/12 passaram, 0 warnings**.
- **GitHub Actions `windows-latest` (Run `51247517267`, MSVC 14.52, SDK 10.0.26100.0, `/W4 /WX`):** build de `nexus_core_common`, `nexus_core_win32`, `nexus_v01_capture.exe` e `ctest` → **passou com 0 warnings**.
- **Execução interativa WGC + DXGI em hardware Windows real:** **não executada** (pendente máquina Windows com desktop/GPU).

## Bloqueios

- Runner CI e VM atual não possuem sessão interativa de GPU/desktop Windows para testes manuais de captura de janela.

## Próximo passo exato

1. Clonar/atualizar o repositório em uma máquina Windows 10/11 x64 e compilar em Release (`cmake -S . -B build-win -G Ninja -DCMAKE_BUILD_TYPE=Release` ou gerador Visual Studio).
2. Executar `nexus_v01_capture.exe` seguindo o checklist de `docs/evidence/V0.1/README.md`.
3. Registrar hardware/driver/Windows e resultados em `docs/evidence/V0.1/` e fechar o aceite da V0.1.

## Aprovação necessária

- Nenhuma pendente para continuar os testes manuais da V0.1.
