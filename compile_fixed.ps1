# 设置Visual Studio环境变量
& 'C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat'

# 创建输出目录
if (-not (Test-Path "obj")) {
    New-Item -ItemType Directory -Path "obj" -Force | Out-Null
}

# 构建并执行编译命令
$compileCommand = @"
cl.exe /EHsc /std:c++17 /Fe:test_order_book.exe /Fo:obj/ /I"include" /I"source" /I"modules\CppCommon\include" source\trader\matching\order_book.cpp source\trader\matching\order.cpp source\trader\matching\market_manager.cpp source\trader\matching\level.cpp source\trader\matching\symbol.cpp simple_order_book_test.cpp
"@

Write-Host "执行编译命令: $compileCommand"
$compileResult = Invoke-Expression $compileCommand
Write-Host $compileResult

# 检查编译是否成功
if ($LASTEXITCODE -eq 0) {
    Write-Host "编译成功!"
    Write-Host "开始运行测试..."
    $testResult = .\test_order_book.exe
    Write-Host $testResult
} else {
    Write-Host "编译失败!"
    exit 1
}
