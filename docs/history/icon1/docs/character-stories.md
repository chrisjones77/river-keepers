# Big characters and small, ridiculous stories

The four stations now reserve a separate portrait area for large original
four-colour characters, approximately 60 by 76 pixels instead of the earlier
20-pixel helpers. They have blinking pupils, curious/concentrating/pleased faces,
large gesturing hands and distinct costumes: Quack's helmet and bill, Ribbit's
white lab coat and yellow goggles, Oxy's antennae, and Post-Bot's antenna, ears
and paper panel. Equipment and readings were rearranged beside the portraits;
tool-strip locations and all trackball hit targets are unchanged.

| Activity | Setup | Progress | Payoff and learning |
| --- | --- | --- | --- |
| Great Bolt Detective | Quack investigates the mysterious clank. | Three case folders record inspected bolts. | He finds a loose mount or clears all three; observation comes before repair. A cleared bolt is not proof the entire plant is healthy. |
| Sample Safari | Ribbit needs a sample without extra crumbs. | Animated crumb smugglers wave their bags outside the fixed route; Ribbit concentrates while the bottle is carried. | The sample reaches its case. The existing lesson still says clear-looking water is not proof it is safe to drink. |
| Wrench Rhythm | Quack assembles the Bolt Train. | Ordered bolt clicks attach numbered cars and set their wheel spokes turning. | The train is ready for its test run. Repair alone is not verification. |
| Two Pumps, One Big Job | Oxy prepares a bubble parade. | The two labelled 50-capacity pump pictures have cartoon wheels; Oxy reacts when the chosen total matches. | The parade has capacity; the next step is testing. The wheels are a visual joke, not a claim that pumps are vehicles. |
| Gauge Detective | A gauge tries to impress Ribbit with a fake moustache. | The moustache moves to a prop stand when the reading matches the reference within the selected grade tolerance. | The reference is checked and the moustache retired; appearance is not measurement evidence. The existing lesson asks the player to test again. |
| Fishy Facts | Three fish reports need checking. | Each plotted reading completes another report; the reporter concentrates beside the graph. | A verified result reports checked evidence. An unresolved result reports more work, with a magnifier instead of a green verification tick. |

Large portraits and task-specific props also appear in the lesson/payoff screen.
The story caption and the original science/maths explanation are separate, so
the joke cannot replace the learning point. Stories respond to the player's
actual observations and completed steps, not to an unseen fault.

The grades 4–5 and 6–8 modes, fixed sample route, target tolerances, free retries,
keyboard alternatives, mute controls and reduced-motion option remain. There
are no timed story choices, new resource costs or surprise obstacles. Cartoon
microbes and crumb smugglers are fictional, not microscopic diagrams or real
sampling instructions. No classroom study or physical ICON test is claimed.

## Reproduction

Build with `make check-elks-ui elks`. Current disk is
`dist/WRBG-Character-Stories-v4-ELKS.img`. The game remains C89 and uses the
existing 80186/512 KB configuration, four-colour software drawing and actual
one-bit speaker. No new framebuffer cache or emulator capability was added.

`docs/demos/character-stories-events.json` records a pump mission followed by a
gauge mission, covering all six activities. Its `highlights` list defines the
shorter preview edit. Both picture and sound in that edit come from the actual
emulator, with matching cuts. Final test receipts and the reviewed contact sheet
are delivered alongside the disk and editable source.

Queued keyboard input is now processed before painting the next software frame. Each movement still runs the challenge collision/path checks. The test driver waits for launches and flushes receipts between missions instead of relying on a final save alone.

Final emulator verification passed all three missions in both grade modes, keyboard inspection, cancellation, mute and the water tour. The reviewed 173-second highlight edit covers all six stories; its audio/video streams match and decode cleanly.
