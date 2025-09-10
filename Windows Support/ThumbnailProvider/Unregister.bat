if not "%1"=="am_admin" (
    powershell -Command "Start-Process -Verb RunAs -FilePath '%0' -ArgumentList 'am_admin', '%~dp0'"

    exit /b
)

cd /D "%~dp0"

Regsvr32.exe /u ThumbnailProvider.dll
pause