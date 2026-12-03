# Etapa 3 — Matriz Predictiva LL(1) y Prueba de Escritorio (Romms)

- **Fecha de registro:** 2 de diciembre de 2026
- **Proyecto:** Compilador Romms (`~/romms-compiler`)
- **Base:** `docs/01_producciones.md` y `docs/02_first_follows.md`

## 1. Criterio de Llenado de la Tabla LL(1)
- Si `a in First(alpha)` (`a != epsilon`), `M[A, a] = produccion`.
- Si `epsilon in First(alpha)`, para cada `b in Follow(A)` (incluyendo `$`), `M[A, b] = produccion`.
- Celdas no cubiertas representan error sintáctico (por ejemplo, codificado como `600+` o `ERR_SIN`).

## 2. Reglas de Selección Principales en la Matriz
- `<Programa>`: `class -> P1`
- `<CuerpoClase>`: `declare, id, If, while, do, read, write -> P2`
- `<Declaraciones>`: `declare -> P3a`; `endclass, id, If, while, do, read, write -> P3b (ε)`
- `<Declaracion>`: `declare -> P4`
- `<ListaIds>`: `id -> P5`; `<ListaIdsPrima>`: `, -> P6a`, `: , ) -> P6b (ε)`
- `<Tipo>`: `int -> P7a`, `float -> P7b`, `char -> P7c`, `string -> P7d`
- `<Sentencias>`: `id, If, while, do, read, write -> P8a`; `endclass, elseif, else, endif, endwhile, enddo -> P8b (ε)`
- `<Sentencia>`: `id -> P9a`, `If -> P9b`, `while -> P9c`, `do -> P9d`, `read -> P9e`, `write -> P9f`
- `<Asignacion>`: `id -> P10`
- `<IfStmt>`: `If -> P11`; `<ElseIfList>`: `elseif -> P12a`, `else, endif -> P12b (ε)`; `<ElseOpt>`: `else -> P13a`, `endif -> P13b (ε)`
- `<WhileStmt>`: `while -> P14`
- `<DoStmt>`: `do -> P15`
- `<ReadStmt>`: `read -> P16`
- `<WriteStmt>`: `write -> P17`
- `<ExprLogicaPrima>`: `&& -> P20a`, `|| -> P20b`, `) -> P20c (ε)`
- `<OpRelOpt>`: `==, !=, <, <=, >, >= -> P22a`; `&&, ||, ) -> P22b (ε)`
- `<ExprPrima>`: `+ -> P25a`, `- -> P25b`; `; , ), to, relacionales, lógicos -> P25c (ε)`
- `<TerminoPrima>`: `* -> P27a`, `/ -> P27b`, `% -> P27c`; `+ , -` y `Follow(<Expr>) -> P27d (ε)`

## 3. Prueba de Escritorio (Ejemplo Válido)
Entrada: `class demo x = 5 ; endclass`
1. Pila `[ $, <Programa> ]`, token `class` -> aplica `P1` (`class id <CuerpoClase> endclass`).
2. Consume `class` e `id` (`demo`); en `<CuerpoClase>` aplica `P2` y `<Declaraciones> -> P3b (ε)`.
3. En `<Sentencias>` aplica `P8a` -> `P9a` -> `P10`, consume `id` (`x`), `=`, `num_entero` (`5`) y `;`.
4. En `<Sentencias>` aplica `P8b (ε)` ante `endclass`, consume `endclass` y llega a `$` en pila y entrada -> **Aceptado**.
