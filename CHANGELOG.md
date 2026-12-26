# CHANGELOG

Alterações relevantes do projeto, em ordem cronológica inversa.

## [0.1.0-dev] — 2026-12-26
- Preparada distribuição Windows x64 Release com executável, shader e instruções.
- Removido o caminho absoluto de desenvolvimento da resolução do shader.
- Registrados testes controlados de captura e apresentação na Radeon RX 550.
  O aceite visual da V0.1 permanece pendente.

## [0.1.0-dev] — 2026-12-23
- Adicionada estrutura inicial CMake + C++20 (`CMakeLists.txt`, `.gitignore`, `core/`, `apps/`, `tests/`).
- Implementado módulo portável `nexus_core_common` (`Result<T>`, `Logger`, `CliOptions`, `PipelineMetrics`, `frame_policy`, `window_filter`) com 12 testes unitários passando em GCC e Clang.
- Implementados módulos nativos Windows da V0.1 (`D3D11Device`, `BlitRenderer` + `passthrough.hlsl`, `win32_window_enumerator`, `WgcCaptureSession`, `DxgiOutputWindow`, `v01_pipeline`, `nexus_v01_capture`) — pendentes de compilação MSVC e teste em hardware Windows real.
- Adicionado roteiro de evidências em `docs/evidence/V0.1/README.md`.

## [Planejamento] — 2026-12-23
- Definido NEXUS SCALING como aplicativo Windows de upscaling externo por captura de janelas.
- Definidos React, TypeScript, Electron, C++20, WGC, Direct3D 11, HLSL e DXGI.
- Definido suporte planejado a Windows 10/11 e GPUs NVIDIA/AMD/Intel por etapas.
- Definido desenvolvimento incremental V0.1–V1.0.
- Criado protocolo de continuidade para múltiplos agentes de IA.
- Implementação ainda não iniciada.
