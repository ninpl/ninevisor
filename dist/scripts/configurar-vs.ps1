using namespace System.Runtime.InteropServices

if ([RuntimeInformation]::OSArchitecture -ne [Architecture]::X64) {
    throw 'La arquitectura del equipo no es compatible.'
}

$arquitectura =
    $env:arquitecturaCompilacion -eq 'X86' ? 'x64_x86' :
    $env:arquitecturaCompilacion -eq 'Arm64' ? 'x64_arm64' :
    'x64'
$rutaVs = Resolve-Path "${env:ProgramFiles}\Microsoft Visual Studio\*\*\VC\Auxiliary\Build" | Select-Object -ExpandProperty Path

cmd.exe /c "call `"$rutaVs\vcvarsall.bat`" $arquitectura && set > %temp%\vcvars.txt"

$exclusiones = @('VCPKG_ROOT') # Solución temporal para https://developercommunity.visualstudio.com/t/VCPKG_ROOT-is-being-overwritten-by-the-D/10430650
Get-Content "$env:temp\vcvars.txt" | ForEach-Object {
    if ($_ -match "^(.*?)=(.*)$" -and $matches[1] -notin $exclusiones) {
        [Environment]::SetEnvironmentVariable($matches[1], $matches[2])
    }
}
