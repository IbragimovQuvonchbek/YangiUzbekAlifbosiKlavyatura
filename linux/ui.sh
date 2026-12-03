# Terminal ko'rinishi: ranglar, sarlavha, qadamlar. install.sh va uninstall.sh ulaydi.
# Rang faqat haqiqiy terminalda ishlatiladi; NO_COLOR o'rnatilsa o'chadi.
if [ -t 1 ] && [ -z "${NO_COLOR:-}" ] && [ "${TERM:-dumb}" != dumb ]; then
    ESC=$(printf '\033')
    R="$ESC[0m" B="$ESC[1m" DIM="$ESC[2m"
    BLUE="$ESC[38;5;39m" CYAN="$ESC[38;5;51m" TEAL="$ESC[38;5;43m"
    GREEN="$ESC[38;5;78m" YELLOW="$ESC[38;5;221m" RED="$ESC[38;5;203m"
else
    R= B= DIM= BLUE= CYAN= TEAL= GREEN= YELLOW= RED=
fi

line() { printf '%s\n' "  $1────────────────────────────────────────────────────$R"; }

banner() { # $1: sarlavha ostidagi matn
    printf '\n'
    line "$BLUE"
    printf '%s\n' "   $B$CYAN Ö   Ğ   Ş   Ç $R   ${B}Yangi o'zbek harflari$R"
    printf '%s\n' "   $DIM ö   ğ   ş   ç $R   $1"
    line "$TEAL"
    printf '%s\n' "   ${DIM}Muallif $R  ${B}Ibragimov Kuvonchbek$R"
    printf '%s\n' "   ${DIM}GitHub  $R  $BLUE https://github.com/IbragimovQuvonchbek$R"
    printf '%s\n' "   ${DIM}Telegram$R  $BLUE https://t.me/IbragimovQuvonchbek$R"
    line "$GREEN"
}

step() { printf '\n  %s %s\n' "$B$CYAN[$1]$R" "$B$2$R"; }
info() { printf '        %s\n' "$DIM$1$R"; }
ok()   { printf '        %s %s\n' "$GREEN✔$R" "$1"; }
warn() { printf '        %s %s\n' "$YELLOW!$R" "$1"; }
fail() { printf '        %s %s\n' "$RED✘$R" "$1"; }

ask() { # h = ha, y = yo'q; boshqa har qanday javob ham yo'q hisoblanadi
    printf '        %s %s ' "$YELLOW?$R" "$1 $DIM[h/y]$R"
    read -r answer || answer=
    [ -t 0 ] || printf '\n'
    case $answer in h | H | ha | Ha) return 0 ;; esac
    return 1
}
