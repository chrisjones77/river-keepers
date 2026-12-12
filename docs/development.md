# Building and testing River Keepers

[Play an installed game](playing.md) · [ICON1 boot](#boot-and-compile) ·
[ICON2 boot](#build-and-play-on-icon2) · [Recording](#capture-the-icon2-station-musicians)

New here? The [ICON QNX Native C skill](https://github.com/chrisjones77/skills/tree/main/icon-qnx-native-c)
provides historical toolchain, native task, graphics and audio guidance. Follow
its README to install it in your agent, then invoke `$icon-qnx-native-c` in this
checkout. Select the hardware target you intend to run. Skill installation is optional and does not install the tools.

## External tools and media

Obtain `icon-cli` and `icon-ci` from [icon-emu releases](https://github.com/danifunker/icon-emu/releases)
or build its CLI separately. Add them to PATH, or set `ICON_CI` to the absolute
client path. The scripts no longer require this project to be nested in the
emulator checkout. Follow the emulator's [rebuild guide](https://github.com/danifunker/icon-emu/blob/main/docs/REBUILD.md)
for permitted system media. Preserve the original disk checksum and work on copies.

The period Quantum C tools were obtained from the
[QNX 2.21 preservation archive](https://archive.org/details/qnx_2.21_86box).
Access and licensing are separate from this source repository. After obtaining
and extracting it locally, the project-owned setup helper can prepare a NEW disk:

```sh
python3 qnx/setup_toolchain.py --icon-cli /path/to/icon-cli \
  --base /path/to/original-icon.img \
  --toolchain-image /path/to/qnx-toolchain.img \
  --output /path/to/river-keepers-dev.img
```

It refuses an existing output and checks the base checksum. It copies compiler
programs/libraries into the private development disk, not into this repository.

## Host setup

From the repository root, with Clang, Make, Bash and Python 3.11 available, run

```sh
python3 -m venv .venv
. .venv/bin/activate
python3 -m pip install -r requirements-dev.txt
export ICON_CI=/absolute/path/to/icon-ci
make check check-elks-ui check-retained check-band check-assets
python3 qnx/prepare.py --target icon1
python3 qnx/prepare.py --target icon2
```

Preparation preprocesses the shared C sources with Clang and translates them
into separate Quantum C compilation units. It also packs each target's assets.
The generated directories are `build/qnx` and `build/qnx-icon2`. Keep disk
images and recordings you want to save outside `build/` because `make clean`
removes that entire directory.

## Boot and compile

Start the emulator separately (replace the example paths):

```sh
icon-cli serve --socket /tmp/river-keepers.sock --rom /path/to/rom.bin \
  --hd /path/to/river-keepers-dev.img --workstations 1 --ram-kb 1024
```

In another terminal, use `icon-ci --socket /tmp/river-keepers.sock` with `power 0`,
`power 1`, then `login` for fileserver slot 0 and workstation slot 1 using the
credentials for your disk. Consult the installed client's help for exact syntax.
Use an ordinary workstation text console with no competing graphical app.

From the repository root, compile on the fileserver and install on its disk.

```sh
make icon1
python3 qnx/install.py --target icon1
python3 qnx/test_guest.py --target icon1 --scenario 0 --output build/icon1/mission
```

The build creates scratch floppies and writes to `/tmp`. Installation replaces
the game under `/plant`. Use separate disk copies because both targets install
to the same guest path. The mission test starts and quits the game itself. Full builds are the default. Use `--incremental` only when the
same live guest still has matching objects and headers.

After a clean game exit, save a new private image with:

```sh
icon-ci --socket /tmp/river-keepers.sock hd-save /path/to/river-keepers-built.img
```

Do not edit the disk offline while a server owns an in-memory copy. Keep disk
images outside Git. A public source archive must also exclude linked executables
containing proprietary compiler runtime material unless separately cleared.

## Tests

Run `make check check-elks-ui check-retained check-band check-assets` on the host.
For guest tests, use `qnx/test_guest.py`, `qnx/test_voices.py`, and
`qnx/test_rtos.py` with `--socket /tmp/river-keepers.sock`. Their `--help` lists
supported arguments. They act on the running development guest.

Native helpers can be built with `qnx/build_helper.py`, for example:

```sh
python3 qnx/build_helper.py qnx/sync_test.c --name synctest --socket /tmp/river-keepers.sock
icon-ci --socket /tmp/river-keepers.sock run --slot 1 --timeout 180 /tmp/synctest
```

Inspect the printed guest receipts. Host command success alone does not establish
that gameplay, audio or shutdown passed. See [rendering](../qnx/RENDERING.md),
[tasks](../qnx/RTOS.md) and [singing](../qnx/SINGING.md).

## Assets and optional recording

Runtime title, dialogue and singing assets are included. A normal game build
needs no TTS download. For voice regeneration, obtain the source headers and
prepared diphone/dictionary files documented in [speech provenance](../assets/voices/README.md),
set `ICON_ELKS_SPEECH` to their directory, and run the corresponding script in
`scripts/`. The external TTS implementation/data are not bundled here.

The optional recorder builds with Rust/Cargo and requires FFmpeg. It uses the
pinned external `icon-core` source, not a bundled emulator:

```sh
cargo build --release --manifest-path tools/demo-recorder/Cargo.toml --bin qnx_record
tools/demo-recorder/target/release/qnx_record /path/to/rom.bin \
  /path/to/river-keepers-built.img qnx/singing-demo.json build/recording
```

Its event script assumes the prepared game is at `/plant/run`. Review it for your
guest before use. It outputs actual emulated video, raw speaker/speech audio and
capture metadata. Check combined audio levels before muxing/encoding; disclose
any gain adjustment. Generated recordings remain local/ignored by default.

## Build and play on ICON2

Use a private copy of a Quantum C development fileserver disk with
`/config/boot_config` serving `/boot/ws2_high_boot` for boot type 16.
On emulator revision `ad760e3`, the generated keyboard table for the 4.10
kernel omits the two ACTION keys. In a separate checkout of icon-emu at that
revision, apply the supplied two-key mapping and build the emulator:

```sh
git apply /path/to/river-keepers/qnx/icon2/action-buttons.patch
cargo build --release -p icon-cli --bins
```

Use this build's `target/release/icon-cli` to start the server. The change
maps physical button presses into guest console characters. Trackball
movement, hit testing and the challenge itself execute in the guest.
Start the patched server from the emulator checkout in one terminal.

```sh
target/release/icon-cli serve --socket /tmp/river-keepers-icon2.sock \
  --rom /path/to/rom.bin --hd /path/to/river-keepers-icon2-dev.img \
  --workstations 0 --ram-kb 1024
```

In another terminal, return to River Keepers and activate the host environment.
Use the matching client. The following assumes the emulator's default fileserver
login. Use the credentials for your disk if they differ.

```sh
export ICON_CI=/absolute/path/to/icon-emu/target/release/icon-ci
socket=/tmp/river-keepers-icon2.sock
"$ICON_CI" --socket "$socket" power 0
"$ICON_CI" --socket "$socket" idle 30
"$ICON_CI" --socket "$socket" login 0
"$ICON_CI" --socket "$socket" icon2 0 on 24 video
"$ICON_CI" --socket "$socket" idle 100
"$ICON_CI" --socket "$socket" icon2-screenshot 0 "$PWD/build/login.ppm"
```

Check the login prompt in the screenshot. Send the workstation user name
with `icon2-type 0 'USERNAME\r'`, advance with `idle 2`, then do the same
for the password and allow the shell to start. Prefix each command with
`"$ICON_CI" --socket "$socket"`. The fileserver and ICON2 each use slot 0
in separate device lists. Node 24 is the workstation's network address.

The CLI server runs headlessly. Its `idle` command advances guest time.
Use it for builds, scripted input and captures. For hands-on play, save the
installed image with `hd-save`, then open a copy in a graphical emulator
built with the same ACTION mapping. Configure the fileserver and a network
ICON2 Video workstation, boot the server first and sign in on the workstation.
The tested game disk is a fileserver image. Selecting standalone ICON2 asks
for a different boot arrangement.

With the Python requirements installed, run:

```sh
make icon2
python3 qnx/install.py --target icon2
python3 qnx/test_guest.py --target icon2 --output build/icon2/evidence
```

For manual play, enter `sh /plant/run` at the ICON2 workstation.
Use a dedicated text console with the DAC and DMA0 idle. The pump audio task selects original two-beat phrases at 120 BPM.
Each phrase contains a sustained bass, a banjo roll and a mandolin backbeat.
A wrong guess cues a descending double quack; a successful inspection or repair
cues a rising answer. These are synthesized duck calls stored as PCM. Dialogue
uses captions. The title and map share a pickup. The lab, blower and office
each have a different picked figure. Action cues select a musical answer at
the phrase boundary. With music off, a short brushed chord gives feedback.

Source for the arrangement and timbres is [pump_score.py](../qnx/icon2/pump_score.py).
Preparation generates a 192,000-byte bank of signed little-endian 8 kHz samples.
Installation copies it to `/plant/pumpband`. Before starting the input and
audio tasks, the game loads eleven one-second phrases and two half-second strums into separate QNX segments.
DMA plays directly from these segments while the renderer draws. Two phrases
carry the calls alone for use when music is off.

Use `qnx/test_guest.py --target icon2 --rapid` for the mission with rapid
input. It records the emulator DAC in short chunks and checks the guest's
phrase and reaction counts. Add `--music-off` to check for action cues
and rests with the tune muted. On a logged-in workstation with the game closed,
`python3 qnx/test_cursor_latency.py --socket /tmp/river-keepers-icon2.sock`
measures 24 trackball movements at the pump. It samples the framebuffer until
the pointer appears at each new position and reports elapsed guest time.

The ICON2 title, plant map and pump use original indexed PNGs in
`assets/icon2/`. Pillow runs on the build host. Preparation packs the
left pixel into the low nibble of each byte and emits three scene banks.
Each bank fits in a QNX far segment. Installation copies them to
`/plant/titleart`, `/plant/mapart` and `/plant/pumpart`. If a bank is
unavailable at launch, its scene uses the original renderer and hitboxes.

The title hand follows the music task's beat. The map has four clickable
buildings and animated aeration bubbles. At the pump, sweep the pointer
over all three mounts, then choose the loose bolt or **ALL OK**. Press
**M** to stop motion. A static mark keeps a revealed loose mount readable.

The native renderer copies the backdrop on scene entry, then blits small
cached poses directly to the 4-bit display. It saves the pixels beneath
the cursor and uses precomputed masks for the packed cursor rows. The other rooms, tools, help and record screens, six feedback cards and both
handoff outcomes use 23 additional view banks. Edit the indexed PNGs in
`assets/icon2/` and run preparation to rebuild them with
`qnx/icon2/gallery.py`. Only two banks (up to 31,040 bytes each) need to
reside in guest memory at once. The game draws readings, selected settings,
chart points, tool progress and outcome badges from the current shift.

Run `qnx/test_guest.py --target icon2 --gallery --scenario 0` with Pillow
installed to visit the guide, records, early handoff and pump mission. Use
`--scenario 2 --grade 1` for the narrower sample route, capacity and calibration.
The test drives the trackball and compares the guest framebuffer with indexed
pixels from the corresponding asset bank. Use `--room lab`, `--room air`,
`--room office` or `--room sample` with the cursor probe to measure those views.
Add `--inspect` to
`qnx/test_cursor_latency.py` to run the 24-move test inside the challenge. Use `--title` or `--map`
to measure those scenes.

`make icon1` keeps the original compiler output in `build/qnx`.
ICON2 writes to `build/qnx-icon2`. Each build installs as `/plant/plant`
on its own development disk. Supply `SOCKET=/path/to/socket` to make and
`--socket /path/to/socket` to the install and test scripts for custom guests.

## Capture the ICON2 station musicians

With a logged-in ICON2 and the game closed, run

```sh
python3 qnx/demo_players.py --socket /tmp/river-keepers-icon2.sock --output build/crew-demo
```

The script plays the gauge mission, saves short framebuffer recordings and
matching DAC audio tracks, checks all six poses per character, and assembles
`River-Keepers-Station-Band.mp4` in the output directory. It requires
FFmpeg and the ICON2 build assets. The video timings are in `clips.json`.
The room poses follow the audio task’s quarter-second score steps. Press **M**
to freeze motion or **T** to stop the tune. Challenge outcomes still have a
distinct pose when motion is off. During performances the crew borrows the
title and pump art segments. The renderer reloads their scenery on return.
