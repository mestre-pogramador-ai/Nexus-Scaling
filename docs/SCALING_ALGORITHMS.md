# SCALING_ALGORITHMS — Algoritmos de upscaling

## Princípio

A entrada do motor é uma textura capturada externamente. Portanto, a primeira geração de algoritmos deve operar sobre uma imagem presente, sem exigir motion vectors, depth buffer ou histórico interno do jogo.

## Ordem de implementação

### Básicos — V0.2
- Nearest Neighbor.
- Integer Scaling.
- Bilinear.

### Intermediários — V0.2/V0.3
- Bicubic.
- Lanczos, se o custo e a qualidade justificarem.
- Sharpening configurável.

### Integrações candidatas — V0.3
- AMD FidelityFX Super Resolution 1 (spatial).
- NVIDIA Image Scaling.
- FidelityFX CAS, quando apropriado.

Cada integração exige revisão de:
- licença;
- versão;
- requisitos de GPU/API;
- redistribuição;
- atribuições;
- custo de processamento;
- qualidade em conteúdo real.

## Não presumir compatibilidade temporal

FSR temporal, XeSS temporal e tecnologias similares normalmente dependem de dados do pipeline do jogo, como motion vectors, depth e histórico de quadros. Uma captura externa comum não fornece esses dados. Não prometer tais modos sem uma solução tecnicamente validada e autorizada.

## Testes de qualidade

Comparar:
- nitidez;
- aliasing;
- ringing;
- shimmer;
- estabilidade de texto;
- artefatos em movimento;
- custo GPU;
- latência.

Guardar imagens de entrada, saída e parâmetros para reproduzir comparações.
