@echo off
rem Turn off page heap for heapdemo.exe (run as administrator).
rem Same as: gflags /p /disable heapdemo.exe
reg delete "HKLM\SOFTWARE\Microsoft\Windows NT\CurrentVersion\Image File Execution Options\heapdemo.exe" /v GlobalFlag /f
reg delete "HKLM\SOFTWARE\Microsoft\Windows NT\CurrentVersion\Image File Execution Options\heapdemo.exe" /v PageHeapFlags /f
echo.
echo Page heap is OFF for heapdemo.exe
