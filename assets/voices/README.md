# River Keepers character speech

27 original short lines, pre-rendered by icon-elks TTS into TMS5220 LPC.
No cloud TTS, speech ROM extraction, PCM playback, or Rust game runtime.
Each line lasts 1.3–2.575 seconds; the game reads one clip into 576 bytes.

* Beaver: warm descending emcee delivery.
* Quack: raised pitch and clipped timing, absurd duck detective.
* Ribbit: low pitch and longer timing, pompous frog professor.
* Oxy: highest pitch and briskest timing, excitable microbe.
* Post-Bot: fixed pitch, deadpan paperwork machine.

These are five treatments of one diphone source, not five sampled actors.
`dialogue.json` records words, pitch-period setting, offsets and duration.
`plant.vox` is an indexed concatenation; `src/voice_clips.h` is its metadata.
Rebuild both together with `python3 scripts/build-voices.py` (host C compiler).

Provenance: icon-elks commit 1bec3c58ef7545abf9a7136b26153f4967ecf730,
apps/speech/tts.h, tts-rules.h, out/diphones.dat and out/tts.dic.
The diphones were re-encoded from CMU Flite's rms voice. This derivative adds
original dialogue, character pitch, frame timing and a flat robot contour.
Credit Carnegie Mellon University and the University of Edinburgh.
Upstream MIT notice: ../../third_party/icon-elks-LICENSE.
Flite notices: ../../third_party/FLITE-COPYING, obtained from
https://github.com/festvox/flite/blob/master/COPYING .
The source TTS files/data are external dependencies, not bundled here.
Set ICON_ELKS_SPEECH to a directory containing tts.h, tts-rules.h, diphones.dat
and tts.dic from the pinned upstream before regenerating assets.
Character transformations are in build-voices.py.

## Singing prototype

`python3 scripts/build-singing.py` creates `songs` (native QNX frame format),
`singing.json` (words, durations, pitch targets and table indices), and
`qnx/singing_index.h`. It uses these same credited diphones, with original scat,
fixed musical pitches, half-second syllables and a short energy taper. These
are five treatments of the same synthetic source, not sampled character actors.
See `../../qnx/SINGING.md` for the music arrangement and native speech worker.
