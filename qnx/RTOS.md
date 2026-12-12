# Native QNX 2 tasks

This page describes the ICON1 edition. For the ICON2 sampled audio and
16-colour renderer, see the [ICON2 guide](../docs/development.md#build-and-play-on-icon2).

River Keepers uses four application processes, created with the native `fork`
service. The existing QNX Speech Administrator remains a separate OS-owned service.
No Linux/ELKS services or modern Neutrino APIs are used by this build.

| Owner | Priority | Work |
|---|---:|---|
| Input task | 6 | Open `$con` for keyboard ownership, sample kernel trackball, queue ordered input |
| Audio task | 7 | Sequence bluegrass, speaker effects, queue speech through the separate speech worker |
| Speech worker | 7 | Deliver blocking Speech Administrator packets without stalling music |
| Game and renderer | 8 | Educational rules, challenge interpretation, scene drawing, presentation |

QNX 2 uses lower numbers for higher priority. The core device, network,
filesystem, timer and speech tasks on this tested image run above these tasks.
Input and audio sleep using `set_timer` between service cycles. They can preempt
CPU-heavy drawing rather than waiting for a graphics callback.

## Input contract

Input is sampled at the native 50 ms tick. A startup request identifies its
parent, and conditional receives accept requests only from that parent; native
device notifications must not be interpreted as requests to drain the FIFO. Every retained event contains logical
pixel deltas, a decoded key/action and its tick timestamp. A 128-entry FIFO keeps
movement and button events ordered; requests return at most 16 events. The game
applies each motion to the challenge before applying that event's button, and
drains a received batch before redrawing. It does not collapse a carried sample's
path into its final coordinate. Ring overflow is counted and invalidates the
active challenge rather than silently accepting an unobserved path.

The input task opens `$con` itself. On QNX 2 the latest read-open owns console
input; a forked task cannot simply reuse the parent's stream. Closing the child
restores the previous console owner.

## Audio contract

The game sends station, mood, title arrangement, sound settings and discrete
voice/effect commands. The audio task owns all score clocks, speech streaming,
timer-1 speaker access and the interrupt vector. It returns note/beat telemetry
so the beaver can animate to the current score. Speech still uses native
Send/Reply to system service 19. Captions and educational state stay in the game.

The native 50 ms timer quantizes score updates and the picked-note transient.
The old ELKS microsecond/timeval clock, Linux signal setup, direct speech FIFO
polling and BIOS page-flip path are absent from the QNX build.

## Lifecycle and storage

Children own private data. Requests use native `send`, `creceive` and `reply`;
no child retains pointers into the parent's address space. A forced-ready timer
bounds requests. Twenty seconds without a request makes a service release its
owned device and exit. Normal Q exit requests both stops, restores the speaker
vector, waits for each child before stopping the next, then restores the text console and palette.
QNX also terminates descendants when their parent dies; forced termination is
not a substitute for the normal device-restoring stop protocol.

The game writes only its reserved display page. It uses a software framebuffer,
not the second hardware page, which QNX may allocate to other tasks.

## Source boundary

`src/frontend.c`, `scene.h`, `challenges.h` and `title.h` hold the shared game UI.
`src/elks_main.c` is now a thin ELKS entry point, with its BIOS-specific blit and
half-pixel conversion in `elks_platform.h`. QNX includes its own `platform.h`,
`sound.h`, `voice.h` and `tasks.h` explicitly. `prepare.py` only converts the
shared C syntax to Quantum C and expands the speech asset format; it no longer
patches an ELKS frontend or substitutes pieces of its audio implementation.

The host emulator and optional recorder remain Rust programs; all guest game
and service code is C with a small 80186 assembly hardware adapter.

## Singing extension

The current build adds a speech worker beneath the music task. See
[SINGING.md](SINGING.md) for its asynchronous ready/reply protocol, cancellation
and shutdown. Four application processes are active; the renderer still joins
its two immediate children, and the music task joins the speech worker.
