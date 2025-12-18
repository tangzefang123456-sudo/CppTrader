@echo off

REM Set Visual Studio environment variables
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"

REM Create output directory
if not exist "obj" mkdir obj

REM Compile program
cl.exe /std:c++17 /Fe:test_order_book.exe /Fo:obj/ /Iinclude /Isource /Imodules\CppCommon\include /EHsc /O2 /MD simple_order_book_test.cpp source\trader\matching\order_book.cpp source\trader\matching\limit_order_book.cpp source\trader\matching\price_level.cpp source\trader\matching\order.cpp

REM Check compilation result
if %ERRORLEVEL% equ 0 (
    echo Compilation successful!
    echo Running test program...
    test_order_book.exe
) else (
    echo Compilation failed!
    exit /b 1
)