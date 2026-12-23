# Installs the Leonida Voices local voice service (Python 3.12 + PyTorch CUDA + Whisper + Qwen3-TTS, ~10 GB with models).
# Installe le service de voix locales de Leonida Voices (~10 Go avec les modeles).
# Usage: install.bat   or   powershell -ExecutionPolicy Bypass -File install.ps1 [-Dest E:\LeonidaVoices]
# Default: this folder (mods\LeonidaVoices\service). Elsewhere: also set [local] home=<folder> in mods\LeonidaVoices.ini.
param([string]$Dest = $PSScriptRoot)
$ErrorActionPreference = "Stop"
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
