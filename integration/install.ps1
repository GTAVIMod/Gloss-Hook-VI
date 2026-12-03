[CmdletBinding()]
param(
    [Parameter(Mandatory=$true)][string]$VictoryRoot,
    [string]$RuntimeDir
)
$ErrorActionPreference = 'Stop'
$root = (Resolve-Path -LiteralPath $VictoryRoot).ProviderPath
$project = Split-Path $PSScriptRoot -Parent
$patch = Join-Path $PSScriptRoot 'victory-nvidia.patch'
if (!(Test-Path -LiteralPath (Join-Path $root 'apps/victory/src/run.rs') -PathType Leaf)) {
    throw "Expected a VIctory-NVIDIA checkout at $root"
}

# The HUD touches the core file introduced by the first patch. Check the
# other original hunks separately when the HUD is already installed.
$hudPatch = Join-Path $PSScriptRoot 'victory-nvidia-hud.patch'
& git -C $root apply --reverse --check --quiet $hudPatch
$hasHud = $LASTEXITCODE -eq 0
$baseFilter = @()
if ($hasHud) { $baseFilter = @('--exclude=crates/victory-core/src/script_hook_vi.rs') }
& git -C $root apply --reverse --check --quiet @baseFilter $patch
if ($LASTEXITCODE -ne 0) {
    & git -C $root apply --check @baseFilter $patch
    if ($LASTEXITCODE -ne 0) { throw 'The base host patch does not match this checkout.' }
    & git -C $root apply @baseFilter $patch
    if ($LASTEXITCODE -ne 0) { throw 'Could not apply the base host patch.' }
}
if (!$hasHud) {
    & git -C $root apply --check $hudPatch
    if ($LASTEXITCODE -ne 0) { throw 'The coordinate HUD patch does not match this checkout.' }
    & git -C $root apply $hudPatch
    if ($LASTEXITCODE -ne 0) { throw 'Could not apply the coordinate HUD patch.' }
}
$release = Join-Path $root 'target/release'
Push-Location -LiteralPath $root
try {
    & cargo build --locked --target-dir (Join-Path $root 'target') --release -p victory
    if ($LASTEXITCODE -ne 0) { throw 'VIctory host build failed.' }
} finally { Pop-Location }
if (!$RuntimeDir) {
    Push-Location -LiteralPath $project
    try {
        & xmake f -p windows -a x64 -m release -o build
        if ($LASTEXITCODE -ne 0) { throw 'xmake configuration failed.' }
        & xmake build
        if ($LASTEXITCODE -ne 0) { throw 'Script Hook VI build failed.' }
    } finally { Pop-Location }
    $RuntimeDir = Join-Path $project 'build/release/runtime'
}
$source = (Resolve-Path -LiteralPath $RuntimeDir).ProviderPath
$files = @('ScriptHookVI.dll', 'supported_builds.tsv', 'plugins/Coordinates.asi')
$release = (Resolve-Path -LiteralPath $release).ProviderPath
$destination = Join-Path $release 'script-hook-vi'
$marker = 'Script-Hook-VI host package v1'
$markerName = 'installed-by-shvi.txt'
$hashes = @{}
foreach ($item in $files) { $hashes[$item] = (Get-FileHash -LiteralPath (Join-Path $source $item)).Hash }
if ([IO.Directory]::Exists($destination)) {
    $tag = Join-Path $destination $markerName
    if (!(Test-Path -LiteralPath $tag -PathType Leaf) -or [IO.File]::ReadAllText($tag).Trim() -ne $marker) {
        throw "Existing directory has no matching installation marker: $destination"
    }
    $different = @($files | Where-Object {
        $file = Join-Path $destination $_
        !(Test-Path -LiteralPath $file -PathType Leaf) -or (Get-FileHash -LiteralPath $file).Hash -ne $hashes[$_]
    })
    if ($different.Count -eq 0) { Write-Output "Already installed: $destination"; return }
}
$stamp = [Guid]::NewGuid().ToString('N')
$staging = Join-Path $release "script-hook-vi.stage-$stamp"
$backup = Join-Path $release "script-hook-vi.previous-$stamp"
foreach ($path in @($destination, $staging, $backup)) {
    if ([IO.Path]::GetDirectoryName([IO.Path]::GetFullPath($path)) -ne $release) { throw "Unexpected install path: $path" }
}
[void][IO.Directory]::CreateDirectory((Join-Path $staging 'plugins'))
foreach ($item in $files) {
    $copy = Join-Path $staging $item
    [IO.File]::Copy((Join-Path $source $item), $copy, $false)
    if ((Get-FileHash -LiteralPath $copy).Hash -ne $hashes[$item]) { throw "Failed to verify $copy" }
}
[IO.File]::WriteAllText((Join-Path $staging $markerName), $marker)
$hadPrevious = [IO.Directory]::Exists($destination)
if ($hadPrevious) { [IO.Directory]::Move($destination, $backup) }
try {
    [IO.Directory]::Move($staging, $destination)
} catch {
    if ($hadPrevious -and ![IO.Directory]::Exists($destination)) { [IO.Directory]::Move($backup, $destination) }
    throw
}
Write-Output "Installed: $destination"
if ($hadPrevious) { Write-Output "Previous package: $backup" }
