@echo off
chcp 65001 >nul
echo ========================================
echo Compiling Book Management System...
echo Current directory: %cd%
echo ========================================

REM List files in current directory
echo Source files in current directory:
dir *.c

REM Compile
echo Compiling main.c and book.c...
gcc main.c book.c -o program.exe

if errorlevel 1 (
    echo ========================================
    echo ERROR: Compilation failed!
    echo ========================================
    pause
    exit /b 1
)

echo ========================================
echo SUCCESS: Compilation completed!
echo Starting program...
echo ========================================
program.exe