<#
.SYNOPSIS
  Build 000_UltimateConversationCamera.dll (Release|x64).
.DESCRIPTION
  Expects the SKSE64 source folders (skse64, skse64_common, xbyak, sheets) and ianpatt/common's
  "common" folder next to this script, as in upstream's README. They are git-ignored.
  Forces the installed MSVC toolset and Windows 10 SDK on every project, so the SKSE project files
  can be used unmodified.
  Post-build events are disabled: SKSE's sheets\Postbuild.props copies its output to
  $(Skyrim64Path), which (unset) meant the root of the current drive. Nothing may be written
  outside this repo; installable builds come from package.ps1.
#>
param(
    [string] $Configuration = 'Release',
    [string] $Toolset = 'v145'
)
$ErrorActionPreference = 'Stop'
Set-Location $PSScriptRoot

foreach ($d in 'common', 'skse64', 'skse64_common', 'xbyak', 'sheets') {
    if (-not (Test-Path $d)) { throw "Missing dependency folder '$d' (see README build instructions)." }
}

$vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
$msbuild = & $vswhere -latest -requires Microsoft.Component.MSBuild -find 'MSBuild\**\Bin\amd64\MSBuild.exe' | Select-Object -First 1
if (-not $msbuild) { throw 'MSBuild not found.' }

& $msbuild UltimateConversationCamera.sln /m /nologo /v:m `
    "/p:Configuration=$Configuration" /p:Platform=x64 "/p:PlatformToolset=$Toolset" /p:WindowsTargetPlatformVersion=10.0 /p:PostBuildEventUseInBuild=false
if ($LASTEXITCODE -ne 0) { throw "Build failed ($LASTEXITCODE)." }
Get-Item "x64\$Configuration\000_UltimateConversationCamera.dll" | Select-Object FullName, Length, LastWriteTime
