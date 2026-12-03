@echo off
rem Sinov o'rnatuvchisi. O'ng tugma - "Administrator sifatida ishga tushirish".
set DIR=%ProgramFiles%\UzbekNewTest6
mkdir "%DIR%\x64" "%DIR%\x86"
copy /y "%~dp0x64\uzbek-new.dll" "%DIR%\x64\"
copy /y "%~dp0x86\uzbek-new.dll" "%DIR%\x86\"
"%SystemRoot%\System32\regsvr32.exe" /s "%DIR%\x64\uzbek-new.dll" || echo XATO: 64 bit ro'yxatga olinmadi
"%SystemRoot%\SysWOW64\regsvr32.exe" /s "%DIR%\x86\uzbek-new.dll" || echo XATO: 32 bit ro'yxatga olinmadi
powershell -NoProfile -Command "$l = Get-WinUserLanguageList; if (-not ($l | Where-Object LanguageTag -like 'uz-Latn*')) { $l.Add('uz-Latn-UZ') }; $u = $l | Where-Object LanguageTag -like 'uz-Latn*'; $u.InputMethodTips.Clear(); $u.InputMethodTips.Add('0443:{EB872D18-CAD9-4047-A0B5-68DE19B93E80}{0594106B-E027-4119-8A68-355A870EB745}'); Set-WinUserLanguageList $l -Force"
echo.
echo Til o'z-o'zidan ENG ga qaytmasligi uchun "O'zbek (yangi)" asosiy qilinishi mumkin.
set ANSWER=y
set /p ANSWER=Asosiy klaviatura qilinsinmi? [h/y] 
if /i "%ANSWER%"=="h" powershell -NoProfile -Command "Set-WinDefaultInputMethodOverride -InputTip '0443:{EB872D18-CAD9-4047-A0B5-68DE19B93E80}{0594106B-E027-4119-8A68-355A870EB745}'; $l = Get-WinUserLanguageList; $u = $l | Where-Object LanguageTag -like 'uz-Latn*'; [void]$l.Remove($u); $l.Insert(0, $u); Set-WinUserLanguageList $l -Force"
echo Tayyor. Kompyuterni qayta yoqing yoki tizimdan chiqib qayta kiring.
rem Win+Space bilan o'zbek tilini tanlang.
pause
