# Fractales de Newton con Maxima y C++

Cada píxel representa un punto de partida del método de Newton. El tono
indica a qué raíz se llega y el brillo, cuántos pasos se necesitan.
Los [tres ejemplos en PNG](ejemplos/) y la [memoria en PDF](fractales-isac.pdf)
se pueden consultar sin compilar el proyecto.

## Preparación

Se necesitan GNU Make, Maxima y `g++` con soporte para C++17. Una vez
clonado el repositorio o descomprimido el ZIP, las órdenes se ejecutan
desde la carpeta que contiene `Makefile`.

**Linux.** En Debian o Ubuntu, los paquetes se instalan con:

```sh
sudo apt install make maxima g++
```

**Windows (PowerShell).** Se instala Maxima junto con una distribución
de MinGW-w64 que incluya `g++` y GNU Make. Tras añadir las carpetas de
los ejecutables al `Path`, se comprueba la instalación desde una nueva
sesión de PowerShell:

```powershell
Get-Command maxima, g++, mingw32-make
```

Si GNU Make está instalado como `make`, se usa ese nombre en lugar de
`mingw32-make`.

## Ejecución

| Modo | Linux | Windows (PowerShell) |
| --- | --- | --- |
| Por defecto: `z^3-1` a 1024 × 1024 | `make` | `mingw32-make` |
| Interactivo: se eligen el polinomio y la resolución | `make interactivo` | `mingw32-make interactivo` |

Por ejemplo, en modo interactivo se obtiene el [fractal de cuatro
raíces](ejemplos/cuatro.png) con estas entradas:

```text
Type polynomial (Default: z^3-1): z^4-1
Choose output image resolution (Default: 1024x1024): 800x450
```

Se admiten polinomios no constantes, con coeficientes racionales y sin
raíces repetidas. La multiplicación se escribe con `*` y las potencias
con `^`, como en `z^3-2*z+2`. La resolución se indica como
`ANCHOxALTO`, de 1 a 9999 píxeles por lado. Si solo cambia la
resolución, no hace falta recompilar. Al pulsar Intro sin escribir
nada, se acepta el valor por defecto de esa pregunta.

## Imagen de salida

En cada ejecución se sobrescribe `fractal.ppm`. Para conservar una
copia en PNG y verla en un navegador, se puede usar ImageMagick 7:

```sh
magick fractal.ppm cuatro.png
```

## Memoria

La memoria se edita en [fractales-isac.org](fractales-isac.org). Para obtener el PDF,
se abre el fichero en Emacs y se pulsa `C-c C-e l p`. Se necesita una
instalación de LaTeX con `pdflatex` y TikZ para la rueda de color.
