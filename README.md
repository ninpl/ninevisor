<div align="center">

```text
NINE VISOR · TUS IMÁGENES A LA VISTA
```

</div>

<a id="nine-visor"></a>
<a id="readme-template"></a>
<h1 align="center">
  <a href="https://github.com/ninpl/ninevisor"><img src="./res/logo.png" alt="Logotipo de Nine Visor" width="96"></a>
  <br>Nine Visor
</h1>

<p align="center"><em>Un visor de imágenes personal, ligero y minimalista, basado en <a href="https://github.com/jurplel/qView">qView</a>.</em></p>

<p align="center">
  <!-- insignias:inicio · node res/automatizacion/generar-insignias.mjs -->
<a href="https://github.com/ninpl/ninevisor/releases/latest"><img src="https://img.shields.io/github/v/release/ninpl/ninevisor?style=flat&label=versi%C3%B3n&sort=semver" alt="versión" title="versión"></a>&nbsp;<a href="https://github.com/ninpl/ninevisor/blob/main/LICENSE"><img src="https://img.shields.io/github/license/ninpl/ninevisor?style=flat&label=licencia" alt="licencia" title="licencia"></a>&nbsp;<a href="https://isocpp.org/"><img src="https://img.shields.io/badge/C%2B%2B-14-00599C?logo=cplusplus&logoColor=white&style=flat&label=C%2B%2B" alt="C++" title="C++"></a>&nbsp;<a href="https://cmake.org/cmake/help/latest/"><img src="https://img.shields.io/badge/CMake-3.16%2B-064F8C?logo=cmake&logoColor=white&style=flat&label=CMake" alt="CMake" title="CMake"></a>
<!-- insignias:fin -->
</p>

<pre align="center">
<a href="#configuracion">CONFIGURACIÓN</a> • <a href="#dependencias">DEPENDENCIAS</a> • <a href="#descargar">DESCARGAR</a> • <a href="#compilar">COMPILAR</a> • <a href="#colaboradores">COLABORADORES</a> • <a href="#seguridad">SEGURIDAD</a> • <a href="#licencia">LICENCIA</a>
</pre>

<p align="center">
  <!-- idiomas:inicio · node res/automatizacion/generar-barra-idiomas.mjs -->
  <a href="#nine-visor"><picture><source media="(prefers-color-scheme: dark)" srcset="./res/idiomas/espanol-activo-oscuro.svg"><img src="./res/idiomas/espanol-activo-claro.svg" alt="Español" height="32"></picture></a>
  <a href="./README.en.md"><picture><source media="(prefers-color-scheme: dark)" srcset="./res/idiomas/ingles-inactivo-oscuro.svg"><img src="./res/idiomas/ingles-inactivo-claro.svg" alt="English" height="32"></picture></a>
  <a href="./README.jp.md"><picture><source media="(prefers-color-scheme: dark)" srcset="./res/idiomas/japones-inactivo-oscuro.svg"><img src="./res/idiomas/japones-inactivo-claro.svg" alt="日本語" height="32"></picture></a>
  <a href="./README.zh.md"><picture><source media="(prefers-color-scheme: dark)" srcset="./res/idiomas/chino-inactivo-oscuro.svg"><img src="./res/idiomas/chino-inactivo-claro.svg" alt="简体中文" height="32"></picture></a>
<!-- idiomas:fin -->
</p>

<p align="center">
  <img src="./res/fondo.png" width="600" alt="Maqueta visual del diseño de README-Template">
</p>

<p align="center"><em>Diseño de README-Template adaptado a Nine Visor; no es una captura de la aplicación.</em></p>

## :octocat: <sup><sub>¡HOLA! ¡GRACIAS POR VENIR!</sub></sup>

<img src="./res/info-espanol.png" align="right" alt="Ilustración de README-Template en español" width="260">

Nine Visor es un visor de imágenes de escritorio para Windows, macOS y Linux. Su interfaz sencilla permite centrarse en la imagen y acceder a las acciones habituales desde el menú o con atajos de teclado.

> [!IMPORTANT]
> Nine Visor está basado en qView y se distribuye bajo la licencia GPL-3.0-or-later.

<div align="center">

```text
ABRE UNA IMAGEN Y DISFRUTA
```

</div>

<a id="configuracion"></a>
## <samp>Configuración</samp>

Abre un archivo desde el menú o arrástralo a la ventana. Usa las flechas izquierda y derecha para recorrer la carpeta, y el botón derecho para acceder al menú. Puedes ajustar el zoom, girar o reflejar la imagen, reproducir animaciones y configurar atajos desde las opciones.

## <a id="dependencias"></a><samp>Dependencias</samp>

| Componente | Requisito | Uso |
| :-- | :-- | :-- |
| C++ | C++14 | Lenguaje del proyecto |
| CMake | 3.16 o posterior | Sistema de compilación |
| Qt | Qt 5 o Qt 6 | Core, Gui, Network, Widgets y Svg |
| X11 | Dependencias de desarrollo en Linux | Integración con el escritorio Linux |

## <a id="descargar"></a><samp>Descargar</samp>

Consulta las [versiones de Nine Visor](https://github.com/ninpl/ninevisor/releases) para obtener las compilaciones publicadas.

## <a id="compilar"></a><samp>Compilar</samp>

```sh
git clone https://github.com/ninpl/ninevisor.git
cd ninevisor
cmake -S . -B build -DBUILD_TESTS=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

Para omitir las pruebas, configura CMake con `-DBUILD_TESTS=OFF`.

## <a id="colaboradores"></a><samp>Colaboradores</samp>

1. Crea una bifurcación del repositorio.
2. Crea una rama para tus cambios: `git checkout -b nueva-funcion`.
3. Confirma los cambios: `git commit -am 'Añadir una función'`.
4. Sube la rama y abre una pull request.

Nine Visor está mantenido por [ninpl](https://github.com/ninpl). Consulta también la [lista de colaboradores](https://github.com/ninpl/ninevisor/graphs/contributors).

<a href="https://github.com/ninpl/ninevisor/graphs/contributors">
  <img src="https://contrib.rocks/image?repo=ninpl/ninevisor" alt="Colaboradores de Nine Visor">
</a>

## <a id="agradecimientos"></a><samp>Agradecimientos</samp>

| Proyecto | Aportación | Licencia |
| :-- | :-- | :-- |
| [qView](https://github.com/jurplel/qView) | Código original e inspiración; creado por jurplel y sus colaboradores. | [GPL-3.0-or-later](https://github.com/jurplel/qView/blob/main/LICENSE) |
| [README-Template](https://github.com/ninpl/README-Template) | Estructura visual, recursos e insignias de esta documentación. | [MIT](./res/automatizacion/LICENCIA-README-TEMPLATE.txt) |

## <a id="seguridad"></a><samp>Política de seguridad</samp>

Consulta la [política de seguridad](./SECURITY.md) para informar de vulnerabilidades.

## <a id="licencia"></a><samp>Licencia</samp>

Nine Visor se distribuye bajo la licencia [GNU GPL versión 3 o posterior](./LICENSE).

<pre align="center">
  <a href="https://github.com/ninpl/README-Template/blob/master/LICENSE">MIT</a> • <a href="https://ninpl.com">ninpl.com</a> • <a href="https://github.com/ninpl">@ninpl</a>
</pre>

<pre align="center">
  <a href="#readme-template">VOLVER ARRIBA</a>
</pre>
