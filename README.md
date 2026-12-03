# Compilador Romms (`romms-compiler`)

Implementación en **C++17** del compilador para el lenguaje **Romms** (archivos fuente con extensión `.rms`), desarrollada como proyecto académico para la asignatura **Lenguajes y Autómatas I** (Ingeniería en Sistemas Computacionales)[cite: 6, 8, 9].

## 1. Información General y Alcance

- **Lenguaje fuente:** Romms (`.rms`)[cite: 6, 8, 9]
- **Estándar y entorno:** C++17 sobre Fedora Linux (`g++`, `make`, `gdb`, `valgrind`, `pkg-config`, `gtkmm-4.0`)[cite: 6, 7, 9]
- **Repositorio local:** `~/romms-compiler` (rama `main`)[cite: 7, 9]
- **Módulos principales:**
  - **Análisis Léxico:** matriz de transición (`20 × 29`), clasificación de entrada, tokens `100`–`128`, palabras reservadas, errores léxicos `500`–`507`, control de líneas y retroceso centinela[cite: 6, 7, 9, 10].
  - **Análisis Sintáctico:** gramática y producciones del lenguaje, conjuntos *First* y *Follows*, matriz predictiva, validación sintáctica y reporte integrado en consola y en el panel *Sintaxis* de la interfaz gráfica[cite: 6, 8, 9].

## 2. Estructura del Proyecto

- `include/lexer.hpp`: Declaración de `Token`, `ErrorLexico` y `AnalizadorLexico`, incluyendo la matriz de transición (`20 × 29`), regla de retroceso (`unget`) y catálogo de palabras reservadas[cite: 7, 10].
- `src/lexer.cpp`: Clasificación de caracteres de entrada, recorrido del flujo `.rms`, evaluación de transiciones, retroceso de lectura, conteo de líneas y separación de tokens válidos frente a errores léxicos[cite: 7, 10].
- `include/parser.hpp` y `src/parser.cpp`: Definición de estructuras sintácticas, tabla/matriz predictiva y lógica de `AnalizadorSintactico` para validar la estructura de programas `.rms` y reportar errores sintácticos[cite: 6, 9].
- `docs/`: Documentación de diseño y análisis (producciones, conjuntos *First* y *Follows*, y matriz predictiva)[cite: 6, 9].
- `src/main.cpp`: Punto de entrada de línea de comandos (`./rommsc`) encargado de validar argumentos, exigir la extensión `.rms`, verificar la apertura del archivo e invocar el análisis léxico y sintáctico[cite: 7, 9].
- `src/gui.cpp`: Punto de entrada de la interfaz gráfica (`./romms_gui`) construida con **gtkmm 4**, conectada con el motor léxico y el analizador sintáctico[cite: 6, 8].
- `tests/`: Archivos de prueba `.rms` (`prueba1.rms`, `prueba_gui.rms`, `prueba_completa.rms`) para validar análisis léxico, sintáctico, manejo de errores y ausencia de fugas de memoria con `valgrind`[cite: 9].
- `Makefile`: Reglas de compilación para los ejecutables CLI (`rommsc`) y gráfico (`romms_gui`) con `-std=c++17 -Wall -Wextra -g -Iinclude` y enlace con `pkg-config --cflags --libs gtkmm-4.0`[cite: 8, 9].

## 3. Puntos de Entrada (`main` CLI y `main` GUI)

### CLI (`src/main.cpp` → `./rommsc`)
- Valida la cantidad de argumentos recibidos desde la terminal[cite: 9].
- Verifica que el archivo de entrada tenga extensión `.rms` y que pueda abrirse correctamente[cite: 9].
- Alimenta el flujo de caracteres al análisis léxico y sintáctico, mostrando tokens, resultados sintácticos y errores reportados por línea[cite: 7].

### Interfaz Gráfica (`src/gui.cpp` → `./romms_gui`)
- Implementa una ventana adaptable en **gtkmm 4** integrada con el analizador léxico y el analizador sintáctico sin duplicar lógica[cite: 8, 9].
- **Áreas de trabajo:**
  - **Código:** Editor de texto para escribir, modificar o cargar programas `.rms`[cite: 8, 9].
  - **Tokens:** Salida estructurada de los tokens detectados (línea, código, categoría y lexema)[cite: 8].
  - **Sintaxis:** Panel de resultados del análisis sintáctico sobre el código analizado[cite: 6, 8, 9].
  - **Errores:** Reporte consolidado de errores léxicos (`500`–`507`), errores sintácticos y avisos de archivo/extensión[cite: 6, 8, 9, 10].
- **Controles / Botones:** **Limpiar**, **Abrir**, **Guardar**, **Analizar** y **Salir**[cite: 8, 9].

## 4. Motor Léxico y Análisis Sintáctico

### Motor Léxico (Matriz `20 × 29`)
- **Categorías de entrada:** letras minúsculas (`l`), mayúsculas (`L`), dígitos (`d`), guion bajo (`_`), punto decimal (`.`), notación científica (`E`/`e`), signos (`+`/`-`), asignación (`=`), relacionales/negación (`<`, `>`, `!`), operadores lógicos (`&`, `|`), comillas simple y doble (`'`, `"`), comentario de línea (`#`), salto de línea (`\n`), espacios/tabuladores, delimitadores/aritméticos y carácter no esperado (`otro`)[cite: 10].
- **Códigos de aceptación (`100`–`128`):**
  - `100`: Identificador (inicia con minúscula seguida de minúscula, mayúscula, dígito o `_`; se contrasta contra las 18 palabras reservadas)[cite: 10].
  - `101`–`103`: Literales numéricos (entero, real y notación científica)[cite: 10].
  - `104`–`108`: Operadores aritméticos (`+`, `-`, `*`, `/`, `%`)[cite: 10].
  - `109`–`114`: Asignación y relacionales (`=`, `==`, `<`, `<=`, `>`, `>=`)[cite: 10].
  - `115`–`118`: Operadores lógicos (`!=`, `!`, `&&`, `||`)[cite: 10].
  - `119`–`124`: Delimitadores y puntuación (`(`, `)`, `[`, `]`, `;`, `,`)[cite: 10].
  - `125`–`126`: Constantes de carácter y cadena[cite: 10].
  - `127`–`128`: Comentario de línea (`#...`) y delimitadores en blanco[cite: 10].
- **Palabras reservadas (`18`):** `class`, `endclass`, `int`, `float`, `char`, `string`, `If`, `elseif`, `else`, `endif`, `do`, `enddo`, `while`, `endwhile`, `read`, `write`, `declare`, `to` (respetando `If` con mayúscula inicial)[cite: 10].
- **Códigos de error léxico (`500`–`507`):**
  - `500`: Identificador inválido iniciado con mayúscula[cite: 10].
  - `501`: Número real incompleto[cite: 10].
  - `502`: Notación científica incompleta[cite: 10].
  - `503`–`504`: Operador lógico incompleto (`&` o `|` aislado)[cite: 10].
  - `505`–`506`: Carácter o cadena sin cerrar[cite: 10].
  - `507`: Carácter no reconocido en el estado inicial `0`[cite: 10].
- **Retroceso centinela (`*`) y líneas:** En los estados de aceptación o error marcados con retroceso (`100*`, `101*`, `102*`, `103*`, `109*`, `111*`, `113*`, `116*`, `500*`–`506*`), se devuelve el último carácter leído al flujo (`unget`) para no perder el inicio del siguiente lexema; cada `\n` consumido incrementa el contador de línea[cite: 7, 10].

### Análisis Sintáctico
- Verifica la estructura gramatical de las construcciones del lenguaje Romms a partir de las producciones, conjuntos *First* y *Follows* y la matriz predictiva documentados en `docs/`[cite: 6, 9].
- Entrega el resultado de la validación sintáctica y los errores detectados con su número de línea tanto en la salida por consola como en los paneles **Sintaxis** y **Errores** de la interfaz gráfica[cite: 7, 8].

## 5. Compilación y Pruebas

```bash
# Compilar binarios (CLI y GUI según objetivos del Makefile)
make

# Ejecutar compilador en consola sobre un archivo de prueba
./rommsc tests/prueba1.rms

# Ejecutar interfaz gráfica en gtkmm 4
./romms_gui

# Verificar fugas de memoria con Valgrind
valgrind --leak-check=full ./rommsc tests/prueba1.rms
