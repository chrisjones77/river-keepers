# River Keepers

A ridiculous, musical water-treatment mystery for the **ICON and ICON2**,
written in C and running natively on historical QNX 2. Roll the trackball between
stations, help expressive characters solve problems, and keep the river flowing
to the station’s bluegrass score.

![Ribbit shakes sample bottles, Oxy plays concertina and Post-Bot scrapes a washboard in the ICON2 emulator](docs/media/icon2-band.png)

**Play a shift** on a prepared workstation with `sh /plant/run`. Select your
grade, choose **PLAY**, then click **PUMP → LOOK**. Sweep all three mounts.
The board is green. Why did the night crew hear a hum?

[Player guide and mission solutions](docs/playing.md) ·
[Classroom activity for grades 4–8](docs/teaching.md) ·
[Build and install](docs/development.md) ·
[Emulator results](docs/provenance.md)

## Choose an edition

| | ICON1 | ICON2 |
| --- | --- | --- |
| Graphics | Four-ink scenes and cached character poses | Illustrated 320 × 240 scenes in 16 colours |
| Music | One-bit speaker and five synthesized scat parts | Sampled bluegrass with bass, banjo, mandolin and station variations |
| Character feedback | 27 spoken lines and captions | Captions, sampled duck calls and beat-driven character reactions |
| Native build | [ICON1 setup](#build-and-play-on-icon1) | [ICON2 setup](docs/development.md#build-and-play-on-icon2) |

Both editions run the same three mysteries. Collect evidence, decide whether
the fault is mechanical, a capacity problem or a misleading gauge, and test
your explanation. A team can also earn a badge by documenting an unresolved
incident and arranging help. The plant and its numbers are fictional.

![ICON1 title screen with the banjo-playing beaver](docs/media/icon1-title.png)

![ICON2 station, trackball challenge and handoff screens from the illustrated edition](docs/media/icon2-crew.png)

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

## Target and dependencies

The tested network uses a 1 MiB fileserver with Rel 2.11 ROM, QNX 2.05b /
SSW 4.10.05 and Quantum C. ICON2 uses the Video workstation boot path. Use [icon-emu](https://github.com/danifunker/icon-emu)
with separately obtained system media and tools. No ROM, OS image, compiler,
SDK library or prelinked native executable is included here.

[Development and native build](docs/development.md) ·
[Playing and controls](docs/playing.md) ·
[Verification and provenance](docs/provenance.md) ·
[Third-party notices](THIRD_PARTY.md)

## Quick host checks

With a C compiler, Python 3, Make, Bash and a POSIX shell:

```sh
make check check-elks-ui check-retained check-band check-assets
```

These exercise the shared game logic, frontend and renderer. They do **not** run
QNX. A text-only host preview is available with `./build/plant 0 1` after `make`.
The `check-elks-ui` name identifies a historical shared-frontend test with mocked
hardware; it does not require an ELKS installation.

To try the first mystery in the text preview, enter one command per line.
Use `i`, `s`, `p`, `v`, `d`, `h`, then `q` to inspect, sample, repair, verify,
document, finish and quit. The preview applies actions directly. The QNX
editions add the graphical challenges, trackball and music.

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

The native executable and voice banks are built/installed locally. Keep the emulated fileserver running while you play. The workstation reads
assets from its disk over the emulated network.

## Status and limitations

The source was extracted from a tested native singing prototype. Historical
emulator evidence and extraction checks are distinguished in the
[provenance record](docs/provenance.md). This extraction does not claim a new
physical-hardware test or human listening acceptance.

On ICON1, the singing is robotic and pitch-quantized. Cold scene/pose rendering remains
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
