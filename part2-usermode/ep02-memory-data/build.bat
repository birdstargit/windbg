@echo off
setlocal

rem ------------------------------------------------------------
rem  WinDbg lecture part2 ep02 - build memdemo and place the files
rem  Run in "x64 Native Tools Command Prompt for VS".
rem
rem  Result:
rem    C:\Lab\part2\ep02\memdemo.exe
rem    C:\Lab\part2\ep02\memdemo.pdb   (next to the exe on purpose:
rem                                       WinDbg finds it without .sympath+)
rem ------------------------------------------------------------

set "SRC=%~dp0memdemo.c"
set "BUILD=%~dp0build"
set "LAB=C:\Lab\part2\ep02"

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

copy /y "%BUILD%\memdemo.exe" "%LAB%\" >nul
copy /y "%BUILD%\memdemo.pdb" "%LAB%\" >nul

echo.
echo Done.
echo   exe : %LAB%\memdemo.exe
echo   pdb : %LAB%\memdemo.pdb
echo.
echo Demo: WinDbg ^> File ^> Launch executable ^> %LAB%\memdemo.exe
endlocal
