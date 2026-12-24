param(
    [Parameter(Mandatory)][ValidateSet('client', 'server')][string]$Side,
    [Parameter(Mandatory)][ValidateSet('26.60', '26.51')][string]$Line
)
$ErrorActionPreference = 'Stop'
$name = if ($Side -eq 'client') { 'BeetrootSkin' } else { 'BeetrootSkinServer' }
$dir = "bin/$name"
$manifest = Get-Content "$dir/manifest.json" -Raw | ConvertFrom-Json
if ($manifest.name -ne $name -or $manifest.entry -ne "$name.dll" -or !(Test-Path "$dir/$name.dll")) {
    throw "Invalid $Side mod layout: $dir"
}

function Pack([string]$Source, [string]$File) {
    # lip's mcmod asset expects manifest.json at the ZIP root with '/' separators.
    [System.IO.Compression.ZipFile]::CreateFromDirectory(
        (Resolve-Path $Source).Path, (Join-Path (Get-Location) $File),
        [System.IO.Compression.CompressionLevel]::Optimal, $false
    )
}

Copy-Item COPYING, COPYING.LESSER, README.md, README.zh-CN.md -Destination $dir
if ($Side -eq 'client') {
    Copy-Item assets/textures/NOTICE -Destination "$dir/textures/NOTICE"
    Copy-Item COPYING, COPYING.LESSER -Destination bin/BeetrootSkin-sdk/
    Pack bin/BeetrootSkin-sdk "beetrootskin-sdk-client-win-x64-ll$Line.zip"
}
Pack $dir "beetrootskin-$Side-win-x64-ll$Line.zip"
