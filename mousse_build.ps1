#Requires -Version 7
param([string]$Mode = "")

$projectFolder = $PSScriptRoot
$sourceFolder = Join-Path $projectFolder "src"
$buildFolder = Join-Path $projectFolder "build"
$objectFolder = Join-Path $buildFolder "objects"
$llvmLibFolder = "C:\Program Files\LLVM\lib\clang\22\lib\windows"

$warningFlags = @("-Wall", "-Wextra", "-Wpedantic", "-Wshadow", "-Wconversion", "-Wundef", "-Werror")
$compileFlags = @(
    "-std=c++23", "-g", "-O0",
    "-DUNICODE", "-D_UNICODE", "-DWIN32_LEAN_AND_MEAN", "-DNOMINMAX",
    "-fmacro-prefix-map=$sourceFolder\=",
    "-I$sourceFolder"
)

# ASan is opt-in (mousse_build.ps1 asan), it replaces operator new and disables the memory tracker
$useAsan = $Mode -ieq "asan"
$sanitizerFlags = @()
if ($useAsan) {
    $sanitizerFlags = @("-fsanitize=address,undefined")
}

Stop-Process -Name mousse -Force -ErrorAction SilentlyContinue

Remove-Item $objectFolder -Recurse -Force -ErrorAction SilentlyContinue
New-Item -ItemType Directory -Force $objectFolder | Out-Null

if ($useAsan) {
    Copy-Item "$llvmLibFolder\clang_rt.asan_dynamic-x86_64.dll" $buildFolder -Force
}

# Wayland/Linux code must not be built on Windows
$sources = Get-ChildItem $sourceFolder -Recurse -Filter *.cpp |
    Where-Object { $_.FullName -notlike "*\platform\backends\linux\*" }

$allFlags = $compileFlags + $warningFlags + $sanitizerFlags

# Compile every source in its own process, one per core
$failed = $sources | ForEach-Object -ThrottleLimit ([Environment]::ProcessorCount) -Parallel {
    $flags = $using:allFlags
    $relativeSource = $_.FullName.Substring(($using:sourceFolder).Length + 1)
    $object = Join-Path $using:objectFolder (($relativeSource -replace '[\\/]', '__') + ".obj")

    Write-Host "Compiling $relativeSource"
    & clang++ -c @flags $_.FullName -o $object | Out-Host
    if ($LASTEXITCODE -ne 0) {
        Write-Output $relativeSource
    }
}

if ($failed) {
    Write-Host "Build failed."
    exit 1
}

$objects = Get-ChildItem $objectFolder -Filter *.obj | ForEach-Object FullName
& clang++ @sanitizerFlags @objects -luser32 -o (Join-Path $buildFolder "mousse.exe")
if ($LASTEXITCODE -ne 0) {
    Write-Host "Build failed."
    exit 1
}

Write-Host "Build succeeded."
