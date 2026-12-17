# River Keepers QNX source snapshots

This branch preserves the early ICON1 source editions. Open each directory for its original instructions. The repository root contains the later standalone game. Keep this branch separate from main.

1. **01-qnx** carries the first native QNX release.
2. **02-rtos** adds the real-time task split and its tests.
3. **03-dirty-rectangles** preserves the retained rendering edition before the singing release.

Run `make check` inside a snapshot for host game tests. Native builds and recordings assumed the original icon-emu/icon/wrbg-plant layout, external media and toolchain. These snapshots do not include generated build directories, installed disks, linked guest programs or captures. Private paths and guest passwords have been removed. Where applicable supply ICON_BASE_IMAGE, ICON_USER and ICON_PASSWORD in your local lab. Packaging checks retain the historic input digest.

See [third-party attribution](../THIRD_PARTY.md) and [voice notices](../third_party/). Each SOURCE.sha256 records the private source ZIP digest for provenance. The snapshots are source extracts with the above adjustments.
