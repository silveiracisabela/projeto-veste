const unsigned long INTERVALO_MS = 100;  // 10 registros por segundo
unsigned long proximaLeitura = 0;
unsigned long numeroLeitura = 0;

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("tipo,tempo_ms,ax_g,ay_g,az_g,evento");
}

void loop() {
  unsigned long agora = millis();
  if (agora < proximaLeitura) return;
  proximaLeitura = agora + INTERVALO_MS;

  // Dados de teste: simula um pico a cada 50 leituras.
  float ax = (numeroLeitura % 50 == 0 && numeroLeitura > 0) ? 2.8 : 0.1;
  float ay = 0.0;
  float az = 1.0;
  bool evento = ax > 2.5;

  Serial.print("SIMULADO,");
  Serial.print(agora);
  Serial.print(",");
  Serial.print(ax, 2);
  Serial.print(",");
  Serial.print(ay, 2);
  Serial.print(",");
  Serial.print(az, 2);
  Serial.print(",");
  Serial.println(evento ? "SIM" : "NAO");

  numeroLeitura++;
}