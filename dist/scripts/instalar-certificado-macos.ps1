#!/usr/bin/env pwsh

using namespace System.Security.Cryptography.X509Certificates

if ($env:APPLE_DEVID_APP_CERT_DATA) {
    $rutaCertificado = Join-Path $env:RUNNER_TEMP 'codesign.p12'
    $rutaLlavero = Join-Path $env:RUNNER_TEMP 'codesign.keychain-db'
    $claveLlavero = [Guid]::NewGuid().ToString()

    [IO.File]::WriteAllBytes($rutaCertificado, [Convert]::FromBase64String($env:APPLE_DEVID_APP_CERT_DATA))

    & security create-keychain -p $claveLlavero $rutaLlavero
    & security unlock-keychain -p $claveLlavero $rutaLlavero
    & security import $rutaCertificado -P $env:APPLE_DEVID_APP_CERT_PASS -A -t cert -f pkcs12 -k $rutaLlavero
    & security set-key-partition-list -S apple-tool:,apple: -s -k $claveLlavero $rutaLlavero
    & security list-keychains -d user -s $rutaLlavero

    $certificado = New-Object X509Certificate2($rutaCertificado, $env:APPLE_DEVID_APP_CERT_PASS)
    $nombreCertificado = $certificado.GetNameInfo([X509NameType]::SimpleName, $false)
}
else {
    $nombreCertificado = '-'
}

[Environment]::SetEnvironmentVariable('NOMBRE_CERTIFICADO_FIRMA', $nombreCertificado)
