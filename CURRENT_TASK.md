# CURRENT_TASK — Tarefa ativa

**Estado:** Aguardando início da implementação.  
**Milestone:** V0.1 — Fundação gráfica.  
**Tarefa autorizada atual:** Nenhuma implementação foi iniciada por este pacote.

## Objetivo da próxima tarefa

Quando o responsável humano autorizar o início da V0.1, o agente deverá criar a fundação técnica e provar a captura e apresentação de uma janela simples usando WGC + D3D11.

## Escopo permitido da primeira tarefa V0.1

- Preparar estrutura inicial do repositório.
- Configurar CMake para o módulo nativo.
- Criar aplicação mínima de teste de captura.
- Selecionar uma janela por fluxo suportado pelo Windows.
- Capturar frames usando WGC.
- Manter texturas no caminho GPU sempre que possível.
- Apresentar a imagem capturada em uma janela de saída de teste.
- Tratar mudança de tamanho, encerramento da janela e erros básicos.
- Documentar limitações encontradas.

## Fora do escopo desta tarefa

- Algoritmos avançados FSR/NIS.
- Perfis de jogo.
- Interface final.
- Frame Generation.
- Instalador.
- Otimizações prematuras sem benchmark.

## Critérios de conclusão

- O protótipo captura uma janela de teste compatível.
- A saída apresenta a imagem recebida.
- A janela de saída não entra em loop de captura.
- Resize e encerramento são tratados sem crash.
- Erros são reportados de forma compreensível.
- Testes e evidências são documentados.
- `STATUS_WORK.md`, este arquivo e `AI_SESSION_LOG.md` são atualizados.

## Próxima ação

Aguardar autorização humana para iniciar a V0.1. Não interpretar a criação desta documentação como autorização para programar.
