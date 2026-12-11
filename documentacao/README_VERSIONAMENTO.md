# Sistema de versionamento — Projeto VESTE

**Instituído em:** 02/10/2026  
**Objetivo:** preservar códigos, decisões, testes e evidências do projeto para permitir rastreabilidade, reprodução e uso acadêmico futuro.

## Regra principal

Nenhum código considerado importante deverá ser alterado sem que a versão anterior esteja preservada. O arquivo de trabalho pode continuar com um nome simples, como `painel_colete.html`, mas cada marco deve gerar uma cópia imutável em `versionamento/`.

## Fluxo obrigatório

### Antes de alterar

1. Identificar o arquivo atual e sua versão formal.
2. Confirmar que existe uma cópia imutável da versão anterior.
3. Registrar no diário o objetivo da mudança.
4. Anotar quais dados e testes serão usados para conferir o resultado.

### Depois de alterar

1. Testar a função modificada.
2. Registrar resultado, erro, evidência e decisão.
3. Atualizar o `CHANGELOG.md`.
4. Criar uma nova cópia versionada somente quando a mudança representar um marco verificável.
5. Manter arquivos brutos, capturas e CSVs sem sobrescrever os anteriores.

## Numeração

Será usada a forma `MAIOR.MENOR.CORREÇÃO`:

- **MAIOR:** mudança incompatível na arquitetura ou no formato dos dados;
- **MENOR:** nova função compatível, como cadastro de atletas ou nova tela;
- **CORREÇÃO:** ajuste de erro sem nova função.

Sufixos:

- `alpha`: experimental e ainda não validado;
- `beta`: funcional, mas ainda em avaliação;
- sem sufixo: marco conferido conforme os critérios registrados.

Exemplos:

- `painel_colete_v0.1.0_2026-10-02.html`;
- `painel_colete_v0.2.0_2026-10-10.html`;
- `firmware_v0.1.0-alpha_mpu_sd_2026-09-18.ino`.

## Arquivos de controle

- `CHANGELOG.md`: o que mudou entre versões.
- `DIARIO_DE_TESTES.md`: como cada teste foi realizado e qual foi o resultado.
- `MANIFESTO_VERSOES.md`: inventário dos arquivos preservados e suas somas SHA-256.
- `cronograma_colete_prototipo.md`: situação geral e próximas etapas.

## Regras acadêmicas

- Não registrar retrospectivamente como observado aquilo que não tem evidência.
- Diferenciar teste contemporâneo de resumo reconstruído a partir da conversa e dos arquivos.
- Preservar dados `SIMULADO`, `PILOTO`, `AJUSTE` e `AVALIACAO` em categorias distintas.
- Não reescrever CSV bruto; correções e processamento devem gerar novos arquivos derivados.
- Guardar versão do firmware, dashboard, hardware, protocolo e regra de análise associada a cada coleta.
- Usar códigos pseudônimos para participantes e separar identificação pessoal dos arquivos brutos.

## Marco inicial

O versionamento formal começa em 02/10/2026. O dashboard corrente foi preservado como `v0.1.0`. A revisão interna anterior do arquivo e os registros da conversa continuam como histórico, mas não serão renomeados retroativamente como versões acadêmicas validadas.

