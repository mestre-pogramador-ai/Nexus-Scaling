# STATUS_WORK — Estado oficial do projeto

**Projeto:** NEXUS SCALING  
**Estado:** V0.1 em andamento. Build Windows x64 Release e testes controlados concluídos. Aceite visual pendente.
**Versão:** 0.1.0-dev
**Última atualização:** 2026-12-26

## Estado confirmado nesta sessão

- Código C++20 com captura WGC, D3D11 e apresentação DXGI Flip Model.
- Windows 10 Pro x64 build 19045, Intel Core i5-3570S, Radeon RX 550,
  driver 31.0.21925.1001.
- Release x64 compilado com MSVC 19.51, SDK 10.0.26100 e `/W4 /WX`.
- CTest 1/1 e testes unitários 12/12 aprovados.
- Testes controlados por título e HWND registraram quadros recebidos e apresentados,
  resize do pool e encerramento limpo. Resize da saída registrado.
- Distribuição local em `dist/windows-v0.1/` e `dist/windows-v0.1.zip`.
  Inclui executável, shader e documentação. Sem instalador.

## Limitações

- Inspeção visual da imagem, proporção e ausência de recursão pendente.
- Picker permaneceu ativo no teste e precisou de término forçado. Seleção e cancelamento pendentes.
- Outras GPUs, drivers, aplicativos e Windows 11 não foram validados nesta sessão.
- A pasta recebida não contém `.git`. Os 57 arquivos rastreados foram comparados com
  `709967c` antes das alterações e correspondiam à referência oficial.
- Sem commit ou push. Artefatos de build e distribuição são locais.

## Evidências e próximo passo

Consulte `docs/evidence/V0.1/RELATORIO_COMPILACAO_WINDOWS.md` para comandos,
resultados e limitações. Siga `docs/evidence/V0.1/TESTE_EXECUTAVEL_WINDOWS.md`
para concluir o checklist visual e registrar os resultados.

## Direção aprovada

Windows 10/11 x64, C++20, WGC, D3D11, HLSL, DXGI Flip Model.
A interface React/TypeScript/Electron e o IPC versionado permanecem planejados.
Scaling avançado e Frame Generation estão fora da V0.1. Não há integração por
injeção no processo do jogo.

## Validação visual V0.1.1

Procedimento e registro em `docs/evidence/V0.1/TESTE_EXECUTAVEL_WINDOWS.md` e
`docs/evidence/V0.1/RESULTADOS_VALIDACAO_VISUAL.md`. A inspeção identificou
riscos no ciclo de vida do Picker. O timeout anterior não confirma a causa.
Aceite visual e teste interativo do Picker permanecem pendentes. Nenhum código
foi alterado nesta etapa. Resultados anteriores de compilação preservados.
