@echo off

REM Set compiler and linker paths
set "VC_PATH=C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build"
set "GTEST_PATH=%~dp0gtest\googletest"

REM Check if Visual Studio is installed
if not exist "%VC_PATH%\vcvars64.bat" (
    echo Error: Visual Studio 2022 installation path not found
    echo Please ensure Visual Studio 2022 is installed, or manually set the VC_PATH variable
    exit /b 1
)

REM Initialize Visual Studio environment
call "%VC_PATH%\vcvars64.bat"

REM Create output directory
if not exist "bin" mkdir "bin"

REM Compile test program
cl.exe /EHsc /std:c++17 /I"%~dp0include" /I"%GTEST_PATH%\include" /I"%GTEST_PATH%\googlemock\include" /I"%~dp0modules\CppCommon\include" "%~dp0gtest\test_order_book.cpp" "%~dp0source\trader\matching\order_book.cpp" "%~dp0source\trader\matching\market_manager.cpp" "%~dp0source\trader\matching\limit_order_book.cpp" "%~dp0source\trader\matching\price_level.cpp" "%~dp0source\trader\matching\order.cpp" "%~dp0source\trader\matching\symbol.cpp" "%GTEST_PATH%\src\gtest-all.cc" "%GTEST_PATH%\src\gtest_main.cc" /Fe:"bin\test_order_book.exe" /Fo:"bin\" /link /OUT:"bin\test_order_book.exe"

REM Check compilation result
if %errorlevel% equ 0 (
    echo Compilation successful!
    echo Executable generated: bin\test_order_book.exe
    echo Running test program...
    bin\test_order_book.exe
) else (
    echo Compilation failed!
    exit /b 1
)