@echo off

REM Create build directory
if not exist "build" mkdir "build"
cd build

REM Run CMake configuration
cmake -G "Visual Studio 17 2022" -A x64 ..

REM Check if CMake configuration succeeded
if %ERRORLEVEL% neq 0 (
    echo CMake configuration failed!
    exit /b 1
)

REM Build the project
cmake --build . --config Debug

REM Check if build succeeded
if %ERRORLEVEL% neq 0 (
    echo Build failed!
    exit /b 1
)

REM Run the test program
echo Running test program...
Debug\test_order_book.exe
