# Working on River Keepers

This repository preserves the original ICON1 native QNX game. Read README.md,
docs/development.md and docs/provenance.md before changing the build or target.
Do not silently turn this into an ICON2, ELKS or modern QNX Neutrino port.

Use the public [ICON QNX Native C skill](https://github.com/chrisjones77/skills/tree/main/icon-qnx-native-c)
when available (`$icon-qnx-native-c`). Its README explains installation; its
source map links tools and manuals. It is guidance, not a bundled SDK. The game
can be built without installing a skill. Prefer this repository's recorded ICON1
baseline over examples for other targets in the skill.

Host checks:

```
make check check-elks-ui check-retained check-band check-assets
python3 qnx/prepare.py
```

Install requirements-dev.txt and provide Clang before preparation. Native build
and guest tests require a separate provisioned QNX disk, a running emulator and
ICON_CI/PATH. Preserve original media and prior builds; use a dedicated socket.
Never commit ROMs, OS/SDK/compiler files, prepared disks or prelinked guest
binaries. Keep necessary asset attribution. The original code has no selected
reuse license yet; do not infer one from the third-party notices.

Treat generated build/ output as disposable. Editable src/, qnx/ and assets/
are authoritative. Keep native source ABI and segmented-memory constraints in
mind. Validate guest receipts and shutdown when changing hardware adapters.
Distinguish host tests, historical evidence and fresh guest testing in reports.
