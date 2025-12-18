@echo off

REM Set Visual Studio environment variables
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"

REM Create output directories
if not exist "simple_test_output" mkdir "simple_test_output"
if not exist "logs" mkdir "logs"

REM Compile the simple test program with logging
echo Compiling simple_order_book_test.cpp...
echo Compilation started at %date% %time% > logs\compile.log
cl.exe /EHsc /std:c++17 /Fe:simple_test_output\simple_order_book_test.exe /Fo:simple_test_output\ /Iinclude /Isource simple_order_book_test.cpp source\trader\matching\order_book.cpp source\trader\matching\limit_order_book.cpp source\trader\matching\price_level.cpp source\trader\matching\order.cpp source\trader\matching\symbol.cpp source\trader\matching\market_manager.cpp >> logs\compile.log 2>&1

REM Check compilation result
if %ERRORLEVEL% equ 0 (
    echo Compilation successful!
    echo Compilation completed at %date% %time% >> logs\compile.log
    echo Executable generated at: simple_test_output\simple_order_book_test.exe
    echo.
    echo Running test program...
    echo ==========================================
    simple_test_output\simple_order_book_test.exe
) else (
    echo Compilation failed! Check logs\compile.log for details.
    type logs\compile.log
    exit /b 1
)
