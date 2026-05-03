@echo off
cd /d "%~dp0"
echo Building backend...
g++ -O2 -std=c++11 -D_WIN32_WINNT=0x0A00 main.cpp ProblemTracker.cpp MistakeAnalyzer.cpp AuthService.cpp AIService.cpp -o server.exe -lws2_32
if %errorlevel% neq 0 (
    echo Build failed!
    exit /b %errorlevel%
)
echo Build successful! Run server.exe to start the server.
