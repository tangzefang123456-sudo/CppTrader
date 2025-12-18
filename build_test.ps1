# PowerShell脚本：编译和运行OrderBook单元测试

Write-Host "正在编译OrderBook单元测试..." -ForegroundColor Green

# 设置编译器路径
$vcPath = "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build"
$vcVarsScript = Join-Path $vcPath "vcvars64.bat"

# 检查Visual Studio是否安装
if (-not (Test-Path $vcVarsScript)) {
    Write-Host "错误: 未找到Visual Studio 2022安装路径" -ForegroundColor Red
    Write-Host "请确保Visual Studio 2022已安装，或手动设置vcPath变量" -ForegroundColor Yellow
    exit 1
}

# 初始化Visual Studio环境
cmd /c "$vcVarsScript && set" | foreach-object {
    if ($_ -match "^(.*?)=(.*)$") {
        [Environment]::SetEnvironmentVariable($matches[1], $matches[2])
    }
}

# 创建输出目录
$outputDir = "bin"
if (-not (Test-Path $outputDir)) {
    New-Item -ItemType Directory -Path $outputDir -Force | Out-Null
}

# 编译参数
$includePaths = @(
    "-I`"$PWD\include`"",
    "-I`"$PWD\gtest\googletest\include`"",
    "-I`"$PWD\gtest\googletest\googlemock\include`""
)

$sourceFiles = @(
    "`"$PWD\gtest\test_order_book.cpp`"",
    "`"$PWD\source\trader\matching\order_book.cpp`"",
    "`"$PWD\source\trader\matching\market_manager.cpp`"",
    "`"$PWD\gtest\googletest\googletest\src\gtest-all.cc`""
)

$compileOptions = @(
    "/EHsc",
    "/std:c++17",
    "/Fe:`"$outputDir\test_order_book.exe`"",
    "/Fo:`"$outputDir\`""
)