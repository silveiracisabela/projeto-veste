#include <SPI.h>
#include <SD.h>

const int PINO_CS = 5;
const char* ARQUIVO = "/VESTE01.CSV";

void setup() {
  Serial.begin(115200);
  delay(1000);

  SPI.begin(18, 19, 23, PINO_CS);

  if (!SD.begin(PINO_CS, SPI, 4000000)) {
    Serial.println("Cartao nao detectado");
    return;
  }

  Serial.println("Cartao detectado!");

  if (SD.exists(ARQUIVO)) {
    Serial.println("VESTE01.CSV ja existe. Nao alterei o arquivo.");
    return;
  }

  File arquivo = SD.open(ARQUIVO, FILE_WRITE);
  if (!arquivo) {
    Serial.println("Nao consegui criar o arquivo");
    return;
  }

  arquivo.println("tipo,tempo_ms,ax_g,ay_g,az_g,evento");
  arquivo.println("SIMULADO,0,0.10,0.00,1.00,NAO");
  arquivo.close();

  arquivo = SD.open(ARQUIVO, FILE_READ);
  if (!arquivo) {
    Serial.println("Arquivo criado, mas nao consegui reler");
    return;
  }

  Serial.println("Conteudo gravado no cartao:");
  while (arquivo.available()) {
    Serial.write(arquivo.read());
  }
  arquivo.close();
}

void loop() {
}