@echo off

REM 设置Visual Studio环境变量
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"

REM 创建输出目录
if not exist "simple_test_output" mkdir "simple_test_output"

REM 编译简单的测试程序
echo 正在编译simple_order_book_test.cpp...
cl.exe /EHsc /std:c++17 /Fe:simple_test_output\simple_order_book_test.exe /Fo:simple_test_output\ /Iinclude /Isource simple_order_book_test.cpp ^
source\trader\matching\order_book.cpp ^
source\trader\matching\limit_order_book.cpp ^
source\trader\matching\price_level.cpp ^
source\trader\matching\order.cpp ^
source\trader\matching\symbol.cpp ^
source\trader\matching\market_manager.cpp

REM 检查编译结果
if %ERRORLEVEL% equ 0 (
    echo 编译成功！
    echo 可执行文件已生成在: simple_test_output\simple_order_book_test.exe
    echo.
    echo 正在运行测试程序...
    echo ==========================================
    simple_test_output\simple_order_book_test.exe
) else (
    echo 编译失败！
    exit /b 1
)
