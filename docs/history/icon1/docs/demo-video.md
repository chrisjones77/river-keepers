# River Keepers end-to-end demo

Video: River-Keepers-demo.mp4 — 3:48.53, 1440x1080, 15 fps, H.264/AAC.

Shows the real ELKS boot and root login, game launch, mission briefing, a complete
pump investigation through workstation menus, repair, independent verification,
trend review, documentation and handoff. Continues through the flood and biased
instrument missions to earn all three badges, switches music off and exits to
ELKS with a successful receipt.

Picture and audio come from the unchanged local icon-emu core, running the
packaged WRBG-Bluegrass-ELKS-v2.img on a Solo ICON with 512 KB and Rel2.11 ROM.
No recreated game frames or substituted soundtrack are used. The host-only Rust
recorder is an adapter to the existing Rust emulator; the game remains C.

Edits: first 100 seconds of boot/wait at 8x, then normal-speed gameplay. Nearest-
neighbour 2x picture scaling, pillarboxing, and captions outside the guest display.
Actual speaker/speech samples captured at 22,050 Hz; gain 0.8; boot audio time-
compressed with the picture. The prerecorded WAV preview is not used.

Checks: all three badges and verified handoff in guest receipt; visual inspection
of boot, gameplay and completion frames; full MP4 decode without errors; audio
and video end times within 80 ms. Raw capture audio/frame duration differs by
less than 10 ms. Music has measurable signal and the demonstrated music-off
interval is silent. These are capture/technical checks, not a listening review.

Reproduction: tools/demo-recorder (Cargo.lock pins existing dependencies),
evidence/demo/events.json, scripts/render-demo.py. Raw capture, actual PCM,
final guest image, console receipt, frame samples and verification records remain
in evidence/demo. Original game disks were not modified. No upload/publication.
