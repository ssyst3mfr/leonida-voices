# Installs the Leonida Voices local voice service (Python 3.12 + PyTorch CUDA + Whisper + Qwen3-TTS, ~10 GB with models).
# Installe le service de voix locales de Leonida Voices (~10 Go avec les modeles).
# Usage: install.bat   or   powershell -ExecutionPolicy Bypass -File install.ps1 [-Dest E:\LeonidaVoices]
# Default: this folder (mods\LeonidaVoices\service). Elsewhere: also set [local] home=<folder> in mods\LeonidaVoices.ini.
# NVIDIA version: the card is checked first, before any download. -Force skips that check.
# AMD version (edition.txt says "cpu", or -Cpu): the voices run on the processor, ~2 GB, with any graphics card.
# English and French only. Other languages are added when asked: install.bat -Lang ar   (ar Arabic, ru Russian, pt Portuguese; several: -Lang ar,pt)
# A language already installed stays, and is completed if files are missing.
[CmdletBinding(PositionalBinding = $false)]
param([string]$Dest = $PSScriptRoot, [switch]$Force, [switch]$Cpu, [string[]]$Lang = @(), [Parameter(ValueFromRemainingArguments = $true)][string[]]$More = @())
$ErrorActionPreference = "Stop"
$langs = @(@($Lang) + @($More) | ForEach-Object { "$_" -split "[,; ]+" } | Where-Object { $_ } | ForEach-Object { $_.ToLower() })  # PowerShell turns "ar,pt" into two arguments
foreach ($l in $langs) { if ("en", "fr", "ar", "ru", "pt" -notcontains $l) { throw "unknown language: $l (ar, ru or pt)" } }
$edition = "$PSScriptRoot\edition.txt"
if ((Test-Path $edition) -and "$(Get-Content $edition)".Trim() -eq "cpu") { $Cpu = $true }

# The file gets its name only once it is complete: a cut download is never mistaken for a good one.
function Get-Url($url, $file, $sha) {
    & curl.exe --location --fail --silent --show-error --retry 3 --output "$file.part" $url
    if ($LASTEXITCODE) { throw "download failed, run install.bat again: $url" }
    if ($sha -and (Get-FileHash "$file.part").Hash -ne $sha) { Remove-Item "$file.part"; throw "damaged download, run install.bat again: $url" }
    Move-Item "$file.part" $file -Force
}

if (-not $Cpu -and -not $Force) {
    # Whisper and Qwen3-TTS run on CUDA: they need an NVIDIA card (PCI vendor 10DE) and its driver (nvcuda.dll).
    try { $cards = @(Get-CimInstance Win32_VideoController) } catch { $cards = @() }
    $nvidia = @($cards | Where-Object { "$($_.PNPDeviceID) $($_.Name)" -match "VEN_10DE|NVIDIA" })
    $driver = Test-Path (Join-Path ([Environment]::SystemDirectory) "nvcuda.dll")
    $stop = ""
    if ($cards.Count -and -not $nvidia.Count) { $stop = "The local voices need an NVIDIA graphics card. This PC has: $(@($cards | ForEach-Object { $_.Name }) -join ', ')." }
    elseif (-not $driver) { $stop = "The NVIDIA driver was not found. The local voices need an NVIDIA graphics card and its driver: https://www.nvidia.com/drivers" }
    if ($stop) {
        Write-Host ""
        Write-Host $stop -ForegroundColor Yellow
        Write-Host "Nothing was downloaded or installed."
        Write-Host "Download the AMD version of Leonida Voices instead: its voices run on the processor, with any graphics card."
        Write-Host "https://github.com/ssyst3mfr/leonida-voices/releases"
        Write-Host "If this is a mistake, run: install.bat -Force"
        exit 1
    }
}
$uv = (Get-Command uv -ErrorAction SilentlyContinue).Source
if (-not $uv) { $uv = "$env:USERPROFILE\.local\bin\uv.exe" }
if (-not (Test-Path $uv)) {
    Write-Host "uv (Python package manager by Astral) is missing: installing it from https://astral.sh/uv ..."
    powershell -ExecutionPolicy Bypass -NoProfile -Command "irm https://astral.sh/uv/install.ps1 | iex"
    if (-not (Test-Path $uv)) { throw "uv not found, install it by hand: https://docs.astral.sh/uv/" }
}
New-Item -ItemType Directory -Force $Dest, "$Dest\piper" | Out-Null
$env:UV_CACHE_DIR = "$Dest\uv-cache"
& $uv venv --allow-existing --python 3.12 "$Dest\venv"  # run again: keep the packages already there
if ($LASTEXITCODE) { throw "uv venv failed" }
$py = "$Dest\venv\Scripts\python.exe"
if ($Cpu) {
    & $uv pip install --python $py -r "$PSScriptRoot\requirements-cpu.txt"
    if ($LASTEXITCODE) { throw "package install failed" }
} else {
    & $uv pip install --python $py "torch==2.11.0" "torchaudio==2.11.0" --index-url https://download.pytorch.org/whl/cu128
    if ($LASTEXITCODE) { throw "PyTorch install failed" }
    & $uv pip install --python $py -r "$PSScriptRoot\requirements.txt"
    if ($LASTEXITCODE) { throw "package install failed" }
}
if ((Resolve-Path $Dest).Path -ne (Resolve-Path $PSScriptRoot).Path) {
    $files = if ($Cpu) { "server.py", "supertonic.py", "langs.py", "lang-files.txt", "cpu.py", "pocket-french.yaml", "pocket-english.yaml", "pocket-portuguese.yaml" } else { "server.py", "supertonic.py", "langs.py", "lang-files.txt", "fastloop.py", "vram.py" }
    $files | ForEach-Object { Copy-Item "$PSScriptRoot\$_" $Dest -Force }
}
Set-Content "$Dest\edition.txt" $(if ($Cpu) { "cpu" } else { "nvidia" }) -Encoding ascii  # read by the mod and by server.py
foreach ($have in ("ar", "supertonic\onnx"), ("pt", "pocket\portuguese"), ("pt", "piper\pt_BR-faber-medium.onnx"), ("ru", "piper\ru_RU-dmitri-medium.onnx"), ("ru", "piper\ru_RU-irina-medium.onnx")) {
    if (Test-Path "$Dest\$($have[1])") { $langs += $have[0] }
}
$langs = @($langs | Select-Object -Unique)
# One file per line = size, sha256, path, address
function Get-List($name) {
    $list = @(Get-Content "$PSScriptRoot\$name" | Where-Object { $_ })
    $n = 0
    foreach ($line in $list) {
        $size, $sha, $path, $url = $line -split " ", 4
        $n++
        $f = Join-Path $Dest $path
        if ((Test-Path $f) -and (Get-Item $f).Length -eq $size -and (Get-FileHash $f).Hash -eq $sha) { continue }  # run again: only what is missing
        Write-Host ("[{0}/{1}] {2} ({3:N0} MB)" -f $n, $list.Count, $path, ($size / 1MB))
        New-Item -ItemType Directory -Force (Split-Path $f) | Out-Null
        Get-Url $url $f $sha
    }
}
if ($Cpu) {  # Pocket TTS (speaks) and Parakeet (backup listening)
    Get-List "cpu-files.txt"
    Expand-Archive "$Dest\pocket\pocket-tts.zip" "$Dest\pocket\x" -Force
    Copy-Item (Get-ChildItem "$Dest\pocket\x" -Recurse -Filter pocket-tts.exe | Select-Object -First 1).FullName "$Dest\pocket" -Force
    Remove-Item "$Dest\pocket\x" -Recurse -Force
}
$hf = "https://huggingface.co/rhasspy/piper-voices/resolve/main"
if ($langs) {  # the other languages: lang-files.txt
    $env:LV_HOME = $Dest
    & $py "$PSScriptRoot\langs.py" @langs
    if ($LASTEXITCODE) { throw "language download failed, run install.bat again" }
}
$voices = "fr/fr_FR/tom/medium/fr_FR-tom-medium", "fr/fr_FR/siwis/medium/fr_FR-siwis-medium", "en/en_US/ryan/medium/en_US-ryan-medium", "en/en_US/amy/medium/en_US-amy-medium"  # amy stays last: the Setup looks for it
foreach ($v in $voices) {
    $n = Split-Path $v -Leaf
    foreach ($e in "onnx", "onnx.json") {
        if (-not (Test-Path "$Dest\piper\$n.$e")) { Get-Url "$hf/$v.$e" "$Dest\piper\$n.$e" }
    }
}
Write-Host ""
Write-Host "Languages: $((@("en", "fr") + $langs | Select-Object -Unique) -join ", "). To add one: install.bat -Lang ar (or ru, pt), or the menu of the mod"
if ($Cpu) { Write-Host "Done: service installed in $Dest. Nothing else to download." }
else { Write-Host "Done: service installed in $Dest. Whisper and Qwen3-TTS (~4 GB) download the first time the game starts it." }
if ((Resolve-Path $Dest).Path -ne (Resolve-Path $PSScriptRoot).Path) { Write-Host "Set [local] home=$Dest in mods\LeonidaVoices.ini" }
