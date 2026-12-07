@echo off
setlocal

rem ------------------------------------------------------------
rem  WinDbg lecture part2 ep01 - build stackdemo and place the files
rem  Run in "x64 Native Tools Command Prompt for VS".
rem
rem  Result:
rem    C:\Lab\part2\ep01\stackdemo.exe
rem    C:\Lab\part2\ep01\stackdemo.pdb   (next to the exe on purpose:
rem                                       WinDbg finds it without .sympath+)
rem ------------------------------------------------------------

set "SRC=%~dp0stackdemo.c"
set "BUILD=%~dp0build"
set "LAB=C:\Lab\part2\ep01"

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

copy /y "%BUILD%\stackdemo.exe" "%LAB%\" >nul
copy /y "%BUILD%\stackdemo.pdb" "%LAB%\" >nul

echo.
echo Done.
echo   exe : %LAB%\stackdemo.exe
echo   pdb : %LAB%\stackdemo.pdb
echo.
echo Demo: WinDbg ^> File ^> Launch executable ^> %LAB%\stackdemo.exe
endlocal
