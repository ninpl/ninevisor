<h1 align="center">
  <a href="https://github.com/ninpl/ninevisor">
    <img src="./dist/linux/hicolor/256x256/apps/io.github.ninpl.ninevisor.png" alt="Icono de Nine Visor" width="96">
  </a>
  <br>Nine Visor
</h1>

<p align="center"><em>Un visor de imágenes personal, práctico y minimalista, basado en <a href="https://github.com/jurplel/qView">qView</a>.</em></p>

<p align="center">
  <a href="https://github.com/ninpl/ninevisor/actions/workflows/compilar.yml"><img src="https://github.com/ninpl/ninevisor/actions/workflows/compilar.yml/badge.svg?branch=main" alt="Estado de compilación"></a>
  <a href="https://github.com/ninpl/ninevisor/actions/workflows/comprobaciones.yml"><img src="https://github.com/ninpl/ninevisor/actions/workflows/comprobaciones.yml/badge.svg?branch=main" alt="Estado de comprobaciones"></a>
  <a href="https://github.com/ninpl/ninevisor/blob/main/LICENSE"><img src="https://img.shields.io/github/license/ninpl/ninevisor?style=flat&label=licencia" alt="Licencia"></a>
</p>

<pre align="center">
<a href="#caracteristicas">CARACTERÍSTICAS</a> • <a href="#dependencias">DEPENDENCIAS</a> • <a href="#descargar">DESCARGAR</a> • <a href="#compilar">COMPILAR</a> • <a href="#colaborar">COLABORAR</a> • <a href="#licencia">LICENCIA</a>
</pre>

## :octocat: <sup><sub>¡HOLA! GRACIAS POR VISITAR NINE VISOR</sub></sup>

Nine Visor es un visor de imágenes de escritorio para Windows, macOS y Linux. Su interfaz sencilla permite centrarse en la imagen y acceder a las acciones habituales desde el menú o con atajos de teclado.

## <samp>Características</samp>

- Navega por las imágenes de una carpeta.
- Amplía, reduce, gira, refleja e invierte imágenes.
- Reproduce imágenes animadas, controla la reproducción y recorre sus fotogramas.
- Inicia presentaciones y personaliza los atajos de teclado.
- Abre archivos locales y direcciones URL compatibles.

## <samp>Dependencias</samp>

| Componente | Uso |
| :-- | :-- |
| [Qt 5](https://www.qt.io/) o [Qt 6](https://www.qt.io/) | Interfaz y manejo de imágenes |
| [CMake](https://cmake.org/) 3.16 o posterior | Configuración de la compilación |
| Compilador C++14 | Compilación del proyecto |

## <samp>Descargar</samp>

Consulta la página de [versiones de Nine Visor](https://github.com/ninpl/ninevisor/releases) para obtener las compilaciones publicadas.

## <samp>Compilar</samp>

Necesitas CMake 3.16 o posterior, un compilador compatible con C++14 y Qt 5 o Qt 6 con los módulos Core, Gui, Network, Widgets y Svg.

```sh
git clone https://github.com/ninpl/ninevisor.git
cd ninevisor
cmake -S . -B build -DBUILD_TESTS=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

En Linux también se necesitan las dependencias de desarrollo de X11. Para compilar sin las pruebas, configura CMake con `-DBUILD_TESTS=OFF`.

## <samp>Colaborar</samp>

Para informar de un error o proponer una mejora, abre un [issue](https://github.com/ninpl/ninevisor/issues) o una pull request en GitHub.

## <samp>Créditos</samp>

Nine Visor es un proyecto personal basado en [qView](https://github.com/jurplel/qView), creado por jurplel y sus colaboradores. El desarrollo de Nine Visor está a cargo de [ninpl](https://github.com/ninpl).

El diseño de este README está adaptado de [README-Template](https://github.com/ninpl/README-Template).

## <samp>Licencia</samp>

Nine Visor se distribuye bajo la licencia [GNU GPL versión 3 o posterior](./LICENSE).

<pre align="center">
  <a href="https://github.com/ninpl/ninevisor">VOLVER ARRIBA</a>
</pre>
