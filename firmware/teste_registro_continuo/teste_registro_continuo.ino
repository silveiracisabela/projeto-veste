#include <SPI.h>
#include <SD.h>

const int PINO_CS = 5;
const char* ARQUIVO = "/VESTE02.CSV";

void setup() {
  Serial.begin(115200);
  delay(1000);
  SPI.begin(18, 19, 23, PINO_CS);

  if (!SD.begin(PINO_CS, SPI, 4000000)) {
    Serial.println("Cartao nao detectado");
    return;
  }

  if (SD.exists(ARQUIVO)) {
    Serial.println("VESTE02.CSV ja existe. Nao alterei o arquivo.");
    return;
  }

  File arquivo = SD.open(ARQUIVO, FILE_WRITE);
  if (!arquivo) {
    Serial.println("Nao consegui criar o arquivo");
    return;
  }

  arquivo.println("tipo,tempo_ms,ax_g,ay_g,az_g,evento");

  for (int n = 0; n < 100; n++) {
    bool pico = (n == 50);  // Um evento simulado no meio do teste.

    arquivo.print("SIMULADO,");
    arquivo.print(millis());
    arquivo.print(",");
    arquivo.print(pico ? "2.80" : "0.10");
    arquivo.print(",0.00,1.00,");
    arquivo.println(pico ? "SIM" : "NAO");

    if (n % 10 == 0) {
      Serial.print("Registros gravados: ");
      Serial.println(n + 1);
    }
    delay(100);
  }

  arquivo.close();
  Serial.println("Terminou: 100 registros gravados em VESTE02.CSV");
}

void loop() {
}