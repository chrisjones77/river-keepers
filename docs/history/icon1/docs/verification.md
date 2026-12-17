# Verification — implementation checkpoint 2026-12-11

Host `make check preview` passes strict C89 `-pedantic -Wall -Wextra -Werror`.
86,518 assertions cover all three repair routes, all three deferrals, no-supply
deferral, false-green indication, repair without verification, failed checks,
stale notes, invalidated verification, 24-tick trend wrap, bounds, rejected
no-mutation actions and identical seeded replay across 14,400 generated steps.
The host Game state is 1616 bytes. Scripted UI playthroughs cover pump repair,
freshet deferral, instrument resolution and rejected unobserved repair.
CLI tests reject negative/oversized/nondecimal/empty seeds and accept 0/996.

15 four-colour 320x240 HOST previews were rendered. Overview was visually reviewed
and revised to six stations and readable 5x7 glyphs. These are design previews,
not evidence of native graphics, keyboard services or 512KB operation.

C native gates are blocked by missing compiler/library image. A K&R conversion
candidate and minimal probe recipe are provided; neither means Quantum accepts
all APIs or constructs. C graphics adapter and F-key delivery are not qualified.
The standard Pascal available-toolchain edition is independent of the C binary;
actual native playthrough evidence is owned by the primary task. See
`tests/native-smoke.md` for required checks and the discovered input issue.

Scope/rights: all new files are authored here under icon/wrbg-plant, no copied
BridgeIncluded engine/assets, music, private records, ROM, QNX runtime, compiler,
SDK or other proprietary media. Existing upstream docs only inform recipes and
the unqualified framebuffer lookup probe. No commit, network transfer, push,
deployment or publication was performed by this implementation task.

Acceptance: host playable model/text package passes. Native interpreted gameplay
requires the primary's verified run; compiled-C/graphical/512KB gates remain open.
The plan's full first visual-game acceptance is not claimed.

## Primary verification: actual ICON guest

On 11 December 2026, primary built icon-cli/icon-ci at ad760e3 and booted a
network workstation with 1 MB RAM from a temporary derived copy of the user's
existing system disk. QNX 2.05b, SSW 4.10.05, WATCOM Pascal V3.2 were observed.
The original user disk was not saved or modified.

The Pascal source was transferred on an in-memory floppy, loaded with
`pascal 2:/plant.pas`, and executed with the editor's `run` command.
Guest repair paths passed: Pump tick9/A8/S1/C7; Freshet tick8/A8/S2/C8;
Instrument tick10/A6/S1/C7. All reported verified, defensible handoffs.
Instrument deferral passed at tick4/A11/S3/C11 with incident unresolved and
escalated. Unknown z and unobserved repair were rejected; restart and scenario
switching worked. The prompt must use writeln before readln: the Watcom console
reads the beginning of the current screen line, including a same-line prompt.
Letter input now uses a guarded if chain. Exit with q; EOF/Ctrl-D is unqualified.
These are interpreted guest gameplay tests, not compiled-C or graphics evidence.
Final source differs from the tested source only in restart-message wording.

Primary also repeated host tests with AddressSanitizer and UndefinedBehaviorSanitizer;
all 86,518 checks passed. Independent review found a CLI seed width issue, fixed
and rechecked. No remaining confirmed core defect was reported. Independent
visual review found no clipped text; host previews remain separate from guest proof.

## ELKS graphical edition

The newer ELKS edition is separate from the QNX/Quantum C qualification above.
Native Apple Silicon ia16-elf-gcc 6.3.0 and ELKS libc compile the C core and
`elks_main.c` frontend. The game is installed on a separate v0.2.1-derived Solo
ICON disk; its root filesystem passes mfsck. The original base image is unchanged.

Real emulator keyboard tests passed Pump (tick 9), Freshet (tick 8), and Instrument
(tick 10) with verified, documented handoffs. Instrument deferral remains unresolved
with its incident open. Unknown/rejected commands, page navigation, scenario
cycling and reset were exercised. Result receipts are extracted from the saved
guest filesystem after `sync`, rather than inferred from host calculations.

The cross-compiled rule test passes 86,518 checks with `sizeof(Game) == 808`.
Host tests pass independently with `sizeof(Game) == 1616`. Screens were visually
inspected. Tested target: Solo ICON, Rel 2.11 ROM, 512 KB RAM, icon-emu ad760e3.
No physical ICON, ICON2, trackball UI, native QNX C build or network workstation
installation is claimed by these tests. See ELKS.md for reproduction commands.

## River Keepers graphical update

Native ELKS build passed. Host core: 86,518 checks. Host frontend: workstation-only
playthrough, navigation wrap, badge persistence and idle invariants passed.
Actual guest (Solo ICON 512 KB, Rel2.11): all three repairs, deferral, navigation,
workstation-only repair, three badges in one session, restart persistence passed.
Screenshot comparisons verified moving animation and a stationary scene with M
off; final restart receipt retained tick 0 and full attention after animation.
See `evidence/river-keepers-final/results.json` and screenshots. Core code was
unchanged; the prior 86,518-check guest run remains its target ABI evidence.
The graphical update was tested with `--ui-only`; it did not rerun that stress
test inside ELKS. Original QNX and earlier packaged disks were preserved.

## Speaker update

Host frontend tests passed including muted successful repair and re-enable.
Native build and filesystem check passed. Real Solo ICON guest: existing routes,
workstations, badges, animation and a fully muted successful mission passed.
The muted mission produced only the startup cue (before mute).
Speaker probe result:

```
speaker edges: quiet=0 playing=439 stopped=0
PASS ICON speaker starts and stops
```

This checks speaker-bit activity and stopping; no listening review was performed.
Evidence: `evidence/river-keepers-sound/results.json`.

## One-bit bluegrass

Host checks passed: note gate, cue priority/resume, music/master toggles,
clock wrap and phrase wrap. Native build and filesystem check passed.
Guest regression suite passed with music enabled, plus an idle music run
that left game tick at zero and a complete repair with music disabled.
Speaker driver check passed. No emulator listening review. Preview WAV was
verified mono with exactly two active signal levels and silent gaps; it is
a synthetic rendition of the shared score, not an emulator recording.

```
PLANT scenario=0 tick=0 attention=14 supply=4 crew=12
ended=0 verified=0 handoff=0 events=1
INCOMPLETE: evidence or handoff missing
UI badges=0 motion=1 station=0
SOUND enabled=1 cues=1
MUSIC enabled=1 notes=43
```

### Music timing correction

The first build emitted only 43 notes in the idle test because rendering
blocked its sequencer. Periodic service calls during pixel drawing and
framebuffer copying corrected this: the same guest run emitted 185 notes
with game tick still zero. Full guest suite passed again. Final evidence:
`evidence/bluegrass-timed/results.json`; final disk:
`dist/WRBG-Bluegrass-ELKS-v2.img`. The idle cadence assertion now requires
more than 100 emitted notes and passes against the saved final receipt.

## Graphics-first edition

Host frontend routes, mute and music timing checks passed. Native build and
filesystem integrity check passed. Actual guest tests passed for all three
missions, deferral, workstation-only repair, badge collection, animation on/off,
music cadence, master mute and speaker start/stop. Screenshots reviewed from
`evidence/animated`. Larger scenes and native word blit run on the tested Solo
ICON/512 KB/Rel2.11 target. Game rules remain unchanged.

## Trackball classroom edition

Native build and filesystem check passed. Portable core still passes 86,518
checks. Host frontend tests cover all six gated field actions, both grade modes,
wrong answers, path interpolation (a jump across dirt fails), no resource costs
for failed attempts, and verification that correctly remains unresolved.

Actual Solo ICON/512 KB/Rel2.11 guest: all three missions passed using only
trackball motion and ACTION clicks in each grade mode (six playthroughs).
Deliberate route errors were retried successfully. Extra tests verified free
cancellation, an inspection completed using keypad arrows and Space, right
ACTION cancellation, clickable master mute and the water tour. Exact result
receipts are in `evidence/trackball-school` and `evidence/trackball-extras`.

A separate pointer-only demo records the actual framebuffer and speaker audio.
It completes four activities and a verified handoff after a deliberate sample
route mistake. Its 184-second MP4 decodes without errors, has synchronized
audio/video streams, and selected rendered frames were inspected. No listening
review or classroom/physical-hardware acceptance is claimed. School grade
labels are design targets, not a curriculum or accessibility certification.

## Animated title and adaptive music checkpoint

Strict C89 build, 86,518 core checks, scripted playthroughs and frontend tests pass.
New checks cover hidden-fault non-disclosure, station selection, observed/change/
verified/deferred/incomplete/task moods, bar-boundary transitions, cue priority,
mute and timer wrap. ELKS binary is 33,408 bytes.

Actual ICON 512KB emulator: all three missions passed in both grade modes with
pointer controls. Native title screenshots were inspected; frames taken two
seconds apart differ. The generated Print Shop-style concept was separately
reviewed for exact copy and composition; it is not the runtime bitmap.

The 382-second raw emulator recording captures all five score voices, observed,
changed, verified and focus arrangements, and a completed pump mission (tick 9,
attention 8, supply 1, crew 7, four challenges, no retries). Speaker PCM duration
382.016 seconds; the trimmed demonstration is 268.000 seconds for both video and
audio streams, and decodes without errors. Six representative frames inspected.
Deferred and incomplete score selection are host-tested, not demonstrated in
this recording. No separate listening assessment or classroom trial claimed.

Extra emulator controls passed after resetting the test cursor following the new title button: keyboard inspection, cancel without cost, right-click cancel, mute and water tour.

## Detailed beaver checkpoint

See `docs/beaver-title.md`. Final v7 native pump smoke and strict frontend checks pass. Actual emulator recording reports 504 title frames, zero skipped notes and max scheduling lateness 38 ms. Visual inspection confirms readable title/subtitle, large detailed mascot and clean controls; a one-second contact sheet shows picking and moving water. Muted-hand and reduced-motion video checks pass.

Final v7 extra controls also pass: keyboard inspection, no-cost cancellation, right-click cancellation, help mute and water tour. Exported demo audio/video streams are both 109.000 seconds and decode without errors.

## River revue checkpoint

Strict frontend checks and final native pump smoke pass. Four acts restore cleanly, click-to-jam works, mute and reduced motion are confirmed in emulator capture. See `docs/river-revue.md` for timing and review evidence.

## Gameplay learning revue: final v4

Strict host frontend tests pass, including station rendering without game-state
changes, reduced-motion stability and distinct verified/unresolved lessons.
The final 512 KB ICON run passed all three missions in both grade modes, the
keyboard challenge, cancellation, mute, water tour and all 86,518 native core
checks. This includes the new 80186-targeted, section-garbage-collected build.

Actual emulator screenshots and an eight-panel contact sheet were reviewed for
all stations and four challenge types; the addition/gauge screenshot was also
reviewed. Animated aeration microbes and sample dancers had three and two
distinct palette-normalized frames respectively in sampled two-second windows.
The recorded pump route completed at tick 9 with attention 8, supplies 1, crew 7,
verified handoff, four successful challenges and no retries. Music reported no
skipped notes, with maximum scheduling lateness 40 ms. Both exported audio/video
streams are 268.000 seconds and the MP4 decodes without errors. Audio is the
actual emulated speaker. No physical-hardware, classroom or subjective listening
acceptance is asserted.

## Large characters and stories: final v4

Strict host frontend tests pass. Final actual 512 KB ICON suite passes all three
missions in both grade modes, keyboard inspection, right-click cancellation,
no-cost cancellation, sound mute and the water tour. Queued input is drained
before rendering; this fixes the rapid-arrow backlog found with the larger
portraits. Test launches wait for initialization and receipts are flushed after
each mission. Failed earlier run receipts are not used as passing evidence.

The final recording completes pump and instrument missions with verified handoffs,
four/five completed activities respectively and no retries. It covers all six
stories. Both recorded missions report zero skipped notes and maximum scheduling
lateness 40 ms. All stations, six challenge types and their displayed story payoffs
were visually reviewed in native screenshots/contact sheets. The highlight edit
uses identical cuts for real framebuffer video and actual speaker PCM. Its audio
and video streams are both 173.000 seconds and it decodes without errors.

The full executable is 38,960 bytes. No physical-hardware trial, classroom study
or separate subjective listening acceptance is asserted.
