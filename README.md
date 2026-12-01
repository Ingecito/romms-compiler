# Compilador Romms (`romms-compiler`)

Implementación en **C++17** del compilador para el lenguaje **Romms** (archivos fuente con extensión `.rms`), desarrollada como proyecto académico para la asignatura **Lenguajes y Autómatas I** (Ingeniería en Sistemas Computacionales).

## 1. Información General y Cronograma

* **Lenguaje fuente:** Romms (`.rms`)
* **Estándar y entorno:** C++17 sobre Fedora Linux (`g++`, `make`, `gdb`, `valgrind`, `pkg-config`, `gtkmm-4.0`)
* **Repositorio local:** `~/romms-compiler` (rama `main`)
* **Hitos del proyecto:**
  * **Análisis Léxico:** 4 de diciembre (matriz de transición, autómatas/tokens `100`–`128`, errores `500`–`507` y retroceso centinela)
  * **Análisis Sintáctico:** 14 de diciembre (producciones, conjuntos *First* y *Follows*, matriz predictiva y conexión con el panel *Sintaxis*)

## 2. Estructura del Proyecto

* `include/lexer.hpp`: Declaración de `Token`, `ErrorLexico` y `AnalizadorLexico`, incluyendo la matriz de transición (`20 × 29`), tabla de retroceso (`unget`) y catálogo de palabras reservadas.
* `src/lexer.cpp`: Clasificación de caracteres de entrada, recorrido del flujo `.rms`, evaluación de transiciones, regla de retroceso, conteo de líneas y separación de tokens válidos frente a errores léxicos.
* `src/main.cpp`: Punto de entrada de línea de comandos (`./rommsc`) encargado de validar argumentos, exigir la extensión `.rms`, verificar la apertura del archivo e invocar el análisis léxico.
* `src/gui.cpp`: Punto de entrada de la interfaz gráfica (`./romms_gui`) construida con **gtkmm 4**, conectada con `AnalizadorLexico` y preparada para la etapa sintáctica.
* `tests/prueba1.rms` (y casos adicionales en `tests/`): Archivos de prueba `.rms` para validar análisis léxico, manejo de errores y ausencia de fugas de memoria con `valgrind`.
* `Makefile`: Reglas de compilación para los ejecutables CLI (`rommsc`) y gráfico (`romms_gui`) con `-std=c++17 -Wall -Wextra -g -Iinclude` y enlace con `pkg-config --cflags --libs gtkmm-4.0`.

## 3. Puntos de Entrada (`main` CLI y `main` GUI)

### CLI (`src/main.cpp` → `./rommsc`)
* Valida la cantidad de argumentos recibidos desde la terminal.
* Verifica que el archivo de entrada tenga extensión `.rms` y que pueda abrirse correctamente.
* Alimenta el flujo de caracteres a `AnalizadorLexico` e imprime los tokens reconocidos y los errores léxicos reportados por línea.

### Interfaz Gráfica (`src/gui.cpp` → `./romms_gui`)
* Implementa una ventana adaptable en **gtkmm 4** integrada con el motor léxico sin duplicar la lógica de `include/lexer.hpp` y `src/lexer.cpp`.
* **Áreas de trabajo:**
  * **Código:** Editor de texto para escribir, modificar o cargar programas `.rms`.
  * **Tokens:** Salida estructurada de los tokens detectados (línea, código, categoría y lexema).
  * **Sintaxis:** Panel reservado para los resultados del analizador sintáctico.
  * **Errores:** Reporte de errores léxicos (`500`–`507`) y avisos de archivo/extensión.
* **Controles / Botones:** **Limpiar**, **Abrir**, **Guardar**, **Analizar** y **Salir**.

## 4. Matriz de Transición y Motor Léxico

El autómata léxico opera mediante tablas de `20` filas (estados de proceso `0`–`19`) por `29` columnas de clasificación de caracteres:

* **Categorías de entrada:** letras minúsculas (`l`), mayúsculas (`L`), dígitos (`d`), guion bajo (`_`), punto decimal (`.`), notación científica (`E`/`e`), signos (`+`/`-`), asignación (`=`), relacionales/negación (`<`, `>`, `!`), operadores lógicos (`&`, `|`), comillas simple y doble (`'`, `"`), comentario de línea (`#`), salto de línea (`\n`), espacios/tabuladores, delimitadores/aritméticos y carácter no esperado (`otro`).
* **Códigos de aceptación (`100`–`128`):**
  * `100`: Identificador (inicia con minúscula seguida de minúscula, mayúscula, dígito o `_`; se contrasta contra las 18 palabras reservadas).
  * `101`–`103`: Literales numéricos (entero, real y notación científica).
  * `104`–`108`: Operadores aritméticos (`+`, `-`, `*`, `/`, `%`).
  * `109`–`114`: Asignación y relacionales (`=`, `==`, `<`, `<=`, `>`, `>=`).
  * `115`–`118`: Operadores lógicos (`!=`, `!`, `&&`, `||`).
  * `119`–`124`: Delimitadores y puntuación (`(`, `)`, `[`, `]`, `;`, `,`).
  * `125`–`126`: Constantes de carácter y cadena.
  * `127`–`128`: Comentario de línea (`#...`) y delimitadores en blanco.
* **Palabras reservadas (`18`):** `class`, `endclass`, `int`, `float`, `char`, `string`, `If`, `elseif`, `else`, `endif`, `do`, `enddo`, `while`, `endwhile`, `read`, `write`, `declare`, `to` (respetando `If` con mayúscula inicial).
* **Códigos de error léxico (`500`–`507`):**
  * `500`: Identificador inválido iniciado con mayúscula.
  * `501`: Número real incompleto.
  * `502`: Notación científica incompleta.
  * `503`–`504`: Operador lógico incompleto (`&` o `|` aislado).
  * `505`–`506`: Carácter o cadena sin cerrar.
  * `507`: Carácter no reconocido en el estado inicial `0`.
* **Retroceso centinela (`*`) y líneas:** En los estados de aceptación o error marcados con retroceso (`100*`, `101*`, `102*`, `103*`, `109*`, `111*`, `113*`, `116*`, `500*`–`506*`), se devuelve el último carácter leído al flujo (`unget`) para no perder el inicio del siguiente lexema; cada `\n` consumido incrementa el contador de línea.

## 5. Compilación y Pruebas

```bash
# Compilar binarios (CLI y GUI según objetivos del Makefile)
make

# Ejecutar analizador léxico en consola sobre un archivo de prueba
./rommsc tests/prueba1.rms

# Ejecutar interfaz gráfica en gtkmm 4
./romms_gui

# Verificar fugas de memoria con Valgrind
valgrind --leak-check=full ./rommsc tests/prueba1.rms
