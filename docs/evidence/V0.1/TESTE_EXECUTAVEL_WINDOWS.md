# Validação visual do executável Windows — V0.1.1

## Preparação

1. Extraia o ZIP inteiro ou abra `dist/windows-v0.1/`. Mantenha `shaders/`
   ao lado de `nexus_v01_capture.exe`.
2. Abra um PowerShell nessa pasta. Use o desktop Windows com monitor e GPU.
3. Abra o Bloco de Notas e digite um padrão simples, por exemplo:

   ```text
   +------------------+
   | ABC 123     O O  |
   | [  QUADRADO  ]   |
   +------------------+
   ```

4. Deixe origem e saída lado a lado, sem sobreposição. Registre Windows,
   GPU, driver, resolução do monitor e data em
   [RESULTADOS_VALIDACAO_VISUAL.md](RESULTADOS_VALIDACAO_VISUAL.md).

## Captura por título ou HWND

```powershell
.\nexus_v01_capture.exe --list
.\nexus_v01_capture.exe --title "trecho do título" --width 1280 --height 720 --vsync --log-file nexus-title.log
```

Substitua o título por um trecho identificável da lista. Como alternativa,
use o HWND atual da origem, substituindo o exemplo abaixo.

```powershell
.\nexus_v01_capture.exe --hwnd 0x123456 --log-file nexus-hwnd.log
```

A saída tem o título **NEXUS SCALING V0.1 — Output (ESC to exit)**.
Digite na origem e confirme visualmente que a saída acompanha as alterações.
O comando permanece em execução até o fechamento da origem ou da saída.

## Inspeção da imagem

- Compare as bordas, os caracteres e os quadrados da origem com a saída.
  Círculos devem continuar circulares e os quadrados devem manter a forma.
- Redimensione a saída para uma proporção diferente da origem. A imagem deve
  ficar centralizada, com bordas pretas quando necessário. Essas bordas são
  esperadas. Uma área inteira preta ou conteúdo congelado com a origem
  visível e mudando deve ser registrado como falha ou investigação.
- Mova as janelas mantendo a origem visível. Verifique se a saída não contém
  cópias recursivas dela mesma. Evite selecionar a saída no seletor.
- Redimensione a origem e confira o conteúdo após estabilizar. Depois
  redimensione a saída e confira novamente a proporção.
- Minimize e restaure cada janela separadamente. Registre o que ocorre
  durante a minimização e após restaurar. A origem minimizada pode parar de
  fornecer quadros. Verifique se a imagem volta após restaurar.

## Aplicações reais e encerramento

1. Faça a sequência acima com o Bloco de Notas.
2. Repita com um navegador aberto em uma página simples sem conteúdo pessoal.
   Role a página e mude o tamanho da janela. Registre o navegador e a versão.
3. Feche a origem durante a captura. Observe se a saída fecha e o processo
   termina. Em outra execução, feche a saída pelo X e depois teste Esc com
   a saída em foco.
4. Após o retorno ao PowerShell, consulte `$LASTEXITCODE`. Registre erros,
   travamentos e se foi necessário encerrar o processo manualmente.

## Picker

```powershell
.\nexus_v01_capture.exe --picker --log-file nexus-picker-select.log --verbose
```

1. Confirme se o seletor aparece e responde. Escolha a janela do Bloco de
   Notas. Verifique a imagem e encerre pelo X da saída.
2. Execute novamente com outro arquivo de log e cancele pelo botão Cancelar
   ou pela opção oferecida no diálogo. Verifique se o processo retorna ao
   PowerShell e registre o código de saída.
3. Repita a seleção com o navegador. Se o diálogo não aparecer ou ficar
   bloqueado, anote a etapa e o tempo de espera. Tente fechar o diálogo e a
   saída pelos controles visíveis. Se continuar bloqueado, use o Gerenciador
   de Tarefas para encerrar apenas essa execução e registre isso.

O cancelamento pode produzir código diferente de zero nesta implementação.
O comportamento esperado para aceite é retornar ao console sem travar.

## Evidências e logs

Use nomes de log diferentes por execução. Procure início de WGC, criação e
resize da SwapChain, métricas e mensagens WARN/ERROR. Esses registros ajudam
no diagnóstico, mas a confirmação da imagem exige observação visual.

Capture uma imagem comparando origem e saída quando possível. O Windows pode
omitir janelas excluídas de captura em screenshots. Nesse caso, registre a
observação manual ou use uma foto sem dados pessoais. Revise títulos e caminhos
antes de compartilhar logs. Preencha o registro de resultados para cada caso.
