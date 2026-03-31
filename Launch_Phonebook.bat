@echo off
color 0b
echo =======================================
echo 🚀 Launching C++ Phonebook Web App...
echo =======================================
echo.

:: 1. Safety check: make sure the server is compiled. If not, automatically compile it.
IF NOT EXIST phonebook_server.exe (
    echo [INFO] Compiling backend server. This only happens once...
    g++ server.cpp Phonebook.cpp -o phonebook_server.exe -std=c++11 -lws2_32 -lwsock32
    if %ERRORLEVEL% NEQ 0 (
        color 0c
        echo [ERROR] Compilation failed. Ensure MSYS2 g++ is in your PATH.
        pause
        exit
    )
    echo [SUCCESS] Backend Compiled!
)

:: 2. Instruct Windows to open the default Browser automatically
echo [INFO] Popping open your Web Browser automatically!
echo.
start http://localhost:8080

:: 3. Run the backend HTTP server indefinitely
echo =======================================
echo Server is running! Do not close this black window until you are done.
echo Press (Ctrl + C) when you want to turn off the server.
echo =======================================
.\phonebook_server.exe

:: Keep window open if server crashes
pause
