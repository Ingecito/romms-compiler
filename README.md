Redacta un `README.md` completo, claro y profesional en español para el repositorio `~/romms-compiler` del compilador **Romms** (`*.rms`), desarrollado en **C++17** para la asignatura de Lenguajes y Autómatas I (Ing. en Sistemas Computacionales). El documento debe presentar el proyecto con el mismo nivel de madurez y cobertura tanto en el **análisis léxico** como en el **análisis sintáctico**, además de su **interfaz gráfica en `gtkmm-4.0`** y su **CLI (`./rommsc`)**.

Incluye las siguientes secciones:

1. **Descripción General**: Qué es el lenguaje Romms (`.rms`), el propósito del compilador `rommsc` y cómo abarca tanto el análisis léxico como el análisis sintáctico, con soporte para ejecución por línea de comandos y entorno visual.
2. **Arquitectura del Compilador**:
   - **Analizador Léxico**: Autómata / matriz de transición, categorías de entrada, retroceso (`unget` / centinela), control de líneas, reconocimiento de las 18 palabras reservadas (incluyendo `If` con mayúscula inicial), tokens válidos (100–128) y errores léxicos (500–507).
   - **Analizador Sintáctico**: Gramática / producciones, conjuntos First y Follows, matriz predictiva y validación sintáctica integrada con el flujo de compilación y los reportes de error.
   - **Interfaz Gráfica (`gtkmm 4`) y CLI**: Aplicación gráfica (`./romms_gui`) con áreas de Código, Tokens, Sintaxis y Errores y botones Limpiar, Abrir, Guardar, Analizar y Salir, junto con la herramienta de consola (`./rommsc archivo.rms`).
3. **Estructura del Repositorio**: Organización en `~/romms-compiler` (`src/`, `include/`, `tests/`, `docs/`, `Makefile`, `.gitignore`).
4. **Requisitos e Instalación en Fedora Linux**: `g++` (C++17), `make`, `gtkmm4.0-devel`, `pkg-config`, `git`, `gdb` y `valgrind`.
5. **Compilación y Uso**: Comandos con `make`, `make clean`, ejecución de `./rommsc <archivo.rms>`, uso de `./romms_gui` y ejecución de pruebas en `tests/`.

Usa formato Markdown limpio con bloques de código y tablas o listas donde convenga, manteniendo un tono técnico y directo.
