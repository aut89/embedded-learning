@echo off
cd /d E:\embedded

echo ================================
echo  building...
echo ================================

E:\mingw\bin\gcc.exe -std=c99 -Wall -Iinclude src\ds.c test\main.c -o test\test.exe
if errorlevel 1 (
    echo.
    echo [BUILD FAILED] read the errors above
    echo.
    pause
    exit /b
)

echo.
echo ================================
echo  running...
echo ================================
test\test.exe

echo.
pause
