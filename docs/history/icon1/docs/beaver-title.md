# River Keepers: banjo-playing beaver title

The executable title now follows the approved retro-DTP sketch: large yellow title lines, a diamond border, full green banks, a single-span truss bridge, and a large white beaver in a yellow hardhat/vest. The mascot has a muzzle, two front teeth, whiskers, a crosshatched paddle tail, fretting fingers and a five-string banjo. The original game bitmap font remains deliberately different from the concept's lettering.

## Animation and sound

Four picking poses and string glints follow the actual music note timer. Muting music parks the hand; muted music does not keep driving an unrelated animation. Fretting fingers respond to the current pitch. The beaver blinks, notes rise, river ripples move, and tank bubbles rise. M disables motion; B mutes all sound; T toggles music. The title's trackball buttons and keyboard start still work.

The original adaptive station score remains. Notes now have a brief octave transient, then the fundamental and a gated release, suggesting a picked string on the single-bit speaker. The focus arrangement omits the bright transient. This is one physical speaker voice with time-varying pitch, not simultaneous polyphony, sampled banjo, or an added soundtrack.

## Working within the ICON

The local upstream graphics header describes 320x240 four-colour and 640x240 two-colour modes, two display pages, and software drawing. Four-colour mode preserves the WRBG palette and artwork. The ELKS bell-icon.c driver uses the 80186 timer interrupt to toggle one speaker bit twice per waveform cycle; it caps very high frequencies to avoid swamping the CPU. This score peaks at 1568 Hz during attacks. No emulator hardware capability or CPU speed was altered.

The original authored drawing source is scripts/build-title-art.py. Build-time Pillow rasterizes its primitives and the existing game glyphs. A 3473-byte LZ stream reconstructs the 19200-byte framebuffer once. Only six small animation rectangles are then restored from a 1240-byte cache (1158 bytes used), with a separate tiny pointer background. The existing word-copy and hardware page flip present completed frames. The original full-screen-cache attempt exceeded ELKS memory limits and was discarded; this edition boots on the 512 KB configuration.

Rebuild art with `python3 scripts/build-title-art.py`, then run `make check-elks-ui elks`. The art builder independently decodes its output and asserts exact byte equality before writing the generated header. The game itself remains C89; Python is a build-time tool only.

## Verification

Strict host frontend tests cover all existing challenge routes in both grade modes, music timing and mute, score state changes, the four picking phases, and pointer movement without trails. The final native disk completed the pump mission by trackball with the expected tick/resource/verified-handoff receipt.

The final actual-speaker emulator recording captured 504 title frames in roughly 56 seconds (including four seconds of reduced motion), compared with 82 frames for the initial full-redraw implementation. It recorded zero skipped music notes, with maximum measured note scheduling lateness 38 ms over the entire demonstration. These are measured results for this configuration, not an assertion of the hardware's theoretical maximum.

Video analysis recovered four distinct hand poses during a two-second musical passage, one pose while muted, and one whole-screen frame during reduced motion. Palette quantization removed H.264 noise before comparing frames. Speaker RMS was 0.2104 during music and effectively zero during mute. Separate host checks establish the note-to-pose timing. The recording uses the unchanged emulator's actual framebuffer and speaker PCM. No physical ICON test or subjective listening acceptance is claimed.

Use docs/demos/beaver-picking-events.json with tools/demo-recorder to reproduce the capture. It tours all station parts after the title. The delivered video retains the deliberate mute and reduced-motion demonstrations.
