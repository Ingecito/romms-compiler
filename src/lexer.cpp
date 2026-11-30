#include "lexer.hpp"
#include <cctype>
#include <unordered_set>

AnalizadorLexico::AnalizadorLexico() {
    inicializarMatriz();
}

bool AnalizadorLexico::esPalabraReservada(const std::string& lexema) {
    static const std::unordered_set<std::string> reservadas = {
        "class", "endclass", "int", "float", "char", "string",
        "If", "elseif", "else", "endif", "do", "enddo",
        "while", "endwhile", "read", "write", "declare", "to"
    };
    return reservadas.find(lexema) != reservadas.end();
}

int AnalizadorLexico::columnaDeCaracter(char c) {
    unsigned char uc = static_cast<unsigned char>(c);
    if (uc >= 'a' && uc <= 'z') return 0;
    if (uc >= 'A' && uc <= 'Z') return 1;
    if (uc >= '0' && uc <= '9') return 2;
    if (uc == '_') return 3;
    if (uc == '.') return 4;
    if (uc == 'E' || uc == 'e') return 5;
    if (uc == '+') return 6;
    if (uc == '-') return 7;
    if (uc == '*') return 8;
    if (uc == '/') return 9;
    if (uc == '%') return 10;
    if (uc == '=') return 11;
    if (uc == '<') return 12;
    if (uc == '>') return 13;
    if (uc == '!') return 14;
    if (uc == '&') return 15;
    if (uc == '|') return 16;
    if (uc == '(') return 17;
    if (uc == ')') return 18;
    if (uc == '[') return 19;
    if (uc == ']') return 20;
    if (uc == ';') return 21;
    if (uc == ',') return 22;
    if (uc == '\'' || uc == 0x91 || uc == 0x92) return 23;
    if (uc == '"'  || uc == 0x93 || uc == 0x94) return 24;
    if (uc == '#') return 25;
    if (uc == '\n') return 26;
    if (uc == ' ' || uc == '\t' || uc == '\r') return 27;
    return 28;
}

std::string AnalizadorLexico::describirToken(int codigo) {
    switch (codigo) {
        case 100: return "Identificador";
        case 101: return "Entero";
        case 102: return "Real";
        case 103: return "Notacion cientifica";
        case 104: return "Operador aritmetico";
        case 105: return "Suma (+)";
        case 106: return "Resta (-)";
        case 107: return "Multiplicacion (*)";
        case 108: return "Division (/)";
        case 109: return "Asignacion (=)";
        case 110: return "Igual (==)";
        case 111: return "Menor que (<)";
        case 112: return "Menor o igual (<=)";
        case 113: return "Mayor que (>)";
        case 114: return "Mayor o igual (>=)";
        case 115: return "Diferente (!=)";
        case 116: return "Negacion (!)";
        case 117: return "AND logico (&&)";
        case 118: return "OR logico (||)";
        case 119: return "Parentesis abre (";
        case 120: return "Parentesis cierra )";
        case 121: return "Corchete abre [";
        case 122: return "Corchete cierra ]";
        case 123: return "Punto y coma (;)";
        case 124: return "Coma (,)";
        case 125: return "Constante caracter";
        case 126: return "Constante string";
        case 127: return "Comentario de linea";
        case 128: return "Delimitador / Modulus";
        default:  return "Token";
    }
}

std::string AnalizadorLexico::describirError(int codigo) {
    switch (codigo) {
        case 500: return "Identificador invalido (inicia con mayuscula)";
        case 501: return "Numero real incompleto (falta digito tras punto)";
        case 502: return "Notacion cientifica incompleta";
        case 503: return "Operador logico '&' incompleto (se esperaba '&&')";
        case 504: return "Operador logico '|' incompleto (se esperaba '||')";
        case 505: return "Constante caracter sin cerrar o invalida";
        case 506: return "Constante string sin cerrar";
        case 507: return "Caracter no reconocido";
        default:  return "Error lexico";
    }
}

void AnalizadorLexico::inicializarMatriz() {
    for (int s = 0; s < NUM_ESTADOS; ++s) {
        for (int c = 0; c < NUM_COLUMNAS; ++c) {
            matriz_[s][c] = 507;
            retroceso_[s][c] = false;
        }
    }

    auto setTrans = [&](int estado, int destino, bool back, std::initializer_list<int> cols) {
        for (int col : cols) {
            matriz_[estado][col] = destino;
            retroceso_[estado][col] = back;
        }
    };

    auto todasCols = {
        0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28
    };

    // Estado 0: inicial
    setTrans(0, 1, false, {0, 5});
    setTrans(0, 2, false, {1});
    setTrans(0, 3, false, {2});
    setTrans(0, 507, false, {3, 4});
    setTrans(0, 105, false, {6});
    setTrans(0, 106, false, {7});
    setTrans(0, 107, false, {8});
    setTrans(0, 108, false, {9});
    setTrans(0, 128, false, {10, 26, 27});
    setTrans(0, 9, false, {11});
    setTrans(0, 10, false, {12});
    setTrans(0, 11, false, {13});
    setTrans(0, 12, false, {14});
    setTrans(0, 13, false, {15});
    setTrans(0, 14, false, {16});
    setTrans(0, 119, false, {17});
    setTrans(0, 120, false, {18});
    setTrans(0, 121, false, {19});
    setTrans(0, 122, false, {20});
    setTrans(0, 123, false, {21});
    setTrans(0, 124, false, {22});
    setTrans(0, 15, false, {23});
    setTrans(0, 17, false, {24});
    setTrans(0, 19, false, {25});
    setTrans(0, 507, false, {28});

    // Estado 1: identificador en curso
    setTrans(1, 1, false, {0, 1, 2, 3, 5});
    setTrans(1, 100, true, {
        4,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28
    });

    // Estado 2: id invalido iniciado con L
    setTrans(2, 2, false, {0, 1, 2, 3, 5});
    setTrans(2, 500, true, {
        4,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28
    });

    // Estado 3: entero en curso
    setTrans(3, 3, false, {2});
    setTrans(3, 4, false, {4});
    setTrans(3, 101, true, {
        0,1,3,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28
    });

    // Estado 4: punto decimal
    setTrans(4, 5, false, {2});
    setTrans(4, 501, true, {
        0,1,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28
    });

    // Estado 5: real en curso
    setTrans(5, 5, false, {2});
    setTrans(5, 6, false, {5});
    setTrans(5, 102, true, {
        0,1,3,4,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28
    });

    // Estado 6: exponente E/e
    setTrans(6, 7, false, {6, 7});
    setTrans(6, 8, false, {2});
    setTrans(6, 502, true, {
        0,1,3,4,5,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28
    });

    // Estado 7: signo tras exponente
    setTrans(7, 8, false, {2});
    setTrans(7, 502, true, {
        0,1,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28
    });

    // Estado 8: notacion cientifica en curso
    setTrans(8, 8, false, {2});
    setTrans(8, 103, true, {
        0,1,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28
    });

    // Estados 9..12: =, <, >, !
    setTrans(9, 110, false, {11});
    setTrans(9, 109, true, {
        0,1,2,3,4,5,6,7,8,9,10,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28
    });

    setTrans(10, 112, false, {11});
    setTrans(10, 111, true, {
        0,1,2,3,4,5,6,7,8,9,10,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28
    });

    setTrans(11, 114, false, {11});
    setTrans(11, 113, true, {
        0,1,2,3,4,5,6,7,8,9,10,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28
    });

    setTrans(12, 115, false, {11});
    setTrans(12, 116, true, {
        0,1,2,3,4,5,6,7,8,9,10,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28
    });

    // Estados 13..14: && y ||
    setTrans(13, 117, false, {15});
    setTrans(13, 503, true, {
        0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,16,17,18,19,20,21,22,23,24,25,26,27,28
    });

    setTrans(14, 118, false, {16});
    setTrans(14, 504, true, {
        0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,17,18,19,20,21,22,23,24,25,26,27,28
    });

    // Estados 15..16: constante caracter
    setTrans(15, 16, false, todasCols);
    setTrans(15, 505, true, {23, 26});
    setTrans(16, 125, false, {23});
    setTrans(16, 505, true, {
        0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,24,25,26,27,28
    });

    // Estados 17..18: constante string
    setTrans(17, 126, false, {24});
    setTrans(17, 506, true, {26});
    setTrans(17, 18, false, {
        0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,25,27,28
    });

    setTrans(18, 126, false, {24});
    setTrans(18, 506, true, {26});
    setTrans(18, 18, false, {
        0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,25,27,28
    });

    // Estado 19: comentario de linea hasta \n
    setTrans(19, 127, false, {26});
    setTrans(19, 19, false, {
        0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,27,28
    });
}

void AnalizadorLexico::analizar(std::istream& entrada) {
    tokens_.clear();
    errores_.clear();

    int linea = 1;
    char c;

    while (entrada.get(c)) {
        int lineaInicio = linea;
        if (c == '\n') {
            ++linea;
        }

        std::string lexema;
        lexema.push_back(c);

        int estado = 0;
        int col = columnaDeCaracter(c);
        int siguiente = matriz_[estado][col];
        bool back = retroceso_[estado][col];

        while (siguiente < 100) {
            estado = siguiente;
            char sigChar;
            if (!entrada.get(sigChar)) {
                if (estado == 1) siguiente = 100;
                else if (estado == 2) siguiente = 500;
                else if (estado == 3) siguiente = 101;
                else if (estado == 5) siguiente = 102;
                else if (estado == 8) siguiente = 103;
                else if (estado == 9) siguiente = 109;
                else if (estado == 10) siguiente = 111;
                else if (estado == 11) siguiente = 113;
                else if (estado == 12) siguiente = 116;
                else if (estado == 13) siguiente = 503;
                else if (estado == 14) siguiente = 504;
                else if (estado == 15 || estado == 16) siguiente = 505;
                else if (estado == 17 || estado == 18) siguiente = 506;
                else if (estado == 19) siguiente = 127;
                else siguiente = 507;
                back = false;
                break;
            }

            if (sigChar == '\n') {
                ++linea;
            }

            int sigCol = columnaDeCaracter(sigChar);
            siguiente = matriz_[estado][sigCol];
            back = retroceso_[estado][sigCol];

            if (back) {
                if (sigChar == '\n') {
                    --linea;
                }
                entrada.unget();
                break;
            } else {
                lexema.push_back(sigChar);
            }
        }

        if (siguiente >= 100 && siguiente <= 128) {
            if (siguiente == 128) {
                continue;
            }
            if (siguiente == 100 && esPalabraReservada(lexema)) {
                tokens_.push_back({siguiente, "Palabra reservada", lexema, lineaInicio});
            } else {
                tokens_.push_back({siguiente, describirToken(siguiente), lexema, lineaInicio});
            }
        } else if (siguiente >= 500 && siguiente <= 507) {
            errores_.push_back({siguiente, describirError(siguiente), lexema, lineaInicio});
        }
    }
}
