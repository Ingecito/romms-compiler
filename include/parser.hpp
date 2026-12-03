#ifndef ROMMS_PARSER_HPP
#define ROMMS_PARSER_HPP

#include "lexer.hpp"
#include <string>
#include <vector>

struct ErrorSintactico {
    int codigo = 600;
    int linea = 1;
    std::string lexemaEncontrado;
    std::string esperado;
    std::string mensaje;
};

struct ResultadoSintactico {
    bool aceptado = false;
    std::vector<std::string> traza;
    std::vector<ErrorSintactico> errores;
};

class AnalizadorSintactico {
public:
    AnalizadorSintactico() = default;
    ResultadoSintactico analizar(const std::vector<Token>& tokensEntrada);

private:
    enum class Simbolo {
        FIN_CADENA,
        PROGRAMA,
        CUERPO_CLASE,
        DECLARACIONES,
        DECLARACION,
        LISTA_IDS,
        LISTA_IDS_PRIMA,
        TIPO,
        SENTENCIAS,
        SENTENCIA,
        ASIGNACION,
        IF_STMT,
        ELSE_IF_LIST,
        ELSE_OPT,
        WHILE_STMT,
        DO_STMT,
        READ_STMT,
        WRITE_STMT,
        CONDICION,
        EXPR_LOGICA,
        EXPR_LOGICA_PRIMA,
        EXPR_REL,
        OP_REL_OPT,
        OP_REL,
        EXPR,
        EXPR_PRIMA,
        TERMINO,
        TERMINO_PRIMA,
        FACTOR,
        KW_CLASS,
        KW_ENDCLASS,
        KW_DECLARE,
        KW_INT,
        KW_FLOAT,
        KW_CHAR,
        KW_STRING,
        KW_IF,
        KW_ELSEIF,
        KW_ELSE,
        KW_ENDIF,
        KW_DO,
        KW_TO,
        KW_ENDDO,
        KW_WHILE,
        KW_ENDWHILE,
        KW_READ,
        KW_WRITE,
        ID,
        NUM_ENTERO,
        NUM_REAL,
        NUM_CIENTIFICO,
        LIT_CHAR,
        LIT_CADENA,
        ASIG,
        EQ,
        NEQ,
        LT,
        LTE,
        GT,
        GTE,
        AND,
        OR,
        NOT,
        MAS,
        MENOS,
        POR,
        DIV,
        MOD,
        PAR_IZQ,
        PAR_DER,
        DOS_PUNTOS,
        PUNTO_COMA,
        COMA
    };

    static bool esNoTerminal(Simbolo s);
    static std::string nombreSimbolo(Simbolo s);
    static Simbolo mapearTokenATerminal(const Token& tok);
    static std::vector<Simbolo> reglaProduccion(Simbolo noTerminal, Simbolo terminal, std::string& etiquetaRegla);
    static bool esSincronizacion(Simbolo s);
    static bool esInicioFactor(Simbolo t);
    static bool esInicioSentencia(Simbolo t);
};

#endif
