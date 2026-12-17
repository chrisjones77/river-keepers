# River Keepers on the original ICON

This collection preserves the early ELKS experiments and the transition to native QNX 2. For current instructions use the [player guide](../../playing.md), [teaching guide](../../teaching.md) and [build guide](../../development.md).

## Explore the design

- [Character stories](docs/character-stories.md), [speech](docs/character-voices.md) and [adaptive music](docs/adaptive-music.md) show how station clues became part of a musical performance.
- [Title brief](docs/title-design/brief.txt), [layout](docs/title-design/plan.json) and [beaver animation](docs/beaver-title.md) describe the four-colour title screen.
- [Classroom guide](docs/classroom-guide.md), [game model](docs/model.md) and [verification notes](docs/verification.md) record the early teaching and testing decisions.

## Revisit the experiments

[Six demo scripts](docs/demos/) record historical keystrokes, trackball movements and captions. They assume their original guest environment. Read them before replaying on a disposable disk. The [recorder](tools/demo-recorder/src/main.rs), [caption renderer](scripts/render-demo.py) and [highlight editor](scripts/render-story-highlights.py) are preserved as historical source. Captures, local toolchains and disk images are external.

[Guest probes](probes/) cover compiler startup, graphics, segment allocation and interprocess messaging. The [host probe](tools/demo-recorder/src/bin/qnx_probe.rs) writes a full guest RAM dump. Use ICON_USER and ICON_PASSWORD for a test login and keep any dumps private. The local media path was removed, and the caption script writes under outputs/. Old paths and historical results refer to the development layout.

The [QNX snapshot branch](https://github.com/chrisjones77/river-keepers/tree/history/qnx-snapshots/history) holds the earlier source editions. The current game remains on main.
