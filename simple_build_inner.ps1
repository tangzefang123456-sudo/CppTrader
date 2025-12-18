# 内部编译脚本

# 设置编译参数
$sourceFiles = @(
    "source\trader\matching\order_book.cpp",
    "source\trader\matching\order.cpp",
    "source\trader\matching\market_manager.cpp",
    "source\trader\matching\level.cpp",
    "source\trader\matching\symbol.cpp",
    "simple_order_book_test.cpp"
)

$includePaths = @(
    "include",
    "source",
    "modules\CppCommon\include"
)

$compileOptions = @(
    "/EHsc",
    "/std:c++17",
    "/Fe:test_order_book.exe",
    "/Fo:obj/"
)

# 创建输出目录
if (-not (Test-Path "obj")) {
    New-Item -ItemType Directory -Path "obj" -Force | Out-Null
}

# 构建编译命令
$clCommand = "cl.exe"
foreach ($include in $includePaths) {
    $clCommand += " /I`"$include`""
}
foreach ($source in $sourceFiles) {
    $clCommand += " `"$source`""
}
foreach ($option in $compileOptions) {
    $clCommand += " $option"
}

# 执行编译
Write-Host "开始编译OrderBook测试..."
Write-Host "编译命令: $clCommand"

$compileResult = cmd /c "$clCommand 2>&1"
Write-Host $compileResult

# 检查编译是否成功
if ($LASTEXITCODE -eq 0) {
    Write-Host "编译成功!"
    Write-Host "开始运行测试..."
    $testResult = .\test_order_book.exe 2>&1
    Write-Host $testResult
} else {
    Write-Host "编译失败!"
    exit 1
}
