#include "../sketches/LaboratorioSerie/LaboratorioSerie.ino"

int main() {
  setup();
  const auto inicio = Serial.recoger();
  assert(!inicio.empty() && inicio == enviar("ayuda\r\n"));
  assert(enviar("eco Hola mundo\n") == "Hola mundo\n");
  assert(enviar("pi\n") == "3.1416\n");
  assert(enviar("formato\n") == "1234 | 126345 | strings\n");
  assert(enviar("matriz 1 2 3 4 5 6\n") == "1 2 3\n4 5 6\n");
  assert(enviar("operaciones 12 5\n") ==
         "Suma: 17\nResta: 7\nProducto: 60\nCociente entero: 2\n");
  assert(enviar("operaciones -32768 -1\n").find("entero: 32768") != std::string::npos);
  assert(enviar("operaciones 1 0\n").find("division por cero") != std::string::npos);
  assert(enviar("primo -7\nprimo 0\nprimo 1\n") == "No primo\nNo primo\nNo primo\n");
  assert(enviar("primo 2\nprimo 97\nprimo 121\n") == "Primo\nPrimo\nNo primo\n");
  assert(enviar("cuenta 2 1 0 2 0\n") ==
         "Sandwich x 2 = 5,80 EUR\nHamburguesa x 1 = 3,90 EUR\n"
         "Refresco x 2 = 3,00 EUR\nTotal: 12,70 EUR\n");
  assert(enviar("cuenta 0 0 0 0 0\n") == "Total: 0,00 EUR\n");
  for (auto linea : {"cuenta 1 -1 0 0 0", "primo 7x", "primo 32768", "primo 3 4",
                     "matriz 1 2", "operaciones 5", "cuenta 0 0 0 0 0 1"}) {
    assert(enviar(std::string(linea) + "\n").find("Error") == 0);
  }
  assert(enviar(std::string(90, 'a') + "\n").find("Error") == 0);
  assert(enviar("primo 3\n") == "Primo\n");
}
