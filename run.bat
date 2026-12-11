@echo off
title Smart Food Rescue & Redistribution System
echo ========================================================
echo   Smart Food Rescue & Redistribution System
echo   Final-Year Data Structures & Algorithms Project
echo ========================================================
echo.
echo [*] Starting C Winsock HTTP REST Server on Port 8080...
echo [*] Opening Web Dashboard in browser...
echo.

if not exist food_rescue.exe (
    echo [*] food_rescue.exe not found. Building project...
    powershell -ExecutionPolicy Bypass -File .\build.ps1
)

start "" "frontend\index.html"
food_rescue.exe
pause
