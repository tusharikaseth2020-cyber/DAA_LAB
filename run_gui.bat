@echo off
cd /d "%~dp0"
where py >nul 2>nul && (start "" http://localhost:8000 & py -m http.server 8000 & exit /b)
where python >nul 2>nul && (start "" http://localhost:8000 & python -m http.server 8000 & exit /b)
echo Python 3 was not found. Open index.html directly, or install Python 3 for the local server.
pause
