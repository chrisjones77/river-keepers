# River Keepers — native QNX port

The full treatment-plant game runs as a **native Quantum C application on
ICON QNX 2.05b / SSW 4.10.05**. This is distinct from the ELKS binary.

Preserved from the shared game source:

- Original animated title artwork and banjo-playing beaver.
- Quack, Professor Ribbit, Oxy and Postbot, with their animated station stories.
- All six trackball challenges: inspection, clean sample transport, repair,
  capacity adjustment, calibration and graph-based verification.
- All three missions, grade 4–5 and grade 6–8 target sizes, retry feedback,
  learning cards, water tour, badges and auditable handoffs.
- Adaptive one-bit bluegrass: station arrangements and situation changes.
- All 27 original character voice clips, captions and voice/music mute options.
- Keyboard alternatives, reduced motion, restart and next-mission controls.

## Play

Boot `dist/WRBG-River-Keepers-QNX-Singing.img` as the ICON fileserver disk with the
Rel 2.11 ROM and an original-ICON workstation. Configure 1 MiB RAM. Log into
the workstation (`root` / `superuser` on this task's disk) and type:

```
sh /plant/run
```

Roll the trackball and press ACTION to click buildings/tools. Right ACTION
returns to the map. Input samples and music now run independently of redraws.
Dirty rectangles and cached sprites avoid rebuilding scenes for cursor movement
and ordinary animation. Cold poses and scene changes still require software
drawing. See [RENDERING.md](RENDERING.md) for the cache and verification details. Q quits and restores the text
console, default palette, keyboard echo/editing and speaker interrupt vector.
Use an ordinary text console, without another graphical/trackball application
running. This is tested in the emulator, not qualified on physical hardware.

Keyboard: 1 help, 2 map, 3 incident, 4 trends, 5 handoff, 6 station; B all sound,
T music, O voices, M motion, L water tour, N next mission, R restart, Q quit.
Arrow alternatives use the ICON keypad with Cursor Lock; Space activates.
The game remains fictional educational play, not real treatment-plant control.

A singing prototype adds five character scat parts over a 120 BPM accompaniment.
See [SINGING.md](SINGING.md) for controls, pitch limits and validation.

## Native RTOS services

The game forks an input task (priority 6) and an audio task (priority 7), while
the game/renderer runs at priority 8. Native message passing carries input
batches, score context, voice requests and stop acknowledgements. QNX timers
wake the service tasks every 50 ms. Speech uses the OS Speech Administrator;
the music task alone owns the speaker interrupt vector. A separate speech
worker delivers LPC frames so a blocking speech transfer cannot stall the beat. See [RTOS.md](RTOS.md)
for queue, ownership and lifecycle contracts. There is no Neutrino dependency.

Only the console's reserved video page is written. A software backbuffer keeps
partly constructed scenes out of view; the other hardware page is not safe to
borrow from QNX's memory allocator.

## Rebuild

The period toolchain was recovered from the
[QNX 2.21 preservation image](https://archive.org/details/qnx_2.21_86box).
See [standalone setup](../docs/development.md). Prepare a separate copy of an
existing ICON disk; preserve the original.
The native compiler, assembler and linker run inside that QNX guest.

On the host, Python with `pycparser` and Clang are required:

```
python3 qnx/prepare.py
python3 qnx/build.py --socket /tmp/river-keepers.sock
python3 qnx/install.py --socket /tmp/river-keepers.sock
```

Run those from the repository root. The fileserver must be logged in on slot 0.
The linker reserves 4096 bytes of stack per task for the input FIFO and native
service calls. `build.py --incremental` can reuse unchanged objects within the
same live development guest; use the default full build after loading another
guest disk or changing its objects.

Build/install replace the mounted floppy with a scratch transfer disk and use
`/tmp` and `/plant` on the task disk. Save any important mounted floppy first.
The source retains shared frontend adapters for regression tests; this repository
documents and ships the native ICON1 QNX target.

`prepare.py` reads the shared `src/frontend.c` and explicit QNX adapters,
and uses a C AST to produce K&R-compatible code. It gives structure members
unique names (required by this old compiler), removes ANSI prototypes, expands
array bounds, and splits compilation to fit the assembler's symbol arena.
Unsigned long diagnostic counters become signed longs; their bounded gameplay
values do not approach the sign bit. Generated sources are in `build/qnx/`.
This is a purpose-built converter for this game's C89 source, not a general C
translator. The source game remains the authoritative editable implementation.

The original packed LPC clips are expanded into the Speech Administrator's
12-byte frame format. `build/qnx/voices` contains all 27 clips. The native
program and bank are installed as `/plant/plant` and `/plant/voices`.
No Rust is used in the guest application. The optional recording/probe tools
are host-side clients of the existing Rust emulator core.

## Verification

`qnx/test_guest.py` plays missions through actual mouse movements and ACTION
keys; it does not inject game state. For example:

```
python3 qnx/test_guest.py --grade 1 --scenario 2
python3 qnx/test_guest.py --grade 1 --scenario 2 --rapid
python3 qnx/test_voices.py
python3 qnx/test_rtos.py
```

The evidence directory records completed native missions in both grade modes,
including deliberate wrong guesses and contaminated-sample retries. Exit
receipts check verification, handoff, speech faults, music and learning state.
The separate speech stress test plays all 27 clips consecutively. Server reply
3 means idle; waiting for that reply after the final frame prevents premature
completion and the alternating timeouts found during development.
The redraw stress test deliberately leaves the renderer busy for three seconds
while sending twelve alternating movements and two ACTION presses. It checks
that queued samples survive, notes continue, mute works and both children stop.
The ordinary `make check` and `tests/elks_frontend.sh` checks also protect the
shared rules and existing frontend behavior. Final artifact hashes and capture
metadata are in `build/qnx-rtos/evidence/verification.json`.

Synthesized output is captured from the emulator's actual speaker and speech
chip. Machine checks do not substitute for a separate human listening review.
