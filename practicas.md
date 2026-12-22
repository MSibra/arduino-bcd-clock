# Guía de prácticas

[Volver al reloj y al cableado](../README.md)

## Laboratorio por puerto serie

Carga [LaboratorioSerie](../sketches/LaboratorioSerie/LaboratorioSerie.ino) y envía un comando por línea a 9600 baudios. Usa minúsculas y separa los argumentos con espacios. Los enteros admitidos van de −32768 a 32767. El búfer admite hasta 79 bytes de contenido por línea. Si la entrada es demasiado larga, se descarta hasta el siguiente fin de línea.

| Entrada | Resultado esperado |
| --- | --- |
| `operaciones 12 5` | Suma 17, resta 7, producto 60 y cociente entero 2. |
| `primo 97` | `Primo` |
| `matriz 1 2 3 4 5 6` | Dos filas, la primera con 1, 2 y 3 y la segunda con 4, 5 y 6. |
| `eco Hola mundo` | `Hola mundo` |
| `formato` | `1234 \| 126345 \| strings` |
| `pi` | `3.1416` |
| `cuenta 2 1 0 2 0` | Dos sándwiches, una hamburguesa y dos refrescos. Total de 12,70 €. |

La cuenta conserva el orden y los precios del ejercicio de restaurante. Cada cantidad debe ser un entero no negativo.

| Producto | Sándwich | Hamburguesa | Pizza | Refresco | Cerveza |
| --- | ---: | ---: | ---: | ---: | ---: |
| Precio unitario | 2,90 € | 3,90 € | 9,90 € | 1,50 € | 2,50 € |

El cálculo en céntimos usa enteros de 32 bits. Para el ejemplo, la suma es 2 × 290 + 390 + 2 × 150 = 1270 céntimos. La separación de euros y céntimos se hace al imprimir.

**Casos límite.** Prueba `operaciones 9 0`, `primo 1`, `primo 121` y `cuenta -1 0 0 0 0`. La división debe avisar del cero, los dos números deben clasificarse como no primos y la cuenta debe rechazar la cantidad negativa.

## Del borrador al programa

Los TXT conservan el contenido y la codificación de origen. Se han simplificado los nombres de archivo. Algunos documentos reúnen varios bloques con sus propias funciones `setup()` y `loop()`, separados por guiones. Para compilar, abre las carpetas de [sketches](../sketches/).

| Apunte | Contenido de partida | Trabajo de revisión |
| --- | --- | --- |
| [RepI](../originales/RepI.txt) | Cuenta del restaurante. | Lectura definida de cinco cantidades, rechazo de negativos, subtotales y total. |
| [repaso](../originales/repaso.txt) | Seis prácticas de matrices, cadenas, formato decimal, operaciones, eco y primalidad. | Un intérprete permite repetir las prácticas. La matriz se rellena por filas y la prueba de primalidad comprueba divisores hasta la raíz cuadrada. |
| [repaso 3](../originales/repaso_3.txt) | Tres versiones de lectura de tiempo. | El temporizador separa los milisegundos de los segundos y conserva la fracción de cada intervalo. |
| [reloj](../originales/reloj.txt) | Cinco borradores de conteo, funciones y salidas BCD. | La clase Reloj gestiona el tiempo y el archivo principal controla las salidas. |
| [relojdefinitivo](../originales/relojdefinitivo.txt) | Dos variantes con escrituras de pines para cada valor decimal. | Una tabla de pines y una máscara por bit sustituyen las condiciones repetidas. Se añade el ajuste por serie y el reinicio a medianoche. |

### Cómo se evita perder tiempo

Si el programa vuelve a ejecutarse tras 3.999 ms, el reloj avanza tres segundos y desplaza la referencia 3.000 ms. Quedan 999 ms acumulados. Un milisegundo después corresponde avanzar otro segundo. La resta de marcas de 32 bits sin signo funciona incluso cuando el contador pasa por cero, siempre que entre llamadas transcurra menos de una vuelta completa del contador.

### Cómo se conecta el cuarto dígito

El borrador final usaba los números 0, 3, 2 y 1 con `analogWrite()`. Eso reutilizaba salidas de los segundos y los pines serie. La revisión usa A0, A3, A2 y A1 con `digitalWrite()`, en orden de pesos 1, 2, 4 y 8. Se conservan las otras tres agrupaciones. Los cuatro bits de cada cifra proceden del mismo valor, lo que evita patrones inconsistentes como el 5 con el bit de peso 8 activado.

### Prueba manual del reloj

| Qué enviar | Qué observar |
| --- | --- |
| `00:00:09` | D2 y D3 se encienden. Al segundo siguiente, las unidades se apagan y se enciende D6. |
| `00:59:59` | Tras un segundo, el monitor indica `01:00:00` y los LED quedan apagados. |
| `12:34:56` | Se encienden A3, A0, D12, D8, D6, D4 y D5. |
| `24:00:00` | Se muestra un error. El reloj sigue contando desde la hora anterior. |

## Material auxiliar

Los tres archivos comprimidos que acompañaban a los apuntes se revisaron como material de contexto. Ninguno se necesita para estos programas y se han dejado fuera de la distribución.

| Archivo | Contenido |
| --- | --- |
| `TimerOne-r11.zip` | Biblioteca TimerOne, ejemplos y metadatos de Subversion. |
| `TimerThree.zip` | Fuentes de TimerThree y un objeto compilado. |
| `UnoArduSimV1.2.1.zip` | Simulador de Windows, ayuda y un ejemplo independiente. No se ha comprobado la compatibilidad con los programas revisados. |
