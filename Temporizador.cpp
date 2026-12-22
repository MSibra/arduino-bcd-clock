#include "../sketches/Temporizador/Temporizador.ino"

int main() {
  setup();
  ahoraMs = 999;
  loop();
  assert(Serial.recoger().empty());
  ahoraMs = 59999;
  loop();
  assert(Serial.recoger() == "millis=59999  s=59  m:ss=0:59\n");
  ahoraMs = 60000;
  loop();
  assert(Serial.recoger() == "millis=60000  s=60  m:ss=1:00\n");
}
