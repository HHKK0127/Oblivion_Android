#!/usr/bin/env bash
# 35-book IMG log run for #271 (device). Read-only on the repo; writes only the
# log under docs/evidence/271/.
#
# Guard: refuse to start unless the emulator is idle (last log >= 600 s old).
# Abort if mCurrentFocus changes while running (another session took over).
set -u

ADB="${ADB:-/mnt/c/Users/hiroki.kogarumai/AppData/Local/Android/Sdk/platform-tools/adb.exe}"
SERIAL="${SERIAL:-emulator-5554}"
OUT="${OUT:-docs/evidence/271/04_35_books_log.txt}"
PKG="com.example.oblivion"

last=$("$ADB" -s "$SERIAL" logcat -d -t 1 -v epoch 2>/dev/null | tail -1 | awk '{print int($1)}')
now=$("$ADB" -s "$SERIAL" shell date +%s 2>/dev/null | tr -d '\r')
age=$((now - last))
focus=$("$ADB" -s "$SERIAL" shell dumpsys window 2>/dev/null | grep -m1 mCurrentFocus | tr -d '\r')
echo "idle check: age=${age}s focus=${focus}"
if [ "$age" -lt 600 ]; then
    echo "REFUSE: device active (age ${age}s < 600s)"; exit 2
fi

"$ADB" -s "$SERIAL" shell "setprop log.tag.UIComponent DEBUG"
"$ADB" -s "$SERIAL" logcat -c
: > "$OUT"

while read -r id images; do
    case "$id" in ''|'#'*) continue ;; esac
    # Console: focus the input line, type the command, submit.
    "$ADB" -s "$SERIAL" shell input tap 210 169
    "$ADB" -s "$SERIAL" shell input text "readbook%s${id}"
    "$ADB" -s "$SERIAL" shell input keyevent 66
    sleep 3
    cur=$("$ADB" -s "$SERIAL" shell dumpsys window 2>/dev/null | grep -m1 mCurrentFocus | tr -d '\r')
    if [ "$cur" != "$focus" ]; then
        echo "ABORT: focus changed: $cur" | tee -a "$OUT"
        "$ADB" -s "$SERIAL" shell "setprop log.tag.UIComponent ''"
        exit 3
    fi
    "$ADB" -s "$SERIAL" logcat -d 2>/dev/null | grep -aE "IMG: book=|IMG_UNRESOLVED" | tail -2 >> "$OUT"
    # Close the book so the next readbook is not blocked.
    "$ADB" -s "$SERIAL" shell input keyevent 4
    sleep 1
done < docs/evidence/271/03_35_books.txt

"$ADB" -s "$SERIAL" shell "setprop log.tag.UIComponent ''"
echo "wrote $OUT"
