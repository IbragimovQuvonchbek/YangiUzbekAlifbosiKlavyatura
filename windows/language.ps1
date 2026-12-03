# O'rnatuvchi ishga tushiradi (Windows 8 va yangiroq): o'zbek klaviaturasini til
# ro'yxatiga qo'shadi yoki olib tashlaydi.
param([switch]$MakeDefault, [switch]$Remove)
$ErrorActionPreference = 'Stop'
$tip = '0443:{EB872D18-CAD9-4047-A0B5-68DE19B93E80}{0594106B-E027-4119-8A68-355A870EB745}'

$list = Get-WinUserLanguageList
$uzbek = @($list | Where-Object { $_.LanguageTag -like 'uz-Latn*' })[0]

if ($Remove) {
    $override = Get-WinDefaultInputMethodOverride
    if ($override -and $override.InputMethodTip -eq $tip) { Set-WinDefaultInputMethodOverride }
    if ($uzbek) {
        [void]$uzbek.InputMethodTips.Remove($tip)
        # Foydalanuvchining boshqa o'zbek klaviaturasi bo'lsa, til qoladi.
        if ($uzbek.InputMethodTips.Count -eq 0) { [void]$list.Remove($uzbek) }
        Set-WinUserLanguageList $list -Force
    }
    exit 0
}

if (-not $uzbek) {
    $list.Add('uz-Latn-UZ')
    $uzbek = $list[$list.Count - 1]
    $uzbek.InputMethodTips.Clear()
}
if (-not $uzbek.InputMethodTips.Contains($tip)) { $uzbek.InputMethodTips.Add($tip) }
if ($MakeDefault) {
    # Windows amalda ro'yxatdagi birinchi tilni oladi.
    [void]$list.Remove($uzbek)
    $list.Insert(0, $uzbek)
}
Set-WinUserLanguageList $list -Force
if ($MakeDefault) { Set-WinDefaultInputMethodOverride -InputTip $tip }
