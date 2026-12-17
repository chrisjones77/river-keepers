#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
mkdir -p build/retained-test
python3 - <<'PY'
from pathlib import Path
s=Path('tests/elks_frontend.sh').read_text()
d=Path('build/retained-test')
for f in ['icon-gfx.h','icon-sound.h']:
 t=s.split('cat > "$tmp/'+f+'" <<\'HEADER\'\n')[1].split('\nHEADER')[0]
 (d/f).write_text(t)
(d/'test-platform.h').write_text(Path('tests/retained_platform.h').read_text())
PY
${CC:-cc} -std=c89 -O1 -g -fsanitize=address,undefined -Wno-deprecated-declarations \
 -Ibuild/retained-test -Isrc tests/retained_render.c src/icon_graphics.c \
 src/game.c src/handoff.c src/trends.c src/scenario_pump.c \
 src/scenario_freshet.c src/scenario_instrument.c -o build/retained-test/test
build/retained-test/test
