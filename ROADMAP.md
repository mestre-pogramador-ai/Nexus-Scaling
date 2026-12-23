# ROADMAP — NEXUS SCALING

O roadmap define a sequência planejada. Uma etapa só pode ser marcada como concluída com evidências.

## V0.1 — Fundação gráfica
**Objetivo:** capturar uma janela e apresentar a imagem em uma saída independente.

Entregas:
- Estrutura inicial CMake/C++20.
- Inicialização D3D11.
- Sessão Windows Graphics Capture.
- Seleção/identificação de janela.
- Recepção de frames.
- Apresentação de teste em janela de saída.
- Tratamento de resize, encerramento e falhas.
- Diagnóstico básico.

Critérios:
- Captura funcional em janela de teste compatível.
- Sem loop capturando a própria saída.
- Sem crash em encerramento e resize nos cenários testados.
- Limitações documentadas.

## V0.2 — Motor de scaling básico
**Objetivo:** processar texturas capturadas com algoritmos fundamentais.

Entregas:
- Nearest Neighbor.
- Bilinear.
- Integer Scaling.
- Escala configurável.
- Preservação de proporção.
- Testes de qualidade com padrões de imagem.

Critérios:
- Alternância correta de algoritmo.
- Resolução de saída correta.
- Sem corrupção de textura nos cenários testados.

## V0.3 — Upscaling avançado
**Objetivo:** integrar métodos espaciais de melhor qualidade.

Entregas candidatas:
- AMD FSR 1, após análise de licença e integração.
- NVIDIA Image Scaling, após análise de licença e integração.
- Sharpening/CAS quando aplicável.
- Controles de nitidez.
- Comparação de qualidade.

Critérios:
- Cada algoritmo tem origem, licença e requisitos registrados.
- Resultados comparados com imagens de referência.
- Sem alegar suporte universal sem teste.

## V0.4 — Performance e estabilidade
**Objetivo:** medir e reduzir custo do pipeline.

Entregas:
- Benchmark por etapa.
- Medição de latência e tempo GPU/CPU.
- Gestão de buffers e texturas.
- Tratamento de device lost/reset.
- Controle de fila e descarte de frames antigos.
- Testes prolongados.

Critérios:
- Relatório reproduzível.
- Sem otimização baseada em suposição.
- Metas de latência definidas a partir de medições reais.

## V0.5 — Compatibilidade e robustez
**Objetivo:** ampliar a matriz de ambientes.

Entregas:
- Testes NVIDIA, AMD e Intel.
- Windows 10 e 11.
- Múltiplos monitores.
- Formatos SDR e avaliação HDR.
- Diferentes taxas de atualização.
- Casos de janela minimizada/protegida/incompatível documentados.

Critérios:
- Matriz de compatibilidade com resultados reais.
- Mensagens claras para cenários não suportados.

## V0.6 — Aplicativo completo
**Objetivo:** integrar interface e motor.

Entregas:
- Seleção de janela/processo.
- Seleção de algoritmo.
- Resolução e escala.
- Preferências e perfis JSON.
- Atalhos.
- Métricas de desempenho.
- Logs e diagnóstico.
- IPC versionado e recuperação de conexão.

Critérios:
- Fluxo de uso completo sem ferramentas de desenvolvimento.
- Configurações persistem e migram por schema.

## V1.0 — Primeira versão pública estável
**Objetivo:** preparar distribuição.

Entregas:
- QA de regressão.
- Documentação de usuário.
- Licenças e atribuições.
- Instalador Windows x64.
- Tratamento de atualização e desinstalação.
- Política de logs e privacidade.
- Matriz de compatibilidade publicada.

Critérios:
- Instalação, execução, atualização e remoção testadas.
- Nenhuma falha crítica conhecida sem divulgação.
- Evidências e changelog completos.

## Fora do roadmap aprovado
- Frame Generation.
- Injeção de DLL.
- Integração temporal que exige motion vectors do jogo.
- Overclock.
- Suporte garantido a jogos protegidos/DRM.
