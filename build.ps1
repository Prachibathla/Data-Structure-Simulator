Write-Host "Building Web-Based Data Structure Simulator..." -ForegroundColor Cyan

$backendDir = "backend"
$srcFiles = "$backendDir\server.cpp $backendDir\LRUCache.cpp $backendDir\Graph.cpp"
$exeName = "backend_server.exe"

$clFound = Get-Command cl.exe -ErrorAction SilentlyContinue
$gppFound = Get-Command g++ -ErrorAction SilentlyContinue

if ($clFound) {
    Write-Host "Found MSVC (cl.exe). Compiling..." -ForegroundColor Green
    $cmd = "cl.exe /EHsc /std:c++17 $srcFiles /Fe$exeName /I$backendDir\include"
    Invoke-Expression $cmd
    if ($LASTEXITCODE -ne 0) {
        Write-Host "Compilation failed with MSVC." -ForegroundColor Red
        exit 1
    }
}
elseif ($gppFound) {
    Write-Host "Found GCC (g++). Compiling..." -ForegroundColor Green
    $cmd = "g++ -std=c++11 $srcFiles -o $exeName -I$backendDir/include -lws2_32"
    Invoke-Expression $cmd
    if ($LASTEXITCODE -ne 0) {
        Write-Host "Compilation failed with GCC." -ForegroundColor Red
        exit 1
    }
}
else {
    Write-Host "No C++ compiler found (cl.exe or g++). Please install one or open a Developer Command Prompt." -ForegroundColor Red
    exit 1
}

Write-Host "Build successful!" -ForegroundColor Green
Write-Host "Starting server on http://localhost:8080..." -ForegroundColor Cyan
Write-Host "Press Ctrl+C to stop."
.\$exeName
