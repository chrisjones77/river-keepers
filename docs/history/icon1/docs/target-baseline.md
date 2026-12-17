# Target baseline — 2026-12-11

Implementation-only isolated clone: `/tmp/icon-plant-build-20261211`.
Branch `feature/treatment-plant-simulator`, emulator commit
`ad760e3745108466fcd60542456c95bbdeeffa80`. Initial tree clean.
All authored files are confined to `icon/wrbg-plant/`; no emulator edits.

Target remains original ICON 512 KB, QNX 2. Actual guest execution conducted by
primary task uses a provisioned network workstation; its exact RAM configuration
and screenshots belong in primary native evidence. 512KB acceptance is not
inferred from host memory size or a larger guest run.

Primary task reports the local system as QNX 2.05b / SSW 4.10.05 and installed
WATCOM Pascal V3.2. A standard Pascal hello executed on workstation slot1;
initial solo-fileserver GKS startup failed. Available media:
`<private ICON disk>`.
No Quantum C tools `/cmds/cc`, `cc1`, `cc2`, `asm`, or `/lib` found in that image.
The ROM, QNX disk, interpreter, libraries and emulator binaries remain external.
Their presence does not establish redistribution permission. No media is bundled.

Period Quantum 3.00 invocation and special far-memory operator are supported by
upstream `icon/mmcolour` and `icon/nvram` source/docs. Those examples demonstrate
an upstream build path, not availability of that compiler in this environment.
