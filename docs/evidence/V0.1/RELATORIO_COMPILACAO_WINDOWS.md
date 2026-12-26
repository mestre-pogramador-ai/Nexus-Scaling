# Relatório de compilação Windows — 2026-12-26

## Origem e ambiente

- A pasta recebida não contém metadados Git. Uma cópia temporária do repositório
  oficial permitiu comparar os 57 arquivos rastreados com `709967c`.
  Todos correspondiam ao commit antes das alterações de documentação desta
  sessão. A referência completa é `709967c86c95a2b39897a45d336fe98627415437`.
  Não há branch ou status Git local verificável nesta pasta.
- Windows 10 Pro x64, build 19045.
- CPU Intel Core i5-3570S, GPU Radeon RX550/550 Series, driver
  31.0.21925.1001.
- CMake 4.5.2, Ninja 1.13.2, MSVC 19.51.36256, Windows SDK 10.0.26100.0.

## Compilação

O ambiente x64 foi carregado por `vcvars64.bat` do Visual Studio Build Tools.
Os comandos abaixo terminaram com sucesso.

```powershell
cmake -S . -B build-win/portable -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_MSVC_RUNTIME_LIBRARY=MultiThreaded -DNEXUS_WARNINGS_AS_ERRORS=ON
cmake --build build-win/portable --parallel
ctest --test-dir build-win/portable --output-on-failure
.\build-win\portable\nexus_core_tests.exe
```

O executável final foi produzido em `build-win/portable/nexus_v01_capture.exe`
e copiado para `dist/windows-v0.1/`. O ZIP está em `dist/windows-v0.1.zip`.
Uma recompilação no diretório inicial encontrou o executável aberto
(`LNK1104`), por isso a compilação final usou outro diretório.
O caminho absoluto de desenvolvimento foi removido da busca do shader para
permitir executar a distribuição com o shader adjacente.
O build usou `/W4 /WX`. O CTest aprovou 1/1 executável de testes e a execução
direta registrou 12/12 casos aprovados. A distribuição usa runtime C++
estático e inclui `shaders/passthrough.hlsl`. A inspeção de dependências
mostrou bibliotecas do Windows, incluindo D3D11 e D3DCompiler 47. Nenhuma DLL
de terceiros foi adicionada.

## Testes executados

| Teste | Resultado |
| --- | --- |
| `--help` | Código 0, opções exibidas |
| `--list` | Código 0, cinco janelas elegíveis naquele momento |
| `--width 0` | Código 1, erro de argumento esperado |
| `--title` com `--hwnd` | Código 1, conflito esperado |
| `--title`, 800 × 500, `--vsync`, `--log-file` | Captura e apresentação registradas, encerramento ao fechar origem com código 0 |
| `--hwnd`, 640 × 360, `--no-vsync`, `--log-file` | Captura e apresentação registradas, encerramento com código 0 |
| Resize, minimização e restauração da origem | Teste controlado por janela de teste com temporizador. Logs registraram recriação do pool após resize e encerramento limpo |
| Resize, minimização e restauração da saída | Acionados via UI Automation. Log registrou resize da SwapChain para 934 × 611 e encerramento com código 0 |
| `--picker` | Processo permaneceu ativo durante quatro segundos. Seleção e aparência do diálogo não verificadas. Fechamento solicitado não terminou no prazo e o processo de teste foi encerrado à força |

Nos testes de título e HWND, uma janela de teste própria alterava o texto,
redimensionava, minimizava, restaurava e fechava automaticamente. Os logs
registraram início de WGC, criação da SwapChain, quadros recebidos e
apresentados. Ao final, os contadores foram 269/269 e 619/619 respectivamente.
Esses contadores são observações do protótipo nesse cenário, sem valor de
benchmark. A resolução de saída consta na tabela. Não houve medição de latência
ou uso de GPU.

O executável final da distribuição também foi iniciado com o diretório de
trabalho fora do projeto. O log confirmou o carregamento do shader da pasta
da distribuição, início de WGC, criação da SwapChain e 550 quadros recebidos
e apresentados. O processo terminou com código 0.
Trechos dos logs estão em [LOG_TESTE_CONTROLADO.md](LOG_TESTE_CONTROLADO.md).

## Limitações e problemas conhecidos

- Não foi feita inspeção visual da imagem, proporção ou ausência de recursão.
  O teste unitário cobre a política de exclusão, mas o anti-loop visual segue
  pendente.
- O picker não teve seleção nem cancelamento validados. O encerramento durante
  o teste precisou de término forçado. Repetir manualmente para investigar.
- A ação de minimizar a saída foi enviada pela automação. O retorno visual
  após restauração não foi inspecionado.
- O teste cobre este ambiente e uma janela WinForms controlada. Outras GPUs,
  drivers, aplicações e Windows 11 permanecem sem validação nesta sessão.
- A pasta de distribuição é um artefato local ignorado pelo Git. Não houve
  commit ou push. A V0.1 permanece em andamento até a validação manual.

Siga `TESTE_EXECUTAVEL_WINDOWS.md` para concluir o checklist visual.
