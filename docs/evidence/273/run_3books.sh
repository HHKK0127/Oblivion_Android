#!/usr/bin/env bash
# Re-shoots the three #273 book spreadshots (0x3AA3 / 0x22DB0 / 0x8DCCB).
#
#   bash docs/evidence/273/run_3books.sh before
#   ... install the new APK ...
#   bash docs/evidence/273/run_3books.sh after
#
# Same conditions both times: emulator-5554 at 1920x1200 / 240 dpi, debug
# overlay on, console opened with the same taps, 2 s settle after readbook,
# console and debug panel closed before the shot. Read-only on the repo apart
# from the PNGs and the log.
set -u

ADB="${ADB:-/mnt/c/Users/hiroki.kogarumai/AppData/Local/Android/Sdk/platform-tools/adb.exe}"
SERIAL="${SERIAL:-emulator-5554}"
TAG="${1:?usage: run_3books.sh <before|after>}"
OUT="docs/evidence/273"
LOG="$OUT/${TAG}_run.txt"

ids="0x00003AA3 0x00022DB0 0x0008DCCB"
names="3AA3 22DB0 8DCCB"

: > "$LOG"
{
    echo "== $TAG =="
    "$ADB" -s "$SERIAL" shell wm size
    "$ADB" -s "$SERIAL" shell wm density
    "$ADB" -s "$SERIAL" shell dumpsys window | grep -i "inset" | head -4
    "$ADB" -s "$SERIAL" logcat -c
} >> "$LOG" 2>&1

# Close whatever book is open, then open the debug panel and the console.
"$ADB" -s "$SERIAL" shell input keyevent 4
sleep 1
"$ADB" -s "$SERIAL" shell input tap 42 42
sleep 1
"$ADB" -s "$SERIAL" shell input tap 210 169
sleep 2

i=0
for fid in $ids; do
    i=$((i + 1))
    name=$(echo "$names" | cut -d' ' -f"$i")
    "$ADB" -s "$SERIAL" shell input text "readbook%s${fid}"
    "$ADB" -s "$SERIAL" shell input keyevent 66
    sleep 2
    # ESC closes the console and the IME; the book stays open.
    "$ADB" -s "$SERIAL" shell input keyevent 111
    sleep 1
    # Close the debug panel (X at the top right) so it does not cover the page.
    "$ADB" -s "$SERIAL" shell input tap 1881 37
    sleep 1
    "$ADB" -s "$SERIAL" exec-out screencap -p > "$OUT/${i}0_${TAG}_${name}.png"
    echo "--- $fid -> ${i}0_${TAG}_${name}.png ($(stat -c %s "$OUT/${i}0_${TAG}_${name}.png") bytes)" >> "$LOG"
    "$ADB" -s "$SERIAL" logcat -d | grep -aE "IMG: book=|IMG_UNRESOLVED|book IMG:" | tail -3 >> "$LOG"
    "$ADB" -s "$SERIAL" shell input keyevent 4
    sleep 1
    "$ADB" -s "$SERIAL" shell input tap 42 42
    sleep 1
    "$ADB" -s "$SERIAL" shell input tap 210 169
    sleep 1
done

"$ADB" -s "$SERIAL" shell input keyevent 111
echo "wrote $LOG"
