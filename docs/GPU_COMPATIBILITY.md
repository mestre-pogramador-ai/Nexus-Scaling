# GPU_COMPATIBILITY — Plano de compatibilidade

## Estratégia

Um motor comum baseado em D3D11 e shaders HLSL, com detecção de capacidades. Não criar três motores independentes inicialmente.

## Fabricantes

- NVIDIA: validar adaptadores, drivers e execução dos shaders.
- AMD: validar adaptadores, drivers e execução dos shaders.
- Intel: validar GPUs integradas e dedicadas suportadas pelo backend.

## Matriz de testes

Registrar para cada máquina:
- fabricante e modelo da GPU;
- versão do driver;
- CPU;
- versão/build do Windows;
- versão do aplicativo;
- resolução de entrada e saída;
- monitor e taxa de atualização;
- algoritmo;
- resultado de captura;
- resultado de apresentação;
- tempo de processamento;
- problemas encontrados.

## Política de suporte

Não marcar fabricante como totalmente suportado com base em um único modelo. Usar estados:
- Não testado.
- Testado com sucesso.
- Testado com limitações.
- Não suportado.
- Bloqueado por problema conhecido.

## Multi-GPU

Não assumir que a captura e apresentação ocorrerão no mesmo adaptador. Cross-adapter pode exigir cópias e aumentar latência. A primeira versão deve priorizar o adaptador que minimize transferências e documentar limitações.
