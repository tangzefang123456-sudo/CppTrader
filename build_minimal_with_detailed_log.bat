@echo off

REM Set Visual Studio environment
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"

REM Create output directories if they don't exist
if not exist "obj" mkdir "obj"
if not exist "bin" mkdir "bin"
if not exist "logs" mkdir "logs"

REM Compile the minimal test program and log all output
 echo Compiling minimal test program...
cl.exe /EHsc /std:c++17 /Fe:bin\simple_order_book_test_minimal.exe /Fo:obj\ /Iinclude /Isource simple_order_book_test_minimal.cpp source\trader\matching\order_book.cpp source\trader\matching\limit_order_book.cpp source\trader\matching\price_level.cpp source\trader\matching\order.cpp source\trader\matching\symbol.cpp source\trader\matching\market_manager.cpp > logs\compile_output.txt 2>&1

REM Check if compilation succeeded
if %ERRORLEVEL% equ 0 (
    echo Compilation succeeded!
    echo Running minimal test program...
    bin\simple_order_book_test_minimal.exe
) else (
    echo Compilation failed! Detailed output:
    type logs\compile_output.txt
    exit /b 1
)