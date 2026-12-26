@echo off

set "SCRIPT_DIR=%~dp0"
set "SCRIPT_DIR=%SCRIPT_DIR:\=/%"

call "%SCRIPT_DIR%setup-qt-env.bat" || goto :eof
echo QT_PATH=%QT_PATH%

set SLN_VERSION="Visual Studio 17 2022"

set PROJ_DIR=build

rem configure
cmake -S . -B %PROJ_DIR% -G %SLN_VERSION% -A x64 ^
        "-DQT_PATH=%QT_PATH%" ^
        -DCMAKE_BUILD_TYPE=Release ^
        -DCMAKE_INSTALL_PREFIX=Package ^
        -DCLEANUP_INSTALL_FIRST=ON || exit /b 1

rem build
cmake --build %PROJ_DIR% --clean-first --config Release || exit /b 1

rem install
cmake --build %PROJ_DIR% --target INSTALL --config Release || exit /b 1

pause
