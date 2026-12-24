# Installs the Leonida Voices local voice service (Python 3.12 + PyTorch CUDA + Whisper + Qwen3-TTS, ~10 GB with models).
# Installe le service de voix locales de Leonida Voices (~10 Go avec les modeles).
# Usage: install.bat   or   powershell -ExecutionPolicy Bypass -File install.ps1 [-Dest E:\LeonidaVoices]
# Default: this folder (mods\LeonidaVoices\service). Elsewhere: also set [local] home=<folder> in mods\LeonidaVoices.ini.
# The card is checked first, before any download. -Force skips that check.
param([string]$Dest = $PSScriptRoot, [switch]$Force)
$ErrorActionPreference = "Stop"
if (-not $Force) {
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
        Write-Host "The mod works without them: in game, press F3 and set Voice engine to Gemini or Windows."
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
& $uv pip install --python $py "torch==2.11.0" "torchaudio==2.11.0" --index-url https://download.pytorch.org/whl/cu128
if ($LASTEXITCODE) { throw "PyTorch install failed" }
& $uv pip install --python $py -r "$PSScriptRoot\requirements.txt"
if ($LASTEXITCODE) { throw "package install failed" }
if ((Resolve-Path $Dest).Path -ne (Resolve-Path $PSScriptRoot).Path) { Copy-Item "$PSScriptRoot\server.py", "$PSScriptRoot\fastloop.py" $Dest -Force }
$hf = "https://huggingface.co/rhasspy/piper-voices/resolve/main"
foreach ($v in "fr/fr_FR/tom/medium/fr_FR-tom-medium", "fr/fr_FR/siwis/medium/fr_FR-siwis-medium",
               "en/en_US/ryan/medium/en_US-ryan-medium", "en/en_US/amy/medium/en_US-amy-medium",
               "ru/ru_RU/dmitri/medium/ru_RU-dmitri-medium", "ru/ru_RU/irina/medium/ru_RU-irina-medium") {
    $n = Split-Path $v -Leaf
    foreach ($e in "onnx", "onnx.json") {
        if (-not (Test-Path "$Dest\piper\$n.$e")) { Invoke-WebRequest "$hf/$v.$e" -OutFile "$Dest\piper\$n.$e" }
    }
}
Write-Host ""
Write-Host "Done: service installed in $Dest. Whisper and Qwen3-TTS (~4 GB) download the first time the game starts it."
if ((Resolve-Path $Dest).Path -ne (Resolve-Path $PSScriptRoot).Path) { Write-Host "Set [local] home=$Dest in mods\LeonidaVoices.ini" }
