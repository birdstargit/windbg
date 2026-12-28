@echo off
rem Turn off page heap for orderdemo.exe (run as administrator).
rem Removes GlobalFlag and PageHeapFlags
reg delete "HKLM\SOFTWARE\Microsoft\Windows NT\CurrentVersion\Image File Execution Options\orderdemo.exe" /v GlobalFlag /f
reg delete "HKLM\SOFTWARE\Microsoft\Windows NT\CurrentVersion\Image File Execution Options\orderdemo.exe" /v PageHeapFlags /f
echo.
echo Page heap is OFF for orderdemo.exe
