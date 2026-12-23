# GRAPHICS_ENGINE — Especificação do motor gráfico

## Objetivo

Executar captura, scaling e apresentação com baixa sobrecarga, mantendo o máximo possível do caminho de imagem na GPU.

## Pipeline

1. Receber frame WGC.
2. Validar tamanho, formato, cor e timestamp.
3. Obter/reutilizar recurso D3D11 compatível.
4. Executar shader/algoritmo escolhido.
5. Escrever em textura de saída.
6. Apresentar por swap chain.
7. Registrar tempos e contadores.

## Regras de desempenho

- Evitar readback para CPU.
- Reutilizar texturas e views.
- Evitar criar recursos a cada frame.
- Reduzir sincronizações bloqueantes.
- Definir política de descarte de frames atrasados.
- Separar latência de captura, processamento e apresentação.
- Evitar fila crescente de frames; priorizar imagem recente para uso interativo.
- Medir antes de otimizar.

## Tratamento de mudanças

O motor deve reagir a:
- alteração de resolução da janela;
- mudança de formato de frame;
- janela fechada;
- captura interrompida;
- dispositivo removido;
- mudança de monitor/adaptador;
- suspensão/retomada;
- falha de apresentação.

## Cor e HDR

A primeira versão pode priorizar SDR. HDR deve ser avaliado separadamente, com tratamento correto de espaços de cor, transferência e formato. Não converter HDR para SDR silenciosamente sem documentar a política.

## Métricas mínimas

- frames recebidos;
- frames descartados;
- FPS de captura;
- FPS de apresentação;
- tempo CPU por etapa;
- tempo GPU por etapa, quando disponível;
- latência estimada por etapa;
- resolução de entrada/saída;
- uso de memória de recursos quando mensurável.

## Critérios de qualidade

Criar imagens de referência com:
- texto pequeno;
- diagonais;
- padrões de um pixel;
- gradientes;
- cenas com movimento;
- pixel art;
- conteúdo 3D;
- cenas escuras.
