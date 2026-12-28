@echo off
rem Turn on full page heap for orderdemo.exe (run as administrator).
rem GlobalFlag 0x02000000 = page heap, PageHeapFlags 0x3 = full page heap + stack traces
reg add "HKLM\SOFTWARE\Microsoft\Windows NT\CurrentVersion\Image File Execution Options\orderdemo.exe" /v GlobalFlag /t REG_SZ /d 0x02000000 /f
reg add "HKLM\SOFTWARE\Microsoft\Windows NT\CurrentVersion\Image File Execution Options\orderdemo.exe" /v PageHeapFlags /t REG_SZ /d 0x3 /f
echo.
echo Page heap is ON for orderdemo.exe
