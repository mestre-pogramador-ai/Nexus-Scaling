# STATUS_WORK — Estado oficial do projeto

**Projeto:** NEXUS SCALING  
**Estado:** Planejamento técnico documentado; implementação ainda não iniciada neste pacote.  
**Versão atual:** Pré-desenvolvimento / definição técnica.  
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
| Estrutura de repositório | Proposta |
| Implementação V0.1 | Não iniciada |
| Testes em hardware | Não iniciados |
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

Preparar e aprovar a especificação detalhada da V0.1, incluindo:
1. protótipo mínimo de captura WGC;
2. criação do dispositivo D3D11;
3. obtenção e validação de frames;
4. apresentação em janela de saída;
5. exclusão da janela de saída da captura;
6. tratamento de resize, encerramento e falha de dispositivo;
7. testes automatizados e checklist manual.

## 6. Como atualizar este arquivo

Atualize apenas com fatos confirmados no repositório. Inclua data, milestone, estado, testes e pendências. Não copie planos futuros para a seção de concluídos.
