param
(
    $VersionNocturna = ""
)

$versionQt = [version](qmake -query QT_VERSION)
Write-Host "Versión de Qt detectada: $versionQt"

if ($env:arquitecturaCompilacion -ne 'Arm64') {
    # Descargar y extraer OpenSSL.
    if ($versionQt -lt [version]'6.5') {
        $urlDescargaOpenSsl = "https://download.firedaemon.com/FireDaemon-OpenSSL/openssl-1.1.1w.zip"
        $subcarpetaOpenSsl = "openssl-1.1\"
        $versionArchivoOpenSsl = "1_1"
    } else {
        $urlDescargaOpenSsl = "https://download.firedaemon.com/FireDaemon-OpenSSL/openssl-3.5.4.zip"
        $subcarpetaOpenSsl = ""
        $versionArchivoOpenSsl = "3"
    }
    Write-Host "Descargando $urlDescargaOpenSsl"
    $ProgressPreference = 'SilentlyContinue'
    Invoke-WebRequest -Uri $urlDescargaOpenSsl -OutFile openssl.zip
    7z x -y openssl.zip -o"openssl"

    # Instalar los binarios correspondientes a la arquitectura.
    if ($env:arquitecturaCompilacion -eq 'X86') {
        copy "openssl\${subcarpetaOpenSsl}x86\bin\libssl-$versionArchivoOpenSsl.dll" bin
        copy "openssl\${subcarpetaOpenSsl}x86\bin\libcrypto-$versionArchivoOpenSsl.dll" bin
    } else {
        copy "openssl\${subcarpetaOpenSsl}x64\bin\libssl-$versionArchivoOpenSsl-x64.dll" bin
        copy "openssl\${subcarpetaOpenSsl}x64\bin\libcrypto-$versionArchivoOpenSsl-x64.dll" bin
    }
}

# Ejecutar windeployqt.
$compilacionCruzada = $env:arquitecturaCompilacion -eq 'Arm64'
$desplegarQtWindows = $compilacionCruzada ? "$(qmake -query QT_HOST_PREFIX)\bin\windeployqt" : "windeployqt"
$argumentoRutasQt = $compilacionCruzada ? "--qtpaths=$env:QT_ROOT_DIR\bin\qtpaths.bat" : $null
$argumentoOpenSsl = $versionQt -ge [version]'6.8' ? "--force-openssl" : $null
& $desplegarQtWindows $argumentoRutasQt $argumentoOpenSsl --no-compiler-runtime "bin\NineVisor.exe"

$carpetaFormatosImagen = "bin\imageformats"
if ((Test-Path "$carpetaFormatosImagen\kimg_tga.dll") -and (Test-Path "$carpetaFormatosImagen\qtga.dll")) {
    # Preferir el complemento TGA de kimageformats, que admite más formatos.
    Write-Output "Eliminando el complemento TGA duplicado"
    Remove-Item "$carpetaFormatosImagen\qtga.dll"
}

if ($VersionNocturna -eq '') {
    # Crear el instalador normal si no se indicó una versión nocturna.
    & "dist/scripts/crear-instalador-windows.ps1"
} else {
    # Renombrar el ejecutable de la compilación nocturna.
    mv bin\NineVisor.exe "bin\NineVisor-nocturna-$VersionNocturna.exe"
}
