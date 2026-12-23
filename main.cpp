#include "formula.hpp"

#include <algorithm>
#include <array>
#include <charconv>
#include <cmath>
#include <complex>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
#include <string_view>

namespace {
constexpr double span = 4.0; // Extensión del lado más corto del plano.
constexpr double tolerance = 1e-6;
constexpr int max_steps = 50;
using Rgb = std::array<unsigned char, 3>;

// Tres ondas desfasadas reparten los tonos entre todas las raíces.
Rgb color(std::size_t root, int steps) {
    constexpr double turn = 6.283185307179586;
    const double hue = static_cast<double>(root) / std::size(roots);
    const double brightness = 1.0 / (1.0 + 0.075 * steps);
    Rgb rgb{};
    for (int k = 0; k < 3; ++k) {
        double channel = 0.55 + 0.45 * std::cos(turn * (hue - k / 3.0));
        rgb[k] = static_cast<unsigned char>(std::lround(255 * brightness * channel));
    }
    return rgb;
}

Rgb classify(std::complex<double> z) {
    for (int steps = 0; ; ++steps) {
        for (std::size_t i = 0; i < std::size(roots); ++i) {
            if (std::norm(z - roots[i]) < tolerance * tolerance)
                return color(i, steps);
        }
        if (steps == max_steps || !newton_step(z)) return {0, 0, 0};
    }
}

bool dimension(std::string_view text, int& value) {
    if (text.empty()) return false;
    const auto end = text.data() + text.size();
    const auto [pos, error] = std::from_chars(text.data(), end, value);
    return error == std::errc{} && pos == end && value > 0;
}
} // namespace

int main(int argc, char** argv) {
    int width = 1024, height = 1024;
    if (argc > 1) {
        std::string input;
        std::string_view size(argv[1]);
        if (size == "-") {
            std::getline(std::cin, input);
            size = input;
        }
        const auto sep = size.find_first_of("xX");
        const auto h = sep == size.npos ? size : size.substr(sep + 1);
        if (argc > 3 || !dimension(size.substr(0, sep), width) || !dimension(h, height)) {
            std::cerr << "Uso: render [lado|anchoxalto|- [archivo.ppm]]\n";
            return 1;
        }
    }
    const char* path = argc > 2 ? argv[2] : "fractal.ppm";
    std::ofstream out(path, std::ios::binary);
    if (!out) {
        std::cerr << "No se pudo abrir " << path << '\n';
        return 1;
    }
    out << "P6\n" << width << ' ' << height << "\n255\n";
    // La escala es la misma en ambos ejes: un píxel siempre es cuadrado.
    const double scale = span / std::min(width, height);
    for (int row = 0; row < height; ++row) {
        const double y = (height / 2.0 - row - 0.5) * scale;
        for (int col = 0; col < width; ++col) {
            const double x = (col + 0.5 - width / 2.0) * scale;
            const Rgb rgb = classify({x, y});
            out.write(reinterpret_cast<const char*>(rgb.data()), rgb.size());
        }
    }
    out.close();
    if (!out) {
        std::cerr << "Error de escritura en " << path << '\n';
        return 1;
    }
    std::cout << path << ": " << width << 'x' << height << ", "
              << std::size(roots) << " raíces\n";
}
