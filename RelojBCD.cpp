#include "../sketches/RelojBCD/RelojBCD.ino"
#include <cstdio>

int main() {
  setup();
  assert(Serial.recoger() == "00:00:00\n");
  assert(!modo[0] && !modo[1] && !modo[18] && !modo[19]);
  for (int p = 2; p < 18; ++p) assert(modo[p] == OUTPUT);

  // Comprueba un día completo contra la hora decimal y la tabla de cableado.
  const int cables[4][4] = {{15,16,17,14}, {11,12,13,10}, {7,8,9,6}, {3,4,5,2}};
  for (uint32_t t = 1; t <= 86400; ++t) {
    ahoraMs = t * 1000;
    loop();
    char esperado[12];
    snprintf(esperado, sizeof(esperado), "%02u:%02u:%02u\n",
             unsigned(t / 3600 % 24), unsigned(t / 60 % 60), unsigned(t % 60));
    assert(Serial.recoger() == esperado);
    for (int col = 0; col < 4; ++col) {
      int digito = 0;
      for (int pin : cables[col]) digito = 2 * digito + salida[pin];
      assert(digito == esperado[col < 2 ? col + 3 : col + 4] - '0');
    }
  }

  assert(enviar("12:34:56\r\n") == "12:34:56\n");
  for (auto entrada : {"24:00:00", "12:60:00", "12:34:60", "00:0", "12-34-56",
                       "12:34:56x", "0a:00:00"}) {
    assert(enviar(std::string(entrada) + "\n").find("Error") == 0);
  }
  ahoraMs += 3999;
  loop();
  assert(Serial.recoger() == "12:34:59\n");
  ++ahoraMs;
  loop();
  assert(Serial.recoger() == "12:35:00\n");

  ahoraMs = UINT32_MAX - 500;
  loop();  // El salto hasta la frontera genera una lectura antes del ajuste.
  Serial.recoger();
  assert(enviar("23:59:59\n") == "23:59:59\n");
  ahoraMs = 498;
  loop();
  assert(Serial.recoger().empty());
  ahoraMs = 499;
  loop();
  assert(Serial.recoger() == "00:00:00\n");
}
