# STATUS_WORK — Estado oficial do projeto

**Projeto:** NEXUS SCALING  
**Estado:** V0.1 em andamento — código C++20/WGC/D3D11/DXGI compilando sem warnings em Linux (GCC/Clang) e Windows (MSVC `/W4 /WX` via CI), com 12/12 testes unitários aprovados; validação em hardware/desktop Windows real pendente.  
**Versão atual:** 0.1.0-dev (em desenvolvimento).  
**Última atualização:** 2026-12-23

## 1. Resumo

Aplicativo Windows de upscaling externo por captura de janelas. A prioridade é desempenho e baixa latência. A interface será feita com React/TypeScript/Electron e o processamento gráfico ficará em um motor C++20 independente.

## 2. Decisões aprovadas

- Windows 10 e Windows 11, x64.
- Captura de janela; suportar jogos em janela e janela sem bordas quando a API permitir.
- Não priorizar modo exclusivo de tela cheia.
- WGC como tecnologia principal de captura.
- C++20 e C++/WinRT para integração nativa.
- Direct3D 11 como primeiro backend.
- HLSL para shaders.
- DXGI Flip Model para apresentação.
- React + TypeScript + Electron para interface.
- Named Pipes para comunicação local versionada entre processos.
- JSON para configurações locais.
- Compatibilidade NVIDIA, AMD e Intel por etapas.
- Upscaling espacial primeiro; Frame Generation fora do escopo inicial.
- Não injetar código no processo dos jogos.

## 3. Situação por área

| Área | Estado |
|---|---|
| Conceito e escopo | Definido |
| Arquitetura de alto nível | Definida |
| Tecnologias principais | Definidas |
| Protocolo de continuidade entre IAs | Definido |
| Estrutura de repositório e CI | Implementado (`CMakeLists.txt`, `.github/workflows/ci.yml`) |
| Core portável (CLI, logger, métricas, políticas) | Implementado e testado (12/12 testes em GCC, Clang e MSVC) |
| Compilação Windows V0.1 (D3D11/WGC/DXGI/HLSL) | Compila com 0 warnings em MSVC `/W4 /WX` (CI `windows-latest`) |
| Testes manuais WGC/DXGI em hardware Windows | Não executados (requer máquina Windows real com GPU/desktop) |
| Benchmark | Não iniciado |
| Instalador | Fora do estágio atual |

## 4. Restrições importantes

- Não afirmar que captura WGC funciona em todas as janelas; validar por aplicativo e ambiente.
- Janela minimizada, protegida, conteúdo DRM, janelas elevadas ou incompatíveis podem não fornecer quadros utilizáveis.
- Upscaling de captura não garante aumento de FPS por si só. O jogo precisa renderizar em resolução menor para reduzir o custo de renderização.
- Algoritmos temporais que exigem motion vectors e histórico interno do jogo não fazem parte do escopo inicial.
- Windows 10 22H2 é a meta mínima prática de distribuição, mas a compatibilidade deve ser validada em máquina real. Windows 11 é a plataforma principal de validação.
- A licença e os termos de cada SDK/biblioteca devem ser verificados antes da integração.

## 5. Próximo passo recomendado

Executar `nexus_v01_capture.exe` em máquina Windows 10/11 x64 real com GPU/monitor seguindo o checklist de aceite da V0.1 em `docs/evidence/V0.1/README.md`:
1. validar `--list`, seleção por `--title`/`--hwnd` e `--picker`;
2. validar captura WGC e apresentação DXGI Flip Model sem loop de auto-captura;
3. validar resize da janela alvo e da janela de saída;
4. validar minimização, fechamento do alvo e encerramento limpo;
5. registrar hardware, driver, build do Windows e logs em `docs/evidence/V0.1/`.

## 6. Como atualizar este arquivo

Atualize apenas com fatos confirmados no repositório. Inclua data, milestone, estado, testes e pendências. Não copie planos futuros para a seção de concluídos.
