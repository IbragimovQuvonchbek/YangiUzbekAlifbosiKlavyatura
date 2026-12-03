@echo off
rem Sinov modulini olib tashlaydi. Administrator sifatida ishga tushiring.
set DIR=%ProgramFiles%\UzbekNewTest7
powershell -NoProfile -Command "Set-WinDefaultInputMethodOverride"
powershell -NoProfile -Command "$l = Get-WinUserLanguageList; $u = $l | Where-Object LanguageTag -like 'uz-Latn*'; if ($u) { [void]$l.Remove($u); Set-WinUserLanguageList $l -Force }"
"%SystemRoot%\SysWOW64\regsvr32.exe" /s /u "%DIR%\x86\uzbek-new.dll"
"%SystemRoot%\System32\regsvr32.exe" /s /u "%DIR%\x64\uzbek-new.dll"
rmdir /s /q "%DIR%"
rmdir /s /q "%ProgramFiles%\UzbekNewTest5" 2>nul
rmdir /s /q "%ProgramFiles%\UzbekNewTest4" 2>nul
rmdir /s /q "%ProgramFiles%\UzbekNewTest3" 2>nul
rmdir /s /q "%ProgramFiles%\UzbekNewTest2" 2>nul
rmdir /s /q "%ProgramFiles%\UzbekNewTest" 2>nul
echo Olib tashlandi. Fayl band bo'lsa, qayta yoqib yana bir marta ishga tushiring.
pause
