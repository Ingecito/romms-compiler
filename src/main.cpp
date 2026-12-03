#include <iostream>
#include <fstream>
#include <string>
#include "lexer.hpp"
#include "parser.hpp"

static bool tiene_extension_rms(const std::string& ruta) {
    const std::string sufijo = ".rms";
    if (ruta.size() < sufijo.size()) {
        return false;
    }
    return ruta.compare(ruta.size() - sufijo.size(), sufijo.size(), sufijo) == 0;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Uso: rommsc <archivo.rms>\n";
        return 1;
    }

    std::string archivo = argv[1];
    if (!tiene_extension_rms(archivo)) {
        std::cerr << "Error: el compilador rommsc solo acepta archivos *.rms\n";
        return 1;
    }

    std::ifstream entrada(archivo);
    if (!entrada.is_open()) {
        std::cerr << "Error: no se pudo abrir el archivo " << archivo << "\n";
        return 1;
    }

    AnalizadorLexico lexer;
    lexer.analizar(entrada);

    std::cout << "=== TOKENS ===\n";
    for (const auto& t : lexer.tokens()) {
        std::cout << "[Linea " << t.linea << "] Codigo " << t.codigo
                  << " (" << t.categoria << "): " << t.lexema << "\n";
    }

    std::cout << "\n=== ERRORES LEXICOS ===\n";
    for (const auto& e : lexer.errores()) {
        std::cout << "[Linea " << e.linea << "] Error " << e.codigo
                  << " - " << e.mensaje << " | Lexema: " << e.lexema << "\n";
    }
    
    AnalizadorSintactico parser;
    ResultadoSintactico resSin = parser.analizar(lexer.tokens());

    std::cout << "\n=== ANALISIS SINTACTICO ===\n";
    for (const auto& paso : resSin.traza) {
        std::cout << paso << "\n";
    }
    std::cout << "Estado sintactico: "
              << (resSin.aceptado ? "ACEPTADO" : "RECHAZADO") << "\n";
    for (const auto& err : resSin.errores) {
        std::cout << "[Linea " << err.linea << "] Error " << err.codigo
                  << " - " << err.mensaje << "\n";
    }

    int codigoSalida = (lexer.errores().empty() && resSin.aceptado) ? 0 : 2;
    return codigoSalida;

    return lexer.errores().empty() ? 0 : 2;

}
