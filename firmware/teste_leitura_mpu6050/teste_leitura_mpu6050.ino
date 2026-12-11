#include <Wire.h>

const byte MPU = 0x68;

bool escreverRegistro(byte registro, byte valor) {
  Wire.beginTransmission(MPU);
  Wire.write(registro);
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
  Wire.read(); Wire.read();  // Temperatura: não usada neste teste
  gx = (int16_t)((Wire.read() << 8) | Wire.read());
  gy = (int16_t)((Wire.read() << 8) | Wire.read());
  gz = (int16_t)((Wire.read() << 8) | Wire.read());
  return true;
}

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);
  delay(1000);

  if (!escreverRegistro(0x6B, 0x00) ||
      !escreverRegistro(0x1C, 0x00) ||
      !escreverRegistro(0x1B, 0x00)) {
    Serial.println("Erro ao configurar MPU6050");
    while (true) delay(1000);
  }

  Serial.println("tipo,tempo_ms,ax_g,ay_g,az_g,gx_graus_s,gy_graus_s,gz_graus_s,evento");
}

void loop() {
  int16_t ax, ay, az, gx, gy, gz;

  if (!lerEixos(ax, ay, az, gx, gy, gz)) {
    Serial.println("Erro de leitura do MPU6050");
    delay(1000);
    return;
  }

  Serial.print("REAL,");
  Serial.print(millis());
  Serial.print(","); Serial.print(ax / 16384.0, 3);
  Serial.print(","); Serial.print(ay / 16384.0, 3);
  Serial.print(","); Serial.print(az / 16384.0, 3);
  Serial.print(","); Serial.print(gx / 131.0, 3);
  Serial.print(","); Serial.print(gy / 131.0, 3);
  Serial.print(","); Serial.print(gz / 131.0, 3);
  Serial.println(",NAO");

  delay(100);
}