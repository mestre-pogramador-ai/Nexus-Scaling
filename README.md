# NEXUS SCALING

**Windows Graphics Enhancement Software — documentação de desenvolvimento**

NEXUS SCALING é um aplicativo Windows de upscaling externo baseado na captura de janelas. O objetivo é ampliar a imagem de jogos e aplicativos em tempo real, priorizando desempenho, baixa latência e compatibilidade progressiva com GPUs NVIDIA, AMD e Intel.

> Este repositório contém o planejamento e as instruções de desenvolvimento. Não representa uma implementação concluída.

## Direção aprovada

- Plataforma: Windows 10 e Windows 11, x64.
- Funcionamento inicial: captura de janelas; jogos em modo janela ou janela sem bordas.
- Interface: React + TypeScript + Electron.
- Motor nativo: C++20.
- Captura principal: Windows Graphics Capture (WGC).
- Backend gráfico inicial: Direct3D 11.
- Shaders: HLSL.
- Apresentação: DXGI Flip Model.
- Comunicação entre interface e motor: Named Pipes, com protocolo versionado.
- Configuração local: JSON.
- Prioridade: desempenho e baixa latência.
- GPUs: suporte gradual a NVIDIA, AMD e Intel.
- Primeira entrega: V0.1, captura e apresentação básica.

## O que o produto não fará inicialmente

- Frame Generation.
- Captura de jogos em modo exclusivo de tela cheia.
- Injeção de DLL ou modificação dos processos dos jogos.
- Upscaling temporal que dependa de motion vectors ou dados internos do jogo.
- Overclock ou alteração de parâmetros da GPU.
- Integração obrigatória com serviços de IA ou chaves de API.

## Como iniciar

1. Leia `AGENTS.md`.
2. Leia `STATUS_WORK.md` e `CURRENT_TASK.md`.
3. Leia `ARCHITECTURE.md` e `DECISIONS.md`.
4. Confira `ROADMAP.md` e o milestone ativo em `milestones/`.
5. Verifique o estado real do repositório e do Git antes de editar.
6. Execute somente a tarefa autorizada.
7. Siga `docs/AI_HANDOFF_PROTOCOL.md` ao concluir ou pausar.

## Documentos centrais

| Arquivo | Finalidade |
|---|---|
| `AGENTS.md` | Regras obrigatórias para qualquer agente |
| `STATUS_WORK.md` | Estado consolidado e confiável do projeto |
| `CURRENT_TASK.md` | Tarefa em andamento e próximo passo |
| `DECISIONS.md` | Decisões técnicas aprovadas e histórico |
| `ROADMAP.md` | Etapas V0.1 até V1.0 |
| `CHANGELOG.md` | Alterações por versão |
| `AI_SESSION_LOG.md` | Registro cronológico das sessões de IA |
| `docs/AI_HANDOFF_PROTOCOL.md` | Como uma IA entrega o trabalho à próxima |
| `docs/TESTING_STRATEGY.md` | Estratégia de testes e evidências |
| `docs/THIRD_PARTY_AND_LICENSES.md` | Dependências, licenças e atribuições |

## Regra de ouro

**Código e testes demonstram o que existe; documentação registra como continuar.** Se o documento disser que algo está concluído, o agente deve encontrar evidência no código, nos testes ou nos relatórios. Nunca marcar uma funcionalidade como pronta apenas porque foi planejada ou porque um agente afirmou que terminou.
