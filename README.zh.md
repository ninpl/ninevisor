<div align="center">

```text
NINE VISOR · 轻松浏览你的图像
```

</div>

<a id="nine-visor"></a>
<a id="readme-template"></a>
<h1 align="center">
  <a href="https://github.com/ninpl/ninevisor"><img src="./res/logo.png" alt="Nine Visor 标志" width="96"></a>
  <br>Nine Visor
</h1>

<p align="center"><em>一款基于 <a href="https://github.com/jurplel/qView">qView</a> 的个人轻量级极简图像查看器。</em></p>

<p align="center">
  <!-- insignias:inicio · node res/automatizacion/generar-insignias.mjs -->
<a href="https://github.com/ninpl/ninevisor/releases/latest"><img src="https://img.shields.io/github/v/release/ninpl/ninevisor?style=flat&label=%E7%89%88%E6%9C%AC&sort=semver" alt="版本" title="版本"></a>&nbsp;<a href="https://github.com/ninpl/ninevisor/blob/main/LICENSE"><img src="https://img.shields.io/github/license/ninpl/ninevisor?style=flat&label=%E8%AE%B8%E5%8F%AF%E8%AF%81" alt="许可证" title="许可证"></a>&nbsp;<a href="https://isocpp.org/"><img src="https://img.shields.io/badge/C%2B%2B-14-00599C?logo=cplusplus&logoColor=white&style=flat&label=C%2B%2B" alt="C++" title="C++"></a>&nbsp;<a href="https://cmake.org/cmake/help/latest/"><img src="https://img.shields.io/badge/CMake-3.16%2B-064F8C?logo=cmake&logoColor=white&style=flat&label=CMake" alt="CMake" title="CMake"></a>
<!-- insignias:fin -->
</p>

<pre align="center">
<a href="#configuracion">配置</a> • <a href="#dependencias">依赖项</a> • <a href="#descargar">下载</a> • <a href="#compilar">构建</a> • <a href="#colaboradores">贡献者</a> • <a href="#seguridad">安全</a> • <a href="#licencia">许可证</a>
</pre>

<p align="center">
  <!-- idiomas:inicio · node res/automatizacion/generar-barra-idiomas.mjs -->
  <a href="./README.md"><picture><source media="(prefers-color-scheme: dark)" srcset="./res/idiomas/espanol-inactivo-oscuro.svg"><img src="./res/idiomas/espanol-inactivo-claro.svg" alt="Español" height="32"></picture></a>
  <a href="./README.en.md"><picture><source media="(prefers-color-scheme: dark)" srcset="./res/idiomas/ingles-inactivo-oscuro.svg"><img src="./res/idiomas/ingles-inactivo-claro.svg" alt="English" height="32"></picture></a>
  <a href="./README.jp.md"><picture><source media="(prefers-color-scheme: dark)" srcset="./res/idiomas/japones-inactivo-oscuro.svg"><img src="./res/idiomas/japones-inactivo-claro.svg" alt="日本語" height="32"></picture></a>
  <a href="#nine-visor"><picture><source media="(prefers-color-scheme: dark)" srcset="./res/idiomas/chino-activo-oscuro.svg"><img src="./res/idiomas/chino-activo-claro.svg" alt="简体中文" height="32"></picture></a>
<!-- idiomas:fin -->
</p>

<p align="center">
  <img src="./res/fondo.png" width="600" alt="README-Template 的视觉布局示意图">
</p>

<p align="center"><em>此 README 根据 README-Template 的视觉设计为 Nine Visor 调整；这不是应用截图。</em></p>

## :octocat: <sup><sub>你好！感谢访问 Nine Visor！</sub></sup>

<img src="./res/info-chino.png" align="right" alt="README-Template 中文插图" width="260">

Nine Visor 是一款适用于 Windows、macOS 和 Linux 的桌面图像查看器。简洁的界面让你专注于图像，并可通过菜单或键盘快捷键使用常用操作。

> [!IMPORTANT]
> Nine Visor 基于 qView，并以 GPL-3.0-or-later 许可证发行。

<div align="center">

```text
打开图像，开始浏览
```

</div>

## <a id="configuracion"></a><samp>配置</samp>

从菜单打开文件，或将文件拖入窗口。使用左右方向键浏览文件夹中的图像，右键单击可打开菜单。你可以缩放、旋转或镜像图像、播放动画，并在设置中自定义快捷键。

## <a id="dependencias"></a><samp>依赖项</samp>

| 组件 | 要求 | 用途 |
| :-- | :-- | :-- |
| C++ | C++14 | 项目语言 |
| CMake | 3.16 或更高版本 | 构建系统 |
| Qt | Qt 5 或 Qt 6 | Core、Gui、Network、Widgets 和 Svg |
| X11 | Linux 开发依赖项 | Linux 桌面集成 |

## <a id="descargar"></a><samp>下载</samp>

前往 [Nine Visor 版本页面](https://github.com/ninpl/ninevisor/releases)获取已发布的构建版本。

## <a id="compilar"></a><samp>构建</samp>

```sh
git clone https://github.com/ninpl/ninevisor.git
cd ninevisor
cmake -S . -B build -DBUILD_TESTS=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

如需跳过测试，请使用 `-DBUILD_TESTS=OFF` 配置 CMake。

## <a id="colaboradores"></a><samp>贡献者</samp>

1. Fork 此仓库。
2. 为你的修改创建分支：`git checkout -b new-feature`。
3. 提交修改：`git commit -am 'Add a feature'`。
4. 推送分支并创建 pull request。

Nine Visor 由 [ninpl](https://github.com/ninpl) 维护。也可以查看[贡献者名单](https://github.com/ninpl/ninevisor/graphs/contributors)。

<a href="https://github.com/ninpl/ninevisor/graphs/contributors">
  <img src="https://contrib.rocks/image?repo=ninpl/ninevisor" alt="Nine Visor 贡献者">
</a>

## <a id="agradecimientos"></a><samp>致谢</samp>

| 项目 | 贡献 | 许可证 |
| :-- | :-- | :-- |
| [qView](https://github.com/jurplel/qView) | 由 jurplel 和贡献者创建的原始代码与灵感。 | [GPL-3.0-or-later](https://github.com/jurplel/qView/blob/main/LICENSE) |
| [README-Template](https://github.com/ninpl/README-Template) | 本文档使用的视觉结构、资源和徽章。 | [MIT](./res/automatizacion/LICENCIA-README-TEMPLATE.txt) |

## <a id="seguridad"></a><samp>安全策略</samp>

漏洞报告方式请参阅[安全策略](./SECURITY.md)。

## <a id="licencia"></a><samp>许可证</samp>

Nine Visor 根据 [GNU GPL 3 版或更高版本](./LICENSE)发行。

<pre align="center">
  <a href="https://github.com/ninpl/README-Template/blob/master/LICENSE">MIT</a> • <a href="https://ninpl.com">ninpl.com</a> • <a href="https://github.com/ninpl">@ninpl</a>
</pre>

<pre align="center">
  <a href="#readme-template">返回顶部</a>
</pre>
