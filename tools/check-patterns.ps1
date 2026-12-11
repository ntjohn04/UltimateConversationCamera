<#
.SYNOPSIS
  Offline check of every scan_memory() byte pattern in the source against a SkyrimSE.exe on disk.
.DESCRIPTION
  Mirrors PatternScanner.h: searches executable sections, takes the FIRST match, applies the
  offset, and optionally decodes a rel32 at [start, size). Reports match count per pattern so
  ambiguous (count > 1) or missing (count 0) patterns stand out after a game update.
.EXAMPLE
  .\tools\check-patterns.ps1 -Exe "C:\Program Files (x86)\Steam\steamapps\common\Skyrim Special Edition\SkyrimSE.exe"
#>
param(
    [Parameter(Mandatory)] [string] $Exe,
    [string] $SourceDir = (Join-Path $PSScriptRoot '..')
)

Add-Type -TypeDefinition @'
using System;
using System.Collections.Generic;
public static class PeScan {
    public class Section { public string Name; public uint Rva; public uint VSize; public uint RawPtr; public uint RawSize; public uint Chars; }
    public static List<Section> Sections(byte[] f) {
        int pe = BitConverter.ToInt32(f, 0x3C);
        int n = BitConverter.ToUInt16(f, pe + 6);
        int optSize = BitConverter.ToUInt16(f, pe + 20);
        int sh = pe + 24 + optSize;
        var l = new List<Section>();
        for (int i = 0; i < n; i++) {
            int o = sh + i * 40;
            l.Add(new Section {
                Name = System.Text.Encoding.ASCII.GetString(f, o, 8).TrimEnd('\0'),
                VSize = BitConverter.ToUInt32(f, o + 8), Rva = BitConverter.ToUInt32(f, o + 12),
                RawSize = BitConverter.ToUInt32(f, o + 16), RawPtr = BitConverter.ToUInt32(f, o + 20),
                Chars = BitConverter.ToUInt32(f, o + 36) });
        }
        return l;
    }
    // returns RVAs of all matches in executable sections
    public static List<long> Find(byte[] f, List<Section> secs, byte[] pat) {
        var r = new List<long>();
        foreach (var s in secs) {
            if ((s.Chars & 0x20000000) == 0) continue; // IMAGE_SCN_MEM_EXECUTE
            long end = s.RawPtr + Math.Min(s.RawSize, s.VSize) - pat.Length;
            for (long i = s.RawPtr; i <= end; i++) {
                if (f[i] != pat[0]) continue;
                int k = 1; while (k < pat.Length && f[i + k] == pat[k]) k++;
                if (k == pat.Length) r.Add(i - s.RawPtr + s.Rva);
            }
        }
        return r;
    }
    public static long RvaToRaw(List<Section> secs, long rva) {
        foreach (var s in secs) if (rva >= s.Rva && rva < s.Rva + Math.Max(s.VSize, s.RawSize)) return rva - s.Rva + s.RawPtr;
        return -1;
    }
}
'@

$bytes = [IO.File]::ReadAllBytes($Exe)
$secs = [PeScan]::Sections($bytes)
$ver = (Get-Item $Exe).VersionInfo.FileVersion
Write-Host "Exe: $Exe ($ver)"
Write-Host ("Sections: " + (($secs | ForEach-Object { "{0}{1}" -f $_.Name, $(if ($_.Chars -band 0x20000000) { '*' } else { '' }) }) -join ' '))

$results = foreach ($file in Get-ChildItem $SourceDir -Filter *.cpp) {
    $text = Get-Content $file.FullName -Raw
    # strip line comments so disabled patterns are ignored
    $code = ($text -split "`n" | ForEach-Object { $_ -replace '^\s*//.*$', '' }) -join "`n"
    # drop '#if 0 ... #endif' blocks (non-nested), they are not compiled
    $code = [regex]::Replace($code, '(?ms)^\s*#if 0\b.*?^\s*#endif', '')
    $arrays = @{}
    foreach ($m in [regex]::Matches($code, 'std::array<BYTE,\s*\d+>\s+(\w+)\s*=\s*\{([^}]*)\}')) {
        $arrays[$m.Groups[1].Value] = [byte[]]($m.Groups[2].Value -split ',' | ForEach-Object { [Convert]::ToByte($_.Trim(), 16) })
    }
    foreach ($m in [regex]::Matches($code, '(\w+)\s*=\s*\(uintptr_t\)scan_memory\((\w+),\s*(0x[0-9A-Fa-f]+|\d+),\s*(true|false)(?:,\s*(0x[0-9A-Fa-f]+|\d+),\s*(0x[0-9A-Fa-f]+|\d+))?(?:,\s*(?:true|false))?\)')) {
        $target = $m.Groups[1].Value; $pname = $m.Groups[2].Value
        $off = [Convert]::ToInt32($m.Groups[3].Value, $(if ($m.Groups[3].Value -like '0x*') { 16 } else { 10 }))
        $pos = $m.Groups[4].Value -eq 'true'
        $start = if ($m.Groups[5].Success) { [Convert]::ToInt32($m.Groups[5].Value, 16) } else { 0 }
        $size = if ($m.Groups[6].Success) { [Convert]::ToInt32($m.Groups[6].Value, 16) } else { 0 }
        $pat = $arrays[$pname]
        $hits = [PeScan]::Find($bytes, $secs, $pat)
        $resolved = $null
        if ($hits.Count -gt 0) {
            $a = $hits[0] + $(if ($pos) { $off } else { -$off })
            if ($size -ne 0) {
                $raw = [PeScan]::RvaToRaw($secs, $a + $start)
                $disp = 0L; for ($i = 0; $i -lt ($size - $start); $i++) { $disp += [long]$bytes[$raw + $i] -shl (8 * $i) }
                if ($disp -ge 0x80000000L) { $disp -= 0x100000000L }
                $a = $a + $disp + $size
            }
            $resolved = $a
        }
        [pscustomobject]@{
            File = $file.Name; Target = $target; Pattern = $pname; Matches = $hits.Count
            FirstHit = $(if ($hits.Count) { '0x{0:X}' -f $hits[0] } else { '-' })
            Resolved = $(if ($null -ne $resolved) { '0x{0:X}' -f $resolved } else { 'NOT FOUND' })
        }
    }
}
$results | Format-Table -AutoSize
$bad = @($results | Where-Object Matches -ne 1)
Write-Host ("{0} patterns, {1} missing, {2} ambiguous (first match used)" -f $results.Count, @($bad | Where-Object Matches -eq 0).Count, @($bad | Where-Object Matches -gt 1).Count)
