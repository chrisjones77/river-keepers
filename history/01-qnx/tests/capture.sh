#!/bin/sh
# Capture an already-running native Pascal game. Does not start/save a system disk.
# Precondition: game is waiting for numeric input on workstation SLOT (default1).
set -eu
: "${ICON_CI_SOCKET:?Set ICON_CI_SOCKET to the test emulator socket}"
ci=${ICON_CI:-icon-ci}
slot=${SLOT:-1}
out=${1:-evidence}
mkdir -p "$out"
for pair in 21:overview 22:incident 23:trends 24:handoff; do
 key=${pair%%:*}; name=${pair#*:}
 "$ci" --socket "$ICON_CI_SOCKET" type "$slot" "$key\r"
 "$ci" --socket "$ICON_CI_SOCKET" idle 2
 "$ci" --socket "$ICON_CI_SOCKET" screenshot "$slot" "$out/$name.ppm"
 "$ci" --socket "$ICON_CI_SOCKET" screen "$slot" > "$out/$name.txt"
done
printf '%s\n' 'Captured current native text state; inspect images and record scenario/input sequence.'
