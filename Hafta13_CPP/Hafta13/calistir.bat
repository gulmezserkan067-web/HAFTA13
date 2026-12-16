@echo off
setlocal
cd /d "%~dp0"
set "PATH=C:\msys64\ucrt64\bin;%PATH%"
echo Hafta 13 derleniyor...
g++ -std=c++17 -IC:/msys64/ucrt64/include/opencv4 main.cpp gorev1/renk.cpp gorev2/doku.cpp gorev3/uzaklik.cpp -o Hafta13.exe -lopencv_objdetect -lopencv_features2d -lopencv_imgcodecs -lopencv_imgproc -lopencv_core
if errorlevel 1 (
    echo Derleme basarisiz. MSYS2 UCRT64 ve OpenCV kurulumunu kontrol et.
    pause
    exit /b 1
)
Hafta13.exe
if errorlevel 1 (
    pause
    exit /b 1
)
echo.
echo Vektorler ve sonuclar gorev klasorlerine kaydedildi.
pause
