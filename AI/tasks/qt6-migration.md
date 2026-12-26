# Qt 6 migration

**Stage 6 of 6 · Final review** · `feature/qt6`

Stages 1–4 are complete. Local builds produced a Windows x64 ZIP, a Linux x86_64 tar.gz and a macOS Universal DMG with Qt 6.10.3, C++17 and CMake 3.31+. The macOS app ran on Intel.

## 5. GitHub Actions

- [x] Update the shared workflow and check all four workflows with actionlint. Keep manual triggers and verify macOS architectures and signatures during packaging.
- [x] Update checkout to v7, upload-artifact to v7, download-artifact to v8 and action-gh-release to v3.
- [x] [Make Draft Release](https://github.com/steptosky/x-csl-updater/actions/runs/51957121765) passed at `c81aced`. Verified direct ZIP, tar.gz and DMG downloads against their SHA-256 digests. Workflow logs confirmed all three packages and `changeLog.txt` uploaded to an unpublished draft. No tag was created.
- [x] No Node.js 20 warnings in either run. Windows and Linux passed the [packaging run](https://github.com/steptosky/x-csl-updater/actions/runs/51957052796) and both downloads matched their digests. The run was canceled while macOS was queued. The same macOS job passed in the draft workflow.
- [ ] Manually check native arm64 launch, startup without Qt installed and Gatekeeper on a downloaded DMG.

## 6. Final review

- [x] Check build and user documentation, OS requirements and the license files in all three packages.
- [x] Add OS requirements to both user guides. Update Qt 6.10.3 source links and notices using all three Qt kits and ICU 73.2. Verify the packaged documents in a local Windows ZIP.
- [x] Verify the existing lupdate and lrelease scripts with Qt 6.10.3. All 103 translations survived. Tested language switching, external QM overrides and embedded resource updates.
- [ ] Review the final diff and remaining limitations before closing the migration.

Translation content and dark mode are outside this migration.

Keep this public note in English. Omit machine details, personal paths, access information and local logs.
