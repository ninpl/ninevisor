#!/usr/bin/env pwsh

# Descarga complementos binarios del repositorio kimageformats-binaries mediante la API de GitHub.

$nombresComplementos = "qtapng", "kimageformats"

$versionQt = [version](qmake -query QT_VERSION)
Write-Host "Versión de Qt detectada: $versionQt"

# Se presupone la disponibilidad de esta versión de Qt y de estos ejecutores.
if ($IsWindows) {
    $nombreEjecutor = "windows-2022"
} elseif ($IsMacOS) {
    $nombreEjecutor = $versionQt -lt [version]'6.5.3' ? "macos-13" : "macos-14"
} else {
    $nombreEjecutor = "ubuntu-20.04"
}

$urlBaseBinarios = "https://github.com/jurplel/kimageformats-binaries/releases/download/cont"

if ($nombresComplementos.count -eq 0) {
    Write-Host "La lista de complementos está vacía."
}

foreach ($nombreComplemento in $nombresComplementos) {
    $sufijoArquitecturaQt = $env:arquitecturaQt ? "-$env:arquitecturaQt" : ''
    $nombreArtefacto = "$nombreComplemento-$nombreEjecutor-$versionQt$sufijoArquitecturaQt.zip"
    $urlDescarga = "$urlBaseBinarios/$nombreArtefacto"

    Write-Host "Descargando $urlDescarga"
    Invoke-WebRequest -URI $urlDescarga -OutFile $nombreArtefacto
    Expand-Archive $nombreArtefacto -DestinationPath $nombreComplemento
    Remove-Item $nombreArtefacto
}

if ($IsWindows) {
    $carpetaBibliotecas = "bin"
    $carpetaFormatosImagen = "bin/imageformats"
} elseif ($IsMacOS) {
    $carpetaBibliotecas = "bin/NineVisor.app/Contents/Frameworks"
    $carpetaFormatosImagen = "bin/NineVisor.app/Contents/PlugIns/imageformats"
} else {
    $carpetaBibliotecas = "bin/appdir/usr/lib"
    $carpetaFormatosImagen = "bin/appdir/usr/plugins/imageformats"
}

New-Item -Type Directory -Path "$carpetaBibliotecas" -Force
New-Item -Type Directory -Path "$carpetaFormatosImagen" -Force

function MoverBibliotecas($categoria, $carpetaDestino, $archivos) {
    foreach ($archivo in $archivos) {
        Write-Host "${categoria}: $($archivo.Name)"
        Move-Item -Path $archivo.FullName -Destination $carpetaDestino
    }
}

# Distribuir QtApng.
if ($nombresComplementos -contains 'qtapng') {
    Write-Host "`nDistribuyendo QtApng:"
    MoverBibliotecas 'formatos-imagen' $carpetaFormatosImagen (Get-ChildItem "qtapng/QtApng/output")
}

# Distribuir KImageFormats.
if ($nombresComplementos -contains 'kimageformats') {
    Write-Host "`nDistribuyendo KImageFormats:"
    MoverBibliotecas 'formatos-imagen' $carpetaFormatosImagen (Get-ChildItem "kimageformats/kimageformats/output" -Filter "kimg_*")
    MoverBibliotecas 'frameworks' $carpetaBibliotecas (Get-ChildItem "kimageformats/kimageformats/output")
}

Write-Host ''
