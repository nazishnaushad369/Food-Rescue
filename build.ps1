# build.ps1
# PowerShell compilation script for the Smart Food Rescue System

$compiler = ""
$fallback_gcc = "C:\Program Files (x86)\Dev-Cpp\MinGW64\bin\gcc.exe"

if (Get-Command "gcc" -ErrorAction SilentlyContinue) {
    $compiler = "gcc"
} elseif (Get-Command "clang" -ErrorAction SilentlyContinue) {
    $compiler = "clang"
} elseif (Get-Command "cl" -ErrorAction SilentlyContinue) {
    $compiler = "cl"
} elseif (Test-Path $fallback_gcc) {
    $compiler = $fallback_gcc
}

if ($compiler -eq "") {
    Write-Host "[-] Error: No C compiler (gcc, clang, or cl.exe) found on your system PATH." -ForegroundColor Red
    Write-Host "Please install MinGW (for gcc) or Visual Studio Build Tools, add them to your system PATH, and try again." -ForegroundColor Yellow
    Exit 1
}

Write-Host "[*] Compiling project using C compiler: $compiler" -ForegroundColor Cyan

# Stop any existing running instance to prevent Permission Denied lock
Get-Process -Name "food_rescue" -ErrorAction SilentlyContinue | Stop-Process -Force -ErrorAction SilentlyContinue
Start-Sleep -Milliseconds 300

# Core C source files for the food rescue distribution & optimization engine
$sources = "src/donor.c src/ngo.c src/food.c src/queue.c src/priority_queue.c src/stack.c src/file_handler.c src/bst.c src/graph.c src/hashmap.c src/algorithms.c src/server.c src/main.c"

if ($compiler -eq "gcc" -or $compiler -eq "clang" -or $compiler -eq $fallback_gcc) {
    $cmd = "& `"$compiler`" -Wall -Wextra -std=c99 -Iinclude $sources -o food_rescue.exe -lws2_32"
    Write-Host "[>] Running command: $cmd"
    Invoke-Expression $cmd
} else {
    # Microsoft C/C++ Compiler
    $sources_win = $sources.Replace("/", "\")
    $cmd = "& `"$compiler`" /W4 /Iinclude $sources_win ws2_32.lib /Fefood_rescue.exe"
    Write-Host "[>] Running command: $cmd"
    Invoke-Expression $cmd
}

if ($LASTEXITCODE -eq 0) {
    Write-Host "`n[SUCCESS] Compilation Successful! 'food_rescue.exe' is ready." -ForegroundColor Green
} else {
    Write-Host "`n[ERROR] Compilation Failed." -ForegroundColor Red
}
