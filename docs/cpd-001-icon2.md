# The Acceptance Test That Passed
## WRBG Continuing Education · CPD-001 · Native ICON2 edition

**Feature 002 · Draft 1 · 2026-12-17**  
River Keepers · `docs/cpd-001-icon2.md` · Standalone professional learning module. This is a build specification. No guest build, classroom trial or credit award is claimed.

> **WASI RIVER PUBLIC WORKS — SHIFT CHANGE, 15:55**  
> The supplier has signed off. Order 14 is still on the board. The chairman has booked a photographer for four. You have the acceptance file and two people who want different answers.

The learner takes the duty engineer's chair. They replay a successful test, investigate an untested handover and reconcile a bad daily total. They leave with two recommendations and a reproducible follow-up test. The recurring joke is that the photographer is the only resource whose availability has been verified.

### 1. Definition of complete

One native QNX 2 application, proposed guest command `accept`, runs the entire case on an emulated ICON2 Video workstation. A learner can use it from login to a reopened plain-text record without a browser, host scoring, external web service or instructor intervention. A reviewer can inspect every finding and a model memo immediately. The fileserver remains necessary for network boot and file access. No Internet connection is required.

The delivered product includes original graphics, editable sources, case data, native executable, installation and recovery instructions, a facilitator sheet, an accessible plain-text companion, tests and an evidence index. The separate browser pilot is a reference only. Keep the existing River Keepers game and its launch command unchanged. This edition excludes CPD-002, payments, accounts beyond the guest login, employer material, plant control, standalone Disk-card support and claims about physical hardware.

### 2. Learning contract

At the end, a learner can distinguish contract verification from operational validation, trace a claim to a specific observation, identify a missing criterion, and give procurement and operations separate advice. Only the three fixed claims are scored. Prose, experiment design and professional judgement receive a rubric.

| Planned minutes | Learner action | Evidence retained |
|---:|---|---|
| 5 | Read the commissioning note and identify who decides payment and readiness | Scope and authority note |
| 10 | Replay the supplier tests and distinguish verification from validation | Test observations |
| 10 | Inspect the contract, shift note and field return | Exhibit references for all three claims |
| 10 | Build the three-row traceability matrix | Claim, evidence, finding and reason |
| 10 | Run the handover experiment and reconcile the export | Trial log, unresolved question and proposed criterion |
| 5 | Write the two recommendations | Operations decision and procurement advice |
| 5 | Compare the memo with the technical debrief | Revision or reason for retaining the decision |
| 5 | Reflect and save the learning record | Personal application and actual minutes |

Sixty minutes is a design estimate. No countdown, enforced delay, attendance threshold or automatic hour award. Before starting, show “Fictional exercise. Use invented details only. No certification or guaranteed CPD credit.” Provide the reference title and sections locally. Reading an external source is optional.

### 3. Evidence file and answer contract

Treat the supplied WRBG worked example and the pilot scorer as authoritative for the facts below. The early concept brief describes a failed transfer. For this revision the crew **reported delays** and nobody timed or witnessed a transfer in the original evidence. An actual failed attempt would change what the learner can infer. Keep all newly generated trials in a separate file marked SIMULATION.

| ID | Record shown to learner | Claim to classify | Key and explanation |
|---|---|---|---|
| R1 / T1 | An assigned technician must be able to close a completed order. The assigned technician closes 14 and reopens the list. Its status is closed. | T1 verifies closure in the tested single-technician case. | Supported. The stored state was checked. No change of assignee occurred. |
| R2 / T2 / N2 | The contract calls for a shift roster. T2 displays both shifts. N2 reports delays, with no transfer observation or timing. | A new shift can take over and finish an order within five minutes. | Untested. Seeing a roster establishes visibility. Ask both leads to agree on a target and witness a transfer. |
| R3 / T3 / F3 | The contract calls for a count of closed orders. T3 has ten closures and no cancellations and reports ten. Witnessed F3 has nine closures and one cancellation and reports ten closures. | The export excludes cancellations in F3. | Contradicted. The field total conflicts with the claim. Confirm the reporting definition and repeat the mixed case. The underlying software cause remains unknown. |

The evidence desk displays document ID, author role, scope, input, observation and missing information. The reviewer can reopen a cited exhibit from any matrix row without losing focus or text. The roster target is a proposal pending confirmation. Preserve the exact distinction between a disputed report definition and a proven contractual breach.

**Scoring interface.** Encode blank 0, supported 1, contradicted 2 and untested 3. For R1 through R3 the key is (1,3,2). Reject any value outside 1–3 before bit operations and return 8. Otherwise OR the matching bits 1, 2 and 4. Zero is a valid completed review. Generate all 125 vectors over 0–4 and compare the guest C results against an independent host oracle using the key above, cross-checked with the separate Rust pilot when available. Also reject negative and overlong input at the decoding boundary. Do not link the WebAssembly build into the guest.

### 4. Screen and interaction specification

| Screen | What the learner sees and does | Exit condition |
|---|---|---|
| 00 · Station | Water tower, file number, edition, New case, Resume, Worked example, Help, Quit | Resume names the revision and last desk. Confirm replacement before resetting. |
| 01 · In tray | Read the chairman’s note. Assign payment to procurement and operational readiness to operations. Write a scope note. | Explain reversed roles and allow correction. No score. |
| 02 · Test bench | Select T1, close 14, reopen the list. Select T2 and inspect the two shift names. Replay T3 and compare F3. | Record each inspection. Provide a keyboard command for every manipulation. |
| 03 · Trace desk | Pin one or more exhibit IDs per row. Choose a classification and enter a short reason. Open the selected exhibit beside the claim. | Check requires three complete rows. Focus the first omission and explain it. |
| 04 · Shift bench | Configure an invented handover, run three trials and inspect the resulting log. Recount the F3 tray. | Save the trial set, one open question and the proposed test. |
| 05 · Out tray | Choose Accept, Accept with conditions or Defer. Write scope, rationale, procurement advice, owner and measurable follow-up. | Review the evidence before opening the debrief. All choices remain available. |
| 06 · Debrief | Compare the original response with explanations and a model memo. Keep or revise the decision and explain why. | Preserve the first submission. Require a fresh review after classification edits. |
| 07 · Record | Enter reflection, optional name, date and actual minutes. Preview all pages, save, reopen or return to edit. | Success requires verified readback. Quit remains available even if storage fails. |

Allow free navigation to earlier desks. Show a checklist of outstanding tasks on request. A click on a locked destination explains exactly what remains. Resume returns to the relevant desk, never directly to a destructive confirmation. Escape closes the topmost window first.

**Worked example.** One action from 00 opens a read-only tour. It includes every exhibit, three findings and reasons, the worked trial log, model memo, rubric and an explicitly watermarked sample record. Use the same renderers with a separate immutable dataset. Keep EXAMPLE visible on every screen. No writes to learner storage, progress, interaction clock, print queue or record destination. Returning to 00 restores the previous selection. Do not require a learner file to exist.

### 5. The native interaction that earns the port

At the shift bench, an outgoing work-order pocket sits on the left and the incoming crew’s pocket on the right. Moving the card across the boundary changes the **proposed** assignee. A separate acknowledgement changes the recorded owner. The history strip shows who actually accepted it. Make the difference between a visible card and a committed transfer impossible to miss.

1. Start with a fresh simulated copy of open order 14. T1’s closed order remains in the original file. Select a destination by trackball or arrows, then activate it. Dropping outside a pocket returns the card with a short caption.
2. Choose “Show roster only” or “Request transfer”. The former exposes both names while the outgoing technician retains ownership. The latter creates a pending request. Acknowledge it as the incoming technician before attempting closure. Refuse an unauthorized close without changing state. Explain the reason in words.
3. Replay the fixed fixtures below. Step advances a simulated event, Run completes it and Back rewinds from an immutable fixture. Input speed and emulator speed cannot change the outcome. Show timestamps, acknowledgement, closing identity and history. A failed trial remains valid learning evidence.
4. Ask both leads to confirm the proposed five-minute limit in the learner’s plan. For the demonstration assume agreement. Pass a trial only if elapsed time is at most 300 seconds, the incoming technician owns and closes the order, and the event history is complete. Require all three trials to satisfy the proposed rule for a passing set. Do not turn this rule into a contract term.
5. At the report tray, move each of ten F3 tickets into Closed or Cancelled according to its printed status. Offer a list alternative. Show the learner tally alongside the supplier’s ten. A recount never edits the supplier record.

| Synthetic fixture | Acknowledged | Closed | History | Expected finding |
|---|---:|---:|---|---|
| S1 | 00:45 | 04:59 | Complete | Pass |
| S2 | 01:10 | 05:00 | Complete | Pass, inclusive boundary |
| S3 | 01:10 | 05:01 | Complete | Fail, late |
| S4 · regression only | 00:45 | 04:00 | Missing transfer | Fail, incomplete trace |
| S5 · regression only | Never | Never | Roster view only | Incomplete, no timed closure |

Times are offsets from the same trial’s shift change. S1–S3 form the standard exercise. The optional roster-only branch can be retried without erasing the standard results. S3 defeats the proposed trial set. It cannot retroactively classify R2 as contradicted.

### 6. Technical debrief and output

> **Keep the photographer. Hold the handover.** T1 shows that one technician can close an order. We still need to see what happens when that technician goes home.

The model memo recommends deferring rollout pending a witnessed handover with both leads. It asks procurement to confirm the treatment of cancellations and repeat F3 expecting nine. Explain how an approved, demonstrated alternate process could support conditional acceptance. A different choice is defensible when the learner identifies the risk owner and remaining uncertainty.

The self-review asks whether a second engineer could reproduce the test, what observation would change the decision, who can authorize the remaining risk and which issue is an omitted need. Require a short reflection about future practice. Display first and final versions side by side or on paired pages. Never grade by matching words.

The plain-text record must contain module and data revision, confirmed date, optional name, learning outcomes, scope, cited IDs, claims, learner answers, key explanations, review count, trial inputs and results, unresolved questions, both recommendations, test criterion, owner, debrief response, reflection, time fields and further reading. End with “Self-reported participation. No certification or guaranteed credit.” Wrap to 72 printable columns without dropping words or long tokens. Preview, disk export and optional print use one formatter. Retain a complete export example as a regression fixture.

### 7. Platform decision and proof gates

Adopt the documented **River Keepers networked Video** route for the first build. The following values are reference inputs. Confirm them on the development copy before selecting adapters.

| Item | Proposed starting profile | Required receipt |
|---|---|---|
| Emulator | Separate icon-emu checkout at ad760e3745108466fcd60542456c95bbdeeffa80 or recorded compatible revision | Commit, patch digest, matching icon-cli and icon-ci versions |
| Server | Private writable LEXICON copy, 1024 KiB server configuration, boot type 16 serving `/boot/ws2_high_boot` | Original checksum, copy identity, boot configuration and server login |
| Workstation | ICON2 Video, slot 0 in ICON2 list, network node 24 | Workstation login, ROM, actual RAM, QNX kernel, system release and free memory |
| Toolchain | Period Quantum C compiler, assembler and linker in the guest | Paths, header and library inventory, native hello compile/link and execution |
| Input | Two ACTION keys and trackball on the workstation console | Raw movement, both axes, edges, press and release for each key |
| Display | Native 320 × 240 packed 4-bit mode, 16 palette entries | Mode, stride, pixel order, palette round trip, clipping and restore |

The reference 4.10 keyboard mapping can lose ACTION presses. Inspect the actual table and run an event probe. Only if reproduced on a matching revision, review the River Keepers two-key patch in a separate emulator checkout, rebuild both tools and repeat the probe. Publish the dependency in the build notes. Keep all application decisions inside QNX. Do not import release 5.00 sound-service assumptions into this profile.

Before building the whole case, demonstrate a native load file that opens the shift bench, draws the order, accepts a trackball transfer and a keyboard transfer, displays the owner change, saves one trial, reopens it, restores the console and relaunches. Record a fresh-boot capture. Stop and resolve any unproven service before expanding its use.

### 8. Art direction, layout and access

Aim for an Ontario school microcomputer running an original municipal training title. The cream paper, dark evergreen ink, ochre rules and rust annotations come from the WRBG field manual. Draw the water tower, two pines, river bend and sunset as original indexed artwork. Put the photographer at the edge of the opening scene. Move the camera to the other shoulder after a deferral. Put the technical explanation in the foreground. No host UI, web fonts or ornamental desktop widgets.

| Region at 320 × 240 | Function |
|---|---|
| y 0–19 | Station, desk number, EXAMPLE or unsaved marker |
| y 20–43 | Current question or case-file tab |
| y 44–171 | Two 144-pixel pockets with 8-pixel outer margins and a 16-pixel gutter, or a full-width paged document |
| y 172–211 | Live history, reason or error text with continuation affordance |
| y 212–239 | Contextual key legend, page number and focus cue |

Use a tested 6 × 10 cell or larger with a generous reading option. At 6 pixels, 304 usable pixels fit 50 characters. Paginate by actual glyph width and preserve paragraph boundaries where possible. Provide a full-screen reader for every long caption and a single-row matrix view. Keep live state out of static art. Use labels, shapes and an inverse focus outline alongside colour. Inspect default and corrected monitor rendering. No flashing, timing puzzle or audio-only instruction.

**Controls.** Arrows move focus, Return activates, Escape backs out. ACTION 1 selects or places and ACTION 2 cancels. Trackball movement alone never commits. Support select-then-place as well as dragging. Tab advances fields where delivered reliably, with labelled Next and Previous alternatives. Expose Help, Save and Quit as focusable commands. Text entry supports insertion, deletion, cursor movement, wrapping, remaining capacity and cancellation. Do not intercept typed letters as shortcuts. Parked pointer position cannot steal keyboard focus. Debounce a held button across scene changes. Provide text equivalents for every diagram, printable case materials and a keyboard-only route. Test accessibility separately before claiming parity with the web edition.

**Sound decision.** The complete core works silently. An optional original two-bar banjo station call may accompany the title if a native ICON2 playback path is proven on this profile. Provide mute before playback, immediate cancellation, caption and silent fallback. Require service ownership, bounded buffers, clean stop, restored state, captured guest output under redraw and a listening review. Omit sound from the build if any check fails.

### 9. Engineering constraints

- Keep the module under `modules/accept/` with native code in `modules/accept/src/`. Follow the existing `src/` and `qnx/` conventions for target adapters. Proposed units are `case.c` (evidence and review), `trial.c` (deterministic events), `desk.c` (navigation), `view.c` (composition), `edit.c`, `files.c`, `record.c` and `station.c` (guest adapters). Keep source filenames compatible with verified tools. Use conservative Quantum C syntax and explicit widths verified by a guest probe. No assumed flat addresses, modern QNX APIs or host runtime.
- Use one foreground event loop initially. Own display and input once. Process quit and cancellation before redraw, coalesce only motion, retain ordered button transitions and report overflow. Keep simulation time separate from drawing and learner time. If an optional service requires a child, specify bounded messages, timeouts, stop acknowledgement and join before releasing resources.
- Use guest services to obtain display storage. A 320 × 240 × 4-bit pixel plane costs 38,400 bytes before headers. Do not duplicate it in near data. Stream a 320 × 128 backdrop in eight-row strips of 1,280 bytes, assuming the verified 160-byte packed row. Check each asset length and row offset with wide arithmetic. Split transfers at segment boundaries. Bound caches and document stack, code, near data, far allocations and free memory under worst-case load.
- Generate packed assets, masks, font metrics and fixture tables deterministically on the host. Check palette indices, crop bounds, row length and digest. Restore dirty rectangles for the cursor, order, pocket and history, leaving unrelated pixels stable. Missing decorative art can fall back to labelled boxes. A missing or invalid case table blocks the exercise with a diagnostic.
- Measure 30 warm selections and 10 cold desk changes using the guest clock. Record clock resolution and emulator speed. Proposed targets are 95th-percentile feedback within 200 ms and a ready desk within two seconds. Report coarse-clock uncertainty. Reject lost activations, stale hit regions or unexplained redraw damage regardless of timing.
- Every exit path unwinds acquired resources in reverse order, including partial startup, failed file access and cancelled playback. Restore previous palette, mode, cursor and console. Verify a subsequent shell command and relaunch.

### 10. Persistence and privacy

Use a verified per-user writable location on the fileserver. Explain that the server holds the work and its administrator may have access. If separation between users cannot be established, default to an in-memory session with a warning and explicit export to a user-selected permitted destination. No analytics, hidden answer uploads or names in diagnostics. Never store learner files in the repository or a distributable image.

Maintain two bounded save slots with magic, schema, case revision, sequence, payload length and checksum. Encode counted fields explicitly, independent of C struct padding. Proposed limits are 48 printable bytes for a name, 160 per matrix reason, 512 per narrative field and 16 KiB total payload. Validate the worst-case serialized fixture before freezing limits. Reject overflow visibly and leave existing text intact. Snapshot the first submission once and retain only the current revision thereafter.

Save on desk transition, explicit Save and confirmed quit. Write the inactive slot, close, reopen and verify before marking it current. Resume the newest valid compatible slot. Report recovery from an older slot. Preserve unknown versions and corrupt files until the learner chooses recovery. Confirm reset and remove only the current learner’s case slots. Never remove exports. Simulate a short write, full disk and server disconnect. Preserve unsaved work in memory and offer retry, review or explicit discard.

Bind feedback to the reviewed matrix revision. An edit to a finding, citation or reason invalidates the current review. Any substantive edit invalidates the current export preview. Existing exported files remain historical. Require explicit confirmation to overwrite or write a new version. Export to a separate verified file, reopen and compare with the formatter output. A printer is optional and requires a demonstrated spool path. Offer a verified host extraction procedure for the user's own record.

Use a confirmed YYYY-MM-DD date. Treat the emulated clock as untrusted for the calendar date. Display planned time, observed interaction estimate and self-reported minutes separately. Count only intervals between learner actions of at most 60 seconds on active exercise screens. Exclude help, preview, suspension, disk waits and resumes. Restart the baseline after a clock jump. Mark observation unavailable when the timing source is unreliable. Require explicit nonnegative whole minutes including zero. Never backfill the estimate as actual time.

### 11. Build, test and handoff

**Proposed module targets** run from `modules/accept/` with a separate Makefile. Existing root targets build and test the game. Keep those commands intact. Keep guest binaries in ignored build output and outside Git.

| Target | Required result |
|---|---|
| `make check` | Host rules, Scoring parity vectors, trial fixtures, editor limits, pagination, save corruption and asset checks |
| `make probe` | Machine manifest, service inventory, native hello, input, palette and storage proofs |
| `make icon2` | Stage sources on disposable transfer media, compile and link in QNX, capture diagnostics, retrieve load file and compute hashes |
| `make install` | Verify destination identity, install only application files, inspect guest copy responses, read each file back and compare |
| `make guest-test` | Fresh boot, real console and trackball sequence, guest receipts, screenshots, export readback and restoration report |
| `make package` | Original sources and permitted artifacts, checksums, build guide, facilitator material and sanitized test evidence |

Use a dedicated automation socket and separate build directory. Never edit mounted media offline. Keep original images read-only and compare original hashes before and after. Check guest replies even on host exit zero. Move a build into the verified output directory only after binary readback succeeds. On failure collect the current screen and guest log, release held input, request orderly exit, then recover from a disposable copy if necessary. Never package ROMs, OS images, proprietary compiler tools, credentials or private records.

#### Acceptance suite

| ID | Action | Required observation |
|---|---|---|
| A01 | Boot a fresh verified copy and launch from workstation shell | Native ICON2 mode and application revision visible. No compatibility service or host UI required. |
| A02 | Open Worked example before starting, then again with a partial case | All findings, memo and sample output visible. Case bytes and learner time unchanged. |
| A03 | Use only keys, then only trackball for navigation. Move focus away from a parked pointer. | Correct desk opens. Both buttons, both axes, corners, missed drop, cancel and retry work. Typing remains available. |
| A04 | Run the 125 vectors and deliberately submit an incomplete row | Exact pilot scoring parity, blank rejected, zero-match review accepted, explanations attached to correct rows |
| A05 | Run S1–S5 and change the simulated outcome | Boundary and ownership rules hold. Original documents and R2 key unchanged. |
| A06 | Recount F3, enter each decision in separate runs and revise after review | Nine closures and one cancellation. All three recommendations export. Stale review blocked. |
| A07 | Interrupt a save, corrupt the newest slot, try another user and reset | Last valid state recoverable, no cross-user load, unrelated files untouched |
| A08 | Export maximum-length fields, zero minutes and no name. Reopen outside the application. | Complete readable record, no clipped or missing lines, times distinct, no award language |
| A09 | Inject a guest copy error with successful host status and then corrupt binary readback | Both runs fail. Previous verified package preserved. |
| A10 | Exercise cold and warm transitions under rapid input | Ready marker precedes assertions. Static regions match packed art. Live overlays checked separately. No lost clicks or overflow. |
| A11 | Quit during editing, failed save and optional audio. Repeat launch and exit ten times. | No unjoined tasks or leaked device state. Shell and palette restored. |
| A12 | With Internet disconnected, complete case from fresh boot on the isolated emulator network | No host scoring, web requests or external reading needed. Record recoverable from the fileserver. |

Capture native build/link transcripts, manifest, deployed digests, guest assertion counts, failure logs, full-screen captures of 00, 03, 04, 06 and 07, timing table and a fictional reopened record. Report automated results, visual inspection, listening review and physical testing separately. A screenshot alone cannot establish native execution.

### 12. Delivery sequence and release decision

1. **Machine proof.** Complete the native transfer slice and document actual service signatures, memory and input behaviour. Resolve any mismatch before producing all artwork.
2. **Review build.** Ship the read-only tour first, with final artwork, all exhibits, memo and sample record. The author can inspect it in one sitting without taking the course.
3. **Learner build.** Complete the editor, matrix, simulations, decision workflow, debrief, recovery and export. Pass A01–A12. Keep optional sound and printing outside the critical path.
4. **Classroom pilot.** Observe five engineers independently. At least four must identify the missing handover criterion and export a usable record without coaching. Record time range and median, navigation errors, illegible screens and mistaken inferences. Do not advertise one hour until evidence supports it.
5. **Publication review.** Check source permissions, professional boundaries, accessibility, fictional content, duration and export privacy. Block release on inaccessible core actions, data loss, false evidence, unverified binaries or bundled restricted material. A passing build confers no publication approval.

### Reference trail

- External browser pilot inputs include `docs/cpd/001-acceptance.md`, `specs/001-acceptance-pilot/spec.md`, `specs/001-acceptance-pilot/contracts/review.md`, `src/lib.rs` and the supplied `WRBG-worked-example.html`. These files are external to River Keepers. The tables above define the complete local scoring contract.
- [ICON QNX Native C](https://github.com/chrisjones77/skills/tree/d1490a0ae8db169bdd99c40491b28f143c884e0f/icon-qnx-native-c) and its [ICON2 target guide](https://github.com/chrisjones77/skills/blob/d1490a0ae8db169bdd99c40491b28f143c884e0f/icon-qnx-native-c/references/icon2.md), [guest regression guide](https://github.com/chrisjones77/skills/blob/d1490a0ae8db169bdd99c40491b28f143c884e0f/icon-qnx-native-c/references/guest-testing.md) and companion runtime, art and toolchain notes.
- [River Keepers development guide](https://github.com/chrisjones77/river-keepers/blob/main/docs/development.md#build-and-play-on-icon2) provides the reference boot route. [Upstream emulator baseline](https://github.com/danifunker/icon-emu/tree/ad760e3745108466fcd60542456c95bbdeeffa80) provides the emulator context.
- Learner reading from the pilot is the [NASA Systems Engineering Handbook](https://www.nasa.gov/reference/systems-engineering-handbook/), sections 5.3 and 5.4 on product verification and validation.

The S-series simulations, screen design, resource budgets, timing thresholds and proposed build targets are design decisions for this module. They have not been measured on the target.
