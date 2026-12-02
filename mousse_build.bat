@echo off
setlocal enabledelayedexpansion

set "project_folder=%~dp0"
set "build_folder=%project_folder%build"
set "llvm_lib_folder=C:\Program Files\LLVM\lib\clang\22\lib\windows"

set "warning_flags=-Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wundef -Werror"
set "compile_flags=-std=c++23 -g -O0 -DUNICODE -D_UNICODE -DWIN32_LEAN_AND_MEAN -DNOMINMAX -fmacro-prefix-map=%project_folder%src\="

rem ASan is opt-in (mousse_build.bat asan), it replaces operator new and disables the memory tracker
set "sanitizer_flags="
set "use_asan=0"
if /I "%~1"=="asan" set "use_asan=1"
if "%use_asan%"=="1" set "sanitizer_flags=-fsanitize=address,undefined"

taskkill /F /IM mousse.exe >nul 2>&1

if not exist "%build_folder%" mkdir "%build_folder%"
if "%use_asan%"=="1" copy /Y "%llvm_lib_folder%\clang_rt.asan_dynamic-x86_64.dll" "%build_folder%\" >nul

set "sources="
for /r "%project_folder%src" %%f in (*.cpp) do (
    set "source_path=%%f"
    rem Wayland/Linux code must not be built on Windows
    if "!source_path:\platform\backends\linux\=!"=="!source_path!" set sources=!sources! "%%f"
)

clang++ %compile_flags% %warning_flags% %sanitizer_flags% ^
    -I"%project_folder%src" ^
    %sources% ^
    -luser32 ^
    -o "%build_folder%\mousse.exe"

if errorlevel 1 (
    echo Build failed.
    exit /b 1
)

echo Build succeeded.
