# ARCHITECTURE — Arquitetura do NEXUS SCALING

## 1. Visão geral

Aplicativo desktop Windows dividido em dois processos principais:

1. **Desktop/UI:** Electron + React + TypeScript. Responsável por interface, seleção de janela, preferências, perfis, logs apresentados e comandos.
2. **NEXUS Core:** processo nativo C++20. Responsável por captura WGC, dispositivo Direct3D, processamento de texturas, shaders, apresentação e métricas.

A UI não executa o pipeline gráfico pesado. O processo nativo deve continuar responsivo mesmo que a interface esteja ocupada.

## 2. Diagrama lógico

```text
┌───────────────────────────────────────────────┐
│ Electron + React + TypeScript                 │
│ UI / seleção de janela / perfis / métricas    │
└──────────────────────┬────────────────────────┘
                       │ Named Pipes
                       │ protocolo versionado
┌──────────────────────▼────────────────────────┐
│ NEXUS Core — C++20                             │
│                                               │
│  Window Discovery                             │
│       │                                       │
│  Capture Manager — Windows Graphics Capture   │
│       │                                       │
│  Frame Validation / Format Handling           │
│       │                                       │
│  D3D11 Resource Manager                       │
│       │                                       │
│  Scaling Engine — HLSL                        │
│       │                                       │
│  Output / DXGI Swap Chain                     │
│       │                                       │
│  Metrics / Diagnostics                        │
└───────────────────────────────────────────────┘
```

## 3. Componentes

### Desktop
- React: componentes visuais.
- TypeScript: contratos da UI.
- Electron main: ciclo de vida e integração desktop.
- Preload: API mínima e segura para renderer.
- Renderer sem acesso irrestrito ao Node.js.
- IPC interno do Electron separado do protocolo com o NEXUS Core.

### NEXUS Core
- `window_discovery`: enumeração e identificação de janelas.
- `capture`: sessão WGC e gerenciamento de frames.
- `graphics`: dispositivo D3D11 e recursos.
- `scaling`: seleção e execução dos algoritmos.
- `presentation`: janela de saída e swap chain.
- `gpu`: identificação de adaptador e capacidades.
- `ipc`: Named Pipes, mensagens e reconexão.
- `metrics`: tempos, contadores e diagnóstico.

## 4. Captura e apresentação

WGC será o caminho principal. O frame capturado deve permanecer como recurso GPU sempre que a API e o formato permitirem. O projeto deve evitar readback para CPU no caminho normal.

A apresentação usa janela de saída independente. O sistema deve evitar capturar a própria janela de saída e deve documentar comportamento com janelas minimizadas, protegidas, elevadas ou incompatíveis.

DXGI Flip Model é a direção escolhida para a swap chain, mas o modo concreto, formato, buffer count, tearing e sincronização serão definidos e medidos durante V0.1/V0.4.

## 5. Backend gráfico

- Inicialmente D3D11.
- D3D12 não é requisito de V0.1–V1.0.
- HLSL para shaders.
- Recursos e formatos devem ser validados em tempo de execução.
- Tratar remoção/reset do dispositivo.
- Não presumir que adaptadores de fabricantes diferentes suportam as mesmas capacidades.

## 6. Comunicação entre processos

Named Pipes locais com:
- versão do protocolo;
- mensagens estruturadas;
- tamanho máximo;
- validação de entrada;
- timeout;
- identificação de requisição;
- resposta de sucesso/erro;
- heartbeat ou mecanismo equivalente;
- reconexão quando o Core reiniciar.

O schema completo será definido em `docs/IPC_PROTOCOL.md` antes da integração UI-Core.

## 7. Configurações

JSON local com versão de schema. Não guardar segredos. Preferências incluem algoritmo, escala, proporção, janela selecionada e opções de saída. Mudanças de schema precisam de migração testada.

## 8. Limites de responsabilidade

- UI não processa pixels.
- Core não depende de serviços online.
- Captura não injeta código no jogo.
- Algoritmos são módulos substituíveis.
- Métricas distinguem tempo de captura, processamento e apresentação.
