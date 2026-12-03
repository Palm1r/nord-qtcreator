# Nord theme for Qt Creator

[![Build plugin](https://github.com/Palm1r/nord-qtcreator/actions/workflows/build_cmake.yml/badge.svg)](https://github.com/Palm1r/nord-qtcreator/actions/workflows/build_cmake.yml)
![GitHub Downloads (all assets, all releases)](https://img.shields.io/github/downloads/Palm1r/nord-qtcreator/total?color=41%2C173%2C71&label=downloads)

An arctic, north-bluish theme and editor color scheme for [Qt Creator](https://www.qt.io/product/development-tools),
built on the [Nord](https://www.nordtheme.com) color palette.

The plugin installs four UI themes and two editor color schemes:

- **Nord** (`nord.creatortheme`) — the dark theme: Polar Night backgrounds,
  Snow Storm text, Frost/Aurora accents, official Nord terminal scheme.
- **Nord Light** (`nord-light.creatortheme`) — the bright variant: Snow Storm
  backgrounds, Polar Night text, accents darkened for readability.
- **Nord Fusion** / **Nord Light Fusion** — the same colors rendered with Qt's
  Fusion widget style;
- **Nord** (`nord.xml`) and **Nord Light** (`nord-light.xml`) editor color
  schemes — syntax highlighting following the official Nord port conventions:
  keywords in Frost blue, strings in Aurora green, numbers in Aurora purple.
  The matching scheme is applied automatically when you select a Nord theme.

The plugin never changes your settings: it only installs the files and leaves
enabling the theme up to you.

<img width="100%" alt="Nord theme in Qt Creator" src="https://github.com/user-attachments/assets/306af5f4-fdf4-482c-8ed4-206c12962901" />
<p align="center">
  <img width="32.5%" alt="Nord theme in Qt Creator" src="https://github.com/user-attachments/assets/a8e4a317-3e68-492e-9946-3c46dfacb925" />
  <img width="32.5%" alt="Nord theme in Qt Creator" src="https://github.com/user-attachments/assets/ad10bebc-f41e-43a4-bcdc-66bceff38272" />
  <img width="32.5%" alt="Nord theme in Qt Creator" src="https://github.com/user-attachments/assets/8cfb3bfb-b806-4094-bcb1-0d13e31cfc03" />
</p>

## Installation

The released plugin is built for **Qt Creator 21.x**. A Qt Creator plugin only
loads in the major version it was built against, so use a release that matches
your Qt Creator.

### As a plugin (recommended)

1. Download the archive for your platform from the
   [latest release](https://github.com/Palm1r/nord-qtcreator/releases).
2. In Qt Creator, open **Preferences > Extensions** (in Qt Creator 20 and
   earlier: the separate **Extensions** mode), or
   **Help > About Plugins… > Install Plugin…**, and install the downloaded
   archive.
3. Restart Qt Creator, then select the theme (see [Enabling the theme](#enabling-the-theme)).

### Manually (no plugin needed)

Copy the two files from [themes/](themes/) into your Qt Creator user resource
directory:

| OS      | Destination |
|---------|-------------|
| Linux   | `~/.config/QtProject/qtcreator/` |
| macOS   | `~/.config/QtProject/qtcreator/` |
| Windows | `%APPDATA%\QtProject\qtcreator\` |

- `themes/*.creatortheme` → `<destination>/themes/`
- `themes/*.xml` → `<destination>/styles/`

Create the `themes/` and `styles/` subdirectories if they do not exist yet.

## Enabling the theme

1. **Preferences > Environment > Interface**: select one of the Nord themes as
   *Theme*.
2. Restart Qt Creator when asked.
3. The matching editor scheme is applied automatically with the theme. To set it
   manually: **Preferences > Text Editor > Font & Colors**, select **Nord**.

## Building from source

Requires a Qt Creator development package (or build) and a matching Qt —
currently Qt Creator 21.0.0 with Qt 6.12.x, which is what the CI builds against.

```sh
cmake -DCMAKE_PREFIX_PATH=<path_to_qtcreator_dev_package> -B build -S .
cmake --build build
```

Or with CMake presets: create a `CMakeUserPresets.json` that inherits the
`default` preset and sets `CMAKE_PREFIX_PATH` to your Qt Creator dev package,
then run `cmake --preset <your-preset> && cmake --build --preset <your-preset>`.

To try the plugin in place, build the `RunQtCreator` target: it starts
Qt Creator with `-pluginpath` pointing at the freshly built plugin.

## Credits

- [Nord](https://www.nordtheme.com) color palette — © Sven Greb, MIT license.
- Plugin structure inspired by
  [qt-creator-onedark-pro](https://github.com/cristianadam/qt-creator-onedark-pro).

## License

[MIT](LICENSE)
