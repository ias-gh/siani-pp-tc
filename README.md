# Fractales de Newton con Maxima y C++

Cada color representa la cuenca de atracción de una raíz del polinomio. Los [ejemplos en PNG](ejemplos/) y la [memoria en PDF](memoria.pdf) se pueden consultar sin compilar el proyecto.

## Preparación

Clonar el repositorio o descomprimir el ZIP. Ejecutar las órdenes desde la carpeta que contiene `Makefile`.

**Linux.** Se necesitan GNU Make, Maxima y `g++` con soporte para C++17. En Debian o Ubuntu:

```sh
sudo apt install make maxima g++
```

**Windows (PowerShell).** Instalar Maxima y una distribución de MinGW-w64 con `g++` y GNU Make. Añadir las carpetas de los ejecutables al `Path`. Comprobar la instalación en una nueva sesión de PowerShell:

```powershell
Get-Command maxima, g++, mingw32-make
```

Si GNU Make está instalado como `make`, usar ese nombre en lugar de `mingw32-make`.

## Ejecución

| Modo | Linux | Windows (PowerShell) |
| --- | --- | --- |
| Por defecto: `z^3-1` a 1024 × 1024 | `make` | `mingw32-make` |
| Interactivo: elegir polinomio y resolución | `make interactivo` | `mingw32-make interactivo` |

Entrada para reproducir el [ejemplo de cuatro raíces](ejemplos/cuatro.png) en modo interactivo:

```text
Type polynomial (Default: z^3-1): z^4-1
Choose output image resolution (Default: 1024x1024): 800x450
```

- **Polinomio:** debe ser no constante, con coeficientes racionales y raíces simples. Usar `*` para multiplicar y `^` para las potencias, como en `z^3-2*z+2`.
- **Resolución:** `ANCHOxALTO`, de 1 a 9999 píxeles por lado. Cambiar solo la resolución no requiere recompilar.

Para aceptar el valor por defecto de una pregunta, pulsar Intro.

## Imagen de salida

La imagen se guarda en `fractal.ppm` y se sobrescribe en cada ejecución. Para conservar una copia y abrirla en un navegador, convertirla a PNG con ImageMagick 7:

```sh
magick fractal.ppm cuatro.png
```

## Exportar la memoria

Abrir [memoria.org](memoria.org) en Emacs y pulsar `C-c C-e l p` para generar `memoria.pdf`. Se necesita una instalación de LaTeX con `pdflatex`.
