@echo off

REM 设置编译器和链接器路径
set "VC_PATH=C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build"
set "GTEST_PATH=%~dp0gtest\googletest"

REM 检查Visual Studio是否安装
if not exist "%VC_PATH%\vcvars64.bat" (
    echo 错误: 未找到Visual Studio 2022安装路径
    echo 请确保Visual Studio 2022已安装，或手动设置VC_PATH变量
    exit /b 1
)

REM 初始化Visual Studio环境
call "%VC_PATH%\vcvars64.bat"

REM 创建输出目录
if not exist "bin" mkdir "bin"

REM 编译测试程序
cl.exe /EHsc /std:c++17 /I"%~dp0include" /I"%GTEST_PATH%\include" /I"%GTEST_PATH%\googlemock\include" \
    "%~dp0gtest\test_order_book.cpp" \
    "%~dp0source\trader\matching\order_book.cpp" \
    "%~dp0source\trader\matching\market_manager.cpp" \
    "%GTEST_PATH%\src\gtest-all.cc" \
    "%GTEST_PATH%\src\gtest_main.cc" \
    /Fe:"bin\test_order_book.exe" /Fo:"bin\" /link /OUT:"bin\test_order_book.exe"

REM 检查编译结果
if %errorlevel% equ 0 (
    echo 编译成功！
    echo 可执行文件已生成: bin\test_order_book.exe
    echo 运行测试程序...
    bin\test_order_book.exe
) else (
    echo 编译失败！
    exit /b 1
)