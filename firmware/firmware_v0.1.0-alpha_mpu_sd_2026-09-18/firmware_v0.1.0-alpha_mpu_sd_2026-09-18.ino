#include <Wire.h>
#include <SPI.h>
#include <SD.h>

// ESP32 Dev Module: I2C do MPU6050 e SPI do modulo microSD.
// Confira os pinos antes de ligar a alimentacao.
const uint8_t MPU = 0x68;
const uint8_t CS_SD = 5;
const int TOTAL_AMOSTRAS = 100;
const uint32_t INTERVALO_MS = 100;

File arquivo;
char nomeArquivo[16];

bool escreverRegistro(uint8_t reg, uint8_t valor) {
  Wire.beginTransmission(MPU);
  Wire.write(reg);
  Wire.write(valor);
  return Wire.endTransmission() == 0;
}

bool lerEixos(int16_t &ax, int16_t &ay, int16_t &az,
              int16_t &gx, int16_t &gy, int16_t &gz) {
  Wire.beginTransmission(MPU);
  Wire.write(0x3B);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(MPU, (uint8_t)14) != 14) return false;

  ax = (int16_t)((Wire.read() << 8) | Wire.read());
  ay = (int16_t)((Wire.read() << 8) | Wire.read());
  az = (int16_t)((Wire.read() << 8) | Wire.read());
  Wire.read(); Wire.read();  // Temperatura ignorada.
  gx = (int16_t)((Wire.read() << 8) | Wire.read());
  gy = (int16_t)((Wire.read() << 8) | Wire.read());
  gz = (int16_t)((Wire.read() << 8) | Wire.read());
  return true;
}

bool escolherNome() {
  for (unsigned int n = 1; n <= 99999; ++n) {
    snprintf(nomeArquivo, sizeof(nomeArquivo), "/SES%05u.CSV", n);
    if (!SD.exists(nomeArquivo)) return true;
  }
  return false;
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Wire.begin(21, 22);                 // MPU: SDA=21, SCL=22.
  SPI.begin(18, 19, 23, CS_SD);      // Cartao: SCK=18, MISO=19, MOSI=23, CS=5.

  if (!escreverRegistro(0x6B, 0x00) || // Acorda o sensor.
      !escreverRegistro(0x1C, 0x00) || // Acelerometro: +/-2 g.
      !escreverRegistro(0x1B, 0x00)) { // Giroscopio: +/-250 graus/s.
    Serial.println("ERRO: MPU6050 nao respondeu. Nada foi gravado.");
    return;
  }
  Serial.println("MPU6050 encontrado em 0x68.");

  if (!SD.begin(CS_SD, SPI, 1000000)) {
    Serial.println("ERRO: cartao nao detectado. Nada foi gravado.");
    return;
  }
  if (!escolherNome()) {
    Serial.println("ERRO: sem nome livre para um novo CSV.");
    return;
  }

  arquivo = SD.open(nomeArquivo, FILE_WRITE);
  if (!arquivo) {
    Serial.println("ERRO: nao foi possivel criar o CSV.");
    return;
  }
  arquivo.println("tipo,tempo_ms,ax_g,ay_g,az_g,gx_graus_s,gy_graus_s,gz_graus_s,evento");
  arquivo.flush();
  if (arquivo.getWriteError()) {
    Serial.println("ERRO: falha ao escrever o cabecalho.");
    arquivo.close();
    return;
  }

  Serial.print("Gravando em ");
  Serial.println(nomeArquivo);
  const uint32_t inicio = millis();
  uint32_t proxima = inicio;
  int gravadas = 0;
  char linha[150];

  while (gravadas < TOTAL_AMOSTRAS) {
    if ((int32_t)(millis() - proxima) < 0) {
      delay(1);
      continue;
    }
    proxima += INTERVALO_MS;
    const uint32_t tempo = millis() - inicio;
    int16_t ax, ay, az, gx, gy, gz;
    if (!lerEixos(ax, ay, az, gx, gy, gz)) {
      Serial.print("ERRO: falha na leitura do MPU, amostra ");
      Serial.println(gravadas + 1);
      break;
    }

    // Ultima coluna vazia: nenhuma regra de deteccao foi aplicada.
    const int tamanho = snprintf(linha, sizeof(linha),
      "REAL,%lu,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,",
      (unsigned long)tempo,
      ax / 16384.0, ay / 16384.0, az / 16384.0,
      gx / 131.0, gy / 131.0, gz / 131.0);
    if (tamanho <= 0 || tamanho >= (int)sizeof(linha) ||
        arquivo.println(linha) != (size_t)tamanho + 2) {
      Serial.println("ERRO: falha ao escrever uma linha no cartao.");
      break;
    }
    ++gravadas;
    if (gravadas % 10 == 0) {
      arquivo.flush();
      if (arquivo.getWriteError()) {
        Serial.println("ERRO: falha ao salvar no cartao.");
        break;
      }
      Serial.print("Registros gravados: ");
      Serial.println(gravadas);
    }
  }

  arquivo.flush();
  const bool erroGravacao = arquivo.getWriteError();
  arquivo.close();
  if (erroGravacao) Serial.println("ATENCAO: houve falha de gravacao.");
  Serial.print("Terminou: ");
  Serial.print(gravadas);
  Serial.print(" registros em ");
  Serial.println(nomeArquivo);
  Serial.println("Confira a quantidade e o conteudo do arquivo no computador.");
}

void loop() {
  // O teste registra uma sessao apenas, sem alterar arquivos anteriores.
}
