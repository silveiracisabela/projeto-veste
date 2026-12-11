# Diário de testes — Projeto VESTE (cópia anonimizada)

Os identificadores nesta cópia são exclusivos do documento. Os arquivos de evidência com cadastros ficam fora do repositório.

**Início formal do diário:** 02/10/2026  
Os registros anteriores foram reconstruídos a partir do cronograma, arquivos e mensagens. Eles preservam o que foi relatado, mas não substituem anotações contemporâneas completas.

## Resumo retrospectivo

| ID | Data | Objetivo | Configuração/dados | Resultado | Estado da evidência |
|---|---|---|---|---|---|
| TST-2026-09-16-01 | 16/09/2026 | Confirmar comunicação com ESP32 | ESP32 Dev Module, CP210x, COM5, 115200 baud | Upload e comunicação serial funcionaram | Mensagens e capturas existentes |
| TST-2026-09-16-02 | 16/09/2026 | Testar microSD e formato CSV | microSD FAT32; dados simulados | `VESTE01.CSV` criado e relido; depois 100 registros em `VESTE02.CSV` | CSVs preservados |
| TST-2026-09-17-01 | 17/09/2026 | Testar importação e gráficos | Dashboard com `VESTE02.CSV` e `VESTE03.CSV` | Carregamento e gráficos confirmados pela usuária | Arquivos e relato preservados |
| TST-2026-09-18-01 | 18/09/2026 | Testar marcações manuais | CSV simulado e painel A4 | Cores distintas e divisórias confirmadas | Cópia A4 preservada |
| TST-2026-09-18-02 | 18/09/2026 | Localizar MPU6050 | ESP32; SDA 21; SCL 22; MPU soldado | Endereço `0x68` encontrado repetidamente | Captura do Monitor Serial existente |
| TST-2026-09-18-03 | 18/09/2026 | Obter seis eixos | MPU6050 apoiado no sofá | Aceleração e giro apareceram; teste controlado permaneceu pendente | Captura existente; condição inadequada para validação |
| TST-2026-09-18-04 | 18/09/2026 | Integrar MPU6050 e microSD | Firmware combinado experimental | Reinicializações diferentes indicaram cartão não detectado ou MPU não respondendo | Falha preservada; integração não confirmada |
| TST-2026-10-02-01 | 02/10/2026 | Verificar estrutura do dashboard v0.2.0-beta | Análise estática do HTML e JavaScript | Sintaxe válida, 92 IDs únicos, 95 referências a elementos resolvidas e rótulos conferidos | Verificação automatizada; teste funcional da usuária pendente |
| TST-2026-10-02-02 | 02/10/2026 | Testar cadastros e análise da v0.2.0-beta | Navegador da usuária; equipe de teste; quatro atletas; `SESSAO-1`; `VESTE03.CSV` simulado | Cadastros, resumo, sessão e análise do CSV funcionaram; exportação JSON gerada. Foi identificada a ausência de vínculo entre o CSV, o atleta e a sessão | Capturas e exportação JSON preservadas fora do repositório; resultado parcial |
| TST-2026-10-02-03 | 02/10/2026 | Verificar estrutura da correção v0.2.1-beta | Análise estática do HTML e JavaScript | Sintaxe válida, 98 IDs únicos, 68 referências diretas resolvidas e rótulos conferidos | Verificação automatizada; vínculo funcional aguardando teste da usuária |
| TST-2026-10-02-04 | 02/10/2026 | Testar vínculo da coleta e exportação da v0.2.1-beta | Navegador da usuária; `VESTE03.CSV`; `ATLETA-1`; `SESSAO-1` | `COLETA-1` criada e exibida corretamente; JSON versão 2 exportado com vínculo e metadados da coleta | Captura e exportação JSON preservadas fora do repositório; aprovado para vínculo e exportação |
| TST-2026-10-02-05 | 02/10/2026 | Verificar estrutura do controle de coletas da v0.2.2-beta | Análise estática do HTML e JavaScript | Sintaxe válida, 104 IDs únicos, 73 referências diretas resolvidas e rótulos conferidos | Verificação automatizada; visualização da cobertura aguarda teste da usuária |
| TST-2026-10-02-06 | 02/10/2026 | Testar controle das coletas por sessão | Navegador da usuária; JSON versão 2 com `COLETA-1` e `COLETA-2`; dashboard v0.2.2-beta | Área de coletas registradas, filtro por sessão, cobertura e atletas faltantes funcionaram | Confirmação contemporânea da usuária; aprovado |

## Registro contemporâneo — TST-2026-10-02-02

- **Objetivo:** verificar se a v0.2.0-beta mantinha os cadastros e analisava o CSV simulado.
- **Versão do dashboard:** v0.2.0-beta.
- **Dados:** `VESTE03.CSV`, 120 registros simulados, seis segundos e três eventos `SIM` artificiais.
- **Cadastros observados:** equipe de teste; `ATLETA-1` a `ATLETA-4`; sessão `SESSAO-1`, teste controlado.
- **Resultado observado:** análise, gráficos, resumo e cadastros funcionaram normalmente; o JSON de projeto foi exportado.
- **Falha de requisito:** após carregar `VESTE03.CSV`, a interface não informava a qual atleta pertenciam os dados.
- **Conclusão:** parcialmente aprovado. A análise de CSV permaneceu funcional, mas a rastreabilidade individual estava incompleta.
- **Próxima ação:** testar a v0.2.1-beta vinculando `VESTE03.CSV` a um atleta e à `SESSAO-1`, recarregar a página, reabrir o arquivo e confirmar a recuperação de `COLETA-1`.

## Registro contemporâneo — TST-2026-10-02-04

- **Data:** 02/10/2026.
- **Objetivo:** confirmar a criação da coleta individual e sua presença no arquivo de projeto exportado.
- **Versão do dashboard:** v0.2.1-beta.
- **Arquivo bruto usado:** `VESTE03.CSV`, identificado como `SIMULADO`.
- **Vínculo selecionado:** `COLETA-1 → ATLETA-1 → SESSAO-1 — 02/10/2026, Teste controlado`.
- **Metadados exportados:** 120 registros; primeiro `tempo_ms` 2500; último 8450.
- **Resultado observado:** a interface exibiu o vínculo correto e a exportação JSON versão 2 preservou `coletaId`, `atletaId`, `sessaoId`, arquivo, origem e metadados temporais.
- **Falhas:** nenhuma relatada nessa etapa.
- **Critério de aprovação:** criar `COLETA-1`, exibir atleta e sessão corretos e incluir a coleta no JSON exportado.
- **Conclusão:** aprovado para criação do vínculo e exportação. O CSV continua sendo simulado e não valida movimento esportivo real.
- **Próxima ação:** fechar ou atualizar a página, carregar novamente `VESTE03.CSV` e confirmar que `COLETA-1` é recuperada automaticamente.

## Mudança motivada pelo teste — v0.2.2-beta

O teste de persistência mostrou que `COLETA-1` e `COLETA-2` estavam corretamente armazenadas no JSON, mas a permanência dos seletores na tela causava dúvida sobre quais atletas já haviam sido cadastrados. A v0.2.2-beta acrescenta uma visão de controle por sessão, sem alterar os vínculos ou arquivos brutos existentes.

- **Critério para o próximo teste:** selecionar `SESSAO-1` e confirmar que a tabela lista `COLETA-1` e `COLETA-2`, informa `2 de 4` atletas ativos com coleta e aponta `ATLETA-3` e `ATLETA-4` como faltantes.

## Registro contemporâneo — TST-2026-10-02-06

- **Data:** 02/10/2026.
- **Objetivo:** verificar se a v0.2.2-beta permite controlar visualmente as coletas já cadastradas por sessão.
- **Versão do dashboard:** v0.2.2-beta.
- **Dados importados:** pacote JSON versão 2 contendo `COLETA-1` e `COLETA-2`.
- **Resultado observado:** a usuária confirmou que a visualização funcionou corretamente.
- **Conclusão:** aprovado para o conjunto atual de uma sessão, quatro atletas e duas coletas simuladas.
- **Limite:** ainda não foram testadas várias sessões, atleta inativo, arquivo inválido ou múltiplas coletas do mesmo atleta na mesma sessão.
- **Próxima ação:** continuar a Frente A com a estrutura de blocos/eventos ou executar os casos de borda antes de retirar o sufixo beta.

## Modelo obrigatório para novos testes

### TST-AAAA-MM-DD-NN — título curto

- **Data e horário:**
- **Responsável:**
- **Objetivo:**
- **Hipótese ou expectativa:**
- **Versão do firmware:**
- **Versão do dashboard:**
- **Hardware e revisões:**
- **Ligações elétricas:**
- **Alimentação:**
- **Posição e orientação do sensor:**
- **Roupa/adaptador, quando aplicável:**
- **Protocolo passo a passo:**
- **Número de repetições:**
- **Arquivo bruto gerado:**
- **Arquivos derivados:**
- **Capturas/fotos associadas:**
- **Resultado observado:**
- **Falhas e mensagens de erro:**
- **Critério de aprovação:**
- **Conclusão:** aprovado, reprovado ou inconclusivo.
- **Próxima ação:**

## Lembrete antes de desligar ou alterar o código

- [ ] Salvar o código com novo número quando houver mudança verificável.
- [ ] Registrar montagem e versões utilizadas.
- [ ] Copiar o arquivo bruto sem renomear ou editar seu conteúdo.
- [ ] Guardar mensagens de erro e resultados negativos.
- [ ] Atualizar o changelog e este diário.
