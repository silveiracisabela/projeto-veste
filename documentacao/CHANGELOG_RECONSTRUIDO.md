# Changelog reconstruído — Projeto VESTE

Reconstruído em 10/12/2026 a partir dos arquivos recuperados, do [diário de testes anonimizado](DIARIO_DE_TESTES_ANONIMIZADO.md) e do [cronograma](cronograma_colete_prototipo.md). O changelog original não foi recuperado. As datas abaixo correspondem a marcos documentados ou aos nomes preservados. O [manifesto reconstruído](MANIFESTO_VERSOES_RECONSTRUIDO.md) identifica os arquivos consultados.

## Dashboard

| Marco | Mudanças e evidência |
| --- | --- |
| Painel inicial — setembro de 2026 | Importação local de CSV, resumo e gráficos de aceleração, magnitude e giroscópio quando disponível. Os testes documentados usaram dados simulados. [HTML inicial](../dashboard/painel_colete.html) |
| Pré-versionamento A4 — 18/09/2026 | Marcações manuais com faixas coloridas e divisórias. O diário registra a confirmação das cores distintas. [Cópia A4](../dashboard/painel_colete_pre-versionamento_A4_2026-09-18.html) |
| v0.1.0 — 02/10/2026 | Primeira versão arquivada com numeração formal. O HTML recuperado coincide byte por byte com a cópia A4. [v0.1.0](../dashboard/painel_colete_v0.1.0_2026-10-02.html) |
| v0.2.0-beta — 02/10/2026 | Adicionou visão da equipe, cadastro de atletas e sessões, armazenamento local e importação e exportação de cadastros em JSON. No teste, o CSV ainda não ficava vinculado ao atleta e à sessão. [v0.2.0-beta](../dashboard/painel_colete%20%281%29.html) |
| v0.2.1-beta — 02/10/2026 | Adicionou o vínculo entre coleta, atleta e sessão e incluiu o vínculo na exportação JSON. O teste confirmou a criação e a exportação do vínculo com dados simulados. [v0.2.1-beta](../dashboard/painel_colete_v0.2.1-beta_2026-10-02.html) |
| v0.2.2-beta — 02/10/2026 | Adicionou a tabela de coletas por sessão, a cobertura e a indicação de atletas sem coleta. A visualização foi confirmada com uma sessão, quatro atletas e duas coletas simuladas. [v0.2.2-beta](../dashboard/painel_colete_v0.2.2-beta_2026-10-02.html) |

## Firmware ESP32

- **16 a 18/09/2026** — os testes de bancada registraram comunicação serial, escrita e leitura no microSD com dados simulados, detecção do MPU6050 por I²C e leitura preliminar dos seis eixos.
- **v0.1.0-alpha — 18/09/2026** — o sketch experimental combinou MPU6050 e microSD. Os testes registraram falhas alternadas na detecção do cartão e na comunicação com o sensor. A gravação integrada de um CSV real permaneceu inconclusiva. [Firmware experimental](../firmware/firmware_v0.1.0-alpha_mpu_sd_2026-09-18/firmware_v0.1.0-alpha_mpu_sd_2026-09-18.ino)

## Recuperação em 10/12/2026

Foram recuperados os painéis históricos, os sketches do ESP32, o cronograma, o guia de versionamento e o documento técnico-acadêmico. Foi publicada uma cópia anonimizada do diário de testes.
