#include <Arduino.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char separadores[] = " \t";

void ayuda() {
  Serial.println(F("Comandos de ejemplo (9600 baudios, fin de linea CR o LF)"));
  Serial.println(F("  operaciones 12 5"));
  Serial.println(F("  primo 97"));
  Serial.println(F("  matriz 1 2 3 4 5 6"));
  Serial.println(F("  eco Hola mundo"));
  Serial.println(F("  formato"));
  Serial.println(F("  pi"));
  Serial.println(F("  cuenta 2 1 0 2 0"));
  Serial.println(F("Orden: sandwich, hamburguesa, pizza, refresco, cerveza"));
}

// strtok modifica la línea local. Solo se aceptan enteros de 16 bits.
bool leerNumeros(int16_t* valores, uint8_t cantidad) {
  for (uint8_t i = 0; i < cantidad; ++i) {
    char* token = strtok(nullptr, separadores);
    if (!token) return false;
    char* fin;
    const long n = strtol(token, &fin, 10);
    if (fin == token || *fin || n < -32768L || n > 32767L) return false;
    valores[i] = n;
  }
  return strtok(nullptr, separadores) == nullptr;
}

void operaciones(long a, long b) {
  // Se amplían ambos operandos antes de operar, también en AVR.
  Serial.print(F("Suma: "));
  Serial.println(a + b);
  Serial.print(F("Resta: "));
  Serial.println(a - b);
  Serial.print(F("Producto: "));
  Serial.println(a * b);
  Serial.print(F("Cociente entero: "));
  if (b) Serial.println(a / b);
  else Serial.println(F("division por cero"));
}

bool esPrimo(int16_t n) {
  if (n < 2) return false;
  for (int16_t d = 2; d <= n / d; ++d) {
    if (n % d == 0) return false;
  }
  return true;
}

void matriz(const int16_t* valores) {
  for (uint8_t fila = 0; fila < 2; ++fila) {
    for (uint8_t col = 0; col < 3; ++col) {
      if (col) Serial.print(' ');
      Serial.print(valores[3 * fila + col]);
    }
    Serial.println();
  }
}

void euros(uint32_t centimos) {
  Serial.print(centimos / 100UL);
  Serial.print(',');
  if (centimos % 100 < 10) Serial.print('0');
  Serial.print(centimos % 100);
  Serial.println(F(" EUR"));
}

void cuenta(const int16_t* unidades) {
  const uint16_t precios[] = {290, 390, 990, 150, 250};
  const char* nombres[] = {"Sandwich", "Hamburguesa", "Pizza", "Refresco", "Cerveza"};
  for (uint8_t i = 0; i < 5; ++i) {
    if (unidades[i] < 0) {
      Serial.println(F("Error: cantidad negativa"));
      return;
    }
  }
  uint32_t total = 0;
  for (uint8_t i = 0; i < 5; ++i) {
    if (!unidades[i]) continue;
    const uint32_t importe = uint32_t(unidades[i]) * precios[i];
    total += importe;
    Serial.print(nombres[i]);
    Serial.print(F(" x "));
    Serial.print(unidades[i]);
    Serial.print(F(" = "));
    euros(importe);
  }
  Serial.print(F("Total: "));
  euros(total);
}

void procesar(char* linea) {
  char* cmd = strtok(linea, separadores);
  if (!cmd) return;
  int16_t n[6];
  if (!strcmp(cmd, "eco")) {
    char* texto = strtok(nullptr, "");
    if (texto) Serial.println(texto);
    else Serial.println();
  } else if (!strcmp(cmd, "operaciones") && leerNumeros(n, 2)) {
    operaciones(n[0], n[1]);
  } else if (!strcmp(cmd, "primo") && leerNumeros(n, 1)) {
    Serial.println(esPrimo(n[0]) ? F("Primo") : F("No primo"));
  } else if (!strcmp(cmd, "matriz") && leerNumeros(n, 6)) {
    matriz(n);
  } else if (!strcmp(cmd, "cuenta") && leerNumeros(n, 5)) {
    cuenta(n);
  } else if (!strcmp(cmd, "formato") && !strtok(nullptr, separadores)) {
    char buffer[48];
    snprintf(buffer, sizeof(buffer), "%d | %lu | %s", 1234, 126345UL, "strings");
    Serial.println(buffer);
  } else if (!strcmp(cmd, "pi") && !strtok(nullptr, separadores)) {
    Serial.println(PI, 4);
  } else if (!strcmp(cmd, "ayuda")) {
    ayuda();
  } else {
    Serial.println(F("Error: revisa el comando y los argumentos. Escribe ayuda"));
  }
}

void setup() {
  Serial.begin(9600);
  ayuda();
}

void loop() {
  static char linea[80];
  static uint8_t usados = 0;
  static bool invalida = false;
  if (!Serial.available()) return;
  const char c = Serial.read();
  if (c == '\n' || c == '\r') {
    linea[usados] = '\0';
    if (invalida) Serial.println(F("Error: linea no valida o demasiado larga"));
    else if (usados) procesar(linea);
    usados = 0;
    invalida = false;
  } else if (usados < sizeof(linea) - 1 && c != '\0') {
    linea[usados++] = c;
  } else {
    invalida = true;
  }
}
