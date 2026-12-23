# PERFORMANCE_TARGETS — Metas e metodologia

## Princípios

Metas são hipóteses de engenharia até serem medidas. Não publicar números sem ambiente e metodologia.

## Métricas

- Capture FPS.
- Presentation FPS.
- Tempo de processamento GPU.
- Tempo de CPU.
- Latência adicional estimada.
- Frames descartados.
- Uso de VRAM.
- Uso de CPU/GPU.
- Estabilidade durante sessão longa.

## Cenários

- 1280×720 → 1920×1080.
- 1920×1080 → 2560×1440.
- 2560×1440 → 3840×2160.
- 30, 60, 120 e 144 Hz, conforme equipamento.
- Vários algoritmos e conteúdo estático/em movimento.

## Latência

A meta preliminar de engenharia é buscar poucos milissegundos de custo adicional, mas qualquer número-alvo precisa ser validado por hardware. Medir separadamente captura, shader e apresentação. Não confundir latência do pipeline com latência total do jogo.

## Relatório obrigatório

- Data e build.
- Windows e driver.
- CPU/GPU.
- Monitor e Hz.
- Resolução de origem/destino.
- Algoritmo e parâmetros.
- Duração.
- Método de medição.
- Resultados médios e percentis quando disponíveis.
- Erros e limitações.
