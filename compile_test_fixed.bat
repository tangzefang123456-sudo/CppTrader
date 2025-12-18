@echo off

:: 设置Visual Studio环境变量
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"

:: 创建输出目录
if not exist "obj" mkdir obj

:: 编译命令
cl.exe /EHsc /std:c++17 /Fe:test_order_book.exe /Fo:obj/ ^
    /I"include" /I"source" /I"modules\CppCommon\include" ^
    source\trader\matching\order_book.cpp ^
    source\trader\matching\order.cpp ^
    source\trader\matching\market_manager.cpp ^
    source\trader\matching\level.cpp ^
    source\trader\matching\symbol.cpp ^
    simple_order_book_test.cpp

:: 检查编译是否成功
if %ERRORLEVEL% equ 0 (
    echo 编译成功!
    echo 开始运行测试...
    test_order_book.exe
) else (
    echo 编译失败!
    exit /b 1
)
