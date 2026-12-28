# Building X-CSL-Updater

## Requirements

- Git, CMake 3.31 or newer, a C++17 compiler and Qt 6.10.3 with Widgets and Network.
- Windows: Visual Studio 2022 with C++ tools and the Windows SDK, Qt `msvc2022_64`.
- Linux: GCC/G++, Make, Qt `gcc_64` with the Wayland platform plugin and the [Qt X11 dependencies](https://doc.qt.io/qt-6.10/linux-requirements.html), including `libxcb-cursor0` on Ubuntu.
- macOS: Xcode 15 or newer with the macOS 14 SDK or newer, Make, and the [Qt 6.10.3 universal macOS kit](https://doc.qt.io/qt-6.10/macos.html#architectures) for Intel and Apple Silicon. The deployment target is macOS 13.0.

Run commands from the repository root and adjust the Qt paths to your installation.

## Build

### Windows

```text
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DQT_PATH="C:/Qt/6.10.3/msvc2022_64" -DCMAKE_INSTALL_PREFIX=Package
cmake --build build --config Release --target X-CSL-Updater
```

### Linux (terminal)

```sh
export QT_PATH="$HOME/Qt/6.10.3/gcc_64"
cmake -S . -B build -G "Unix Makefiles" -DQT_PATH="$QT_PATH" -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=Package
cmake --build build --target X-CSL-Updater --parallel "$(nproc)"
```

### macOS Universal (terminal)

```sh
export QT_PATH="$HOME/Qt/6.10.3/macos"
cmake -S . -B build -G "Unix Makefiles" -DQT_PATH="$QT_PATH" \
    -DCMAKE_OSX_ARCHITECTURES="x86_64;arm64" -DCMAKE_OSX_DEPLOYMENT_TARGET=13.0 \
    -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=Package
cmake --build build --target X-CSL-Updater --parallel "$(sysctl -n hw.logicalcpu)"
```

For Debug: use `--config Debug` on Windows or configure with `-DCMAKE_BUILD_TYPE=Debug` on Linux/macOS.

## Package a Release build

All platforms use [Qt's CMake deployment API](https://doc.qt.io/qt-6.10/qt-generate-deploy-app-script.html). macOS also requires `create-dmg` on `PATH`.

After building Release, run:

```sh
cmake --install build --config Release
```

Creates packages in `Package/Packaged/`. Installation is Release-only and clears `Package/Deployed/` and `Package/Packaged/` by default.

On Linux, extract the tar.gz and run `./X-CSL-Updater` from the extracted directory. The executable finds Qt in `lib/` and the X11 and Wayland plugins in `plugins/`. X11 requires the system XCB libraries, including `libxcb-cursor.so.0`.
The Linux x86_64 release built on Ubuntu 22.04 requires glibc 2.34 or newer and a libstdc++ providing `GLIBCXX_3.4.29` and `CXXABI_1.3.13`.

Or configure, rebuild, and package using a script:

- Windows: `.\win-build-release.bat`
- Linux: `bash unix-build-release.sh`
- macOS: `bash mac-build-release.sh`

Scripts use `QT_PATH`, falling back to `qt-paths.json`.

On macOS, the release script builds one Universal `.app` and packages it in a DMG.
Qt's `macdeployqt` signs the bundle ad hoc without a developer certificate. The app is not notarized.
Check the deployed executable and bundle signature with:

```sh
lipo -archs Package/Deployed/X-CSL-Updater.app/Contents/MacOS/X-CSL-Updater
codesign --verify --all-architectures --deep --strict Package/Deployed/X-CSL-Updater.app
```

`lipo` should list both `x86_64` and `arm64`. A successful `codesign` check returns zero.
