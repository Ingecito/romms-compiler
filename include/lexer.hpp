#ifndef ROMMS_LEXER_HPP
#define ROMMS_LEXER_HPP

#include <string>
#include <vector>
#include <istream>

struct Token {
    int codigo;
    std::string categoria;
    std::string lexema;
    int linea;
};

struct ErrorLexico {
    int codigo;
    std::string mensaje;
    std::string lexema;
    int linea;
};

class AnalizadorLexico {
public:
    AnalizadorLexico();
    void analizar(std::istream& entrada);

    const std::vector<Token>& tokens() const { return tokens_; }
    const std::vector<ErrorLexico>& errores() const { return errores_; }
    static bool esPalabraReservada(const std::string& lexema);

private:
    static constexpr int NUM_ESTADOS = 20;
    static constexpr int NUM_COLUMNAS = 29;

    int matriz_[NUM_ESTADOS][NUM_COLUMNAS]{};
    bool retroceso_[NUM_ESTADOS][NUM_COLUMNAS]{};

    std::vector<Token> tokens_;
    std::vector<ErrorLexico> errores_;

    static int columnaDeCaracter(char c);
    static std::string describirToken(int codigo);
    static std::string describirError(int codigo);
    void inicializarMatriz();
};

#endif
