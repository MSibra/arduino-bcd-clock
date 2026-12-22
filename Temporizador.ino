#include <Arduino.h>

uint32_t referencia;
uint32_t segundos = 0;

void setup() {
  Serial.begin(9600);
  referencia = millis();
}

void loop() {
  const uint32_t ahora = millis();
  const uint32_t pasos = (ahora - referencia) / 1000UL;
  if (!pasos) return;

  // Si el bucle se retrasa, cuenta todos los segundos completos.
  referencia += pasos * 1000UL;
  segundos += pasos;
  Serial.print(F("millis="));
  Serial.print(ahora);
  Serial.print(F("  s="));
  Serial.print(segundos);
  Serial.print(F("  m:ss="));
  Serial.print(segundos / 60UL);
  Serial.print(':');
  if (segundos % 60 < 10) Serial.print('0');
  Serial.println(segundos % 60);
}
