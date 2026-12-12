# River Keepers

A ridiculous, musical water-treatment mystery for the **ICON and ICON2**,
written in C and running natively on historical QNX 2. Roll the trackball between
stations, help expressive characters solve problems, and keep the river flowing
to the station’s bluegrass score.

ICON1 plays the one-bit band with synthesized voices. The native ICON2 build uses a
320×240 16-colour display and on-screen dialogue. The beaver picks on the title
screen, the station buildings are clickable on the illustrated map, and Quack
helps you check three pump mounts for a wobble. At the pump station, bass rings
under banjo rolls and mandolin chops, and Quack answers with sampled calls.
Ribbit shakes sample bottles, Oxy works a concertina, and Post-Bot scrapes a
washboard with a stamp. Each plays along with the station tune and reacts to
trackball hits and misses. Carry a sample through Ribbit’s lab, match Oxy’s
blower capacity to the load, and give Post-Bot the evidence for the next shift.
Turn music off to hear
the short brushed chords used for action feedback outside the pump. Both
executables use the same missions, characters and trackball challenges.

![River Keepers title running in the ICON1 emulator](docs/media/icon1-title.png)

![Nine ICON2 emulator frames showing three station characters, the trackball tools, the evidence plot and the band at shift change](docs/media/icon2-crew.png)

## Pick it up with a coding agent

Use the public [ICON QNX Native C skill](https://github.com/chrisjones77/skills/tree/main/icon-qnx-native-c).
Its [installation and usage guide](https://github.com/chrisjones77/skills/blob/main/icon-qnx-native-c/README.md)
helps a new contributor find the tools and work with historical QNX. The skill is
optional; this repository contains its own build directions.

```text
Use $icon-qnx-native-c to work on this River Keepers checkout.
Read AGENTS.md and docs/development.md. Select the intended hardware target,
run the host checks, and explain any missing native-development dependencies
before making gameplay changes.
```

## The game

- Animated banjo-playing beaver title screen and four station characters.
- Trackball challenges for inspection, clean sampling, repair, capacity,
  calibration and verification.
- Three missions with grade 4–5 and grade 6–8 interaction sizes and feedback.
- Native input, music and speech-worker tasks independent of scene drawing.
- Cached sprites and dirty rectangles, adaptive bluegrass, 27 spoken lines and
  five short pitch-controlled scat parts.
- Keyboard alternatives, captions, sound controls and reduced motion.

The processes, numbers and incidents are invented for educational play. This is
not operator training, engineering software or a live plant-control interface.

## Target and dependencies

The established target is ICON1 with 1 MiB RAM, Rel 2.11 ROM, QNX 2.05b /
SSW 4.10.05 and Quantum C. Use [icon-emu](https://github.com/danifunker/icon-emu)
with separately obtained system media and tools. No ROM, OS image, compiler,
SDK library or prelinked native executable is included here.

[Development and native build](docs/development.md) ·
[Playing and controls](docs/playing.md) ·
[Verification and provenance](docs/provenance.md) ·
[Third-party notices](THIRD_PARTY.md)

## Quick host checks

With a C compiler, Python 3 and POSIX make/sh:

```sh
make check check-elks-ui check-retained check-band check-assets
```

These exercise the shared game logic, frontend and renderer. They do **not** run
QNX. A text-only host preview is available with `./build/plant 0 1` after `make`.
The `check-elks-ui` name identifies a historical shared-frontend test with mocked
hardware; it does not require an ELKS installation.

For the ICON2 edition, follow the [ICON2 build and play directions](docs/development.md#build-and-play-on-icon2).

## Build and play on ICON1

Prepare your separate development disk and compiler, then from this repository:

```sh
python3 -m venv .venv
. .venv/bin/activate
python3 -m pip install -r requirements-dev.txt
export ICON_CI=/absolute/path/to/icon-ci
python3 qnx/prepare.py
python3 qnx/build.py --socket /tmp/river-keepers.sock
python3 qnx/install.py --socket /tmp/river-keepers.sock
```

Clang is also required for source preparation. The emulator and logged-in guest
must already be running; see the [complete setup](docs/development.md).
Build/install use a scratch floppy and `/tmp` and `/plant` on that development
disk. Save important mounted media before running them.

On the logged-in workstation, run:

```text
sh /plant/run
```

The native executable and voice banks are built/installed locally. No downloads
or network connection are needed by the game at runtime.

## Status and limitations

The source was extracted from a tested native singing prototype. Historical
emulator evidence and extraction checks are distinguished in the
[provenance record](docs/provenance.md). This extraction does not claim a new
physical-hardware test or human listening acceptance.

The singing is robotic and pitch-quantized. Cold scene/pose rendering remains
slower than cached animation. The reference emulator can produce over-range
peaks when speaker and speech overlap; lowering recorded playback gain is not a
live mixer fix. See [audio notes](qnx/SINGING.md).

## Source and licensing

The guest is C plus a small assembly adapter. The optional host recorder is Rust
and depends on an external, pinned emulator revision. Generated assets include
original dialogue and scat derived from credited speech data; their notices are
retained. See [THIRD_PARTY.md](THIRD_PARTY.md).

No license for the original game code/artwork has been selected in this initial
repository. Public availability alone does not grant a general reuse license.
Third-party components remain subject to their own notices.
