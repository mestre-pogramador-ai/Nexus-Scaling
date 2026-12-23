# TESTING_STRATEGY — Estratégia de testes

## Níveis

1. Unitários: parsing, configurações, validação, protocolo e lógica sem GPU.
2. Integração: Named Pipes, ciclo de vida do Core e seleção de janela.
3. Gráficos: shaders, formatos, resize, apresentação e device lost.
4. Compatibilidade: GPUs, drivers e versões do Windows.
5. Manual: fluxo completo com aplicativos e jogos permitidos.
6. Regressão: repetir cenários após mudanças.

## Testes obrigatórios de captura

- Iniciar captura.
- Parar captura.
- Fechar janela alvo.
- Redimensionar janela.
- Minimizar/restaurar.
- Alterar monitor.
- Reiniciar Core.
- Desconectar UI.
- Simular erro de formato.
- Verificar ausência de recaptura da janela de saída.

## Testes de scaling

Usar imagens de referência determinísticas para Nearest, Integer, Bilinear e algoritmos adicionais. Verificar dimensões, proporção, pixels esperados e ausência de corrupção.

## Testes de estabilidade

Executar sessões prolongadas e observar:
- crescimento de memória;
- vazamento de recursos GPU;
- travamentos;
- deadlocks;
- degradação de FPS;
- falhas no encerramento.

## Evidências

Guardar em `docs/evidence/<milestone>/`:
- logs sem segredos;
- comandos executados;
- relatórios;
- capturas de tela quando úteis;
- metadados do hardware;
- resultados de testes.

Nunca colocar tokens, dados pessoais ou informações privadas nos logs.
