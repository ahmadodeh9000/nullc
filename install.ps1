# nullC installer for Windows (PowerShell)
#
#   irm https://raw.githubusercontent.com/ahmadodeh9000/nullc/master/install.ps1 | iex
#
# or, inside a clone of the repo:   powershell -ExecutionPolicy Bypass -File install.ps1
# remove it again:                  powershell -ExecutionPolicy Bypass -File install.ps1 uninstall

$ErrorActionPreference = 'Stop'
$Repo = 'https://raw.githubusercontent.com/ahmadodeh9000/nullc/master'
$Dest = Join-Path $env:LOCALAPPDATA 'nullc'

function Say($msg)  { Write-Host "==> $msg" -ForegroundColor Green }
function Fail($msg) { throw "nullc install: $msg" }   # throw, not exit: exit would close a window that ran  irm | iex

function Add-UserPath($dir) {
    $p = [Environment]::GetEnvironmentVariable('Path', 'User')
    if (-not $p) { $p = '' }
    if (($p -split ';') -notcontains $dir) {
        [Environment]::SetEnvironmentVariable('Path', ($p.TrimEnd(';') + ';' + $dir).TrimStart(';'), 'User')
    }
    if (($env:Path -split ';') -notcontains $dir) { $env:Path = "$env:Path;$dir" }
}

function Refresh-Path {
    $env:Path = [Environment]::GetEnvironmentVariable('Path', 'Machine') + ';' +
                [Environment]::GetEnvironmentVariable('Path', 'User')
}

if ($args.Count -gt 0 -and $args[0] -eq 'uninstall') {
    if (Test-Path $Dest) { Remove-Item -Recurse -Force $Dest }
    $p = [Environment]::GetEnvironmentVariable('Path', 'User')
    if ($p) {
        $p = (($p -split ';') | Where-Object { $_ -and $_ -ne $Dest }) -join ';'
        [Environment]::SetEnvironmentVariable('Path', $p, 'User')
    }
    Say 'nullc removed'
    return
}

# 1. clang: nullC needs it to build programs.
#    LLVM-MinGW is a complete clang that works without Visual Studio.
if (-not (Get-Command clang -ErrorAction SilentlyContinue)) {
    if (-not (Get-Command winget -ErrorAction SilentlyContinue)) {
        Fail 'clang is missing, and winget is not available to install it. Install LLVM-MinGW from https://github.com/mstorsjo/llvm-mingw/releases and run this again.'
    }
    Say 'clang is missing, installing LLVM-MinGW with winget...'
    Say 'this is a big one-time download (a few minutes); nullC itself takes seconds after this'
    winget install --id MartinStorsjo.LLVM-MinGW.UCRT -e --accept-source-agreements --accept-package-agreements
    Refresh-Path
    if (-not (Get-Command clang -ErrorAction SilentlyContinue)) {
        Fail 'clang was installed, but this window cannot see it yet. Open a new terminal and run the installer again.'
    }
}

# 2. the source: use this folder if it has main.c, otherwise download it
if ((Test-Path 'main.c') -and (Test-Path 'lib\std.nc')) {
    $Src = (Get-Location).Path
    $Temp = $null
} else {
    $Temp = Join-Path ([IO.Path]::GetTempPath()) ('nullc-' + [Guid]::NewGuid())
    $Src = $Temp
    New-Item -ItemType Directory -Force -Path (Join-Path $Src 'lib') | Out-Null
    Say 'downloading nullC...'
    Invoke-WebRequest "$Repo/main.c"     -OutFile (Join-Path $Src 'main.c')     -UseBasicParsing
    Invoke-WebRequest "$Repo/lib/std.nc" -OutFile (Join-Path $Src 'lib\std.nc') -UseBasicParsing
}

# 3. build and install
Say 'building nullc...'
New-Item -ItemType Directory -Force -Path (Join-Path $Dest 'lib') | Out-Null
& clang -O2 -o (Join-Path $Dest 'nullc.exe') (Join-Path $Src 'main.c')
if ($LASTEXITCODE -ne 0) { Fail 'building nullc failed' }
Copy-Item (Join-Path $Src 'lib\*.nc') (Join-Path $Dest 'lib') -Force
if ($Temp) { Remove-Item -Recurse -Force $Temp }
Say "installed $Dest\nullc.exe"

# 4. editor support: install the nullC extension into every VS Code-style editor found
#    (skip with $env:NULLC_NO_EDITOR = 1)
if (-not $env:NULLC_NO_EDITOR) {
    $editors = @('code', 'codium', 'cursor', 'windsurf') | Where-Object { Get-Command $_ -ErrorAction SilentlyContinue }
    if ($editors) {
        $local = if ($Temp) { $null } else { Join-Path $Src 'editors\nullc.vsix' }
        if ($local -and (Test-Path $local)) {
            $vsix = $local
        } else {
            $vsix = Join-Path ([IO.Path]::GetTempPath()) 'nullc.vsix'
            try { Invoke-WebRequest "$Repo/editors/nullc.vsix" -OutFile $vsix -UseBasicParsing } catch { $vsix = $null }
        }
        if ($vsix) {
            foreach ($ed in $editors) {
                & $ed --install-extension $vsix --force *> $null
                if ($LASTEXITCODE -eq 0) { Say "installed the nullC extension for $ed" }
            }
        }
    }
}

# 5. put it on PATH
Add-UserPath $Dest
Say 'done! open a new terminal, then try:  nullc run hello.nc'