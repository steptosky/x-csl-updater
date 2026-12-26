# Qt 6 migration

**Stage 5 of 6 · GitHub Actions** · `feature/qt6`

Stages 1–4 are complete. Local builds produced a Windows x64 ZIP, a Linux x86_64 tar.gz and a macOS Universal DMG with Qt 6.10.3, C++17 and CMake 3.31+. The macOS app ran on Intel.

## 5. GitHub Actions

- [x] Update the shared workflow and check all four workflows with actionlint. Keep manual triggers and verify macOS architectures and signatures during packaging.
- [ ] After approval, run `Build+Package[+Upload]` from `feature/qt6` with artifact upload enabled. Record the run link, tool versions and results. Do not create a release.
- [ ] Review all three packages. Check native arm64 launch, startup without Qt installed and Gatekeeper on a downloaded DMG.

## 6. Final review

- [ ] Check build and user documentation, Qt source and license notices, OS requirements and obsolete Qt 5 or VS 2019 references.
- [ ] Discuss dark mode and readability, then review translations including dynamic messages and menus.
- [ ] Review the final diff and remaining limitations before closing the migration.

Keep this public note in English. Omit machine details, personal paths, access information and local logs.
