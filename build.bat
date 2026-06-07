@echo off
REM ============================================================
REM  BUILD.BAT - Build Script untuk SASS
REM  Student Academic Service System
REM ============================================================

echo.
echo  ========================================
echo   Building Student Academic Service System
echo  ========================================
echo.

REM Try to find gcc - check PATH first, then known locations
set GCC=gcc
where gcc >nul 2>nul
if %ERRORLEVEL% neq 0 (
    REM Check known Xilinx MinGW location
    if exist "D:\Xilinx\Vitis_HLS\2022.2\tps\mingw\8.3.0\win64.o\nt\bin\gcc.exe" (
        set GCC=D:\Xilinx\Vitis_HLS\2022.2\tps\mingw\8.3.0\win64.o\nt\bin\gcc.exe
        echo  [INFO] Menggunakan GCC dari Xilinx tools
    ) else if exist "C:\MinGW\bin\gcc.exe" (
        set GCC=C:\MinGW\bin\gcc.exe
    ) else if exist "C:\msys64\mingw64\bin\gcc.exe" (
        set GCC=C:\msys64\mingw64\bin\gcc.exe
    ) else if exist "C:\TDM-GCC-64\bin\gcc.exe" (
        set GCC=C:\TDM-GCC-64\bin\gcc.exe
    ) else (
        echo  [ERROR] gcc tidak ditemukan!
        echo  Pastikan MinGW/GCC sudah terinstall dan ada di PATH.
        echo.
        echo  Download MinGW: https://www.mingw-w64.org/
        pause
        exit /b 1
    )
)

echo  [1/3] Compiling source files from src/...

"%GCC%" -c src/main.c     -o main.o     -Wall
if %ERRORLEVEL% neq 0 goto :error

"%GCC%" -c src/ui.c       -o ui.o       -Wall
if %ERRORLEVEL% neq 0 goto :error

"%GCC%" -c src/student.c  -o student.o  -Wall
if %ERRORLEVEL% neq 0 goto :error

"%GCC%" -c src/queue.c    -o queue.o    -Wall
if %ERRORLEVEL% neq 0 goto :error

"%GCC%" -c src/stack.c    -o stack.o    -Wall
if %ERRORLEVEL% neq 0 goto :error

"%GCC%" -c src/search.c   -o search.o   -Wall
if %ERRORLEVEL% neq 0 goto :error

"%GCC%" -c src/parallel.c -o parallel.o -Wall
if %ERRORLEVEL% neq 0 goto :error

"%GCC%" -c src/bigo.c     -o bigo.o     -Wall
if %ERRORLEVEL% neq 0 goto :error

echo  [2/3] Linking...

"%GCC%" main.o ui.o student.o queue.o stack.o search.o parallel.o bigo.o -o student_system.exe -Wall
if %ERRORLEVEL% neq 0 goto :error

echo  [3/3] Cleaning up object files...
del *.o 2>nul

echo.
echo  ========================================
echo   Build successful!
echo   Run: student_system.exe
echo  ========================================
echo.

goto :end

:error
echo.
echo  [ERROR] Build failed! Check the error messages above.
echo.
del *.o 2>nul

:end
