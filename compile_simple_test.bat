@echo off
setlocal enabledelayedexpansion

:: 设置编译器和选项
set "COMPILER=cl.exe"
set "CFLAGS=/nologo /EHsc /W3 /Iinclude /I. /Fe:bin\simple_order_book_test.exe"

:: 源文件列表
set "SOURCE_FILES=simple_order_book_test.cpp"

:: 添加matching模块的源文件
set "MATCHING_SOURCES=source\trader\matching\market_manager.cpp source\trader\matching\order.cpp source\trader\matching\order_book.cpp"

:: 检查编译器是否可用
where %COMPILER% >nul 2>&1
if %errorlevel% neq 0 (
    echo 错误: 未找到C++编译器。请确保Visual Studio环境已正确配置。
    echo 您可以尝试运行 'vcvarsall.bat x64' 来设置编译环境。
    exit /b 1
)

:: 创建输出目录
if not exist "bin" mkdir "bin"

:: 编译命令
set "COMPILE_CMD=%COMPILER% %CFLAGS% %SOURCE_FILES% %MATCHING_SOURCES%"

echo 正在编译简单的OrderBook测试程序...
echo 编译命令: %COMPILE_CMD%
echo.

:: 执行编译
%COMPILE_CMD%

if %errorlevel% equ 0 (
    echo.
    echo 编译成功！可执行文件已生成: bin\simple_order_book_test.exe
    echo.
    echo 您可以运行以下命令测试程序:
    echo bin\simple_order_book_test.exe
) else (
    echo.
    echo 编译失败！
    exit /b 1
)

endlocal
