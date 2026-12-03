# Etapa 1 — Producciones del Analizador Sintáctico (Romms)

- **Fecha de registro:** 2 de diciembre de 2026
- **Proyecto:** Compilador Romms (`~/romms-compiler`)
- **Entrega sintáctica:** 14 de diciembre

## 1. Objetivo
Definir una Gramática Libre de Contexto (GLC) apta para análisis predictivo LL(1) a partir de las construcciones léxicas del lenguaje Romms (palabras reservadas, identificadores, literales, operadores y delimitadores).

## 2. Producciones (P1–P28)
- `P1`: `<Programa> -> class id <CuerpoClase> endclass`
- `P2`: `<CuerpoClase> -> <Declaraciones> <Sentencias>`
- `P3`: `<Declaraciones> -> <Declaracion> <Declaraciones> | ε`
- `P4`: `<Declaracion> -> declare <ListaIds> : <Tipo> ;`
- `P5`: `<ListaIds> -> id <ListaIdsPrima>`
- `P6`: `<ListaIdsPrima> -> , id <ListaIdsPrima> | ε`
- `P7`: `<Tipo> -> int | float | char | string`
- `P8`: `<Sentencias> -> <Sentencia> <Sentencias> | ε`
- `P9`: `<Sentencia> -> <Asignacion> | <IfStmt> | <WhileStmt> | <DoStmt> | <ReadStmt> | <WriteStmt>`
- `P10`: `<Asignacion> -> id = <Expr> ;`
- `P11`: `<IfStmt> -> If ( <Condicion> ) <Sentencias> <ElseIfList> <ElseOpt> endif`
- `P12`: `<ElseIfList> -> elseif ( <Condicion> ) <Sentencias> <ElseIfList> | ε`
- `P13`: `<ElseOpt> -> else <Sentencias> | ε`
- `P14`: `<WhileStmt> -> while ( <Condicion> ) <Sentencias> endwhile`
- `P15`: `<DoStmt> -> do id = <Expr> to <Expr> <Sentencias> enddo`
- `P16`: `<ReadStmt> -> read ( <ListaIds> ) ;`
- `P17`: `<WriteStmt> -> write ( <Expr> ) ;`
- `P18`: `<Condicion> -> <ExprLogica>`
- `P19`: `<ExprLogica> -> <ExprRel> <ExprLogicaPrima>`
- `P20`: `<ExprLogicaPrima> -> && <ExprRel> <ExprLogicaPrima> | || <ExprRel> <ExprLogicaPrima> | ε`
- `P21`: `<ExprRel> -> <Expr> <OpRelOpt>`
- `P22`: `<OpRelOpt> -> <OpRel> <Expr> | ε`
- `P23`: `<OpRel> -> == | != | < | <= | > | >=`
- `P24`: `<Expr> -> <Termino> <ExprPrima>`
- `P25`: `<ExprPrima> -> + <Termino> <ExprPrima> | - <Termino> <ExprPrima> | ε`
- `P26`: `<Termino> -> <Factor> <TerminoPrima>`
- `P27`: `<TerminoPrima> -> * <Factor> <TerminoPrima> | / <Factor> <TerminoPrima> | % <Factor> <TerminoPrima> | ε`
- `P28`: `<Factor> -> ( <Expr> ) | ! <Factor> | id | num_entero | num_real | num_cientifico | lit_char | lit_cadena`

## 3. Verificación LL(1)
- Sin recursividad izquierda directa en expresiones (`<Expr>`, `<Termino>`, `<Factor>`, `<ExprLogica>`).
- Prefijos comunes factorizados en listas de identificadores, `elseif`/`else` y continuaciones de operadores.
