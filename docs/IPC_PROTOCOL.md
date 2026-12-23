# IPC_PROTOCOL — Contrato entre Desktop e NEXUS Core

**Estado:** Especificação preliminar; schema detalhado deve ser aprovado antes da integração.

## Requisitos

- Transporte local: Windows Named Pipes.
- Mensagens com versão explícita.
- Encoding UTF-8.
- Limite de tamanho de mensagem.
- Validação de todos os campos.
- Respostas correlacionadas por `request_id`.
- Erros estruturados e códigos estáveis.
- Não transmitir credenciais ou segredos.

## Categorias de mensagens

### Desktop → Core
- `hello`: negociar versão e capacidades.
- `list_windows`: solicitar janelas elegíveis.
- `start_capture`: iniciar captura para um identificador de janela.
- `stop_capture`: encerrar sessão.
- `set_scaling`: selecionar algoritmo e parâmetros.
- `set_output`: configurar tamanho e monitor de saída.
- `get_metrics`: solicitar métricas.
- `shutdown`: encerrar o processo de forma controlada.

### Core → Desktop
- `hello_ack`: versão e capacidades negociadas.
- `windows_list`: lista de janelas disponíveis.
- `capture_started` / `capture_stopped`.
- `metrics_update`.
- `status_update`.
- `error`: erro estruturado.
- `core_shutdown`.

## Exemplo conceitual

```json
{
  "protocol_version": 1,
  "request_id": "unique-id",
  "type": "get_metrics",
  "payload": {}
}
```

Resposta conceitual:

```json
{
  "protocol_version": 1,
  "request_id": "unique-id",
  "type": "metrics_update",
  "payload": {
    "capture_fps": 0,
    "processing_ms": 0.0,
    "presentation_fps": 0
  }
}
```

Valores zero são exemplos de schema, não medições.

## Segurança e robustez

- Pipe deve ter permissões locais apropriadas.
- Validar tamanho, tipo e faixa de cada campo.
- Rejeitar versões incompatíveis com mensagem clara.
- Não confiar em nomes de processo como identificador único.
- Não permitir que a UI envie caminhos arbitrários para execução.
- Lidar com desconexão, Core encerrado e requisições expiradas.

## Critério de aceite

Antes de integrar a UI, um cliente de teste deve conseguir conectar, negociar versão, solicitar status, receber erro estruturado e lidar com reinício do Core.
