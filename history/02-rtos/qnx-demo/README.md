# Native QNX beaver demo

This is a small, working **Quantum C / QNX 2** program for the original ICON,
not the ELKS executable and not a modern QNX Neutrino program.

It draws a 320 x 240 four-colour banjo beaver with blinking eyes, animated paw,
bubbles and a movable pointer. Roll the trackball over the beaver or SAY HELLO,
then press either ACTION key (or Space). The original WRBG greeting,
“Welcome, river keepers!”, plays through the native Speech Administrator and
emulated TMS5220. Q returns to the console. The speech is prerecorded LPC,
not general text-to-speech; mouth animation is approximate.

## Run

On a workstation logged into the prepared development disk:

```
sh /tmp/qrun
```

Run from an ordinary text console, with no graphical application or trackball
manager active. The wrapper disables line editing and echo, runs `/tmp/qdemo`,
then restores normal editing and echo. The program saves/restores the console
framebuffer and display mode and restores the NVRAM default palette. It owns
and stops the trackball polling service for this console test. Custom palettes
and arbitrary prior terminal options are not preserved by this small demo.

## Toolchain found

The [QNX 2.21 86Box preservation archive](https://archive.org/details/qnx_2.21_86box)
contains the period Quantum C tools: `/cmds/cc`, `cc1`, `cc2`, `asm`, `link`,
`linklib`, `linkobj`, and `/lib`, `/mathlib`, `/mathlib8087`. They were copied
into a **separate copy** of the existing ICON disk. These tools successfully
compiled and linked both a hello program and this demo under the ICON's
**QNX 2.05b, SSW 4.10.05**. This does not establish compatibility of the entire
PC QNX SDK with every ICON facility.

The downloaded archive is in `../build/qnx-demo/`; the prepared disk is
`../build/qnx-demo/qnx-c-working.img`. The final saved development disk with
compiled demo is `../build/qnx-demo/WRBG-QNX-C-Demo.img`. Proprietary compiler
and OS files are not included in the demo source package.

To prepare another separate disk after extracting that archive:

```
python3 setup_toolchain.py --icon-cli /path/to/icon-cli \
  --base '/path/to/Solo ICON working.bin' \
  --toolchain-image /path/to/qnx2-hdd-c978-h4-s32.img \
  --output /path/to/new-qnx-development.img
```

Boot the new disk with a fileserver and workstation, log in, then run:

```
python3 build_demo.py --icon-ci /path/to/icon-ci --socket /tmp/wrbg-qnx2.sock
```

This uses a new scratch floppy for transfers; eject/save an important mounted
floppy before invoking it. It compiles inside QNX with:

```
cc /tmp/qdemo.c /tmp/hw.a c=/tmp/qdemo
```

`qdemo` is the exported native executable. `voice.h` and `beaver.sp` contain
the game's original greeting expanded into QNX's 12-byte LPC frames.
`font.h` shares the game's original pixel font. The main source is K&R C;
`hw.a` is a tiny Quantum-assembler adapter for ICON kernel services.

## Implementation and scope

- Original ICON 80186, tested in icon-emu with 1024 KiB configured RAM.
- QNX load file, separate code/data segments; roughly 70 KB code/data/BSS.
- Reads the OS framebuffer segment; packed 2-bit pixels, 80 bytes per row.
- Uses native `memxcpy` for display transfer and a cached static background.
- Reads trackball coordinates through INT 5Ch; no ELKS driver dependency.
- Accepts both QNX and ICON/editor ACTION key encodings.
- Uses QNX messaging to Speech Administrator slot 19, in batches of up to
  forty 12-byte frames. QNX owns the speech chip; the demo does not replace it.
- Educational gameplay, station selection, music, and the full ELKS game
  remain future porting work. This establishes a native integration path.

Evidence in `evidence/` is captured from the running QNX guest. The MP4 is a
roughly 4 fps emulator capture with the chip's actual audio, not a host UI mockup.
Animation is modest on this first implementation; it is not yet a tuned game
renderer. Audio generation and click activation were checked; intelligibility
has not had a separate human listening acceptance.
