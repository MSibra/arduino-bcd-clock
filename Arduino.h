#pragma once
#include <cassert>
#include <cstdint>
#include <iomanip>
#include <sstream>
#include <string>

// Implementación mínima de las llamadas utilizadas por estos tres sketches.
#define F(x) x
constexpr double PI = 3.141592653589793;
constexpr uint8_t A0 = 14, A1 = 15, A2 = 16, A3 = 17;
constexpr uint8_t OUTPUT = 1, HIGH = 1, LOW = 0;
uint32_t ahoraMs = 0;
uint8_t modo[20] = {}, salida[20] = {};

uint32_t millis() { return ahoraMs; }
void pinMode(uint8_t pin, uint8_t valor) {
  assert(pin < 20);
  modo[pin] = valor;
}
void digitalWrite(uint8_t pin, uint8_t valor) {
  assert(pin < 20 && modo[pin] == OUTPUT && valor <= 1);
  salida[pin] = valor;
}

struct PuertoSerie {
  std::string entrada;
  std::ostringstream tx;
  void begin(long velocidad) { assert(velocidad == 9600); }
  bool available() { return !entrada.empty(); }
  int read() {
    assert(available());
    const char c = entrada.front();
    entrada.erase(0, 1);
    return c;
  }
  template <typename T> void print(T valor) { tx << valor; }
  void print(uint8_t valor) { tx << unsigned(valor); }
  void println() { tx << '\n'; }
  template <typename T> void println(T valor) { print(valor); println(); }
  void println(double valor, int cifras) {
    tx << std::fixed << std::setprecision(cifras) << valor << '\n';
  }
  std::string recoger() {
    std::string resultado = tx.str();
    tx.str("");
    return resultado;
  }
} Serial;

void loop();
std::string enviar(const std::string& linea) {
  Serial.entrada = linea;
  while (Serial.available()) loop();
  return Serial.recoger();
}
