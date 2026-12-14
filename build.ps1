param([string]$Zig = 'zig')

$ErrorActionPreference = 'Stop'
Push-Location $PSScriptRoot
try {
    $lib = (& $Zig env | ConvertFrom-Json).lib_dir
    $headers = Join-Path $lib 'libc\include\any-windows-any'
    & $Zig cc -target x86_64-windows-gnu -std=c11 -Oz -Wall -Wextra -Werror -s -nostdlib `
        -isystem $headers '-Wl,--subsystem,windows' `
        '-Wl,--entry,WinMainCRTStartup' AutoMoon.c AutoMoon.rc -o AutoMoon.exe `
        -lkernel32 -luser32 -lshell32 -ladvapi32
    if ($LASTEXITCODE) { throw "Build failed ($LASTEXITCODE)" }
    Get-Item -LiteralPath .\AutoMoon.exe | Select-Object FullName, Length
} finally {
    Pop-Location
}
