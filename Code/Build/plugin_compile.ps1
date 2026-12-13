# [CHOSEN, not recovered] Incremental, parallel compile step shared by the plugin build scripts
# (renddx9.cmd, swiffplayer.cmd, bf2audio.cmd, textureatlasbuilder.cmd).
#
# The list file has one line per object: <object path>|<source path>|<name of the env var holding
# the cl flags>. An object is recompiled when it is missing, when its flags changed, or when its
# source or any header it included last time is newer than it. The included headers come from
# cl /showIncludes and are kept in <object>.d (first line: the flags; then one path per line).
# Objects in the output directory that the list no longer names are deleted, so a renumbered or
# removed source cannot reach the link.
#
# Prints "N compiled, M failed, K up to date", writes <out>\relink.flag when the object set changed,
# and exits 1 when any compile failed (that object and its .d are removed so it retries next time).
param(
    [Parameter(Mandatory = $true)][string]$List,
    [Parameter(Mandatory = $true)][string]$Out,
    [switch]$ShowWarnings
)
$ErrorActionPreference = 'Stop'

$entries = @()
foreach ($line in [IO.File]::ReadAllLines($List)) {
    if (-not $line.Trim()) { continue }
    $parts = $line.Split('|')
    $flags = [Environment]::GetEnvironmentVariable($parts[2].Trim())
    if ($null -eq $flags) { throw "plugin_compile: env var '$($parts[2].Trim())' is not set" }
    $entries += [pscustomobject]@{
        Obj   = $parts[0].Trim().Trim('"')
        Src   = $parts[1].Trim().Trim('"')
        Flags = $flags.Trim()
    }
}

$relinkFlag = Join-Path $Out 'relink.flag'
$changed = $false

# Drop objects the list does not name.
$wanted = @{}
foreach ($e in $entries) { $wanted[[IO.Path]::GetFullPath($e.Obj).ToLowerInvariant()] = $true }
foreach ($o in Get-ChildItem -LiteralPath $Out -Filter *.obj -File) {
    if (-not $wanted.ContainsKey($o.FullName.ToLowerInvariant())) {
        Remove-Item -LiteralPath $o.FullName -Force
        Remove-Item -LiteralPath ($o.FullName + '.d') -Force -ErrorAction SilentlyContinue
        $changed = $true
    }
}

$mtime = @{}
function Get-MTime([string]$path) {
    if (-not $mtime.ContainsKey($path)) {
        $item = Get-Item -LiteralPath $path -ErrorAction SilentlyContinue
        $mtime[$path] = if ($item) { $item.LastWriteTimeUtc } else { [DateTime]::MaxValue }
    }
    return $mtime[$path]
}

function Test-Stale($e) {
    if (-not (Test-Path -LiteralPath $e.Obj)) { return $true }
    $dep = $e.Obj + '.d'
    if (-not (Test-Path -LiteralPath $dep)) { return $true }
    $lines = [IO.File]::ReadAllLines($dep)
    if ($lines.Length -lt 1 -or $lines[0] -ne $e.Flags) { return $true }
    $objTime = (Get-Item -LiteralPath $e.Obj).LastWriteTimeUtc
    if ((Get-MTime $e.Src) -gt $objTime) { return $true }
    for ($i = 1; $i -lt $lines.Length; $i++) {
        if ($lines[$i] -and (Get-MTime $lines[$i]) -gt $objTime) { return $true }
    }
    return $false
}

$stale = @($entries | Where-Object { Test-Stale $_ })
$upToDate = $entries.Count - $stale.Count

$limit = [Math]::Max(1, [int]$env:NUMBER_OF_PROCESSORS)
$running = New-Object System.Collections.ArrayList
$ok = 0
$bad = 0
$queue = New-Object System.Collections.Queue
foreach ($e in $stale) { $queue.Enqueue($e) }

function Get-Log($e) {
    return Join-Path $Out ('cl_' + [IO.Path]::GetFileNameWithoutExtension($e.Src) + '.log')
}

function Complete-Job($job) {
    $e = $job.Entry
    $log = Get-Log $e
    $text = if (Test-Path -LiteralPath $log) { [IO.File]::ReadAllLines($log) } else { @() }
    $includes = New-Object System.Collections.Generic.List[string]
    $rest = New-Object System.Collections.Generic.List[string]
    foreach ($l in $text) {
        $m = [regex]::Match($l, '^Note: including file:\s*(.+)$')
        if ($m.Success) { $includes.Add($m.Groups[1].Value.Trim()) } else { $rest.Add($l) }
    }
    [IO.File]::WriteAllLines($log, $rest)
    if ($job.Process.ExitCode -ne 0) {
        $script:bad++
        Write-Host "  COMPILE FAIL $([IO.Path]::GetFileName($e.Src))"
        $rest | ForEach-Object { Write-Host $_ }
        Remove-Item -LiteralPath $e.Obj -Force -ErrorAction SilentlyContinue
        Remove-Item -LiteralPath ($e.Obj + '.d') -Force -ErrorAction SilentlyContinue
        return
    }
    $script:ok++
    $lines = New-Object System.Collections.Generic.List[string]
    $lines.Add($e.Flags)
    $lines.Add([IO.Path]::GetFullPath($e.Src))
    foreach ($inc in ($includes | Sort-Object -Unique)) { $lines.Add($inc) }
    [IO.File]::WriteAllLines($e.Obj + '.d', $lines)
    if ($ShowWarnings -and ($rest -match 'warning C')) { $rest | ForEach-Object { Write-Host $_ } }
}

while ($queue.Count -gt 0 -or $running.Count -gt 0) {
    while ($queue.Count -gt 0 -and $running.Count -lt $limit) {
        $e = $queue.Dequeue()
        $cmd = 'cl ' + $e.Flags + ' /showIncludes /Fo"' + $e.Obj + '" "' + $e.Src + '" >"' + (Get-Log $e) + '" 2>&1'
        $psi = New-Object System.Diagnostics.ProcessStartInfo
        $psi.FileName = $env:ComSpec
        $psi.Arguments = '/d /s /c "' + $cmd + '"'
        $psi.UseShellExecute = $false
        $psi.CreateNoWindow = $true
        [void]$running.Add([pscustomobject]@{ Entry = $e; Process = [Diagnostics.Process]::Start($psi) })
    }
    $done = @($running | Where-Object { $_.Process.HasExited })
    if ($done.Count -eq 0) { Start-Sleep -Milliseconds 50; continue }
    foreach ($job in $done) {
        $job.Process.WaitForExit()
        Complete-Job $job
        [void]$running.Remove($job)
    }
}

if ($ok -gt 0 -or $bad -gt 0) { $changed = $true }
if ($changed) { [IO.File]::WriteAllText($relinkFlag, '') }
Write-Host "  $ok compiled, $bad failed, $upToDate up to date"
if ($bad -gt 0) { exit 1 }
exit 0
