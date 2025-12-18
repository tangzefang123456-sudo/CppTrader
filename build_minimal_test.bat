@echo off

REM Set Visual Studio environment variables
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"

REM Create output directory
if not exist "minimal_test_output" mkdir "minimal_test_output"

REM Compile the minimal test program
echo Compiling minimal test program...
cl.exe /EHsc /std:c++17 /Fe:minimal_test_output\simple_order_book_test_minimal.exe /Fo:minimal_test_output\ /Iinclude /Isource simple_order_book_test_minimal.cpp source\trader\matching\order_book.cpp source\trader\matching\limit_order_book.cpp source\trader\matching\price_level.cpp source\trader\matching\order.cpp source\trader\matching\symbol.cpp source\trader\matching\market_manager.cpp

REM Check compilation result
if %ERRORLEVEL% equ 0 (
    echo Compilation successful!
    echo Executable: minimal_test_output\simple_order_book_test_minimal.exe
    echo.
    echo Running test...
    minimal_test_output\simple_order_book_test_minimal.exe
) else (
    echo Compilation failed!
    exit /b 1
)
