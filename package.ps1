<#
.SYNOPSIS
  Package the Release build as an MO2-installable .7z (SKSE\Plugins\... at archive root).
.EXAMPLE
  .\package.ps1 -Name UCC-test2
#>
param(
    [Parameter(Mandatory)] [string] $Name,
    [string] $OutDir = (Join-Path $PSScriptRoot '..\dist'),
    [string] $SevenZip = (Join-Path $PSScriptRoot '..\tools\7zr.exe')
)
$ErrorActionPreference = 'Stop'
$dll = Join-Path $PSScriptRoot 'x64\Release\000_UltimateConversationCamera.dll'
if (-not (Test-Path $dll)) { throw 'Build first (build.ps1).' }

$stage = Join-Path ([IO.Path]::GetTempPath()) "ucc-package-$Name"
if (Test-Path $stage) { Remove-Item -Recurse -Force $stage }
Copy-Item -Recurse (Join-Path $PSScriptRoot 'package') $stage
Copy-Item $dll (Join-Path $stage 'SKSE\Plugins')

New-Item -ItemType Directory -Force $OutDir | Out-Null
$out = Join-Path (Resolve-Path $OutDir) "$Name.7z"
if (Test-Path $out) { Remove-Item $out }
Push-Location $stage
try { & $SevenZip a -bso0 $out * ; if ($LASTEXITCODE -ne 0) { throw '7z failed' } } finally { Pop-Location }
Remove-Item -Recurse -Force $stage
Get-Item $out | Select-Object FullName, Length
