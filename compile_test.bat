@echo off
chcp 65001 >nul

set "VC_PATH=C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build"
set "PROJECT_DIR=%~dp0"
set "OUTPUT_DIR=%PROJECT_DIR%bin"

if not exist "%VC_PATH%\vcvars64.bat" (
    echo 错误: 未找到Visual Studio 2022
    exit /b 1
)

call "%VC_PATH%\vcvars64.bat"

if not exist "%OUTPUT_DIR%" mkdir "%OUTPUT_DIR%"

cl.exe /EHsc /std:c++17 ^
/I"%PROJECT_DIR%include" ^
/I"%PROJECT_DIR%gtest\googletest\include" ^
/I"%PROJECT_DIR%gtest\googletest\googlemock\include" ^
"%PROJECT_DIR%gtest\test_order_book.cpp" ^
"%PROJECT_DIR%source\trader\matching\order_book.cpp" ^
"%PROJECT_DIR%source\trader\matching\market_manager.cpp" ^
"%PROJECT_DIR%gtest\googletest\googletest\src\gtest-all.cc" ^
"%PROJECT_DIR%gtest\googletest\googletest\src\gtest_main.cc" ^
/Fe:"%OUTPUT_DIR%\test_order_book.exe" ^
/Fo:"%OUTPUT_DIR%\" ^
/link /OUT:"%OUTPUT_DIR%\test_order_book.exe"

if %errorlevel% equ 0 (
    echo.
    echo 编译成功！
    echo 可执行文件: %OUTPUT_DIR%\test_order_book.exe
    echo.
    echo 运行测试...
    echo ========================================
    "%OUTPUT_DIR%\test_order_book.exe"
) else (
    echo.
    echo 编译失败！
)

echo.
pause