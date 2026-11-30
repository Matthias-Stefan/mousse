@echo off
setlocal enabledelayedexpansion

set "project_folder=%~dp0"
set "build_folder=%project_folder%build"
set "llvm_lib_folder=C:\Program Files\LLVM\lib\clang\22\lib\windows"

set "warning_flags=-Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wundef -Werror"
set "sanitizer_flags=-fsanitize=address,undefined"
set "compile_flags=-std=c++23 -g -fmacro-prefix-map="%project_folder%src\=""

taskkill /F /IM mousse.exe >nul 2>&1

if not exist "%build_folder%" mkdir "%build_folder%"
copy /Y "%llvm_lib_folder%\clang_rt.asan_dynamic-x86_64.dll" "%build_folder%\" >nul

set "sources="
for /r "%project_folder%src" %%f in (*.cpp) do set sources=!sources! "%%f"

clang++ %compile_flags% %warning_flags% %sanitizer_flags% ^
    -I"%project_folder%src" ^
    %sources% ^
    -o "%build_folder%\mousse.exe"

if errorlevel 1 (
    echo Build failed.
    exit /b 1
)

echo Build succeeded.
