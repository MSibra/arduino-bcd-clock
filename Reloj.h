#pragma once
#include <stdint.h>

class Reloj {
 public:
  // El argumento es una marca de millis(), no la hora del día.
  void iniciar(uint32_t ahora) {
    referencia_ = ahora;
    segundos_ = 0;
  }

  bool avanzar(uint32_t ahora) {
    // La resta sin signo sigue siendo válida al desbordarse millis().
    const uint32_t pasos = (ahora - referencia_) / 1000UL;
    if (pasos == 0) return false;
    referencia_ += pasos * 1000UL;  // Conserva los milisegundos sobrantes.
    segundos_ = (segundos_ + pasos) % 86400UL;
    return true;
  }

  bool ajustar(const char* texto, uint32_t ahora) {
    // Solo se cambia el estado tras validar la línea HH:MM:SS completa.
    for (uint8_t i = 0; i < 8; ++i) {
      if (i == 2 || i == 5) {
        if (texto[i] != ':') return false;
      } else if (texto[i] < '0' || texto[i] > '9') {
        return false;
      }
    }
    if (texto[8] != '\0') return false;
    const uint8_t h = par(texto);
    const uint8_t m = par(texto + 3);
    const uint8_t s = par(texto + 6);
    if (h >= 24 || m >= 60 || s >= 60) return false;
    segundos_ = h * 3600UL + m * 60UL + s;
    referencia_ = ahora;
    return true;
  }

  uint8_t horas() const { return segundos_ / 3600UL; }
  uint8_t minutos() const { return (segundos_ / 60UL) % 60; }
  uint8_t segundos() const { return segundos_ % 60; }

 private:
  static uint8_t par(const char* p) {
    return 10 * (p[0] - '0') + (p[1] - '0');
  }
  uint32_t referencia_ = 0;
  uint32_t segundos_ = 0;
};
