# Learning through a ridiculous river revue

The four stations now have distinct fictional companions: Inspector Quack at the pump, Professor Ribbit in the lab, dancing microbes in the aeration basin, and a shift-note robot in the office. Short captions connect each scene to its learning aim. Companions react to collected evidence or explicit actions; they do not reveal undiscovered faults.

| Activity | Playful feedback | Learning retained |
| --- | --- | --- |
| Great Bolt Detective | Inspector Quack, magnifier and three evidence pips | Inspect all three mounts before deciding whether one is loose. Finding no fault is a valid result. |
| Sample Safari | Dancing dirt characters, route arrows and a frog at the destination | Keep the sample on the clean route. The characters stay outside the path and are not moving hazards. |
| Wrench Rhythm | Stars for completed bolts and an ascending three-note phrase | Complete the repair in order; speed does not matter. |
| Two Pumps, One Big Job | Animated microbe helper and two labelled pump pictures | Add 50 + 50, then compare capacity and incoming flow. |
| Gauge Detective | Reference icon and the laboratory frog | Match an instrument to independent reference evidence. |
| Fishy Facts | Professor Ribbit, three evidence pips and musical progress | Plot three readings, then compare them to the marked limit. |

The lesson screen celebrates completed activities with companions and stars. A graph activity that finishes but finds the plant still unverified now says GOOD TEST / KEEP INVESTIGATING and shows a magnifier instead of a green success tick. Finishing a motor task is not proof that a treatment process is working.

The existing grades 4–5 and 6–8 modes retain their target sizes, path widths, graph tolerances and mathematical scaffolding. Activities remain untimed. Targets and the sample route stay fixed; decorations never alter hit testing. Retries and cancellation retain their existing resource rules. B/T mute controls and M decorative-motion control remain supported, as do arrow/Space alternatives. The short progress phrase is optional feedback, never information required to solve the task.

The characters are cartoons, not biological diagrams. The clean-route task is a game metaphor, not a real sampling procedure. Keep the existing lesson that clear-looking water is not proof it is safe to drink. The guide's fictional plant and classroom discussion boundaries still apply; no real equipment or wastewater handling is part of this game. No classroom trial or child usability study has been conducted.

## Build and verification

The ELKS build now targets the ICON's 80186 and discards unused function/data sections. This reduced the expanded executable from about 41 KB to about 36 KB and allowed it to boot in the existing 512 KB emulator setup. The game remains C89. No emulator speed, RAM setting or hardware model was changed.

Host tests check that animated station rendering does not change the game state, that reduced-motion rendering is stable, that verified and unresolved test lessons differ, and that all existing challenge routes work in both grade modes. Native six-route playthroughs also cover keyboard input, cancellation, mute and the water tour. Detailed final receipts accompany the delivered disk.

Current disk: dist/WRBG-Learning-Revue-v4-ELKS.img. Reproduce the full gameplay recording with docs/demos/learning-revue-events.json and tools/demo-recorder. The recording captures actual emulator video and speaker output, including the new progress tones, rather than an added soundtrack.

Final validation also passed all 86,518 core checks inside the emulated ICON using the optimized native build.
