# WRBG fictional plant game 0.1.0

Native ICON QNX build: [build, play and test instructions](qnx/README.md).
The shared game also retains its ELKS target.

A turn-based plant mystery for the original ICON project. All values and processes
are invented for play. This is not engineering software or operator training.
There is no live plant data or control path. Gameplay is turn based; animation,
input sampling and music use platform timers.

**Delivery status:** the graphical game runs under both native ICON QNX and ELKS
in the emulator. The Quantum C QNX edition has independent native input and audio
tasks, animated characters, trackball challenges, adaptive bluegrass and speech.
See [QNX build and tests](qnx/README.md) and [task architecture](qnx/RTOS.md).
The ELKS cross-toolchain and Solo ICON route remain available in [ELKS.md](ELKS.md).
Host previews, ELKS captures and native QNX evidence are identified separately.

## Host play and verification

```
cd icon/wrbg-plant
make check preview
./build/plant 0 1
```

Arguments are scenario `0..2` and seed `0..996`, strict decimal. Omitted values are
0 and 1. Seeds change initial flow by 0..2 game bands. Same seed and actions give
identical results. Build needs a C89-capable host compiler and POSIX make/sh.
No Rust, browser, downloaded libraries or assets are needed.

Enter a key followed by Return. `1` help, `2` overview, `3` incident, `4` trends,
`5` log/handoff, `6` action costs; `r` restart, `n` next scenario, `q` exit.
`w` wait, `i` inspect, `s` sample, `p` repair, `c` increase capacity, `k` calibrate,
`v` verify, `e` escalate, `d` document, `f` defer, `h` finish.
Screens consume no time. Accepted actions do; rejected actions change nothing.
EOF exits the host game. Function keys are reserved for a qualified guest adapter;
the current game uses numeric/letter keys, with no guessed escape sequences.

## Guest Pascal edition (available-toolchain route)

`src/plant.pas` is an independent, standard Pascal implementation of the same
three scenario rules at fixed seed 1. It is **interpreted**, not a compiled C
native executable. Its audit records actions (the C core additionally records
alarm, verification and end events); its trend list stores ticks 1..24 (C retains
a 24-entry ring including initial tick until it rolls out). Full byte-level
cross-language parity is not claimed.

Use your own permitted ICON ROM and QNX system image, outside this package.
The qualified environment discovered during this task is QNX 2.05b / SSW4.10.05,
with WATCOM Pascal V3.2. The wrapper needs a working graphical task environment;
a network workstation succeeded where a solo fileserver failed to start GKS.

Transfer `plant.pas` with `icon-ci put fd ... /plant.pas --text` onto a blank
in-memory diskette, then on the workstation run `pascal 2:/plant.pas`.
After the editor loads, enter `run`. Use the same letter and digit keys as the host,
one key followed by Return. The prompt must be on its own line: this Watcom
console reads input from the beginning of the screen line. `write` before
`readln` caused the prompt text to be read as a command; `writeln` fixes it.
Exit with `q`; redirected EOF and Ctrl-D are not qualified.
Primary guest tests passed all three resolution routes and instrument deferral;
see docs/verification.md.
The game restarts and switches scenarios in memory; no disk save is required.

## Quantum C candidate

Upstream `../mmcolour/README.md` and `../nvram/README.md` document Quantum C 3.00:
`cc file.c c=program`. This does not establish ANSI prototype support.
`tools/guest-source.py` creates a single-file K&R-style candidate in
`build/plant.c`. Its transformation is host checked; it still requires actual
Quantum qualification. First qualify `probes/hello.c`, then the generated game.
The available system image has no `/cmds/cc`, `cc1`, `cc2`, `asm`, or `/lib`.
No compiler or proprietary library is redistributed.

## Package

`sh tools/package.sh` makes a source-only archive in `dist/`.
`ICON_CLI=/path/to/icon-cli sh tools/package.sh --disk` also makes a blank QNX
source diskette containing the standalone Pascal game and hello source. It has
no ROM, OS or interpreter; use it with an already provisioned system.
No release publication, commit, push or deployment is performed by these tools.

See `docs/player-guide.md`, `docs/model.md`, `docs/screens.md` and
`docs/target-baseline.md`. Generated builds/previews and evidence are ignored.

## ELKS graphics edition

See [ELKS.md](ELKS.md) for the C cross-toolchain, standalone graphical game,
separate boot disk, controls and guest verification commands.

### River Keepers update

The ELKS frontend now offers an animated plant map, four illustrated workstations,
contextual action menus, a beaver companion and three session badges. See
[ELKS controls](ELKS.md) and [ICON game research](docs/icon-game-inspiration.md).

The sound edition adds original short speaker cues and **B** to mute. Enable
the emulator window's Sound control. See [sound setup](ELKS.md).

The bluegrass edition loops the original **Clarifier Breakdown**. **T** toggles music; **B** mutes music and effects.

### Trackball classroom edition

Buildings, tools, lessons and navigation are clickable. Six field activities
require observation, careful pointer movement, measurement matching and graph
reading. Two target-size/difficulty modes support grades 4–5 and 6–8, with free
retries, keyboard alternatives and a water-treatment tour. See the
[classroom guide](docs/classroom-guide.md). Designed for these ages; not yet
classroom-tested.

### Character speech (ICON1 workstation)

The [character voices guide](docs/character-voices.md) describes the 27-line
TMS5220 cast, spoken challenge hints, talking mouths, captions, voice toggle,
and separate workstation disk package. Use the previous Character Stories edition for Solo play; this speech edition
requires the ICON1 workstation. Rebuild the LPC bank with
`python3 scripts/build-voices.py`; package with `scripts/package-voices.py`.
