# Fractales de Newton con Maxima y C++

Genera una imagen de las cuencas de atracción de un polinomio: el color de cada píxel indica a qué raíz converge el método de Newton desde ese punto. Para ver los resultados sin compilar, abre los [ejemplos en PNG](ejemplos/) o la [memoria en PDF](memoria.pdf).

Para generar una imagen, clona el repositorio o descomprime el ZIP y abre una terminal en la carpeta que contiene `Makefile`.

## Linux

Necesitas GNU Make, Maxima y `g++` con soporte para C++17. En Debian o Ubuntu puedes instalarlos con:

```sh
sudo apt install make maxima g++
```

Ejecuta `make` para dibujar `z^3-1` a 1024 × 1024 sin preguntas. Para elegir el polinomio y la resolución, ejecuta:

```sh
make interactivo
```

## Windows (PowerShell)

Instala Maxima para Windows y una distribución de MinGW-w64 que incluya `g++` y GNU Make. Añade al `Path` las carpetas que contienen los ejecutables y abre una nueva sesión de PowerShell en la carpeta del proyecto. No necesitas Bash.

Si GNU Make se llama `mingw32-make`, comprueba que las tres herramientas estén disponibles y ejecuta el modo interactivo:

```powershell
Get-Command maxima, g++, mingw32-make
mingw32-make interactivo
```

Para generar la imagen por defecto, ejecuta `mingw32-make` sin argumentos. Si el ejecutable se llama `make`, usa ese nombre en lugar de `mingw32-make`.

## Ejemplo interactivo

Escribe `z^4-1` y después `800x450` para reproducir [el ejemplo de cuatro raíces](ejemplos/cuatro.png):

```text
Type polynomial (Default: z^3-1): z^4-1
Choose output image resolution (Default: 1024x1024): 800x450
```

Pulsa Intro para aceptar el valor por defecto de cada pregunta. Usa `*` para multiplicar (por ejemplo, `z^3-2*z+2`) y `^` para las potencias. El polinomio debe tener coeficientes racionales y raíces simples. Introduce la resolución como `ANCHOxALTO`, de 1 a 9999 píxeles por lado. Si solo cambias la resolución, no hace falta recompilar.

## Ver o guardar el resultado

Cada ejecución sobrescribe `fractal.ppm` en la carpeta del proyecto. Puedes abrirlo en un visor compatible con PPM. Para verlo en el navegador o compartirlo, conviértelo a PNG con ImageMagick 7 antes de la siguiente ejecución. La orden es la misma en Linux y en PowerShell:

```sh
magick fractal.ppm cuatro.png
```
