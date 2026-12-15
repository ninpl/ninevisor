$arquitectura = $env:arquitecturaCompilacion
$sufijo = if ($arquitectura -eq 'x86') { '32' } elseif ($arquitectura -eq 'arm64') { 'Arm64' } else { '64' }

New-Item -Path "dist\win\NineVisor-Win$sufijo" -ItemType Directory -ea 0
Copy-Item -Path bin\* -Destination "dist\win\NineVisor-Win$sufijo" -Recurse

$argumentosInno = @()
if ($arquitectura -eq 'x86') {
    $argumentosInno += '/dMyArch=x86'
} elseif ($arquitectura -eq 'arm64') {
    $argumentosInno += '/dMyArch=arm64'
}

iscc.exe $argumentosInno "dist\win\NineVisor.iss"
copy dist\win\Output\* bin\
