<div align="center">

```text
NINE VISOR · YOUR IMAGES IN VIEW
```

</div>

<a id="nine-visor"></a>
<a id="readme-template"></a>
<h1 align="center">
  <a href="https://github.com/ninpl/ninevisor"><img src="./res/logo.png" alt="Nine Visor logo" width="96"></a>
  <br>Nine Visor
</h1>

<p align="center"><em>A personal, lightweight and minimal image viewer based on <a href="https://github.com/jurplel/qView">qView</a>.</em></p>

<p align="center">
  <!-- insignias:inicio · node res/automatizacion/generar-insignias.mjs -->
<a href="https://github.com/ninpl/ninevisor/releases/latest"><img src="https://img.shields.io/github/v/release/ninpl/ninevisor?style=flat&label=release&sort=semver" alt="release" title="release"></a>&nbsp;<a href="https://github.com/ninpl/ninevisor/blob/main/LICENSE"><img src="https://img.shields.io/github/license/ninpl/ninevisor?style=flat&label=license" alt="license" title="license"></a>&nbsp;<a href="https://isocpp.org/"><img src="https://img.shields.io/badge/C%2B%2B-14-00599C?logo=cplusplus&logoColor=white&style=flat&label=C%2B%2B" alt="C++" title="C++"></a>&nbsp;<a href="https://cmake.org/cmake/help/latest/"><img src="https://img.shields.io/badge/CMake-3.16%2B-064F8C?logo=cmake&logoColor=white&style=flat&label=CMake" alt="CMake" title="CMake"></a>
<!-- insignias:fin -->
</p>

<pre align="center">
<a href="#configuracion">SETUP</a> • <a href="#dependencias">DEPENDENCIES</a> • <a href="#descargar">DOWNLOAD</a> • <a href="#compilar">BUILD</a> • <a href="#colaboradores">CONTRIBUTORS</a> • <a href="#seguridad">SECURITY</a> • <a href="#licencia">LICENSE</a>
</pre>

<p align="center">
  <!-- idiomas:inicio · node res/automatizacion/generar-barra-idiomas.mjs -->
  <a href="./README.md"><picture><source media="(prefers-color-scheme: dark)" srcset="./res/idiomas/espanol-inactivo-oscuro.svg"><img src="./res/idiomas/espanol-inactivo-claro.svg" alt="Español" height="32"></picture></a>
  <a href="#nine-visor"><picture><source media="(prefers-color-scheme: dark)" srcset="./res/idiomas/ingles-activo-oscuro.svg"><img src="./res/idiomas/ingles-activo-claro.svg" alt="English" height="32"></picture></a>
  <a href="./README.jp.md"><picture><source media="(prefers-color-scheme: dark)" srcset="./res/idiomas/japones-inactivo-oscuro.svg"><img src="./res/idiomas/japones-inactivo-claro.svg" alt="日本語" height="32"></picture></a>
  <a href="./README.zh.md"><picture><source media="(prefers-color-scheme: dark)" srcset="./res/idiomas/chino-inactivo-oscuro.svg"><img src="./res/idiomas/chino-inactivo-claro.svg" alt="简体中文" height="32"></picture></a>
<!-- idiomas:fin -->
</p>

<p align="center">
  <img src="./res/fondo.png" width="600" alt="README-Template visual layout mockup">
</p>

<p align="center"><em>README-Template visual design adapted for Nine Visor; this is not an application screenshot.</em></p>

## :octocat: <sup><sub>HI THERE! THANKS FOR DROPPING BY!</sub></sup>

<img src="./res/info-ingles.png" align="right" alt="README-Template illustration in English" width="260">

Nine Visor is a desktop image viewer for Windows, macOS and Linux. Its simple interface keeps the focus on your images, with common actions available from the menu and keyboard shortcuts.

> [!IMPORTANT]
> Nine Visor is based on qView and is distributed under the GPL-3.0-or-later license.

<div align="center">

```text
OPEN AN IMAGE AND ENJOY
```

</div>

## <a id="configuracion"></a><samp>Setup</samp>

Open a file from the menu or drag it into the window. Use the left and right arrow keys to browse a folder, and right-click to open the menu. You can zoom, rotate or mirror an image, play animations, and customize shortcuts in the settings.

## <a id="dependencias"></a><samp>Dependencies</samp>

| Component | Requirement | Use |
| :-- | :-- | :-- |
| C++ | C++14 | Project language |
| CMake | 3.16 or later | Build system |
| Qt | Qt 5 or Qt 6 | Core, Gui, Network, Widgets and Svg |
| X11 | Development dependencies on Linux | Linux desktop integration |

## <a id="descargar"></a><samp>Download</samp>

Visit [Nine Visor releases](https://github.com/ninpl/ninevisor/releases) to get published builds.

## <a id="compilar"></a><samp>Build</samp>

```sh
git clone https://github.com/ninpl/ninevisor.git
cd ninevisor
cmake -S . -B build -DBUILD_TESTS=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

To skip tests, configure CMake with `-DBUILD_TESTS=OFF`.

## <a id="colaboradores"></a><samp>Contributors</samp>

1. Fork the repository.
2. Create a branch for your changes: `git checkout -b new-feature`.
3. Commit your changes: `git commit -am 'Add a feature'`.
4. Push the branch and open a pull request.

Nine Visor is maintained by [ninpl](https://github.com/ninpl). See the [contributors list](https://github.com/ninpl/ninevisor/graphs/contributors).

<a href="https://github.com/ninpl/ninevisor/graphs/contributors">
  <img src="https://contrib.rocks/image?repo=ninpl/ninevisor" alt="Nine Visor contributors">
</a>

## <a id="agradecimientos"></a><samp>Acknowledgements</samp>

| Project | Contribution | License |
| :-- | :-- | :-- |
| [qView](https://github.com/jurplel/qView) | Original code and inspiration, created by jurplel and its contributors. | [GPL-3.0-or-later](https://github.com/jurplel/qView/blob/main/LICENSE) |
| [README-Template](https://github.com/ninpl/README-Template) | Visual structure, resources and badges used in this documentation. | [MIT](./res/automatizacion/LICENCIA-README-TEMPLATE.txt) |

## <a id="seguridad"></a><samp>Security Policy</samp>

See the [security policy](./SECURITY.md) for reporting vulnerabilities.

## <a id="licencia"></a><samp>License</samp>

Nine Visor is distributed under the [GNU GPL version 3 or later](./LICENSE).

<pre align="center">
  <a href="https://github.com/ninpl/README-Template/blob/master/LICENSE">MIT</a> • <a href="https://ninpl.com">ninpl.com</a> • <a href="https://github.com/ninpl">@ninpl</a>
</pre>

<pre align="center">
  <a href="#readme-template">BACK TO TOP</a>
</pre>
