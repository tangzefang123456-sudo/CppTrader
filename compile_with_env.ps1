# 设置Visual Studio环境变量
& 'C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat'

# 检查cl.exe是否可用
if (-not (Get-Command 'cl.exe' -ErrorAction SilentlyContinue)) {
    Write-Host "Error: cl.exe not found. Please ensure Visual Studio 2022 is installed."
    exit 1
}

# 创建输出目录
if (-not (Test-Path -Path 'obj' -PathType Container)) {
    New-Item -ItemType Directory -Path 'obj' -Force | Out-Null
}

# 编译参数
$sourceFiles = @(
    'simple_order_book_test.cpp',
    'source/trader/matching/order_book.cpp',
    'source/trader/matching/limit_order_book.cpp',
    'source/trader/matching/price_level.cpp',
    'source/trader/matching/order.cpp'
)

$includePaths = @(
    'include',
    'source',
    'modules/CppCommon/include'
)

$compileOptions = @(
    '/std:c++17',
    '/Fe:test_order_book.exe',
    '/Fo:obj/',
    '/EHsc',
    '/O2',
    '/MD'
)

# 构建编译命令
$compileArgs = @()
foreach ($path in $includePaths) {
    $compileArgs += "/I$path"
}
$compileArgs += $compileOptions
$compileArgs += $sourceFiles

# 执行编译
Write-Host "Compiling test program..."
Write-Host "Command: cl.exe $compileArgs"
& cl.exe $compileArgs

# 检查编译结果
if ($LASTEXITCODE -eq 0) {
    Write-Host "Compilation successful!"
    Write-Host "Running test program..."
    & .\test_order_book.exe
} else {
    Write-Host "Compilation failed!"
    exit 1
}