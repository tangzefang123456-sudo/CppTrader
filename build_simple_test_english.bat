@echo off

REM Set Visual Studio environment variables
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"

REM Create output directory
if not exist "simple_test_output" mkdir "simple_test_output"

REM Compile the simple test program
echo Compiling simple_order_book_test.cpp...
cl.exe /EHsc /std:c++17 /Fe:simple_test_output\simple_order_book_test.exe /Fo:simple_test_output\ /Iinclude /Isource simple_order_book_test.cpp source\trader\matching\order_book.cpp source\trader\matching\limit_order_book.cpp source\trader\matching\price_level.cpp source\trader\matching\order.cpp source\trader\matching\symbol.cpp source\trader\matching\market_manager.cpp

REM Check compilation result
if %ERRORLEVEL% equ 0 (
    echo Compilation successful!
    echo Executable generated at: simple_test_output\simple_order_book_test.exe
    echo.
    echo Running test program...
    echo ==========================================
    simple_test_output\simple_order_book_test.exe
) else (
    echo Compilation failed!
    exit /b 1
)
