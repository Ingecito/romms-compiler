#include <iostream>
#include <fstream>
#include <string>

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

    std::cout << "Archivo valido listo para analisis lexico: " << archivo << "\n";
    return 0;
}
