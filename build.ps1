$CMAKE = Get-Command cmake -ErrorAction SilentlyContinue
$CMAKE_FLAGS = "$($args -join ' ')"

$GIT = Get-Command git -ErrorAction SilentlyContinue

$SCRIPT_DIR = Split-Path -Parent $MyInvocation.MyCommand.Definition
$BUILD_DIR = Join-Path $SCRIPT_DIR "build"

if (-not $CMAKE) {
    Write-Host "CMake not found. Please install CMake and try again." -ForegroundColor Red
    exit 1
}

if (-not (Test-Path -Path $BUILD_DIR)) {
    New-Item -ItemType Directory -Path $BUILD_DIR | Out-Null
}

& $GIT config http.version HTTP/1.1
& $GIT config http.postBuffer 524288000
& $GIT config http.maxRequestBuffer 524288000
& $GIT config http.lowSpeedLimit 0
& $GIT config http.lowSpeedTime 999999

# Change directory to build and generate Visual Studio 2022 project files
Push-Location -Path $BUILD_DIR
& $CMAKE -G 'Visual Studio 17 2022' ..

if ($?) {
    $SolutionFile = Get-ChildItem -Path $BUILD_DIR -Filter "*.sln" | Select-Object -First 1
    if ($SolutionFile) {        
        # Build the solution
        & $CMAKE --build . $CMAKE_FLAGS
    } else {
        Write-Host "Solution file not found. Ensure CMake completed successfully." -ForegroundColor Red
        Pop-Location
        exit 1
    }
} else {
    Write-Host "CMake generation failed. Please check the output for details." -ForegroundColor Red
    Pop-Location
    exit 1
}
Pop-Location
