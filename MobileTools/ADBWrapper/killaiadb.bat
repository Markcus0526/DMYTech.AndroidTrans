REM tasklist /FI "IMAGENAME eq mtadb.exe" 2>NUL | find /I /N "mtadb.exe">NUL
REM if "%ERRORLEVEL%"=="0" taskkill /IM mtadb.exe /F