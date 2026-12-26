# Resultados da validação visual — V0.1.1

## Ambiente da execução

- Data e responsável pelo teste
- Windows e build
- GPU e driver
- Resolução e escala do monitor
- Aplicação e versão
- Executável utilizado
- Pasta dos logs e evidências

## Checklist

Use **Pendente**, **Aprovado**, **Falhou** ou **Não aplicável**. Registre o que
foi observado em cada execução. Os resultados visuais continuam pendentes
até haver observação direta.

| Caso | Resultado | Observação / evidência |
| --- | --- | --- |
| Bloco de Notas — imagem acompanha digitação | Pendente | |
| Bloco de Notas — proporção e ausência de deformação | Pendente | |
| Bloco de Notas — ausência de tela preta inesperada | Pendente | |
| Bloco de Notas — resize da origem | Pendente | |
| Bloco de Notas — resize da saída e bordas | Pendente | |
| Bloco de Notas — minimizar e restaurar origem | Pendente | |
| Bloco de Notas — minimizar e restaurar saída | Pendente | |
| Bloco de Notas — ausência de recursão | Pendente | |
| Bloco de Notas — fechar origem | Pendente | |
| Bloco de Notas — fechar saída pelo X e Esc | Pendente | |
| Navegador — imagem, rolagem e proporção | Pendente | |
| Navegador — resize e restauração | Pendente | |
| Navegador — ausência de recursão e tela preta inesperada | Pendente | |
| Navegador — fechar origem e saída | Pendente | |
| Picker — diálogo visível e responsivo | Pendente | |
| Picker — selecionar Bloco de Notas | Pendente | |
| Picker — cancelar e retornar ao console | Pendente | |
| Picker — selecionar navegador | Pendente | |
| Picker — fechar saída após seleção | Pendente | |

## Registro por execução

Copie este bloco para cada ocorrência relevante.

- Caso e horário
- Comando utilizado
- Passos realizados
- Resultado observado na tela
- Código de saída
- Tempo de espera e necessidade de término manual
- Arquivo de log
- Screenshot ou descrição da evidência
- Resultado e observações

## Diagnóstico do Picker por inspeção de código

O teste anterior iniciou `--picker`, aguardou quatro segundos e solicitou
fechamento da janela principal. O processo foi encerrado à força após timeout.
Não foi registrada seleção ou ação de cancelar no diálogo. Portanto, o teste
é inconclusivo sobre o funcionamento do seletor e seu cancelamento.

Em `core/capture/src/wgc_capture_session.cpp`, `StartWithPicker` cria o
GraphicsCapturePicker, associa o HWND da saída por IInitializeWithWindow e
chama PickSingleItemAsync. Com o callback de mensagens disponível, registra
Completed para sinalizar um evento Win32 e aguarda com
MsgWaitForMultipleObjects enquanto bombeia mensagens. O resultado é obtido
por `op.get()`. Um resultado nulo é tratado como cancelamento. O SDK local
também pode lançar uma exceção quando a operação está Canceled. O catch atual
converte exceções WinRT em erro de inicialização.

A inicialização WinRT ocorre em MTA em `core/src/v01_pipeline.cpp`.
A sessão usa CreateFreeThreaded e registra FrameArrived e Closed. Os handlers
sinalizam o evento de quadros. StopLocked remove os handlers e fecha sessão,
pool e evento.

### Pontos a investigar

- Se a saída for fechada durante o diálogo, o código chama Cancel e segue
  para get sem aguardar explicitamente o estado final. No SDK local,
  `get()` pode aguardar e registrar outro handler se a operação ainda
  estiver Started. Verificar retorno e responsividade nesse cenário.
- O callback Completed guarda uma cópia do HANDLE do evento. O escopo fecha
  o handle ao sair. Verificar se a conclusão pode ocorrer após esse fechamento.
- A falha de CreateEventW não tem tratamento explícito nesse caminho.
  Sem o evento, o laço bombeia mensagens sem a espera de 50 ms.
- A seleção pelo Picker segue diretamente para a inicialização da sessão.
  Verificar visualmente a exclusão da saída no diálogo e a ausência de
  recursão. O caminho por HWND tem validação explícita de exclusão.

São riscos identificados por leitura de código. Nenhum deles foi confirmado
como causa do timeout anterior. A seleção e o cancelamento aguardam teste
interativo. Nenhuma alteração de código foi feita nesta etapa.

## Evidências anteriores preservadas

A compilação Release e os 12 testes unitários constam em
[RELATORIO_COMPILACAO_WINDOWS.md](RELATORIO_COMPILACAO_WINDOWS.md).
Os logs de captura controlada estão em
[LOG_TESTE_CONTROLADO.md](LOG_TESTE_CONTROLADO.md). Contadores de quadros
não comprovam a aparência da imagem.
