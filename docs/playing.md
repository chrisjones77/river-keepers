# Playing River Keepers

The board is green, but the night shift heard a hum. Can you find the cause,
check your fix and leave the next crew enough evidence to trust it?

[Start a shift](#start-a-shift) · [Station tools](#station-tools) ·
[Controls](#controls) · [Mission solutions](#mission-solutions) ·
[Teaching notes](teaching.md) · [Setup](development.md)

## Start a shift

On a prepared QNX workstation, enter `sh /plant/run`. Choose **GR 4–5** or
**GR 6–8** on the title screen and select **PLAY**. Click the beaver for a
musical variation. Use **HELP** for the trackball tutorial and **WATER TOUR**
to see how water moves through the plant.

Roll the trackball to a building and press left **ACTION**. On a computer,
use the mouse and the emulator's left ACTION mapping. Select a tool the same
way. A click picks up the bottle or wrench. Release the button, move the
pointer, then click the destination. You never need to hold the button down.

**First stop** — Choose **PUMP → LOOK**. Sweep the pointer across all three
mounts before making a guess. Read Quack's clue, select **CONTINUE**, then
visit **LAB → SAMPLE**. Press **3** whenever you're back at a station to see
what you've learned and what to try next.

![Quack and the pump equipment on the ICON2](media/icon2-pump.png)

## Station tools

| Station | Tools from left to right | What to look for |
| --- | --- | --- |
| Pump · Quack | LOOK, REPAIR, TEST, WAIT | Does anything wobble even when the board looks fine? |
| Lab · Ribbit | SAMPLE, MATCH, TEST, WAIT | Does the panel agree with the independent reading? |
| Air · Oxy | BOOST, SAMPLE, TEST, WAIT | How much flow can the two blowers handle together? |
| Office · Post-Bot | CALL, LATER, NOTE, FINISH | Can the next crew tell what you checked and what remains open? |

On the illustrated ICON2 map the pump is upper left, the lab lower left,
air upper right and the office lower right. On ICON1 the buildings form a row.

| Challenge | How to play |
| --- | --- |
| LOOK | Pass over every mount. Click the loose one or choose **ALL OK** if all three are sound. |
| SAMPLE | Pick up the bottle on the left. Follow the blue lane around both bends and click the jar. A shortcut across the dirt costs you the bottle. Pick up another and try again. |
| REPAIR | Inspect first. If you find a defect, pick up the wrench and click bolts **1 → 2 → 3**. A miss leaves the next bolt waiting. |
| BOOST | Add both blower ratings. Click the scale to set the total, read **SET**, then click **CHECK**. |
| MATCH | Sample first. When there's a discrepancy, click the scale to match the reference and choose **CHECK**. |
| TEST | Inspect and sample first. Read the number above the graph. Click at that height on each marked vertical line from left to right. Choose **WITHIN LIMIT** for a reading at or below capacity, otherwise **ABOVE LIMIT**. |

The younger grade setting gives a wider lane, larger targets and extra hints.
For example, a slider answer can be within three units in grades 4–5 and one
unit in grades 6–8. Change grades between challenges. Both groups investigate
the same mysteries. Missing a target is free. Completing TEST spends a turn
even if the readings show the problem is still there.

## Read the shift

The top strip shows the mission number, **T** elapsed ticks, **A** attention,
**S** supplies and **C** crew capacity. Each shift lasts **24 ticks**. You start
with 14 attention, 12 crew and either four supplies in Pump Room Hum or three
in the other missions. There's time to think. Music, reading, moving between
rooms and looking at charts use no ticks. **WAIT** spends one tick.

Press **A** to check the costs. An unavailable tool explains what you need and
uses no resources. The table gives costs in the same order as the status strip.

| Tool | Key | T | A | S | C |
| --- | --- | ---: | ---: | ---: | ---: |
| WAIT | W | 1 | 0 | 0 | 0 |
| LOOK | I | 1 | 1 | 0 | 1 |
| SAMPLE | S | 2 | 1 | 1 | 1 |
| REPAIR | P | 3 | 2 | 2 | 2 |
| BOOST | C | 2 | 2 | 0 | 1 |
| MATCH | K | 2 | 2 | 1 | 1 |
| TEST | V | 2 | 1 | 0 | 1 |
| CALL | E | 1 | 1 | 0 | 0 |
| NOTE | D | 1 | 1 | 0 | 0 |
| LATER | F | 1 | 0 | 0 | 0 |
| FINISH | H | 0 | 0 | 0 | 0 |

Use **3** for competing explanations, the observed mount condition and your
next investigation step. **4** plots flow and quality across ticks. **5** shows
the current handoff and the last five events. In that log, event 1 is an action,
2 an alarm change, 3 the end of a shift and 4 a verification result. A 1 in
the result column for verification means it passed.

## Finish the shift

- **Verified handoff.** Resolve the problem, complete TEST and look for
  **VERIFIED YES**. In the office choose **NOTE**, then **FINISH**.
- **Defensible deferral.** If the incident must stay open, collect at least
  one observation with LOOK or SAMPLE, then choose **CALL → LATER → NOTE →
  FINISH**. The next crew gets an unresolved, escalated incident.
- **Incomplete.** A missing or stale note, or insufficient evidence, sends
  the shift to review. Check **LOG** and retry.

Write the note last. Other actions except WAIT and FINISH clear it. Waiting
while flow changes also makes an earlier note stale. Changes to equipment,
calibration or flow require a new test for a verified handoff. The shift ends
automatically at tick 24, so save time for NOTE. Both defensible outcomes earn
the mission badge. Badges last until you quit. Choose **NEXT**, **RETRY** or
**LOG** on the result screen.

## Controls

| Input | Effect |
| --- | --- |
| Left ACTION | Select the object under the pointer |
| Right ACTION, Escape or 2 | Map. Leaving a challenge abandons that attempt |
| 1 or ? | Help. Use **1** to leave a challenge for help |
| 3 / 4 / 5 / 6 | Incident / trends / handoff / current station |
| A / L | Action costs / water tour |
| Left and right arrows, [ and ], or Tab | Cycle through buildings or tools. Tab moves forward |
| Space or Enter | Start, enter the selected building, activate the selected tool or continue |
| Cursor Lock + keypad arrows, then Space | Move the challenge pointer in small steps and click |
| J | Change the beaver's title arrangement |
| B / T / O / M | Toggle all sound / tune / voices / motion |
| N / R | Next mission / restart the current mission with the same seed |
| Q | End the program and return to the workstation console |

Use **2** to leave an active tool before using mission or screen shortcuts.
On ICON1, T and O also affect singing. On ICON2, O controls Quack's sampled
calls. Dialogue appears in captions. With the tune off and sound on you can
still hear action cues. M stops the playing motions while keeping outcome
poses visible.

## Mission solutions

<details>
<summary>Pump Room Hum · A quiet dashboard and a noisy pump</summary>

Choose LOOK and check all three mounts. Select the middle one. Collect a clean
SAMPLE, then REPAIR the loose mount. Run TEST, write a NOTE and FINISH.
With the default seed, plot **49** three times against a limit of **72**.
The flow was within capacity even before the repair. The clue was the wobble.

</details>

<details>
<summary>Freshet Watch · The water keeps rising</summary>

LOOK finds three secure mounts. Choose ALL OK. Take a SAMPLE and use BOOST
to set **50 + 50 = 100**. TEST after the rise settles, then NOTE and FINISH.
Flow increases by five on each of the first four ticks. With the default seed
it starts at **65** and reaches **85**. Use the current reading on the graph.

</details>

<details>
<summary>Blue Board Blues · A reassuring panel hides two problems</summary>

LOOK finds all mounts secure. SAMPLE reveals **73** against a panel reading
of **48** with the default seed. BOOST to **100**, then use MATCH to set the
reference **73**. TEST, NOTE and FINISH. Matching the gauge fixes the reading.
It takes a separate action to give the plant enough capacity.

</details>

## If something seems stuck

- **A tool won't start.** Check the message, resources and remaining ticks.
  A perfectly good mount needs no repair. MATCH needs a measured discrepancy.
- **The pointer moves but nothing selects.** Try Space. For ICON2 check the
  [ACTION mapping and emulator build](development.md#build-and-play-on-icon2).
- **The screen shows a dollar prompt or a printed game report.** The shift
  program has quit. Type `sh /plant/run` once at the workstation to play again.
  If a host window keeps reopening, stop its auto-restart launcher. The game
  returns control to QNX on exit.
- **You hear music but no spoken words.** ICON2 uses captions. On ICON1 check
  B, O and the [speech setup](../qnx/SINGING.md).

[Back to the project](../README.md)
