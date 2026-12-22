#include <Arduino.h>
#include "Reloj.h"

// Columnas de izquierda a derecha (MM:SS). Cada fila va de peso 1 a 8.
const uint8_t pines[4][4] = {
    {A0, A3, A2, A1}, {10, 13, 12, 11}, {6, 9, 8, 7}, {2, 5, 4, 3}};
Reloj reloj;

void imprimirPar(uint8_t valor) {
  if (valor < 10) Serial.print('0');
  Serial.print(valor);
}

void mostrar() {
  const uint8_t m = reloj.minutos();
  const uint8_t s = reloj.segundos();
  const uint8_t digitos[] = {uint8_t(m / 10), uint8_t(m % 10),
                             uint8_t(s / 10), uint8_t(s % 10)};
  for (uint8_t col = 0; col < 4; ++col) {
    for (uint8_t b = 0; b < 4; ++b) {
      digitalWrite(pines[col][b], (digitos[col] & (1U << b)) ? HIGH : LOW);
    }
  }
  imprimirPar(reloj.horas());
  Serial.print(':');
  imprimirPar(m);
  Serial.print(':');
  imprimirPar(s);
  Serial.println();
}

void leerAjuste() {
  static char linea[9];
  static uint8_t usados = 0;
  static bool invalida = false;
  if (!Serial.available()) return;
  const char c = Serial.read();
  if (c == '\n' || c == '\r') {
    if (usados || invalida) {
      linea[usados] = '\0';
      if (!invalida && reloj.ajustar(linea, millis())) {
        mostrar();
      } else {
        Serial.println(F("Error: usa HH:MM:SS (00:00:00 a 23:59:59)"));
      }
    }
    usados = 0;
    invalida = false;
  } else if (usados < sizeof(linea) - 1 && c != '\0') {
    linea[usados++] = c;
  } else {
    invalida = true;
  }
}

void setup() {
  Serial.begin(9600);
  for (const auto& columna : pines) {
    for (uint8_t pin : columna) pinMode(pin, OUTPUT);
  }
  reloj.iniciar(millis());
  mostrar();
}

void loop() {
  leerAjuste();
  if (reloj.avanzar(millis())) mostrar();
}
