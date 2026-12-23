#include <fstream>
#include <iostream>
#include <regex>
#include <string>
#include <string_view>

namespace {
// No se cambia la fecha del fichero si su contenido ya es el elegido.
bool guardar(const char* ruta, const std::string& valor) {
    std::string anterior;
    std::ifstream entrada(ruta);
    if (std::getline(entrada, anterior) && anterior == valor) return true;
    entrada.close();
    std::ofstream salida(ruta, std::ios::binary);
    salida << valor << '\n';
    salida.close();
    if (!salida) std::cerr << "No se pudo escribir " << ruta << '\n';
    return bool(salida);
}

bool preguntar(const char* pregunta, std::string& valor,
               const std::regex& formato, const char* ayuda) {
    std::string linea;
    for (;;) {
        std::cout << pregunta << " (Default: " << valor << "): ";
        if (!std::getline(std::cin, linea)) return false;
        auto inicio = linea.find_first_not_of(" \t\r");
        if (inicio == std::string::npos) return true;
        linea = linea.substr(inicio, linea.find_last_not_of(" \t\r") - inicio + 1);
        if (std::regex_match(linea, formato)) {
            valor = linea;
            return true;
        }
        std::cerr << ayuda << '\n';
    }
}
} // namespace

int main(int argc, char** argv) {
    std::string polinomio = "z^3-1", resolucion = "1024x1024";
    if (argc == 1) {
        if (!preguntar("Type polynomial", polinomio, std::regex("[-0-9z +*/^()]+"),
                       "Use z, integers and arithmetic operators.") ||
            !preguntar("Choose output image resolution", resolucion,
                       std::regex("[1-9][0-9]{0,3}[xX][1-9][0-9]{0,3}"),
                       "Use WIDTHxHEIGHT, from 1 to 9999 pixels per side.")) return 1;
    } else if (argc != 2 || std::string_view(argv[1]) != "--defaults") {
        std::cerr << "Uso: configurar [--defaults]\n";
        return 1;
    }
    return guardar(".resolution", resolucion) && guardar(".polynomial", polinomio) ? 0 : 1;
}
