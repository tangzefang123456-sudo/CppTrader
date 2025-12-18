@echo off

REM Set Visual Studio environment
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"

REM Create output directories if they don't exist
if not exist "obj" mkdir "obj"
if not exist "bin" mkdir "bin"

REM Compile the test program
echo Compiling test program...
cl.exe /EHsc /std:c++17 /Fe:bin\test_order_book.exe /Fo:obj\ /Iinclude /Isource simple_order_book_test.cpp source\trader\matching\order_book.cpp source\trader\matching\limit_order_book.cpp source\trader\matching\price_level.cpp source\trader\matching\order.cpp source\trader\matching\symbol.cpp source\trader\matching\market_manager.cpp

REM Check if compilation succeeded
if %ERRORLEVEL% equ 0 (
    echo Compilation succeeded!
    echo Running test program...
    bin\test_order_book.exe
) else (
    echo Compilation failed!
    exit /b 1
)
