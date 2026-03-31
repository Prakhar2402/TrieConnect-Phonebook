@echo off
echo Compiling Backend HTTP Server...

:: Compile using g++ and link the wsock32 library needed for internet connections
g++ server.cpp Phonebook.cpp -o phonebook_server.exe -std=c++11 -lws2_32 -lwsock32

if %ERRORLEVEL% EQU 0 (
    echo Compilation Successful!
    echo Automatically starting your C++ Backend Server!
    echo ===========================================
    .\phonebook_server.exe
) else (
    echo Compilation Failed. Make sure you have MinGW or G++ installed.
)
