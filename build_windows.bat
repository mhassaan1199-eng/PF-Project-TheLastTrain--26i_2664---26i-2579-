@echo off
g++ -std=c++17 -Wall -Wextra -Iinclude src/core/*.cpp -o last_train.exe
if errorlevel 1 (echo BUILD FAILED) else (echo Build OK - now run last_train.exe)
pause
