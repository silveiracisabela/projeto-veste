#include <Wire.h>

byte enderecoSensor = 0;

int16_t lerNumero16() {
  int alto = Wire.read();
  int baixo = Wire.read();
  return (int16_t)((alto << 8) | baixo);
}

bool encontrarSensor() {
  for (byte endereco : {byte(0x68), byte(0x69)}) {
    Wire.beginTransmission(endereco);
    if (Wire.endTransmission() == 0) {
      enderecoSensor = endereco;
      return true;
    }
  }
  return false;
}

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);
  Wire.setClock(100000);
  delay(1000);
  Serial.println("tempo_ms,ax_g,ay_g,az_g,gx_graus_s,gy_graus_s,gz_graus_s");
}

void loop() {
  if (enderecoSensor == 0) {
    if (!encontrarSensor()) {
      Serial.println("MPU6050 nao encontrado");
      delay(2000);
      return;
    }

    // Acorda o sensor.
    Wire.beginTransmission(enderecoSensor);
    Wire.write(0x6B);
    Wire.write(0x00);
    if (Wire.endTransmission() != 0) {
      enderecoSensor = 0;
      return;
    }
    delay(100);
  }

  // Pede os 14 bytes: aceleração, temperatura e giro.
  Wire.beginTransmission(enderecoSensor);
  Wire.write(0x3B);
  if (Wire.endTransmission(false) != 0 ||
      Wire.requestFrom(enderecoSensor, (byte)14) != 14) {
    Serial.println("Falha na leitura do MPU6050");
    enderecoSensor = 0;
    delay(2000);
    return;
  }

  int16_t ax = lerNumero16();
  int16_t ay = lerNumero16();
  int16_t az = lerNumero16();
  lerNumero16();  // Temperatura: vamos usar depois, se precisar.
  int16_t gx = lerNumero16();
  int16_t gy = lerNumero16();
  int16_t gz = lerNumero16();

  Serial.print(millis());
  Serial.print(",");
  Serial.print(ax / 16384.0, 3);
  Serial.print(",");
  Serial.print(ay / 16384.0, 3);
  Serial.print(",");
  Serial.print(az / 16384.0, 3);
  Serial.print(",");
  Serial.print(gx / 131.0, 2);
  Serial.print(",");
  Serial.print(gy / 131.0, 2);
  Serial.print(",");
  Serial.println(gz / 131.0, 2);

  delay(100);
}