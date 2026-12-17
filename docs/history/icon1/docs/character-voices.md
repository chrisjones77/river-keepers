# River Keepers: character voices

The native C game now feeds original dialogue to the ICON1 workstation's
TMS5220 speech synthesizer. This is real emulated hardware playback, with the
existing one-bit bluegrass score paused briefly while someone speaks.

## The cast

| Character | Delivery | A reaction |
| --- | --- | --- |
| Beaver | Warm, falling-pitch emcee | “Banjo emergency! Pick faster!” |
| Detective Quack | Squeaky, clipped duck detective | “That bolt missed its train!” |
| Professor Ribbit | Low, leisurely frog professor | “Crumb smugglers foiled!” |
| Oxy | High, fast, excitable microbe | “Bubble traffic jam! Check the numbers.” |
| Post-Bot | Fixed-pitch paperwork machine | “Stamped! Fish demand receipts.” |

27 lines last 1.3–2.575 seconds each. Each of the six challenges gets a short
spoken hint, a retry reaction, and a payoff. Failed verification says there is
more work to do. Success never claims the real water is drinkable.

The five voices are pitch and timing treatments of the same LPC diphone source.
Station characters animate their mouths while speaking; this is rhythmic mouth
animation, not phoneme-level lip synchronization. Reduced motion disables it.
Captions and the original task instructions remain visible without sound.

## Play

Use `WRBG-Character-Voices-ELKS.img` as the **fileserver disk**. Boot an ICON1
fileserver, wait for its login prompt, then boot the first ICON1 workstation
(slot 1, network node 16). Log into that workstation as `root`, then run:

```
./plant
```

The package is tested with 512 KB per machine and the existing Rel 2.11 ROM.
The ROM is not bundled. Launch on the workstation, not the fileserver console: at 512 KB its boot
service leaves too little free memory for this larger build, and it has no
speech chip. The previous Character Stories disk remains available for Solo
play. ICON2 speech/DAC support is not implemented in this edition.

Use the trackball and building/tool buttons as before. HELP has a clickable
VOICES toggle. `O` toggles voices alone, `B` toggles all sound, `T` toggles only
music, and `M` toggles animation. A short tail already in the chip FIFO can
finish after mute or a scene change; no new speech is fed after cancellation.
Repeated mistakes have an eight-second speech cooldown and no dialogue queue.

## Build and packaging

```
python3 scripts/build-voices.py
make check check-elks-ui elks
python3 scripts/package-voices.py /path/to/LEXICON-ELKS-fileserver.img /new/output.img
```

The packager checks the pinned base disk hash and refuses to overwrite output.
It adds a private `/ws/16/fd.img`; the shared `/ws/default/fd.img` is preserved.
Only in that derivative workstation floppy, optional `basic` and `vi` are
replaced by the game, voice bank and credits. The floppy is padded back to its
full 1.44 MB geometry after mfs edits, so the network BIOS boots it correctly.
Existing source disks and previously delivered game disks are unchanged.

The guest uses a 576-byte clip buffer and a 10,684-byte on-disk bank. It feeds
at most eight bytes when the 16-byte FIFO reports low, without waiting for a
phrase to finish. Scene replacements wait for the old FIFO to drain. Music
and blocking effect beeps yield to speech. Screen copies and clears are split into ten
chunks, and vertical blank waits keep feeding the FIFO. A watchdog and captions handle
missing hardware/data or interrupted speech.

## Evidence and limits

`tests/elks_frontend.sh` covers FIFO capacity, replacement, mute, absent
hardware, timeout and retry cooldown, plus the existing gameplay checks.
`test-trackball.py --workstation` drives the actual emulated trackball and
extracts guest receipts; speech receipts include chip detection, clip count,
asset availability and underrun/watchdog faults. The demo recorder selects
slot 1 and captures that board's actual speaker/TMS audio with its video.

This verifies execution and audio generation in the emulator. Physical ICON
hardware and human listening/intelligibility acceptance are not claimed.
Source and data provenance, transformations and retained third-party notices
are in `assets/voices/README.md` and `vendor/icon-elks/speech/FLITE-COPYING`.
