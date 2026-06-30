# Set the target directory to a subfolder where the script is located
$targetDir = Join-Path $PSScriptRoot "pico-sdk"

# If the directory already exists, delete it to prevent the "destination path already exists" error
if (Test-Path $targetDir) {
    Write-Host "Directory already exists. Removing old pico-sdk for a clean install..." -ForegroundColor Yellow
    Remove-Item -Path $targetDir -Recurse -Force
}

# Create a fresh directory
New-Item -ItemType Directory -Force -Path $targetDir | Out-Null

# Move into the target directory
Set-Location $targetDir

# Clone the main repository with depth 1
Write-Host "Cloning pico-sdk..." -ForegroundColor Cyan
git clone --depth 1 https://github.com/raspberrypi/pico-sdk .

# Initialize and update submodules (also with depth 1)
Write-Host "Updating submodules (excluding blocked libraries)..." -ForegroundColor Cyan
git -c submodule."lib/btstack".update=none `
    -c submodule."lib/cyw43-driver".update=none `
    -c submodule."lib/lwip".update=none `
    -c submodule."lib/mbedtls".update=none `
    submodule update --init --recursive --depth 1

# List of specific folders to remove (relative to pico-sdk root)
$foldersToRemove = @(
    "lib/btstack",
    "lib/cyw43-driver",
    "lib/lwip",
    "src/boards",
    "src/rp2040",
    "test",
    "docs"
)

# Delete the specified folders if they exist
Write-Host "Removing unneeded folders..." -ForegroundColor Yellow
foreach ($folder in $foldersToRemove) {
    $fullPath = Join-Path $targetDir $folder
    if (Test-Path $fullPath) {
        Remove-Item -Path $fullPath -Recurse -Force | Out-Null
    }
}

#Delete all Python files (.py) since only C files are needed
Write-Host "Removing Python files..." -ForegroundColor Yellow
Get-ChildItem -Path $targetDir -Filter "*.py" -Recurse | Remove-Item -Force

Write-Host "Process completed successfully!" -ForegroundColor Green