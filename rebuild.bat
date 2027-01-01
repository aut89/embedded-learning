@echo off
cd /d E:\embedded
echo ================================
echo  rebuild: src\ds_rebuild.c + test\main.c
echo ================================
E:\mingw\bin\mingw32-make.exe rebuild
echo.
echo ---- done (press any key) ----
pause >nul
