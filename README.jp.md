<div align="center">

```text
NINE VISOR · 画像をすっきり表示
```

</div>

<a id="nine-visor"></a>
<a id="readme-template"></a>
<h1 align="center">
  <a href="https://github.com/ninpl/ninevisor"><img src="./res/logo.png" alt="Nine Visor ロゴ" width="96"></a>
  <br>Nine Visor
</h1>

<p align="center"><em><a href="https://github.com/jurplel/qView">qView</a>をベースにした、個人向けの軽量でシンプルな画像ビューア。</em></p>

<p align="center">
  <!-- insignias:inicio · node res/automatizacion/generar-insignias.mjs -->
<a href="https://github.com/ninpl/ninevisor/releases/latest"><img src="https://img.shields.io/github/v/release/ninpl/ninevisor?style=flat&label=%E3%83%AA%E3%83%AA%E3%83%BC%E3%82%B9&sort=semver" alt="リリース" title="リリース"></a>&nbsp;<a href="https://github.com/ninpl/ninevisor/blob/main/LICENSE"><img src="https://img.shields.io/github/license/ninpl/ninevisor?style=flat&label=%E3%83%A9%E3%82%A4%E3%82%BB%E3%83%B3%E3%82%B9" alt="ライセンス" title="ライセンス"></a>&nbsp;<a href="https://isocpp.org/"><img src="https://img.shields.io/badge/C%2B%2B-14-00599C?logo=cplusplus&logoColor=white&style=flat&label=C%2B%2B" alt="C++" title="C++"></a>&nbsp;<a href="https://cmake.org/cmake/help/latest/"><img src="https://img.shields.io/badge/CMake-3.16%2B-064F8C?logo=cmake&logoColor=white&style=flat&label=CMake" alt="CMake" title="CMake"></a>
<!-- insignias:fin -->
</p>

<pre align="center">
<a href="#configuracion">設定</a> • <a href="#dependencias">依存関係</a> • <a href="#descargar">ダウンロード</a> • <a href="#compilar">ビルド</a> • <a href="#colaboradores">コントリビューター</a> • <a href="#seguridad">セキュリティ</a> • <a href="#licencia">ライセンス</a>
</pre>

<p align="center">
  <!-- idiomas:inicio · node res/automatizacion/generar-barra-idiomas.mjs -->
  <a href="./README.md"><picture><source media="(prefers-color-scheme: dark)" srcset="./res/idiomas/espanol-inactivo-oscuro.svg"><img src="./res/idiomas/espanol-inactivo-claro.svg" alt="Español" height="32"></picture></a>
  <a href="./README.en.md"><picture><source media="(prefers-color-scheme: dark)" srcset="./res/idiomas/ingles-inactivo-oscuro.svg"><img src="./res/idiomas/ingles-inactivo-claro.svg" alt="English" height="32"></picture></a>
  <a href="#nine-visor"><picture><source media="(prefers-color-scheme: dark)" srcset="./res/idiomas/japones-activo-oscuro.svg"><img src="./res/idiomas/japones-activo-claro.svg" alt="日本語" height="32"></picture></a>
  <a href="./README.zh.md"><picture><source media="(prefers-color-scheme: dark)" srcset="./res/idiomas/chino-inactivo-oscuro.svg"><img src="./res/idiomas/chino-inactivo-claro.svg" alt="简体中文" height="32"></picture></a>
<!-- idiomas:fin -->
</p>

<p align="center">
  <img src="./res/fondo.png" width="600" alt="README-Template のビジュアルレイアウト案">
</p>

<p align="center"><em>README-Template のデザインを Nine Visor 向けに調整したものです。アプリのスクリーンショットではありません。</em></p>

## :octocat: <sup><sub>こんにちは！ご覧いただきありがとうございます！</sub></sup>

<img src="./res/info-japones.png" align="right" alt="README-Template の日本語イラスト" width="260">

Nine Visor は Windows、macOS、Linux 向けのデスクトップ画像ビューアです。シンプルなインターフェースで画像に集中でき、メニューやキーボードショートカットからよく使う操作を実行できます。

> [!IMPORTANT]
> Nine Visor は qView をベースにしており、GPL-3.0-or-later ライセンスで配布されています。

<div align="center">

```text
画像を開いて、快適に閲覧
```

</div>

## <a id="configuracion"></a><samp>設定</samp>

メニューからファイルを開くか、ウィンドウにドラッグしてください。左右の矢印キーでフォルダー内の画像を切り替え、右クリックでメニューを表示できます。設定からズーム、回転、反転、アニメーション再生、ショートカットの変更ができます。

## <a id="dependencias"></a><samp>依存関係</samp>

| コンポーネント | 要件 | 用途 |
| :-- | :-- | :-- |
| C++ | C++14 | プロジェクトの言語 |
| CMake | 3.16 以降 | ビルドシステム |
| Qt | Qt 5 または Qt 6 | Core、Gui、Network、Widgets、Svg |
| X11 | Linux の開発用依存関係 | Linux デスクトップとの連携 |

## <a id="descargar"></a><samp>ダウンロード</samp>

[Nine Visor のリリース](https://github.com/ninpl/ninevisor/releases)から公開済みのビルドを入手できます。

## <a id="compilar"></a><samp>ビルド</samp>

```sh
git clone https://github.com/ninpl/ninevisor.git
cd ninevisor
cmake -S . -B build -DBUILD_TESTS=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

テストを省略するには、CMake に `-DBUILD_TESTS=OFF` を指定してください。

## <a id="colaboradores"></a><samp>コントリビューター</samp>

1. リポジトリをフォークします。
2. 変更用のブランチを作成します: `git checkout -b new-feature`。
3. 変更をコミットします: `git commit -am 'Add a feature'`。
4. ブランチをプッシュしてプルリクエストを作成します。

Nine Visor は [ninpl](https://github.com/ninpl) がメンテナンスしています。[コントリビューター一覧](https://github.com/ninpl/ninevisor/graphs/contributors)もご覧ください。

<a href="https://github.com/ninpl/ninevisor/graphs/contributors">
  <img src="https://contrib.rocks/image?repo=ninpl/ninevisor" alt="Nine Visor のコントリビューター">
</a>

## <a id="agradecimientos"></a><samp>謝辞</samp>

| プロジェクト | 貢献 | ライセンス |
| :-- | :-- | :-- |
| [qView](https://github.com/jurplel/qView) | jurplel とコントリビューターが作成した元のコードと着想。 | [GPL-3.0-or-later](https://github.com/jurplel/qView/blob/main/LICENSE) |
| [README-Template](https://github.com/ninpl/README-Template) | このドキュメントのビジュアル構成、リソース、バッジ。 | [MIT](./res/automatizacion/LICENCIA-README-TEMPLATE.txt) |

## <a id="seguridad"></a><samp>セキュリティポリシー</samp>

脆弱性の報告方法は[セキュリティポリシー](./SECURITY.md)をご覧ください。

## <a id="licencia"></a><samp>ライセンス</samp>

Nine Visor は[GNU GPL バージョン 3 以降](./LICENSE)で配布されています。

<pre align="center">
  <a href="https://github.com/ninpl/README-Template/blob/master/LICENSE">MIT</a> • <a href="https://ninpl.com">ninpl.com</a> • <a href="https://github.com/ninpl">@ninpl</a>
</pre>

<pre align="center">
  <a href="#readme-template">ページの先頭へ</a>
</pre>
