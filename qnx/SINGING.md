# Native singing band prototype

This page describes the ICON1 edition. For the ICON2 sampled audio and
16-colour renderer, see the [ICON2 guide](../docs/development.md#build-and-play-on-icon2).

Five original two-second scat calls use the ICON's TMS5220 through QNX Speech
Administrator. The one-bit speaker supplies an independent accompaniment. The
speech chip sings one part at a time; the speaker remains monophonic too.

| Character | Scat | Register |
| --- | --- | --- |
| Beaver | Dum dee dum doo | Middle |
| Quack | Quack a doo dah | Rising answer |
| Ribbit | Bom ba dee dum | Low |
| Oxy | Doo bee dee doo | Bouncing third/fifth |
| Postbot | Beep bop beep boop | Repeated, mechanical notes |

Each syllable occupies twenty 25 ms LPC frames. Voiced frames receive a fixed
musical pitch while consonants keep their unvoiced excitation. Pitch indices
are chosen from the emulator's TMS5220 table for G, C and D harmony; G-key
notes are within 50 cents of their targets. This produces coarse pitch steps,
not arbitrary-frequency synthesis. Vocal energy is lifted two table steps,
capped at 7, with a short syllable-end taper. No PCM playback or recorded
instruments are used by the guest. The source diphones and attribution are
shared with the existing dialogue bank; see `assets/voices/README.md`.

## Arrangement and interaction

The normal native score now runs at 120 BPM, with eight eighth notes per bar.
Five 50 ms subdivisions let one speaker alternate bass notes, offbeat chord
arpeggios, hammer-on attacks, rolls and turnaround pickups. These are sequential
notes, not simultaneous instruments. Focus/deferral/ending moods remain calmer.
Station melodies and observed-state adaptations are preserved.

A vocal call can start at a four-bar boundary in exploration, changed-awaiting-
test or verified moods. Calls follow at least four quiet seconds after spoken
instructions. Challenge-focus music has no automatic singing. During a call,
the accompaniment becomes sparse bass and short offbeat chops. Captions show
the scat and station mouths animate; caption changes use small dirty regions.

Spoken hints interrupt singing and pause the music. **O** disables voices and
singing; **T** disables music and singing; **B** mutes everything. Existing
on-screen controls do the same. A missing song bank disables singing without
removing ordinary dialogue or the instrumental score.

## Native concurrency

Speech Administrator can block a caller for over a second. Sending LPC frames
from the music task therefore skipped beats, even with smaller packets. The
working design has four application processes:

- Renderer, priority 8: game/UI, dirty rectangles, owned scene and console caches.
- Input, priority 6: keyboard, trackball and ordered event queue.
- Music, priority 7: beat clock, speaker ISR, score and dialogue/singing state.
- Speech worker, priority 7: the only process that blocks on Speech Administrator.

The speech worker sends a ready/completion message to the music task. The music
task uses a conditional receive and replies with a copied frame packet when it
has work. It never waits for a speech transfer. Idle exchanges keep the worker
alive through long muted periods. Cancellation resets pending speech before
new hints; normal shutdown waits for the speech worker, then the input/music
children, before restoring the console. The 19,200-byte console backup now uses
an owned QNX segment, leaving room in near data for the 4,860-byte singing bank.
The existing 64 KiB scene/sprite cache is unchanged.

## Rebuild and tests

```
python3 scripts/build-singing.py
python3 tests/singing_assets.py
cc -std=c89 -Isrc -Iqnx tests/band.c -o build/band-test
./build/band-test
make check
make check-retained
bash tests/elks_frontend.sh
python3 qnx/prepare.py
python3 qnx/build.py --socket /tmp/river-keepers.sock
python3 qnx/install.py --socket /tmp/river-keepers.sock
```

Native helpers: `singing_test.c` exercises all five parts with redraw load,
spoken-hint interruption and mute behavior; `sync_test.c` checks the downbeat,
phrase duration and continued accompaniment; `singing_idle_test.c` checks speech
after 25 seconds muted. Existing mission, controls, voice and redraw tests still
apply. Helpers use `qnx/build_helper.py` and the current native object files.

The isolated synchronization test observed a 2,250 ms busy interval for the
2,025 ms phrase, starting on score step 32, with zero skipped notes and a maximum
music-task service gap of 50 ms. The all-character redraw test also recorded
zero skips and speech faults. Emulated timing and rendered footage are checked;
physical hardware and separate human listening acceptance remain unverified.

## Playback level limitation

The final 112-second fresh-boot recording includes all five singers, eleven
phrases, five spoken introductions, zero skipped notes and a clean worker join.
The unchanged emulator mixer can exceed full scale when the speech chip and
speaker overlap: the final raw float capture peaks at 1.2993. Lowering the LPC
energy ceiling did not eliminate every peak. The downloadable demo applies a
constant 0.65 gain before AAC encoding, with no added instruments or replacement
audio. Live emulator playback can still clip; mixer headroom needs a separate
emulator fix before treating this as a polished audio release.

Pitch reference: [MAME TMS5110/TMS5220 coefficient tables](https://raw.githubusercontent.com/mamedev/mame/master/src/devices/sound/tms5110r.hxx), checked against the local emulator table in `crates/icon-core/src/devices/tms5220.rs`.
