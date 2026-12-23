# DECISIONS — Registro de decisões técnicas

Este arquivo registra decisões aprovadas. Não apague decisões antigas; marque como substituídas e registre a nova decisão.

## D-001 — Produto e escopo inicial
**Estado:** Aprovada  
**Decisão:** NEXUS SCALING será um aplicativo Windows de upscaling externo por captura de janelas.  
**Motivo:** Escopo inicial focado em scaling, performance e baixa latência.  
**Consequência:** Não depende de integração interna com cada jogo.

## D-002 — Sistemas operacionais
**Estado:** Aprovada  
**Decisão:** Windows 10 e Windows 11, x64. Windows 10 22H2 como meta mínima prática; Windows 11 como plataforma principal de validação.  
**Consequência:** Testar APIs e comportamento em ambos os sistemas.

## D-003 — Modo de funcionamento
**Estado:** Aprovada  
**Decisão:** Captura de janela; jogos em modo janela ou janela sem bordas.  
**Consequência:** Modo exclusivo de tela cheia não é requisito inicial.

## D-004 — Interface
**Estado:** Aprovada  
**Decisão:** React + TypeScript + Electron.  
**Consequência:** Electron gerencia UI e ciclo desktop; não executa o pipeline gráfico.

## D-005 — Motor nativo
**Estado:** Aprovada  
**Decisão:** C++20, com integração Windows via C++/WinRT quando necessário.  
**Consequência:** Motor gráfico separado da interface.

## D-006 — Captura
**Estado:** Aprovada  
**Decisão:** Windows Graphics Capture como caminho principal. Desktop Duplication poderá ser avaliado apenas como alternativa para casos específicos, não como requisito inicial.  
**Consequência:** Validar limitações reais de WGC.

## D-007 — Backend gráfico
**Estado:** Aprovada  
**Decisão:** Direct3D 11 como backend inicial; Direct3D 12 fica para avaliação futura.  
**Consequência:** Evitar duplicar complexidade antes de provar a primeira versão.

## D-008 — Apresentação
**Estado:** Aprovada  
**Decisão:** DXGI Flip Model para janela de saída, sujeito à validação de compatibilidade e comportamento.  
**Consequência:** Projetar swap chain e sincronização com foco em baixa latência.

## D-009 — Shaders
**Estado:** Aprovada  
**Decisão:** HLSL.  
**Consequência:** Separar shaders e recursos gráficos do restante do código.

## D-010 — Comunicação
**Estado:** Aprovada  
**Decisão:** Named Pipes locais, com protocolo versionado, entre Electron e motor nativo.  
**Consequência:** Definir mensagens, timeouts, erros e reconexão em documento próprio antes da integração.

## D-011 — Configurações
**Estado:** Aprovada  
**Decisão:** JSON local para preferências e perfis.  
**Consequência:** Versionar schema e prever migração de configurações.

## D-012 — Compatibilidade GPU
**Estado:** Aprovada  
**Decisão:** NVIDIA, AMD e Intel com suporte gradual por capacidades e testes.  
**Consequência:** Não prometer paridade até validar cada fabricante, modelo e driver.

## D-013 — Upscaling
**Estado:** Aprovada  
**Decisão:** Priorizar algoritmos espaciais e filtros que possam processar uma textura capturada externamente.  
**Consequência:** FSR 1/NIS e filtros compatíveis podem ser avaliados; algoritmos temporais dependentes de dados internos não são presumidos compatíveis.

## D-014 — Frame Generation
**Estado:** Aprovada  
**Decisão:** Fora do escopo inicial e não prometido para V1.0.  
**Consequência:** Evitar desviar o projeto antes de entregar scaling estável.

## D-015 — Uso de IAs externas no desenvolvimento
**Estado:** Aprovada  
**Decisão:** O projeto poderá ser desenvolvido por múltiplos agentes/modelos, inclusive via gateways de API. A documentação versionada no repositório é a fonte persistente de contexto.  
**Consequência:** Todo agente deve seguir `AGENTS.md` e o protocolo de handoff.

## D-016 — Segredos e APIs de IA
**Estado:** Aprovada  
**Decisão:** Chaves de API de gateways como LLMFree não serão armazenadas no repositório, nos prompts, nos logs ou na documentação. O gateway é ferramenta do fluxo de trabalho, não dependência do produto.  
**Consequência:** Segredos ficam em armazenamento seguro/variáveis locais e nunca são compartilhados entre agentes por commits.

## D-017 — Licenças de terceiros
**Estado:** Aprovada  
**Decisão:** Cada biblioteca, SDK, shader e asset deve ter licença verificada e registrada antes de integrar ou distribuir.  
**Consequência:** Manter `docs/THIRD_PARTY_AND_LICENSES.md`.

## Processo para novas decisões
Proposta → análise de impacto → aprovação humana quando alterar arquitetura/escopo → registro neste arquivo → atualização dos documentos afetados → implementação.
