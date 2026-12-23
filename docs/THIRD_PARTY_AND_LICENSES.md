# THIRD_PARTY_AND_LICENSES — Dependências e licenças

## Regra

Nenhuma biblioteca, SDK, shader, asset ou código externo deve ser incorporado antes de verificar licença, versão, origem, redistribuição e atribuição.

## Candidatos para avaliação

| Projeto/tecnologia | Uso possível | Ação necessária |
|---|---|---|
| Windows Graphics Capture | Captura de janela | Verificar requisitos Windows e documentação |
| Direct3D 11 / DXGI | Motor e apresentação | Usar SDK/documentação Microsoft |
| C++/WinRT | APIs Windows | Verificar versão e redistribuição |
| NVIDIA Image Scaling | Upscaling espacial | Revisar licença e avisos do repositório |
| AMD FidelityFX FSR 1 | Upscaling espacial | Revisar licença e atribuições |
| GoogleTest | Testes C++ | Revisar licença e versão |
| Electron | Aplicativo desktop | Revisar avisos de redistribuição |
| React | Interface | Revisar licença e avisos |
| Vite | Build frontend | Revisar licença e versão |

## Registro obrigatório por dependência

- Nome.
- Versão exata.
- URL oficial.
- Licença.
- Arquivos incorporados.
- Alterações feitas.
- Avisos exigidos.
- Compatibilidade.
- Responsável pela revisão.
- Data da revisão.

## Magpie

Magpie pode ser estudado como referência arquitetural. Não copiar ou incorporar código sem revisar as obrigações da GPL-3.0 e decidir conscientemente se o modelo de distribuição do NEXUS é compatível.

## Observação

Este documento não substitui revisão jurídica. Licenças e termos devem ser confirmados na versão efetivamente utilizada.
