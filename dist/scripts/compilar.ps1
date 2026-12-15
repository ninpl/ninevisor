#!/usr/bin/env pwsh

param
(
    $Prefijo = "/usr"
)

$versionQt = [version](qmake -query QT_VERSION)
Write-Host "Versión de Qt detectada: $versionQt"

if ($IsWindows) {
    dist/scripts/configurar-vs.ps1
} elseif ($IsMacOS) {
    # CMake usa por defecto la versión de macOS del equipo como destino de despliegue. Fijamos
    # la versión compatible con Qt para mantener la compatibilidad con versiones anteriores.
    $env:MACOSX_DEPLOYMENT_TARGET = (Select-String -Path (Join-Path $env:QT_ROOT_DIR 'mkspecs/qconfig.pri'), (Join-Path $env:QT_ROOT_DIR 'mkspecs/common/macx.conf') -Pattern '^\s*QMAKE_MACOSX_DEPLOYMENT_TARGET\s*=\s*(.+?)\s*$').Matches[0].Groups[1].Value
}

# Preparar los argumentos de CMake.
$argumentosCmake = @(
    "-DCMAKE_BUILD_TYPE=Release",
    "-DCMAKE_INSTALL_PREFIX=$Prefijo"
)

if ($env:definicionesNocturnas) {
    $argumentosCmake += "-D$($env:definicionesNocturnas)"
}

if ($IsMacOS) {
    if ($env:arquitecturaCompilacion -eq 'Universal') {
        $argumentosCmake += "-DCMAKE_OSX_ARCHITECTURES=x86_64;arm64"
    } elseif ($env:arquitecturaCompilacion -eq 'Arm64') {
        $argumentosCmake += "-DCMAKE_OSX_ARCHITECTURES=arm64"
    } elseif ($env:arquitecturaCompilacion -eq 'X64') {
        $argumentosCmake += "-DCMAKE_OSX_ARCHITECTURES=x86_64"
    }
} elseif ($IsWindows) {
    # Solución temporal para https://developercommunity.visualstudio.com/t/10664660
    $cmakeArgs += '-DCMAKE_CXX_FLAGS=-D_DISABLE_CONSTEXPR_MUTEX_CONSTRUCTOR'
    if ($env:arquitecturaCompilacion -eq 'X86') {
        $argumentosCmake += "-A Win32"
    } elseif ($env:arquitecturaCompilacion -eq 'Arm64') {
        $argumentosCmake += "-A ARM64"
    }
}

# Crear el directorio de compilación, configurar y compilar.
New-Item -ItemType Directory -Force -Path build
Push-Location build
try {
    cmake $argumentosCmake ..
    cmake --build . --config Release --parallel
} finally {
    Pop-Location
}

# Copiar el artefacto al directorio bin para los scripts de distribución.
New-Item -ItemType Directory -Force -Path bin
if ($IsWindows) {
    # El generador de MSVC puede guardar el ejecutable en una carpeta de configuración.
    $rutaEjecutable = "build/Release/NineVisor.exe"
    if (-not (Test-Path $rutaEjecutable)) {
        $rutaEjecutable = "build/NineVisor.exe"
    }
    Copy-Item -Path $rutaEjecutable -Destination "bin/NineVisor.exe" -Force
} elseif ($IsMacOS) {
    Copy-Item -Path "build/NineVisor.app" -Destination "bin/NineVisor.app" -Recurse -Force
} else {
    Copy-Item -Path "build/ninevisor" -Destination "bin/ninevisor" -Force
}
