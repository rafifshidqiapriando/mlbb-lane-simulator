@echo off
cd /d "%~dp0"
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp graph.cpp queue.cpp game.cpp test.cpp -o simulator.exe
if errorlevel 1 (
    echo Kompilasi gagal. Periksa compiler dan pesan error.
    exit /b 1
)
echo Kompilasi berhasil. Jalankan simulator.exe atau simulator.exe --test
