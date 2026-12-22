@echo off
setlocal

rem ------------------------------------------------------------
rem  WinDbg lecture part2 ep05 - build apidemo and place the files
rem  Run in "x64 Native Tools Command Prompt for VS".
rem
rem  Result:
rem    C:\Lab\part2\ep05\apidemo.exe
rem    C:\Lab\part2\ep05\apidemo.pdb   (next to the exe on purpose:
rem                                       WinDbg finds it without .sympath+)
rem ------------------------------------------------------------

set "SRC=%~dp0apidemo.c"
set "BUILD=%~dp0build"
set "LAB=C:\Lab\part2\ep05"

where cl >nul 2>nul
if errorlevel 1 (
    echo [ERROR] cl.exe not found.
    echo         Open "x64 Native Tools Command Prompt for VS" and run again.
    exit /b 1
)

if not exist "%BUILD%" mkdir "%BUILD%"
if not exist "%LAB%" mkdir "%LAB%"

pushd "%BUILD%"
cl /nologo /Od /Zi "%SRC%" /link /DEBUG /INCREMENTAL:NO
if errorlevel 1 (
    popd
    echo [ERROR] Build failed.
    exit /b 1
)
popd

copy /y "%BUILD%\apidemo.exe" "%LAB%\" >nul
copy /y "%BUILD%\apidemo.pdb" "%LAB%\" >nul

rem settings file next to the exe (the program looks somewhere else)
(echo level=3)> "%LAB%\app.ini"
rem reset the demo: remove a config folder made while fixing it
if exist "%LAB%\config" rmdir /s /q "%LAB%\config"

echo.
echo Done.
echo   exe : %LAB%\apidemo.exe
echo   pdb : %LAB%\apidemo.pdb
echo   ini : %LAB%\app.ini
echo.
echo Demo: WinDbg ^> File ^> Launch executable ^> %LAB%\apidemo.exe
endlocal
