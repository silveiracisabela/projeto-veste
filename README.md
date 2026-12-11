# Projeto VESTE

O VESTE é um protótipo de baixo custo para registrar movimentos durante sessões esportivas e analisar os sinais em um painel. O hardware usa um ESP32 e um MPU6050 para medir aceleração e velocidade angular, com armazenamento em cartão microSD previsto para a coleta integrada. O painel abre arquivos CSV locais e permite organizar equipes, atletas, sessões e coletas.

Os testes documentados confirmaram a leitura do sensor e a gravação em microSD separadamente. O painel foi testado com dados simulados. A gravação integrada de dados reais segue em avaliação.

## Como abrir o painel

1. Abra a [versão mais recente, v0.2.2-beta](dashboard/painel_colete_v0.2.2-beta_2026-10-02.html), e clique em **Download raw file** no GitHub para baixar o HTML.
2. Abra o arquivo baixado no navegador. O painel funciona localmente, sem instalação.
3. Na aba **Análise de CSV**, clique em **Ver demonstração** para explorar os gráficos com dados simulados, ou use o seletor de arquivo para abrir um CSV compatível.

### Testar com o CSV de exemplo

1. Abra o [CSV de coleta simulada](exemplos/coleta_simulada.csv) no GitHub e clique em **Download raw file** para baixá-lo.
2. Com o painel aberto no navegador, vá para **Análise de CSV**.
3. Use o seletor de arquivo para abrir `coleta_simulada.csv`.
4. Confira se o painel indica **Dados simulados** e se o resumo mostra **100 registros**, **2 eventos SIM** e **0 linhas descartadas**.

## Arquivos e histórico

| Onde fica | O que contém |
| --- | --- |
| [Dashboard](dashboard/) | Versão atual e cópias históricas do painel. |
| [Firmware](firmware/) | Sketches de bancada e [firmware experimental v0.1.0-alpha](firmware/firmware_v0.1.0-alpha_mpu_sd_2026-09-18/firmware_v0.1.0-alpha_mpu_sd_2026-09-18.ino). |
| [Diário de testes anonimizado](documentacao/DIARIO_DE_TESTES_ANONIMIZADO.md) | Procedimentos, resultados e limitações dos testes registrados. |
| [Changelog reconstruído](documentacao/CHANGELOG_RECONSTRUIDO.md) | Mudanças no painel e no firmware documentadas pelos arquivos recuperados. |
| [Manifesto de versões reconstruído](documentacao/MANIFESTO_VERSOES_RECONSTRUIDO.md) | Inventário dos arquivos recuperados, com os hashes Git das cópias verificadas. |
| [Guia de versionamento](documentacao/README_VERSIONAMENTO.md) | Regras usadas para registrar testes e preservar versões. |
