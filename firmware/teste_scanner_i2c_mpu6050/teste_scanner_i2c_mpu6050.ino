#include <Wire.h>

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);  // SDA = GPIO 21; SCL = GPIO 22
  delay(1000);
  Serial.println("Procurando MPU6050...");
}

void loop() {
  bool encontrou = false;

  for (byte endereco = 1; endereco < 127; endereco++) {
    Wire.beginTransmission(endereco);

    if (Wire.endTransmission() == 0) {
      Serial.print("Dispositivo encontrado em 0x");
      if (endereco < 16) Serial.print("0");
      Serial.println(endereco, HEX);
      encontrou = true;
    }
  }

  if (!encontrou) {
    Serial.println("Nenhum dispositivo I2C encontrado.");
  }

  Serial.println("Busca concluida.\n");
  delay(3000);
}