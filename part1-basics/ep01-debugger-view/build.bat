@echo off
setlocal

rem ------------------------------------------------------------
rem  WinDbg lecture ep01 - build symdemo and place the files
rem  Run in "x64 Native Tools Command Prompt for VS".
rem
rem  Result:
rem    C:\Lab\part1\ep01\symdemo.exe        (no PDB next to it)
rem    C:\Lab\part1\ep01\pdb\symdemo.pdb    (hidden until .sympath+)
rem ------------------------------------------------------------

set "SRC=%~dp0symdemo.c"
set "BUILD=%~dp0build"
set "LAB=C:\Lab\part1\ep01"

where cl >nul 2>nul
if errorlevel 1 (
    echo [ERROR] cl.exe not found.
    echo         Open "x64 Native Tools Command Prompt for VS" and run again.
    exit /b 1
)

if not exist "%BUILD%" mkdir "%BUILD%"
if not exist "%LAB%\pdb" mkdir "%LAB%\pdb"

pushd "%BUILD%"
cl /nologo /Od /Zi "%SRC%" /link /DEBUG /INCREMENTAL:NO
if errorlevel 1 (
    popd
    echo [ERROR] Build failed.
    exit /b 1
)
popd

rem Copy the exe, then MOVE the pdb away from both the exe folder
rem and the build folder. WinDbg also looks at the PDB path recorded
rem in the exe and at the exe folder, so leaving it there would
rem spoil the "no symbols" part of the demo.
copy /y "%BUILD%\symdemo.exe" "%LAB%\" >nul
move /y "%BUILD%\symdemo.pdb" "%LAB%\pdb\" >nul

if exist "%BUILD%\symdemo.pdb" echo [WARN] %BUILD%\symdemo.pdb still exists.
if exist "%LAB%\symdemo.pdb"   echo [WARN] %LAB%\symdemo.pdb exists next to the exe.

echo.
echo Done.
echo   exe : %LAB%\symdemo.exe
echo   pdb : %LAB%\pdb\symdemo.pdb
echo.
echo Demo: WinDbg ^> File ^> Launch executable ^> %LAB%\symdemo.exe
endlocal
