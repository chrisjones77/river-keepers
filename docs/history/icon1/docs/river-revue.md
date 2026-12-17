# River revue edition

The title now cycles through four miniature performances: jazz-hands microbes, a frog percussion section with stage sunglasses for the beaver, kazoo ducks with googly eyes, and washboard robots with dancing fish. The beaver still picks from the actual music clock. Click him or press J to shift the act; LET'S PLAY still starts the game. B/T mute controls and M reduced motion remain available.

Title-only musical variations add high octave replies, a chromatic duck riff, and a low jug-band bass. These use the existing single-bit timer speaker; station arrangements and game rules remain unchanged. There are no sampled recordings or emulator modifications. All artwork is original game drawing code.

Validated with strict host frontend tests including act cycling without leftover pixels, pointer restoration, click-to-jam, note-driven picking and all challenge routes in both grades. The final native disk completed the pump mission via trackball. Actual 512 KB ICON emulator capture: 365 title frames over roughly 56 seconds (including a reduced-motion interval), zero skipped notes, maximum music scheduling lateness 38 ms. This is about 6-7 frames per second with the extra performers, versus roughly 9 for the simpler title.

The final four-frame contact sheet was visually reviewed. The recorded reduced-motion interval has one unique four-colour screen, and the music-mute interval has effectively zero speaker RMS. The 55-second exported video uses actual emulator audio and has equal 55.000-second audio/video streams; it decodes without errors. It includes the intentional music mute and reduced-motion demonstrations. No physical hardware or separate subjective listening acceptance is claimed.

Reproduce the recording with docs/demos/river-revue-events.json and tools/demo-recorder. Current disk: dist/WRBG-River-Revue-v2-ELKS.img. Previous editions remain preserved.
