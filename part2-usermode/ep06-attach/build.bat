@echo off
setlocal

rem ------------------------------------------------------------
rem  WinDbg lecture part2 ep06 - build attachdemo and place the files
rem  Run in "x64 Native Tools Command Prompt for VS".
rem
rem  Result:
rem    C:\Lab\part2\ep06\attachdemo.exe
rem    C:\Lab\part2\ep06\attachdemo.pdb   (next to the exe on purpose:
rem                                       WinDbg finds it without .sympath+)
rem ------------------------------------------------------------

set "SRC=%~dp0attachdemo.c"
set "BUILD=%~dp0build"
set "LAB=C:\Lab\part2\ep06"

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

copy /y "%BUILD%\attachdemo.exe" "%LAB%\" >nul
copy /y "%BUILD%\attachdemo.pdb" "%LAB%\" >nul

echo.
echo Done.
echo   exe : %LAB%\attachdemo.exe
echo   pdb : %LAB%\attachdemo.pdb
echo.
echo Demo: start %LAB%\attachdemo.exe in a console, then WinDbg ^> File ^> Attach to process
endlocal
