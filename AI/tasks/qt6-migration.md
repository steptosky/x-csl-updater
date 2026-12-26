# Qt 6 migration

**Stage 5 of 6 · GitHub Actions** · `feature/qt6`

Stages 1–4 are complete. Local builds produced a Windows x64 ZIP, a Linux x86_64 tar.gz and a macOS Universal DMG with Qt 6.10.3, C++17 and CMake 3.31+. The macOS app ran on Intel.

## 5. GitHub Actions

- [x] Update the shared workflow and check all four workflows with actionlint. Keep manual triggers and verify macOS architectures and signatures during packaging.
- [x] [Build+Package[+Upload] run 51954809942](https://github.com/steptosky/x-csl-updater/actions/runs/51954809942) passed at `4987841` with Qt 6.10.3, MSVC 19.44, GCC 11.4 and Apple Clang 17. Runner images listed CMake 3.31.6 on Windows and Linux and 4.5.1 on macOS. No release was created.
- [x] Download and check all three archives and their contents. The macOS executable passed the Universal check and the bundle passed signature verification.
- [x] Update checkout to v7, upload-artifact to v7, download-artifact to v8 and action-gh-release to v3. Local tests with simulated GitHub services verified all four draft assets, both prerelease settings and missing-file failures.
- [ ] After push, rerun Build+Package[+Upload] with uploads enabled. Check for Node.js warnings and confirm direct ZIP, tar.gz and DMG downloads.
- [ ] Manually check native arm64 launch, startup without Qt installed and Gatekeeper on a downloaded DMG.

## 6. Final review

- [ ] Check build and user documentation, Qt source and license notices, OS requirements and obsolete Qt 5 or VS 2019 references.
- [ ] Discuss dark mode and readability, then review translations including dynamic messages and menus.
- [ ] Review the final diff and remaining limitations before closing the migration.

Keep this public note in English. Omit machine details, personal paths, access information and local logs.
