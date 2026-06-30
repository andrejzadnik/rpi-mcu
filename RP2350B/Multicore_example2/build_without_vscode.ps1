# 1. Define your tools paths (Update these to match your system)
$BASE_DIR = $PSScriptRoot

$PICO_SDK_DIR = Join-Path $BASE_DIR "pico-sdk/"
$CMAKE_DIR = Join-Path $BASE_DIR "PicoBuildTools/.pico-sdk/cmake/v3.31.5/bin/"
$NINJA_DIR = Join-Path $BASE_DIR "PicoBuildTools/.pico-sdk/ninja/v1.12.1/"
$ARM_GCC_DIR = Join-Path $BASE_DIR "PicoBuildTools/.pico-sdk/toolchain/14_2_Rel1/bin"
$PICOTOOL_DIR = Join-Path $BASE_DIR "PicoBuildTools/.pico-sdk/picotool/2.2.0-a4/picotool"


# 2. Automated Error Validation Checks
Write-Host "Verifying toolchain configuration paths..." -ForegroundColor Cyan
Write-Host ""
$HasErrors = $false

if (-not (Test-Path "$PICO_SDK_DIR\external\pico_sdk_import.cmake")) {
    Write-Host "[ERROR] PICO_SDK_DIR is invalid or incomplete at: $PICO_SDK_DIR" -ForegroundColor Red
    $HasErrors = $true
}

if (-not (Test-Path "$CMAKE_DIR\cmake.exe")) {
    Write-Host "[ERROR] cmake.exe not found in: $CMAKE_DIR" -ForegroundColor Red
    $HasErrors = $true
}

if (-not (Test-Path "$NINJA_DIR\ninja.exe")) {
    Write-Host "[ERROR] ninja.exe not found in: $NINJA_DIR" -ForegroundColor Red
    $HasErrors = $true
}

if (-not (Test-Path "$ARM_GCC_DIR\arm-none-eabi-gcc.exe")) {
    Write-Host "[ERROR] arm-none-eabi-gcc.exe not found in: $ARM_GCC_DIR" -ForegroundColor Red
    $HasErrors = $true
}

if (-not (Test-Path "$PICOTOOL_DIR\picotool.exe")) {
    Write-Host "[ERROR] picotool.exe not found in: $PICOTOOL_DIR" -ForegroundColor Red
    $HasErrors = $true
}

if ($HasErrors) {
    Write-Host "`nBuild aborted. Please fix the paths and try again." -ForegroundColor Red
    Read-Host -Prompt "Press Enter to exit"
    Exit 1
}

# 3. Apply Environment Variables to the active session
if($HasErrors -eq $false)
{
    $env:PICO_SDK_PATH     = $PICO_SDK_DIR
    $env:PICO_TOOLCHAIN_PATH = $ARM_GCC_DIR   # Overrides local environment toolchain mapping
    $env:picotool_DIR        = $PICOTOOL_DIR  # Skips download logic
    $env:Path = "$ARM_GCC_DIR;$PICOTOOL_DIR;" + $env:Path

    Write-Host ""
    Write-Host "--------------------------------------------" -ForegroundColor Cyan
    Write-Host "PICO_SDK_PATH set to: $env:PICO_SDK_PATH"
    Write-Host "PICO_TOOLCHAIN_PATH set to: $env:PICO_TOOLCHAIN_PATH"
    Write-Host "picotool_DIR set to: $env:picotool_DIR"
    Write-Host "--------------------------------------------"
    Write-Host ""
}

# 4. Clean and prepare build directory
if (Test-Path .\build) {
    Write-Host "Clearing old build cache..." -ForegroundColor Yellow
    Remove-Item -Path .\build -Recurse -Force
}
New-Item -ItemType Directory -Force -Path .\build | Out-Null
Set-Location .\build

# 5. Run CMake with explicit Toolchain and Picotool overrides passed directly
Write-Host "Running CMake with Ninja generator..." -ForegroundColor Cyan
Write-Host ""

if($HasErrors -eq $false){
& "$CMAKE_DIR\cmake.exe" -G "Ninja" `
    -DPICO_BOARD=pico2 `
    -DPICO_TOOLCHAIN_PATH="$ARM_GCC_DIR" `
    -Dpicotool_DIR="$PICOTOOL_DIR" ..
}
else{
& "$CMAKE_DIR\cmake.exe" -G "Ninja" `
    -DPICO_BOARD=pico2 ..
}

# 6. Compile the project using the explicit NINJA_DIR path variable
if ($LASTEXITCODE -eq 0) {
    Write-Host "Compiling project with Ninja..." -ForegroundColor Cyan
    & "$NINJA_DIR\ninja.exe"
} else {
    Write-Host "CMake configuration failed! Check your CMakeLists.txt configuration." -ForegroundColor Red
}

Read-Host -Prompt "Press Enter to exit"