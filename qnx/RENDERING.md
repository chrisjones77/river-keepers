# Retained native renderer

This page describes the ICON1 edition. For the ICON2 sampled audio and
16-colour renderer, see the [ICON2 guide](../docs/development.md#build-and-play-on-icon2).

The original dirty-renderer measurements below describe that edition; the singing
extension adds a speech worker and moves the console backup into a separate owned
19,200-byte QNX segment. See [SINGING.md](SINGING.md).

The QNX renderer keeps the static scene and masked character/prop poses in an
owned 64 KiB segment. It updates bounded rectangles on the console's reserved
video page. It never borrows the second hardware video page from QNX.

- `src/retained.h`: scene invalidation, background restoration, pose cache,
  moving decorations and cursor save/restore.
- `src/icon_graphics.c`: clipped, byte-aligned damage rectangles (maximum 16;
  overflow falls back to the whole screen) and opaque-pixel capture masks.
- `qnx/platform.h`: allocation, far-memory transfers and dirty video blits.
- `qnx/hw.a`: native masked sprite blitter. `sprite-blend.S` is its readable
  80186 reference source; the native build assembles the checked-in byte-coded
  routine with Quantum's assembler, without requiring an ELKS toolchain.

## Memory and invalidation

The cache is allocated by the renderer after the input and audio children fork.
Offsets 0–19199 hold the static background. Fifteen 2880-byte slots hold packed
pixels and 2-bit write masks (1440 bytes each). Offset 62400 holds the saved Game
snapshot; its maximum permitted size is 3136 bytes. A 128-byte comparison buffer
avoids adding another whole Game to the constrained near-data segment. The
segment is freed on normal exit and initialization failure unwinds services.

Far offsets are passed through explicitly unsigned values: Quantum C promotes
large literals to long arguments. The native test exercises the highest sprite
slot and saved-state offsets to catch argument-width or segment mistakes.

The masks distinguish untouched scenery from deliberately drawn blue pixels.
Cache keys include position, character/prop, expression, animation pose, blink,
reduced-motion mode and speaking mouth pose. Scene or educational state changes
invalidate the background. Character and decoration movement restore their old
regions, draw the new poses, then composite the cursor last. The title keeps its
existing small animation patches and uses the same cursor handling.

Cursor movement takes priority over a pending decorative animation. It restores
and copies at most two 32×32 rectangles (512 packed bytes before merging).
Animation uses elapsed QNX time, with a 150 ms target interval rather than a
count of idle input loops. This is a scheduling target, not a guaranteed frame
rate. Cold poses and scene transitions still require software drawing.

The input and audio tasks retain their native priorities and 50 ms timers.
No simulation state advances because an animation frame occurs. Reduced motion,
keyboard alternatives, captions, voices and all educational gates remain intact.
If cache allocation fails, the game uses full redraws rather than aborting.

## Repeatable verification

From the repository root:

```
bash tests/retained_render.sh
make check
bash tests/elks_frontend.sh
python3 qnx/prepare.py
python3 qnx/build.py
python3 qnx/install.py
python3 qnx/build_helper.py qnx/blit_test.c --name blit
icon-ci --socket /tmp/river-keepers.sock run --slot 1 --timeout 180 /tmp/blit
python3 qnx/build_helper.py qnx/render_test.c --name bench
icon-ci --socket /tmp/river-keepers.sock run --slot 1 --timeout 180 /tmp/bench
python3 qnx/test_rtos.py --output build/qnx-dirty/evidence
python3 qnx/test_guest.py --grade 1 --scenario 2 --rapid --output build/qnx-dirty/evidence
```

Host tests compare actual dirty-region display updates with complete reference
frames under AddressSanitizer/UBSan. The native blitter test verifies all row
widths 1–18, transparent/opaque/mixed masks, row stride and untouched pixels.
The benchmark measures six cursor frames, six initial animated frames and six
subsequent animated frames per station. Durations use the guest's 50 ms timer;
zero ticks means below that resolution, not zero CPU cost. Voice stress renders
animated stations while playing all 27 clips. Runtime evidence is recorded in
`build/qnx-dirty/evidence/verification.json` with limits and measurements.

## Emulator measurements

Six frames per phase, using the guest's 50 ms clock. The baseline rebuilt each
station on every cursor movement. The subsequent animation phase follows six
initial animated frames; occasional uncached blink poses remain included.

| Station | Previous animated mean | Subsequent cached mean | Cursor-only frames |
| --- | ---: | ---: | ---: |
| Pump / Quack | 1550 ms | 150 ms | below 50 ms |
| Lab / Ribbit | 1350 ms | 158 ms | below 50 ms |
| Aeration / Oxy | 1592 ms | 450 ms | below 50 ms |
| Office / Postbot | 1408 ms | 233 ms | below 50 ms |

The benchmark reported no skipped notes, audio service gaps of at most one
50 ms tick, and both children joined without faults. Full scene changes and
first-time pose capture remain slower; this does not promise constant frame
rate or sub-50-ms end-to-end input latency during a scene transition.

The sample demo is a 103-second feature tour with one solved challenge. It is
not a complete mission. Its speaker and speech audio come from the emulator.
