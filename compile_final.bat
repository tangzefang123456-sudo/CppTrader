@echo off

REM 设置Visual Studio环境变量
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"

REM 创建输出目录
if not exist "obj" mkdir obj

REM 编译程序
cl.exe /std:c++17 /Fe:test_order_book.exe /Fo:obj/ /Iinclude /Isource /Imodules\CppCommon\include /EHsc /O2 /MD simple_order_book_test.cpp source\trader\matching\order_book.cpp source\trader\matching\limit_order_book.cpp source\trader\matching\price_level.cpp source\trader\matching\order.cpp

REM 检查编译结果
if %ERRORLEVEL% equ 0 (
    echo Compilation successful!
    echo Running test program...
    test_order_book.exe
) else (
    echo Compilation failed!
    exit /b 1
)