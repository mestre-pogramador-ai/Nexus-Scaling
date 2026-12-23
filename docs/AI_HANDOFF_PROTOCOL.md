# Protocolo de continuidade entre agentes de IA

## Objetivo

Permitir que Codex, Gemini, Claude, agentes via API gateway ou outro agente assumam o projeto em sessões diferentes sem depender da memória da conversa anterior.

A documentação versionada no repositório é a memória persistente do projeto. A conversa é apenas um canal de trabalho.

## Arquivos que formam a memória

| Arquivo | Papel | Quem atualiza |
|---|---|---|
| `AGENTS.md` | Regras permanentes | Responsável humano; agente propõe mudanças |
| `STATUS_WORK.md` | Estado consolidado | Todo agente ao encerrar |
| `CURRENT_TASK.md` | Tarefa ativa e próximo passo | Todo agente ao iniciar/concluir |
| `DECISIONS.md` | Decisões aprovadas | Agente propõe; humano aprova mudanças relevantes |
| `ROADMAP.md` | Plano de versões | Responsável humano aprova alterações |
| `CHANGELOG.md` | Alterações relevantes | Agente |
| `AI_SESSION_LOG.md` | Histórico de sessões | Todo agente ao encerrar |
| `milestones/*.md` | Escopo e aceite de cada versão | Agente atualiza evidências; humano aprova escopo |

## Ciclo obrigatório de trabalho

### A. Início de sessão

1. Identificar agente/modelo e data.
2. Ler as regras e os documentos centrais.
3. Inspecionar o repositório, Git status e commits recentes.
4. Verificar a tarefa ativa.
5. Conferir se o estado documentado corresponde ao código.
6. Listar divergências e riscos antes de fazer mudanças.

### B. Durante o trabalho

- Trabalhar em uma tarefa pequena e identificável.
- Atualizar comentários e documentação técnica quando contratos mudarem.
- Registrar comandos e resultados de testes.
- Não deixar alterações não relacionadas misturadas.
- Se uma tarefa ficar grande, dividir em subtarefas e atualizar `CURRENT_TASK.md`.
- Não presumir que outro agente conhece decisões feitas na conversa.

### C. Encerramento ou troca de agente

Antes de encerrar, mesmo se a tarefa estiver incompleta:

1. Atualizar `CURRENT_TASK.md` com estado `Concluída`, `Em andamento`, `Bloqueada` ou `Aguardando aprovação`.
2. Atualizar `STATUS_WORK.md` com fatos confirmados.
3. Adicionar uma entrada em `AI_SESSION_LOG.md`.
4. Atualizar `CHANGELOG.md` se houver mudança funcional relevante.
5. Atualizar documentos técnicos afetados.
6. Registrar testes executados, não executados e falhas.
7. Listar arquivos alterados.
8. Escrever o próximo passo em forma de ação concreta.
9. Informar se existem mudanças locais sem commit.
10. Nunca afirmar que o trabalho foi salvo no GitHub se não houver confirmação do push.

## Formato de atualização de CURRENT_TASK.md

- Estado:
- Milestone:
- Objetivo:
- Escopo realizado:
- Escopo restante:
- Arquivos alterados:
- Testes executados:
- Resultado:
- Bloqueios:
- Próximo passo exato:
- Aprovação necessária:

## Como resolver conflitos entre fontes

Ordem de evidência:

1. Código e comportamento observável no checkout atual.
2. Testes executados e relatórios reproduzíveis.
3. Histórico Git e commits.
4. Documentação de estado.
5. Resumos ou afirmações de sessões anteriores.

Se o código contradizer a documentação, não apague o trabalho. Registre a divergência, investigue e atualize os documentos depois de confirmar a realidade.

Se duas alterações conflitarem, preserve ambas até entender o impacto. Não faça reset, rebase destrutivo, checkout de arquivos ou sobrescrita de trabalho sem autorização.

## Uso de várias IAs e gateways de API

O usuário pode alternar entre Codex, Gemini, modelos gratuitos ou serviços agregadores como gateways de API. Cada agente deve receber o mesmo repositório atualizado.

- A chave do gateway é credencial privada do usuário; não pertence ao repositório.
- Nunca registrar a chave em prompts persistentes, Markdown, logs, commits ou arquivos `.env` versionados.
- Cada agente deve receber o contexto por meio dos documentos e do checkout Git.
- Não confiar em memória interna, histórico de outra conta ou contexto de outro provedor.
- Antes de trocar de agente, sincronizar alterações com Git quando o usuário tiver configurado o fluxo.
- Se não houver Git remoto disponível, entregar os arquivos alterados e o relatório de handoff.

## Regra de commit

Commits devem ser pequenos e descritivos. Não fazer push sem autorização explícita ou fluxo previamente autorizado pelo usuário. Nunca incluir segredos ou arquivos de build temporários.

## Checklist de handoff

- [ ] Estado real do código inspecionado.
- [ ] Tarefa e milestone identificados.
- [ ] Arquivos modificados listados.
- [ ] Testes e comandos registrados.
- [ ] Falhas e limitações registradas.
- [ ] Decisões novas registradas ou marcadas como propostas.
- [ ] `CURRENT_TASK.md` atualizado.
- [ ] `STATUS_WORK.md` atualizado.
- [ ] `AI_SESSION_LOG.md` atualizado.
- [ ] Próxima ação exata escrita.
- [ ] Segredos não foram incluídos.
