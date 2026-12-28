@echo off
rem Turn on full page heap for heapdemo.exe (run as administrator).
rem Same as: gflags /p /enable heapdemo.exe /full
reg add "HKLM\SOFTWARE\Microsoft\Windows NT\CurrentVersion\Image File Execution Options\heapdemo.exe" /v GlobalFlag /t REG_SZ /d 0x02000000 /f
reg add "HKLM\SOFTWARE\Microsoft\Windows NT\CurrentVersion\Image File Execution Options\heapdemo.exe" /v PageHeapFlags /t REG_SZ /d 0x3 /f
echo.
echo Page heap is ON for heapdemo.exe
