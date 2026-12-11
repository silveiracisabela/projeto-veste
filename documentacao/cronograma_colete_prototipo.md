# Cronograma e checklist — protótipo do colete

**Atualizado em:** 16/09/2026  
**Escopo desta versão:** ESP32, sensor MPU6050, gravação em microSD, interpretação dos dados e dashboard. O GPS fica para uma etapa posterior.  
**Legenda:** [x] concluído e verificado; [ ] pendente. Datas futuras são previsões, não resultados.

## Duas frentes de trabalho

Esta divisão organiza **onde podemos avançar em cada dia**. O objetivo principal é analisar uma sessão esportiva depois da coleta; reconhecer picos e rotações é uma parte experimental dessa análise. O plano detalhado da proposta está no documento `Plano_de_desenvolvimento_vestivel_esportivo.docx`.

| Frente | Precisa de | Pode ser feita agora | Depende de uma etapa anterior |
|---|---|---|---|
| **A — Computador** | PC e arquivos CSV simulados | Formato de arquivo, dashboard, gráficos, testes do importador, anotações da sessão, método de avaliação e registro de versões. | Para avaliar movimentos de verdade, precisará do CSV real e das anotações do teste físico. |
| **B — Componentes e movimento** | ESP32, MPU6050 soldado, microSD, fios e tempo de bancada; depois montagem segura no corpo | Após a solda: leitura dos seis eixos, integração com cartão e coleta controlada. | Para comparar com o painel, precisa produzir dados reais com tempo e unidades conhecidos. |

**Ponto de encontro:** um CSV por sessão, com origem identificada (`SIMULADO` ou `REAL`), tempo em milissegundos, `ax_g`, `ay_g`, `az_g`, `gx_dps`, `gy_dps` e `gz_dps` na versão destinada ao MPU6050. Identificação da sessão, versão do código, posição do sensor e protocolo devem acompanhar o arquivo. Os CSVs simulados antigos têm menos colunas e continuam sendo evidência do teste de gravação; uma nova versão do formato não muda retroativamente esses arquivos.

### Frente A — somente computador

| Ordem | Tarefa verificável | Estado |
|---|---|---|
| A1 | Formalizar o formato da sessão real, unidades, origem, nome do arquivo e como guardar anotações e versão do programa. | [ ] Próxima tarefa |
| A2 | Abrir `VESTE01.CSV` e `VESTE02.CSV` no painel; conferir o que o navegador exibe com o conteúdo dos arquivos. | [ ] Pendente; o leitor foi testado, falta a conferência pela usuária |
| A3 | Preparar seis gráficos temporais e uma visão ampliada; identificar arquivo vazio, linhas inválidas, amostras faltantes e intervalos irregulares. | [ ] Pendente |
| A4 | Permitir marcar manualmente trechos do teste, por exemplo repouso, caminhada, corrida, giro e parada. | [ ] Pendente |
| A5 | Preparar método de comparação entre eventos sugeridos e movimentos anotados, registrando acertos, ações perdidas e marcações indevidas. | [ ] Pendente |
| A6 | Testar o software com CSVs simulados de formatos e erros conhecidos; versionar regras e resultados. | [ ] Pendente; testes sintéticos não validam gesto esportivo |

### Frente B — componentes e sessões físicas

| Ordem | Tarefa verificável | Estado |
|---|---|---|
| B1 | Soldar o MPU6050, checar as ligações e localizar o sensor pelo I²C. | [ ] Pendente |
| B2 | Obter seis leituras coerentes em repouso e em movimentação simples; documentar orientação e unidades. | [ ] Pendente |
| B3 | Registrar as seis leituras com tempo no microSD e reabrir o arquivo no computador. | [ ] Pendente |
| B4 | Fazer sequência controlada com ações anotadas e repetições, conferindo fixação, segurança e estabilidade do conjunto. | [ ] Pendente |
| B5 | Confrontar as ações observadas com gráficos e marcações; repetir testes após ajustes. | [ ] Pendente; usa as duas frentes |

**Para manter valor acadêmico:** a cada teste, guardar o arquivo original, objetivo, data, montagem, posição do sensor, versão do código, unidades, parâmetros, anotações e resultado, inclusive erros. Não chamar um evento simulado ou um pico sem referência de “movimento validado”.

## Cronograma de execução

| Etapa | Período | Atividade e critério para concluir | Situação |
|---|---|---|---|
| 1. Preparar bancada | Até 16/09/2026 | Separar ESP32 DevKitC V4, protoboard, fios, MPU6050, módulo microSD e cartão; instalar Arduino IDE e suporte ESP32. | [x] |
| 2. Testar comunicação | Até 16/09/2026 | Instalar driver CP210x; selecionar ESP32 Dev Module e porta COM; carregar código e ver mensagens no Monitor Serial a 115200 baud. | [x] |
| 3. Testar formato de dados | 16/09/2026 | Produzir dados simulados com tempo em milissegundos, três eixos e marca de evento. | [x] |
| 4. Testar armazenamento | 16/09/2026 | Criar CSV no cartão, reler pela ESP32 e abrir no computador; testar gravação de 100 registros. | [x] |
| 5. Preparar sensor | Previsto: 17/09/2026 | Soldar os oito pinos do MPU6050 e conferir visualmente as juntas. | [ ] |
| 6. Ler movimento real | Após a solda | Ligar MPU6050 em 3V3, GND, SDA/21 e SCL/22; encontrar endereço I²C 0x68 ou 0x69; obter aceleração e giro. | [ ] |
| 7. Integrar leitura e cartão | Após validar etapa 6 | Gravar medidas reais em novo CSV, conferir 100 registros no computador e registrar falhas de leitura. | [ ] |
| 8. Validar protótipo de bancada | Data a definir | Testar sensor parado e movimentos controlados; medir intervalo entre amostras, perdas e repetibilidade. | [ ] |
| 9. Organizar dados | Data a definir | Definir dicionário de colunas, unidade, versão do código, identificação de sessão, orientação do sensor e condições de coleta; importar CSV e verificar linhas ausentes ou malformadas. | [ ] |
| 10. Interpretar movimento | Data a definir | Calcular medidas derivadas, comparar repouso e movimentos conhecidos, registrar limites de interpretação e testar regras de eventos com dados reais. | [ ] |
| 11. Construir dashboard inicial | Iniciado em 16/09/2026 | Protótipo HTML local lê um CSV por vez e mostra eixos, magnitude, eventos e qualidade. Falta validar no navegador da usuária e com CSV de movimento real; seleção/comparação de várias sessões fica para depois. | [ ] Em andamento |
| 12. Validar dashboard | Data a definir | Confrontar números e eventos exibidos com o CSV original; testar dados faltantes, arquivos vazios e sessões diferentes. | [ ] |
| 13. Evoluir para visualização ao vivo | Opcional, depois do dashboard CSV | Escolher transporte e atualização (por exemplo, USB ou Wi-Fi), sincronização e modo de salvar; implementar somente se necessário para a pesquisa. | [ ] |
| 14. Evoluir para colete | Data a definir | Definir fixação, alimentação portátil, proteção dos fios e conforto; avaliar GPS em etapa separada. | [ ] |
| 15. Finalizar relatório | Data a definir | Descrever montagem, coleta, tratamento, visualização, validação, resultados reais, limitações e próximos passos. | [ ] |

## Resultados já obtidos — evidências para o relatório

- [x] **ESP32 programável:** a comunicação USB foi restabelecida após instalar o driver CP210x; upload e mensagens `ESP32 funcionando!` no Monitor Serial confirmados. O cabo precisa transmitir dados.
- [x] **Busca I²C preparada:** o programa de leitura já foi carregado e, sem sensor conectado, exibiu `MPU6050 nao encontrado`. **Ainda não comprova leitura do MPU6050.** A tentativa de contato sem solda não detectou o sensor.
- [x] **Dados simulados:** geração aproximada de 10 registros/s no Monitor Serial e marca `SIM` em pico criado pelo código. Esses valores não são medidas corporais.
- [x] **Cartão:** SanDisk microSDHC 32 GB em FAT32; havia aproximadamente 26,9 GB livres, com outros arquivos preservados.
- [x] **Arquivo VESTE01.CSV:** criado pelo ESP32, relido pela placa e aberto no PC; contém cabeçalho e uma linha simulada.
- [x] **Arquivo VESTE02.CSV:** 100 linhas simuladas mais cabeçalho; todos os 99 intervalos entre registros foram de 100 ms, do primeiro ao último decorreram 9,9 s e houve um único `SIM` no registro 51 (`ax_g = 2.80`). O intervalo medido vale para esse teste curto, não garante a mesma taxa em todas as condições.
- [x] **Diagnóstico registrado:** com o módulo microSD conectado, houve erros de inicialização/upload (`invalid header` e erro de flash); o teste final de gravação e leitura funcionou. Para novos uploads, desconectar o módulo, carregar código com a ESP32 isolada e religar os fios somente com o USB fora.
- [x] **Painel experimental iniciado:** arquivo `painel_colete.html` criado para abrir CSV local e exibir resumo, aceleração, magnitude, eventos e giro quando disponível. O leitor foi conferido com `VESTE02.CSV`: 100 registros, nenhum descartado e um evento. Ainda falta testar a interface no navegador da usuária e revisar medidas reais; a etapa 11 segue em andamento.

## Checklist de cada sessão de bancada

- [ ] Anotar data, objetivo do teste, versão/nome do código, circuito usado e nome do arquivo CSV.
- [ ] Desconectar USB antes de mudar fios ou retirar/inserir o cartão.
- [ ] Conferir alimentação de cada módulo e correspondência dos pinos antes de energizar: **MPU6050 em 3V3**; o módulo microSD usado nesta bancada tem **VCC em 5V** e sinais SPI em 3,3 V.
- [ ] Fazer upload com a ESP32 isolada se houver interferência na inicialização ou na gravação do programa.
- [ ] Observar mensagens de erro e guardar captura de tela ou texto do resultado.
- [ ] Fechar arquivo antes de desligar; ejetar o cartão no computador antes de retirá-lo.
- [ ] Fazer cópia de arquivos importantes do cartão; usar novo nome de CSV para cada teste, sem sobrescrever anteriores.
- [ ] Anotar o que foi observado, o que falhou, correção aplicada e próximo teste.

## Critérios para as próximas etapas

**MPU6050.** Após soldar, localizar 0x68 ou 0x69, registrar aceleração nos eixos X/Y/Z em g e giro nos eixos X/Y/Z em graus/s. Com a placa parada, comparar a magnitude da aceleração com aproximadamente 1 g e verificar se os valores mudam de modo coerente ao incliná-la. Isso é uma checagem inicial, não calibração certificada.

**Gravação real.** Criar CSV com identificação de dado real, tempo em ms, três acelerações e três taxas de giro. Abrir no PC, contar amostras, verificar sequência temporal e registrar falhas. Salvar cada ensaio com nome único e descrição de posição/movimento.

**Eventos.** O valor de 2,5 g usado na simulação serviu apenas para verificar o código. Definir qualquer limiar somente após coletar dados reais, observar falsos positivos e documentar o método de escolha. Não apresentar a marca `SIM` simulada como detecção validada.

**Interpretação.** Registrar a orientação dos eixos no colete e o contexto de cada ensaio (repouso, caminhada, mudança de direção etc.). Uma primeira medida derivada pode ser a magnitude da aceleração, `sqrt(ax² + ay² + az²)`, que inclui a contribuição da gravidade; não tratar diretamente esse número como distância, velocidade, intensidade de treino ou tipo de gesto. Comparar padrões com movimentos anotados antes de atribuir significado a um pico.

**Qualidade dos dados.** Definir o que fazer com intervalo irregular, linhas inválidas, perda de alimentação, início de arquivo sem cabeçalho e unidades ausentes. O tempo `millis()` conta desde a inicialização; para comparar sessões ou relacioná-las a eventos externos será preciso registrar também data/hora ou uma referência de início confiável.

**Dashboard CSV, primeira versão.** O protótipo em HTML já existe. Conferir seu funcionamento no navegador com `VESTE02.CSV`; em seguida, adaptar a leitura ao novo formato de seis eixos quando estiver definido. Deve distinguir `SIMULADO` de `REAL`, mostrar eixos X/Y/Z de aceleração e giro ao longo do tempo, magnitude da aceleração, marcas de eventos e resumo de amostras, duração e intervalos de coleta. Permitir selecionar uma sessão e inspecionar os dados brutos; exportar imagem ou tabela apenas se o relatório precisar.

**Dashboard ao vivo, etapa opcional.** A coleta em tempo real exigirá decidir como os dados chegam ao computador, como identificar e sincronizar sessões, o que acontece quando a conexão cai e como persistir arquivos. O dashboard inicial por CSV já permite interpretar e documentar os ensaios sem depender dessa infraestrutura.

**Uso no corpo.** Ensaios atuais são de bancada com alimentação USB. Antes de vestir o conjunto, fixar os módulos, proteger contatos, escolher alimentação adequada e testar segurança e estabilidade do conjunto.

## Estrutura sugerida para o relatório final

1. Objetivo e delimitação do protótipo.
2. Componentes e diagrama de ligações das versões testadas.
3. Método: programação, taxa de aquisição, formato CSV, identificação de sessões e protocolo de cada ensaio.
4. Processamento: limpeza, unidades, fórmulas, regras de eventos, configuração e validação do dashboard.
5. Resultados: testes simulados separados dos dados reais, gráficos, tabelas e arquivos/datas identificados.
6. Discussão: interpretação dos sinais, precisão, problemas de contato, perdas de leitura, alimentação, conforto e limitações.
7. Conclusão e próximos passos, inclusive GPS se entrar no escopo.

**Regra de atualização:** ao concluir cada etapa, trocar [ ] por [x], colocar a data real e anexar a evidência correspondente. Não marcar como concluída apenas porque o código compila.
