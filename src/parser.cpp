#include "parser.hpp"
#include <stack>

bool AnalizadorSintactico::esNoTerminal(Simbolo s) {
    return s >= Simbolo::PROGRAMA && s <= Simbolo::FACTOR;
}

std::string AnalizadorSintactico::nombreSimbolo(Simbolo s) {
    switch (s) {
        case Simbolo::FIN_CADENA: return "$";
        case Simbolo::PROGRAMA: return "<Programa>";
        case Simbolo::CUERPO_CLASE: return "<CuerpoClase>";
        case Simbolo::DECLARACIONES: return "<Declaraciones>";
        case Simbolo::DECLARACION: return "<Declaracion>";
        case Simbolo::LISTA_IDS: return "<ListaIds>";
        case Simbolo::LISTA_IDS_PRIMA: return "<ListaIdsPrima>";
        case Simbolo::TIPO: return "<Tipo>";
        case Simbolo::SENTENCIAS: return "<Sentencias>";
        case Simbolo::SENTENCIA: return "<Sentencia>";
        case Simbolo::ASIGNACION: return "<Asignacion>";
        case Simbolo::IF_STMT: return "<IfStmt>";
        case Simbolo::ELSE_IF_LIST: return "<ElseIfList>";
        case Simbolo::ELSE_OPT: return "<ElseOpt>";
        case Simbolo::WHILE_STMT: return "<WhileStmt>";
        case Simbolo::DO_STMT: return "<DoStmt>";
        case Simbolo::READ_STMT: return "<ReadStmt>";
        case Simbolo::WRITE_STMT: return "<WriteStmt>";
        case Simbolo::CONDICION: return "<Condicion>";
        case Simbolo::EXPR_LOGICA: return "<ExprLogica>";
        case Simbolo::EXPR_LOGICA_PRIMA: return "<ExprLogicaPrima>";
        case Simbolo::EXPR_REL: return "<ExprRel>";
        case Simbolo::OP_REL_OPT: return "<OpRelOpt>";
        case Simbolo::OP_REL: return "<OpRel>";
        case Simbolo::EXPR: return "<Expr>";
        case Simbolo::EXPR_PRIMA: return "<ExprPrima>";
        case Simbolo::TERMINO: return "<Termino>";
        case Simbolo::TERMINO_PRIMA: return "<TerminoPrima>";
        case Simbolo::FACTOR: return "<Factor>";
        case Simbolo::KW_CLASS: return "class";
        case Simbolo::KW_ENDCLASS: return "endclass";
        case Simbolo::KW_DECLARE: return "declare";
        case Simbolo::KW_INT: return "int";
        case Simbolo::KW_FLOAT: return "float";
        case Simbolo::KW_CHAR: return "char";
        case Simbolo::KW_STRING: return "string";
        case Simbolo::KW_IF: return "If";
        case Simbolo::KW_ELSEIF: return "elseif";
        case Simbolo::KW_ELSE: return "else";
        case Simbolo::KW_ENDIF: return "endif";
        case Simbolo::KW_DO: return "do";
        case Simbolo::KW_TO: return "to";
        case Simbolo::KW_ENDDO: return "enddo";
        case Simbolo::KW_WHILE: return "while";
        case Simbolo::KW_ENDWHILE: return "endwhile";
        case Simbolo::KW_READ: return "read";
        case Simbolo::KW_WRITE: return "write";
        case Simbolo::ID: return "id";
        case Simbolo::NUM_ENTERO: return "num_entero";
        case Simbolo::NUM_REAL: return "num_real";
        case Simbolo::NUM_CIENTIFICO: return "num_cientifico";
        case Simbolo::LIT_CHAR: return "lit_char";
        case Simbolo::LIT_CADENA: return "lit_cadena";
        case Simbolo::ASIG: return "=";
        case Simbolo::EQ: return "==";
        case Simbolo::NEQ: return "!=";
        case Simbolo::LT: return "<";
        case Simbolo::LTE: return "<=";
        case Simbolo::GT: return ">";
        case Simbolo::GTE: return ">=";
        case Simbolo::AND: return "&&";
        case Simbolo::OR: return "||";
        case Simbolo::NOT: return "!";
        case Simbolo::MAS: return "+";
        case Simbolo::MENOS: return "-";
        case Simbolo::POR: return "*";
        case Simbolo::DIV: return "/";
        case Simbolo::MOD: return "%";
        case Simbolo::PAR_IZQ: return "(";
        case Simbolo::PAR_DER: return ")";
        case Simbolo::DOS_PUNTOS: return ":";
        case Simbolo::PUNTO_COMA: return ";";
        case Simbolo::COMA: return ",";
    }
    return "?";
}

AnalizadorSintactico::Simbolo AnalizadorSintactico::mapearTokenATerminal(const Token& tok) {
    if (tok.codigo == 100) {
        if (tok.lexema == "class") return Simbolo::KW_CLASS;
        if (tok.lexema == "endclass") return Simbolo::KW_ENDCLASS;
        if (tok.lexema == "declare") return Simbolo::KW_DECLARE;
        if (tok.lexema == "int") return Simbolo::KW_INT;
        if (tok.lexema == "float") return Simbolo::KW_FLOAT;
        if (tok.lexema == "char") return Simbolo::KW_CHAR;
        if (tok.lexema == "string") return Simbolo::KW_STRING;
        if (tok.lexema == "If") return Simbolo::KW_IF;
        if (tok.lexema == "elseif") return Simbolo::KW_ELSEIF;
        if (tok.lexema == "else") return Simbolo::KW_ELSE;
        if (tok.lexema == "endif") return Simbolo::KW_ENDIF;
        if (tok.lexema == "do") return Simbolo::KW_DO;
        if (tok.lexema == "to") return Simbolo::KW_TO;
        if (tok.lexema == "enddo") return Simbolo::KW_ENDDO;
        if (tok.lexema == "while") return Simbolo::KW_WHILE;
        if (tok.lexema == "endwhile") return Simbolo::KW_ENDWHILE;
        if (tok.lexema == "read") return Simbolo::KW_READ;
        if (tok.lexema == "write") return Simbolo::KW_WRITE;
        return Simbolo::ID;
    }

    switch (tok.codigo) {
        case 101: return Simbolo::NUM_ENTERO;
        case 102: return Simbolo::NUM_REAL;
        case 103: return Simbolo::NUM_CIENTIFICO;
        case 104: return Simbolo::MAS;
        case 105: return Simbolo::MENOS;
        case 106: return Simbolo::POR;
        case 107: return Simbolo::DIV;
        case 108: return Simbolo::MOD;
        case 109: return Simbolo::ASIG;
        case 110: return Simbolo::EQ;
        case 111: return Simbolo::LT;
        case 112: return Simbolo::LTE;
        case 113: return Simbolo::GT;
        case 114: return Simbolo::GTE;
        case 115: return Simbolo::NEQ;
        case 116: return Simbolo::NOT;
        case 117: return Simbolo::AND;
        case 118: return Simbolo::OR;
        case 119: return Simbolo::PAR_IZQ;
        case 120: return Simbolo::PAR_DER;
        case 123: return Simbolo::PUNTO_COMA;
        case 124: return Simbolo::COMA;
        case 125: return Simbolo::LIT_CHAR;
        case 126: return Simbolo::LIT_CADENA;
        default: break;
    }

    if (tok.lexema == ":") return Simbolo::DOS_PUNTOS;
    return Simbolo::FIN_CADENA;
}

bool AnalizadorSintactico::esSincronizacion(Simbolo s) {
    return s == Simbolo::PUNTO_COMA ||
           s == Simbolo::KW_ENDCLASS ||
           s == Simbolo::KW_ENDIF ||
           s == Simbolo::KW_ENDWHILE ||
           s == Simbolo::KW_ENDDO ||
           s == Simbolo::FIN_CADENA;
}

bool AnalizadorSintactico::esInicioFactor(Simbolo t) {
    using S = Simbolo;
    return t == S::PAR_IZQ || t == S::NOT || t == S::ID ||
           t == S::NUM_ENTERO || t == S::NUM_REAL || t == S::NUM_CIENTIFICO ||
           t == S::LIT_CHAR || t == S::LIT_CADENA;
}

bool AnalizadorSintactico::esInicioSentencia(Simbolo t) {
    using S = Simbolo;
    return t == S::ID || t == S::KW_IF || t == S::KW_WHILE ||
           t == S::KW_DO || t == S::KW_READ || t == S::KW_WRITE;
}

std::vector<AnalizadorSintactico::Simbolo> AnalizadorSintactico::reglaProduccion(
    Simbolo A, Simbolo a, std::string& etiqueta) {
    using S = Simbolo;

    switch (A) {
        case S::PROGRAMA:
            if (a == S::KW_CLASS) {
                etiqueta = "P1: <Programa> -> class id <CuerpoClase> endclass";
                return {S::KW_ENDCLASS, S::CUERPO_CLASE, S::ID, S::KW_CLASS};
            }
            break;

        case S::CUERPO_CLASE:
            if (a == S::KW_DECLARE || esInicioSentencia(a) || a == S::KW_ENDCLASS) {
                etiqueta = "P2: <CuerpoClase> -> <Declaraciones> <Sentencias>";
                return {S::SENTENCIAS, S::DECLARACIONES};
            }
            break;

        case S::DECLARACIONES:
            if (a == S::KW_DECLARE) {
                etiqueta = "P3a: <Declaraciones> -> <Declaracion> <Declaraciones>";
                return {S::DECLARACIONES, S::DECLARACION};
            }
            if (a == S::KW_ENDCLASS || esInicioSentencia(a)) {
                etiqueta = "P3b: <Declaraciones> -> ε";
                return {};
            }
            break;

        case S::DECLARACION:
            if (a == S::KW_DECLARE) {
                etiqueta = "P4: <Declaracion> -> declare <ListaIds> : <Tipo> ;";
                return {S::PUNTO_COMA, S::TIPO, S::DOS_PUNTOS, S::LISTA_IDS, S::KW_DECLARE};
            }
            break;

        case S::LISTA_IDS:
            if (a == S::ID) {
                etiqueta = "P5: <ListaIds> -> id <ListaIdsPrima>";
                return {S::LISTA_IDS_PRIMA, S::ID};
            }
            break;

        case S::LISTA_IDS_PRIMA:
            if (a == S::COMA) {
                etiqueta = "P6a: <ListaIdsPrima> -> , id <ListaIdsPrima>";
                return {S::LISTA_IDS_PRIMA, S::ID, S::COMA};
            }
            if (a == S::DOS_PUNTOS || a == S::PAR_DER) {
                etiqueta = "P6b: <ListaIdsPrima> -> ε";
                return {};
            }
            break;

        case S::TIPO:
            if (a == S::KW_INT) { etiqueta = "P7a: <Tipo> -> int"; return {S::KW_INT}; }
            if (a == S::KW_FLOAT) { etiqueta = "P7b: <Tipo> -> float"; return {S::KW_FLOAT}; }
            if (a == S::KW_CHAR) { etiqueta = "P7c: <Tipo> -> char"; return {S::KW_CHAR}; }
            if (a == S::KW_STRING) { etiqueta = "P7d: <Tipo> -> string"; return {S::KW_STRING}; }
            break;

        case S::SENTENCIAS:
            if (esInicioSentencia(a)) {
                etiqueta = "P8a: <Sentencias> -> <Sentencia> <Sentencias>";
                return {S::SENTENCIAS, S::SENTENCIA};
            }
            if (a == S::KW_ENDCLASS || a == S::KW_ELSEIF || a == S::KW_ELSE ||
                a == S::KW_ENDIF || a == S::KW_ENDWHILE || a == S::KW_ENDDO) {
                etiqueta = "P8b: <Sentencias> -> ε";
                return {};
            }
            break;

        case S::SENTENCIA:
            if (a == S::ID) { etiqueta = "P9a: <Sentencia> -> <Asignacion>"; return {S::ASIGNACION}; }
            if (a == S::KW_IF) { etiqueta = "P9b: <Sentencia> -> <IfStmt>"; return {S::IF_STMT}; }
            if (a == S::KW_WHILE) { etiqueta = "P9c: <Sentencia> -> <WhileStmt>"; return {S::WHILE_STMT}; }
            if (a == S::KW_DO) { etiqueta = "P9d: <Sentencia> -> <DoStmt>"; return {S::DO_STMT}; }
            if (a == S::KW_READ) { etiqueta = "P9e: <Sentencia> -> <ReadStmt>"; return {S::READ_STMT}; }
            if (a == S::KW_WRITE) { etiqueta = "P9f: <Sentencia> -> <WriteStmt>"; return {S::WRITE_STMT}; }
            break;

        case S::ASIGNACION:
            if (a == S::ID) {
                etiqueta = "P10: <Asignacion> -> id = <Expr> ;";
                return {S::PUNTO_COMA, S::EXPR, S::ASIG, S::ID};
            }
            break;

        case S::IF_STMT:
            if (a == S::KW_IF) {
                etiqueta = "P11: <IfStmt> -> If ( <Condicion> ) <Sentencias> <ElseIfList> <ElseOpt> endif";
                return {S::KW_ENDIF, S::ELSE_OPT, S::ELSE_IF_LIST, S::SENTENCIAS,
                        S::PAR_DER, S::CONDICION, S::PAR_IZQ, S::KW_IF};
            }
            break;

        case S::ELSE_IF_LIST:
            if (a == S::KW_ELSEIF) {
                etiqueta = "P12a: <ElseIfList> -> elseif ( <Condicion> ) <Sentencias> <ElseIfList>";
                return {S::ELSE_IF_LIST, S::SENTENCIAS, S::PAR_DER, S::CONDICION,
                        S::PAR_IZQ, S::KW_ELSEIF};
            }
            if (a == S::KW_ELSE || a == S::KW_ENDIF) {
                etiqueta = "P12b: <ElseIfList> -> ε";
                return {};
            }
            break;

        case S::ELSE_OPT:
            if (a == S::KW_ELSE) {
                etiqueta = "P13a: <ElseOpt> -> else <Sentencias>";
                return {S::SENTENCIAS, S::KW_ELSE};
            }
            if (a == S::KW_ENDIF) {
                etiqueta = "P13b: <ElseOpt> -> ε";
                return {};
            }
            break;

        case S::WHILE_STMT:
            if (a == S::KW_WHILE) {
                etiqueta = "P14: <WhileStmt> -> while ( <Condicion> ) <Sentencias> endwhile";
                return {S::KW_ENDWHILE, S::SENTENCIAS, S::PAR_DER, S::CONDICION,
                        S::PAR_IZQ, S::KW_WHILE};
            }
            break;

        case S::DO_STMT:
            if (a == S::KW_DO) {
                etiqueta = "P15: <DoStmt> -> do id = <Expr> to <Expr> <Sentencias> enddo";
                return {S::KW_ENDDO, S::SENTENCIAS, S::EXPR, S::KW_TO, S::EXPR,
                        S::ASIG, S::ID, S::KW_DO};
            }
            break;

        case S::READ_STMT:
            if (a == S::KW_READ) {
                etiqueta = "P16: <ReadStmt> -> read ( <ListaIds> ) ;";
                return {S::PUNTO_COMA, S::PAR_DER, S::LISTA_IDS, S::PAR_IZQ, S::KW_READ};
            }
            break;

        case S::WRITE_STMT:
            if (a == S::KW_WRITE) {
                etiqueta = "P17: <WriteStmt> -> write ( <Expr> ) ;";
                return {S::PUNTO_COMA, S::PAR_DER, S::EXPR, S::PAR_IZQ, S::KW_WRITE};
            }
            break;

        case S::CONDICION:
            if (esInicioFactor(a)) {
                etiqueta = "P18: <Condicion> -> <ExprLogica>";
                return {S::EXPR_LOGICA};
            }
            break;

        case S::EXPR_LOGICA:
            if (esInicioFactor(a)) {
                etiqueta = "P19: <ExprLogica> -> <ExprRel> <ExprLogicaPrima>";
                return {S::EXPR_LOGICA_PRIMA, S::EXPR_REL};
            }
            break;

        case S::EXPR_LOGICA_PRIMA:
            if (a == S::AND) {
                etiqueta = "P20a: <ExprLogicaPrima> -> && <ExprRel> <ExprLogicaPrima>";
                return {S::EXPR_LOGICA_PRIMA, S::EXPR_REL, S::AND};
            }
            if (a == S::OR) {
                etiqueta = "P20b: <ExprLogicaPrima> -> || <ExprRel> <ExprLogicaPrima>";
                return {S::EXPR_LOGICA_PRIMA, S::EXPR_REL, S::OR};
            }
            if (a == S::PAR_DER) {
                etiqueta = "P20c: <ExprLogicaPrima> -> ε";
                return {};
            }
            break;

        case S::EXPR_REL:
            if (esInicioFactor(a)) {
                etiqueta = "P21: <ExprRel> -> <Expr> <OpRelOpt>";
                return {S::OP_REL_OPT, S::EXPR};
            }
            break;

        case S::OP_REL_OPT:
            if (a == S::EQ || a == S::NEQ || a == S::LT ||
                a == S::LTE || a == S::GT || a == S::GTE) {
                etiqueta = "P22a: <OpRelOpt> -> <OpRel> <Expr>";
                return {S::EXPR, S::OP_REL};
            }
            if (a == S::AND || a == S::OR || a == S::PAR_DER) {
                etiqueta = "P22b: <OpRelOpt> -> ε";
                return {};
            }
            break;

        case S::OP_REL:
            if (a == S::EQ) { etiqueta = "P23a: <OpRel> -> =="; return {S::EQ}; }
            if (a == S::NEQ) { etiqueta = "P23b: <OpRel> -> !="; return {S::NEQ}; }
            if (a == S::LT) { etiqueta = "P23c: <OpRel> -> <"; return {S::LT}; }
            if (a == S::LTE) { etiqueta = "P23d: <OpRel> -> <="; return {S::LTE}; }
            if (a == S::GT) { etiqueta = "P23e: <OpRel> -> >"; return {S::GT}; }
            if (a == S::GTE) { etiqueta = "P23f: <OpRel> -> >="; return {S::GTE}; }
            break;

        case S::EXPR:
            if (esInicioFactor(a)) {
                etiqueta = "P24: <Expr> -> <Termino> <ExprPrima>";
                return {S::EXPR_PRIMA, S::TERMINO};
            }
            break;

        case S::EXPR_PRIMA:
            if (a == S::MAS) {
                etiqueta = "P25a: <ExprPrima> -> + <Termino> <ExprPrima>";
                return {S::EXPR_PRIMA, S::TERMINO, S::MAS};
            }
            if (a == S::MENOS) {
                etiqueta = "P25b: <ExprPrima> -> - <Termino> <ExprPrima>";
                return {S::EXPR_PRIMA, S::TERMINO, S::MENOS};
            }
            if (a == S::PUNTO_COMA || a == S::PAR_DER || a == S::KW_TO ||
                a == S::EQ || a == S::NEQ || a == S::LT || a == S::LTE ||
                a == S::GT || a == S::GTE || a == S::AND || a == S::OR) {
                etiqueta = "P25c: <ExprPrima> -> ε";
                return {};
            }
            break;

        case S::TERMINO:
            if (esInicioFactor(a)) {
                etiqueta = "P26: <Termino> -> <Factor> <TerminoPrima>";
                return {S::TERMINO_PRIMA, S::FACTOR};
            }
            break;

        case S::TERMINO_PRIMA:
            if (a == S::POR) {
                etiqueta = "P27a: <TerminoPrima> -> * <Factor> <TerminoPrima>";
                return {S::TERMINO_PRIMA, S::FACTOR, S::POR};
            }
            if (a == S::DIV) {
                etiqueta = "P27b: <TerminoPrima> -> / <Factor> <TerminoPrima>";
                return {S::TERMINO_PRIMA, S::FACTOR, S::DIV};
            }
            if (a == S::MOD) {
                etiqueta = "P27c: <TerminoPrima> -> % <Factor> <TerminoPrima>";
                return {S::TERMINO_PRIMA, S::FACTOR, S::MOD};
            }
            if (a == S::MAS || a == S::MENOS || a == S::PUNTO_COMA ||
                a == S::PAR_DER || a == S::KW_TO || a == S::EQ || a == S::NEQ ||
                a == S::LT || a == S::LTE || a == S::GT || a == S::GTE ||
                a == S::AND || a == S::OR) {
                etiqueta = "P27d: <TerminoPrima> -> ε";
                return {};
            }
            break;

        case S::FACTOR:
            if (a == S::PAR_IZQ) { etiqueta = "P28a: <Factor> -> ( <Expr> )"; return {S::PAR_DER, S::EXPR, S::PAR_IZQ}; }
            if (a == S::NOT) { etiqueta = "P28b: <Factor> -> ! <Factor>"; return {S::FACTOR, S::NOT}; }
            if (a == S::ID) { etiqueta = "P28c: <Factor> -> id"; return {S::ID}; }
            if (a == S::NUM_ENTERO) { etiqueta = "P28d: <Factor> -> num_entero"; return {S::NUM_ENTERO}; }
            if (a == S::NUM_REAL) { etiqueta = "P28e: <Factor> -> num_real"; return {S::NUM_REAL}; }
            if (a == S::NUM_CIENTIFICO) { etiqueta = "P28f: <Factor> -> num_cientifico"; return {S::NUM_CIENTIFICO}; }
            if (a == S::LIT_CHAR) { etiqueta = "P28g: <Factor> -> lit_char"; return {S::LIT_CHAR}; }
            if (a == S::LIT_CADENA) { etiqueta = "P28h: <Factor> -> lit_cadena"; return {S::LIT_CADENA}; }
            break;

        default:
            break;
    }

    etiqueta.clear();
    return {};
}

ResultadoSintactico AnalizadorSintactico::analizar(const std::vector<Token>& tokensEntrada) {
    ResultadoSintactico res;
    std::vector<Token> flujo;
    flujo.reserve(tokensEntrada.size() + 1);

    for (const auto& tok : tokensEntrada) {
        if (tok.codigo == 127 || tok.codigo == 128) {
            continue;
        }
        flujo.push_back(tok);
    }

    Token eofTok;
    eofTok.codigo = 0;
    eofTok.lexema = "$";
    eofTok.linea = flujo.empty() ? 1 : flujo.back().linea;
    flujo.push_back(eofTok);

    std::stack<Simbolo> pila;
    pila.push(Simbolo::FIN_CADENA);
    pila.push(Simbolo::PROGRAMA);

    size_t idx = 0;
    while (!pila.empty()) {
        Simbolo top = pila.top();
        const Token& tokActual = flujo[idx];
        Simbolo termActual = (tokActual.lexema == "$") ? Simbolo::FIN_CADENA
                                                      : mapearTokenATerminal(tokActual);

        if (top == Simbolo::FIN_CADENA && termActual == Simbolo::FIN_CADENA) {
            pila.pop();
            res.traza.push_back("Línea " + std::to_string(tokActual.linea) + ": Aceptación ($)");
            break;
        }

        if (!esNoTerminal(top)) {
            if (top == termActual) {
                pila.pop();
                res.traza.push_back("Línea " + std::to_string(tokActual.linea) +
                                   ": Empareja '" + tokActual.lexema + "'");
                ++idx;
            } else {
                ErrorSintactico err;
                err.codigo = 601;
                err.linea = tokActual.linea;
                err.lexemaEncontrado = tokActual.lexema;
                err.esperado = nombreSimbolo(top);
                err.mensaje = "Se esperaba '" + err.esperado + "' y se encontró '" +
                              tokActual.lexema + "'";
                res.errores.push_back(err);
                pila.pop();
            }
        } else {
            std::string etiqueta;
            std::vector<Simbolo> rhs = reglaProduccion(top, termActual, etiqueta);
            if (!etiqueta.empty()) {
                pila.pop();
                for (Simbolo s : rhs) {
                    pila.push(s);
                }
                res.traza.push_back("Línea " + std::to_string(tokActual.linea) + ": " + etiqueta);
            } else {
                ErrorSintactico err;
                err.codigo = 602;
                err.linea = tokActual.linea;
                err.lexemaEncontrado = tokActual.lexema;
                err.esperado = nombreSimbolo(top);
                err.mensaje = "Error sintáctico en " + nombreSimbolo(top) +
                              " ante token '" + tokActual.lexema + "'";
                res.errores.push_back(err);

                if (esSincronizacion(termActual)) {
                    pila.pop();
                } else if (termActual != Simbolo::FIN_CADENA) {
                    ++idx;
                } else {
                    pila.pop();
                }
            }
        }
    }

    res.aceptado = res.errores.empty() && (flujo[idx].lexema == "$");
    return res;
}