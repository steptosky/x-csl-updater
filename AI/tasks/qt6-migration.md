# Qt 6 migration complete

- Local builds and GitHub Actions produced Windows x64 ZIP, Linux x86_64 tar.gz and macOS Universal DMG packages. macOS launch was verified on Intel only.
- All platforms use Qt's CMake deployment API. Linux supports X11 and Wayland with system XCB libraries for X11.
- Verified the existing `lupdate` and `lrelease` scripts, language switching, and both embedded and external translations.
