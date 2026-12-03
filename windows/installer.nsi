; setup.exe. Yig'ish: scripts/build-windows.sh
Unicode true
!include "MUI2.nsh"
!include "x64.nsh"
!include "WinVer.nsh"

!define VERSION "0.2.0"
!define NAME "Yangi o'zbek harflari"
!define AUTHOR "Ibragimov Kuvonchbek"
!define GITHUB "https://github.com/IbragimovQuvonchbek"
!define TELEGRAM "https://t.me/IbragimovQuvonchbek"
!define TIP "0443:{EB872D18-CAD9-4047-A0B5-68DE19B93E80}{0594106B-E027-4119-8A68-355A870EB745}"
!define UNKEY "Software\Microsoft\Windows\CurrentVersion\Uninstall\UzbekNew"

Var ModuleDir
Name "${NAME}"
OutFile "${OUT}"
RequestExecutionLevel admin
BrandingText "${AUTHOR}"
SetCompressor /SOLID lzma

!define MUI_ICON "assets\icon.ico"
!define MUI_UNICON "assets\icon.ico"
!define MUI_HEADERIMAGE
!define MUI_HEADERIMAGE_RIGHT
!define MUI_HEADERIMAGE_BITMAP "assets\header.bmp"
!define MUI_WELCOMEFINISHPAGE_BITMAP "assets\sidebar.bmp"
!define MUI_ABORTWARNING

!define MUI_WELCOMEPAGE_TITLE "${NAME}"
!define MUI_WELCOMEPAGE_TEXT "o', g', sh, ch yozing va o'ng Shift'ni bosing: ö, ğ, ş, ç.$\r$\n$\r$\nYozgan matningiz saqlanmaydi va hech qayerga yuborilmaydi.$\r$\n$\r$\nMuallif: ${AUTHOR}$\r$\nGitHub: github.com/IbragimovQuvonchbek$\r$\nTelegram: t.me/IbragimovQuvonchbek$\r$\n$\r$\nDavom etishdan oldin ochiq hujjatlaringizni saqlang."
!insertmacro MUI_PAGE_WELCOME
!define MUI_COMPONENTSPAGE_SMALLDESC
!insertmacro MUI_PAGE_COMPONENTS
!insertmacro MUI_PAGE_INSTFILES
!define MUI_FINISHPAGE_TITLE "O'rnatildi"
!define MUI_FINISHPAGE_TEXT "Tugatish uchun kompyuter qayta yoqiladi.$\r$\n$\r$\n'Tugatish'ni bosishdan oldin ochiq hujjatlaringizni saqlang.$\r$\n$\r$\nBoshqa foydalanuvchi uchun administrator paroli bilan o'rnatilgan bo'lsa, tilni Sozlamalardan qo'lda qo'shing."
!define MUI_FINISHPAGE_BUTTON "Tugatish"
!define MUI_FINISHPAGE_LINK "Telegram: t.me/IbragimovQuvonchbek"
!define MUI_FINISHPAGE_LINK_LOCATION "${TELEGRAM}"
!define MUI_PAGE_CUSTOMFUNCTION_LEAVE RestartNow
!insertmacro MUI_PAGE_FINISH

!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_LANGUAGE "Uzbek"

VIProductVersion "${VERSION}.0"
VIAddVersionKey /LANG=${LANG_UZBEK} "ProductName" "${NAME}"
VIAddVersionKey /LANG=${LANG_UZBEK} "CompanyName" "${AUTHOR}"
VIAddVersionKey /LANG=${LANG_UZBEK} "FileDescription" "${NAME} o'rnatuvchisi"
VIAddVersionKey /LANG=${LANG_UZBEK} "FileVersion" "${VERSION}"
VIAddVersionKey /LANG=${LANG_UZBEK} "LegalCopyright" "${AUTHOR}"

!macro Regsvr FLAGS ARCH SYSDIR
    ExecWait '"${SYSDIR}\regsvr32.exe" /s ${FLAGS} "$ModuleDir\${ARCH}\uzbek-new.dll"' $0
!macroend

Section "Dastur (shart)" SecCore
    SectionIn RO
    SetOutPath "$INSTDIR"
    File "assets\icon.ico"
    File "language.ps1"
    ; Har o'rnatishda yangi papka: band yoki o'chirishga belgilangan eski DLL'ga tegilmaydi.
    System::Call 'kernel32::GetTickCount() i.r2'
    StrCpy $ModuleDir "$INSTDIR\v${VERSION}-$2"
    SetOutPath "$ModuleDir\x86"
    File "${DLL86}"
    ${If} ${RunningX64}
        SetOutPath "$ModuleDir\x64"
        File "${DLL64}"
        ${DisableX64FSRedirection}
        !insertmacro Regsvr "" x64 "$SYSDIR"
        ${EnableX64FSRedirection}
        StrCmp $0 0 0 failed
        !insertmacro Regsvr "" x86 "$WINDIR\SysWOW64"
    ${Else}
        !insertmacro Regsvr "" x86 "$SYSDIR"
    ${EndIf}
    StrCmp $0 0 registered
    failed:
        ; Yarim o'rnatilgan holat qolmasin.
        ${If} ${RunningX64}
            ${DisableX64FSRedirection}
            ExecWait '"$SYSDIR\regsvr32.exe" /s /u "$ModuleDir\x64\uzbek-new.dll"'
            ${EnableX64FSRedirection}
        ${EndIf}
        Delete /REBOOTOK "$ModuleDir\x64\uzbek-new.dll"
        Delete /REBOOTOK "$ModuleDir\x86\uzbek-new.dll"
        RMDir /REBOOTOK "$ModuleDir\x64"
        RMDir /REBOOTOK "$ModuleDir\x86"
        RMDir /REBOOTOK "$ModuleDir"
        Abort "Modulni ro'yxatga olib bo'lmadi (kod $0)."
    registered:

    SetOutPath "$INSTDIR"
    WriteRegStr HKLM "${UNKEY}" "ModuleDir" "$ModuleDir"
    WriteUninstaller "$INSTDIR\uninstall.exe"
    WriteRegStr HKLM "${UNKEY}" "DisplayName" "${NAME}"
    WriteRegStr HKLM "${UNKEY}" "DisplayVersion" "${VERSION}"
    WriteRegStr HKLM "${UNKEY}" "Publisher" "${AUTHOR}"
    WriteRegStr HKLM "${UNKEY}" "DisplayIcon" "$INSTDIR\icon.ico"
    WriteRegStr HKLM "${UNKEY}" "URLInfoAbout" "${GITHUB}"
    WriteRegStr HKLM "${UNKEY}" "UninstallString" '"$INSTDIR\uninstall.exe"'
    WriteRegDWORD HKLM "${UNKEY}" "NoModify" 1
    WriteRegDWORD HKLM "${UNKEY}" "NoRepair" 1
SectionEnd

Section "Asosiy til qilib o'rnatish" SecDefault
SectionEnd

; Til ro'yxatiga qo'shish. Windows 7 da PowerShell buyruqlari yo'q, input.dll ishlatiladi.
Section "-til"
    ${If} ${AtLeastWin8}
        StrCpy $1 ""
        ${If} ${SectionIsSelected} ${SecDefault}
            StrCpy $1 "-MakeDefault"
        ${EndIf}
        ${DisableX64FSRedirection}
        nsExec::ExecToLog '"$SYSDIR\WindowsPowerShell\v1.0\powershell.exe" -NoProfile -ExecutionPolicy Bypass -File "$INSTDIR\language.ps1" $1'
        Pop $0
        ${EnableX64FSRedirection}
        StrCmp $0 0 +2
            MessageBox MB_ICONEXCLAMATION "Tilni avtomatik qo'shib bo'lmadi.$\r$\nSozlamalar > Til bo'limidan O'zbek klaviaturasini qo'shing." /SD IDOK
    ${Else}
        System::Call 'input.dll::InstallLayoutOrTip(w "${TIP}", i 0) i.r0'
        ${If} ${SectionIsSelected} ${SecDefault}
            System::Call 'input.dll::SetDefaultLayoutOrTip(w "${TIP}", i 0) i.r0'
        ${EndIf}
    ${EndIf}
SectionEnd

!insertmacro MUI_FUNCTION_DESCRIPTION_BEGIN
    !insertmacro MUI_DESCRIPTION_TEXT ${SecCore} "Klaviatura moduli."
    !insertmacro MUI_DESCRIPTION_TEXT ${SecDefault} "O'zbek tili ro'yxatda birinchi bo'ladi va yoqilganda tanlanadi. Klaviatura joylashuvi AQShniki. Ba'zi ilovalar tilni ham shu ro'yxatdan oladi."
!insertmacro MUI_FUNCTION_DESCRIPTION_END

Function .onInit
    ${IfNot} ${AtLeastWin7}
        MessageBox MB_ICONSTOP "Windows 7 yoki yangiroq kerak." /SD IDOK
        Abort
    ${EndIf}
    ${If} ${RunningX64}
        SetRegView 64
        StrCpy $INSTDIR "$PROGRAMFILES64\UzbekNew"
    ${Else}
        StrCpy $INSTDIR "$PROGRAMFILES\UzbekNew"
    ${EndIf}
FunctionEnd

; Jim o'rnatishda (/S) bu sahifa yo'q, shuning uchun qayta yoqilmaydi.
; Reboot ochiq dasturlarni majburan yopmaydi.
Function RestartNow
    Reboot
FunctionEnd

Function un.onInit
    ${If} ${RunningX64}
        SetRegView 64
    ${EndIf}
FunctionEnd

Section "Uninstall"
    ${If} ${AtLeastWin8}
        ${DisableX64FSRedirection}
        nsExec::ExecToLog '"$SYSDIR\WindowsPowerShell\v1.0\powershell.exe" -NoProfile -ExecutionPolicy Bypass -File "$INSTDIR\language.ps1" -Remove'
        Pop $0
        ${EnableX64FSRedirection}
    ${Else}
        System::Call 'input.dll::InstallLayoutOrTip(w "${TIP}", i 1) i.r0'  ; ILOT_UNINSTALL
    ${EndIf}
    ReadRegStr $ModuleDir HKLM "${UNKEY}" "ModuleDir"
    ${If} ${RunningX64}
        !insertmacro Regsvr "/u" x86 "$WINDIR\SysWOW64"
        ${DisableX64FSRedirection}
        !insertmacro Regsvr "/u" x64 "$SYSDIR"
        ${EnableX64FSRedirection}
    ${Else}
        !insertmacro Regsvr "/u" x86 "$SYSDIR"
    ${EndIf}

    ; Barcha versiya papkalari. Band fayllar keyingi qayta yoqishda o'chiriladi.
    FindFirst $3 $4 "$INSTDIR\v*"
    next:
        StrCmp $4 "" end
        Delete /REBOOTOK "$INSTDIR\$4\x64\uzbek-new.dll"
        Delete /REBOOTOK "$INSTDIR\$4\x86\uzbek-new.dll"
        RMDir /REBOOTOK "$INSTDIR\$4\x64"
        RMDir /REBOOTOK "$INSTDIR\$4\x86"
        RMDir /REBOOTOK "$INSTDIR\$4"
        FindNext $3 $4
        Goto next
    end:
    FindClose $3
    Delete "$INSTDIR\language.ps1"
    Delete "$INSTDIR\icon.ico"
    Delete "$INSTDIR\uninstall.exe"
    RMDir /REBOOTOK "$INSTDIR"
    DeleteRegKey HKLM "${UNKEY}"
    IfRebootFlag 0 done
        MessageBox MB_YESNO "O'chirishni tugatish uchun kompyuter qayta yoqilsinmi?" /SD IDNO IDNO done
        Reboot
    done:
SectionEnd
