$ErrorActionPreference = 'Stop'
$root = $PSScriptRoot
$cli = Join-Path $root 'tools\arduino-cli\arduino-cli.exe'
$config = Join-Path $root 'tools\arduino-cli-local.yaml'
$sketch = Join-Path $root 'firmware-source\ESP32_WiFi_StandAlone_Test'
$buildPath = Join-Path $root 'build'
if (-not (Test-Path -LiteralPath $cli)) { throw 'Run tools\Install-Tools.ps1 first.' }
if (-not (Test-Path -LiteralPath $config)) { throw 'Local Arduino CLI config is missing.' }
& $cli --config-file $config compile --fqbn esp32:esp32:esp32 --build-path $buildPath $sketch
if ($LASTEXITCODE -ne 0) { throw "Build failed with exit code $LASTEXITCODE." }
$app = Join-Path $buildPath 'ESP32_WiFi_StandAlone_Test.ino.bin'
if (-not (Test-Path -LiteralPath $app)) { throw 'Build finished without an application binary.' }
Get-FileHash -LiteralPath $app -Algorithm SHA256 | Format-List
Write-Host 'Build only; no board or COM port was opened.'
