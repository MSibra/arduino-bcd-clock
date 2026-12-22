# Reloj BCD con Arduino Uno

**[Manuel Sieira Bravo](https://github.com/MSibra)** · Electrónica industrial y automática · C++ para sistemas embebidos

El reloj representa los minutos y segundos en cuatro columnas de LED. Cada columna codifica una cifra decimal en binario (BCD). El monitor serie muestra la hora completa y permite ajustarla mientras el programa sigue contando.

![Ejemplo de 12:34:56 con las cuatro columnas de LED en 34:56 y los pines de cada bit](docs/reloj-bcd.svg)

En la tercera columna se encienden D8 y D6. Sus pesos suman **4 + 1 = 5**, la cifra de las decenas de segundo. En la cuarta se encienden D4 y D5, que suman **4 + 2 = 6**. Las dos columnas juntas indican 56 segundos.

## Probar el reloj por USB

1. Abre [RelojBCD.ino](sketches/RelojBCD/RelojBCD.ino) en Arduino IDE. Mantén [Reloj.h](sketches/RelojBCD/Reloj.h) en la misma carpeta.
2. Selecciona **Arduino Uno** (R3, ATmega328P) y el puerto de la placa. Carga el programa.
3. Abre el monitor serie a **9600 baudios** y selecciona nueva línea, retorno de carro o ambos.
4. Envía `12:34:56` para reproducir el ejemplo. También puedes hacerlo sin los LED.

Envía `23:59:58` para comprobar el cambio de día. El monitor debe mostrar estas cuatro lecturas consecutivas.

```text
23:59:58
23:59:59
00:00:00
00:00:01
```

El reloj arranca en cero tras cada reinicio. Usa `millis()` como referencia y puede acumular deriva. Para conservar la hora sin alimentación se necesitaría un reloj de tiempo real con respaldo.

## Conexiones

Se pueden utilizar 16 LED y 16 resistencias de 1 kΩ, una por LED. Con la placa desconectada, conecta cada salida a su resistencia y después al ánodo del LED. Une los cátodos a GND. Un nivel alto enciende el LED. La tabla sigue el mismo orden que el dibujo.

| Peso | Decenas de minuto | Unidades de minuto | Decenas de segundo | Unidades de segundo |
| ---: | :---: | :---: | :---: | :---: |
| 8 | A1 | D11 | D7 | D3 |
| 4 | A2 | D12 | D8 | D4 |
| 2 | A3 | D13 | D9 | D5 |
| 1 | A0 | D10 | D6 | D2 |

Las decenas solo llegan a 5, así que los LED de A1 y D7 siempre están apagados y se pueden omitir. A0–A3 actúan como salidas digitales. D0 y D1 quedan libres para la comunicación serie. Consulta el [mapa de pines de Arduino Uno R3](https://docs.arduino.cc/resources/pinouts/A000066-full-pinout.pdf).

## Tres programas independientes

| Programa | Qué se puede comprobar |
| --- | --- |
| [RelojBCD](sketches/RelojBCD/RelojBCD.ino) | Ajuste por serie, cuenta de 24 horas y codificación de cuatro cifras mediante máscaras de bits. |
| [Temporizador](sketches/Temporizador/Temporizador.ino) | Tiempo desde el arranque en milisegundos, segundos y minutos. Recupera los segundos completos si el bucle se retrasa. |
| [LaboratorioSerie](sketches/LaboratorioSerie/LaboratorioSerie.ino) | Siete ejercicios de entrada, cálculo y formato. Escribe `ayuda` para ver los comandos. |

Cada carpeta contiene un programa que se carga por separado. Los tres utilizan únicamente el núcleo Arduino AVR. La [guía de prácticas](docs/practicas.md) incluye ejemplos, resultados esperados y la relación con los [cinco apuntes originales](originales/).

## Pruebas y compilación

Desde la raíz, ejecuta `make test` con GNU Make y g++ para probar los tres programas en el ordenador. Las [pruebas](tests/) simulan el puerto serie, el tiempo y los pines. Comparan cada segundo de un día con la salida esperada y cubren el desbordamiento de `millis()`, entradas incorrectas y divisiones por cero.

Para compilar los tres programas para Uno R3 con Arduino CLI y Make, ejecuta lo siguiente.

```sh
arduino-cli core update-index
arduino-cli core install arduino:avr
make uno
```

Para compilar solo el reloj sin Make, usa `arduino-cli compile --fqbn arduino:avr:uno sketches/RelojBCD`. El [flujo de GitHub Actions](.github/workflows/arduino.yml) separa las pruebas de escritorio y la compilación AVR. La comprobación eléctrica se realiza en la placa.

## Origen del proyecto

El material de partida son prácticas de programación de Manuel Sieira Bravo. Las versiones de trabajo se han reorganizado y corregido con ayuda de IA. La [guía de prácticas](docs/practicas.md#del-borrador-al-programa) identifica los cambios y las funciones añadidas para poder compararlos con los borradores.
