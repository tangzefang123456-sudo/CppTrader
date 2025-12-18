# Setup Visual Studio environment
& 'C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat'

# Create output directory
if (-not (Test-Path "obj")) {
    New-Item -ItemType Directory -Path "obj" -Force | Out-Null
}

# Build compile command
$compileArgs = @(
    "/EHsc",
    "/std:c++17",
    "/Fe:test_order_book.exe",
    "/Fo:obj/",
    "/Iinclude",
    "/Isource",
    "/Imodules\CppCommon\include",
    "source\trader\matching\order_book.cpp",
    "source\trader\matching\order.cpp",
    "source\trader\matching\market_manager.cpp",
    "source\trader\matching\level.cpp",
    "source\trader\matching\symbol.cpp",
    "simple_order_book_test.cpp"
)

Write-Host "Compiling OrderBook test..."
Write-Host "Compiler arguments: $compileArgs"

# Execute compilation
& cl.exe $compileArgs

# Check compilation result
if ($LASTEXITCODE -eq 0) {
    Write-Host "Compilation successful!"
    Write-Host "Running test..."
    & .\test_order_book.exe
} else {
    Write-Host "Compilation failed!"
    exit 1
}
