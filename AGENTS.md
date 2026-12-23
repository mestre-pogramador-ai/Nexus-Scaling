# AGENTS.md — Instruções obrigatórias para todos os agentes

Estas regras se aplicam ao Codex, Gemini, Claude, agentes conectados por gateways de API, agentes locais e qualquer pessoa que trabalhe no NEXUS SCALING.

## 1. Antes de trabalhar

Leia nesta ordem:

1. `README.md`
2. `STATUS_WORK.md`
3. `CURRENT_TASK.md`
4. `DECISIONS.md`
5. `ARCHITECTURE.md`
6. `ROADMAP.md`
7. O milestone ativo em `milestones/`
8. `docs/AI_HANDOFF_PROTOCOL.md`

Depois, inspecione o repositório real, o estado do Git e os testes disponíveis. A documentação pode estar desatualizada; não presuma que ela descreve perfeitamente o código.

## 2. Regras de escopo

- Trabalhe somente na tarefa autorizada em `CURRENT_TASK.md` ou explicitamente solicitada pelo responsável humano.
- Não implemente funcionalidades de versões futuras antecipadamente.
- Não altere decisões aprovadas silenciosamente.
- Se uma decisão precisar mudar, explique o motivo, os impactos e proponha uma atualização em `DECISIONS.md`. Aguarde aprovação humana quando a mudança afetar escopo, arquitetura, compatibilidade ou requisitos do produto.
- Não reescreva módulos funcionais sem necessidade demonstrável.
- Não substitua tecnologias escolhidas por preferência pessoal.
- Não crie builds, instaladores ou pacotes de distribuição antes da etapa prevista ou de solicitação explícita.

## 3. Regras de engenharia

- Priorize segurança, estabilidade, desempenho mensurável e manutenção.
- Mantenha interface Electron/React separada do motor C++.
- Não execute processamento gráfico pesado na thread da interface.
- Não introduza dependências sem justificar manutenção, licença, tamanho e impacto.
- Trate erros de captura, dispositivo removido, mudança de resolução, encerramento do jogo e falhas IPC.
- Não faça busy-wait desnecessário.
- Evite cópias GPU↔CPU no caminho crítico.
- Não prometa compatibilidade sem teste em hardware/driver real.
- Não use injeção de DLL ou técnicas de alteração do processo do jogo.
- Não contorne anti-cheat, DRM ou mecanismos de proteção.

## 4. Segurança e segredos

- Nunca coloque chaves de API, tokens, senhas, cookies, credenciais ou dados pessoais em arquivos do projeto, logs, commits ou prompts.
- Use variáveis de ambiente ou armazenamento seguro apropriado para credenciais de desenvolvimento.
- Mantenha `.env`, arquivos de credenciais e tokens fora do Git.
- Não peça ao usuário para colar uma chave secreta no chat.
- LLMFree ou gateways semelhantes são ferramentas externas do fluxo de desenvolvimento; não são dependências do produto, a menos que o responsável aprove explicitamente um recurso de IA dentro do aplicativo.

## 5. Testes e alegações

- Não diga que um teste passou se não o executou.
- Registre comando, ambiente, resultado e limitações.
- Diferencie teste automatizado, teste manual e inspeção de código.
- Não esconda falhas, warnings relevantes ou testes não executados.
- Não invente FPS, latência, uso de GPU, compatibilidade ou resultados.
- Para medições, informe GPU, CPU, driver, Windows, resolução, algoritmo e condições.

## 6. Ao terminar ou pausar

É obrigatório seguir `docs/AI_HANDOFF_PROTOCOL.md` e atualizar:

- `CURRENT_TASK.md`
- `STATUS_WORK.md`
- `AI_SESSION_LOG.md`
- `CHANGELOG.md`, quando houver alteração funcional relevante
- `DECISIONS.md`, somente quando uma decisão for aprovada
- documentos técnicos afetados

Informe arquivos modificados, testes executados, resultados, problemas conhecidos e o próximo passo exato.

## 7. Se faltar contexto

Não invente. Faça uma inspeção adicional do repositório e dos documentos. Se ainda faltar uma decisão essencial, pare e pergunte ao responsável humano, apresentando opções e consequências.
