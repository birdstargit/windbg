@echo off
setlocal

rem ------------------------------------------------------------
rem  WinDbg lecture part2 ep09-ep10 - build orderdemo and place the files
rem  Run in "x64 Native Tools Command Prompt for VS".
rem
rem  Result:
rem    C:\Lab\part2\ep09\orderdemo.exe        (program with bugs)
rem    C:\Lab\part2\ep09\orderdemo_fixed.exe  (same source, /DORDERDEMO_FIXED)
rem    C:\Lab\part2\ep09\*.pdb
rem    C:\Lab\part2\ep09\orders.ini           (settings: discount=10)
rem ------------------------------------------------------------

set "SRC=%~dp0orderdemo.c"
set "BUILD=%~dp0build"
set "LAB=C:\Lab\part2\ep09"

where cl >nul 2>nul
if errorlevel 1 (
    echo [ERROR] cl.exe not found.
    echo         Open "x64 Native Tools Command Prompt for VS" and run again.
    exit /b 1
)

if not exist "%BUILD%" mkdir "%BUILD%"
if not exist "%LAB%" mkdir "%LAB%"

pushd "%BUILD%"
cl /nologo /Od /Zi /Foorderdemo.obj /Fdorderdemo_vc.pdb /Feorderdemo.exe "%SRC%" /link /DEBUG /INCREMENTAL:NO
if errorlevel 1 goto :fail
cl /nologo /Od /Zi /DORDERDEMO_FIXED /Foorderdemo_fixed.obj /Fdorderdemo_fixed_vc.pdb /Feorderdemo_fixed.exe "%SRC%" /link /DEBUG /INCREMENTAL:NO
if errorlevel 1 goto :fail
popd

copy /y "%BUILD%\orderdemo.exe" "%LAB%\" >nul
copy /y "%BUILD%\orderdemo.pdb" "%LAB%\" >nul
copy /y "%BUILD%\orderdemo_fixed.exe" "%LAB%\" >nul
copy /y "%BUILD%\orderdemo_fixed.pdb" "%LAB%\" >nul
(echo discount=10)> "%LAB%\orders.ini"

echo.
echo Done.
echo   %LAB%\orderdemo.exe
echo   %LAB%\orderdemo_fixed.exe
echo   %LAB%\orders.ini
echo.
echo Run: %LAB%\orderdemo.exe a   (or b, c)
endlocal
exit /b 0

:fail
popd
echo [ERROR] Build failed.
endlocal
exit /b 1
