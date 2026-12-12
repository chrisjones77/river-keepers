# Dependencies and attribution

- [icon-emu](https://github.com/danifunker/icon-emu) is installed separately.
  The optional host recorder pins its source at `ad760e3745108466fcd60542456c95bbdeeffa80`.
  Refer to upstream LICENSE and THIRD_PARTY.md for its MIT/BSD components.
- [icon-elks](https://github.com/IGWeb-ca/icon-elks), revision
  `1bec3c58ef7545abf9a7136b26153f4967ecf730`, supplied the external host TTS path.
  [MIT notice](third_party/icon-elks-LICENSE) is retained with the generated voice assets.
- CMU Flite rms diphones underlie those assets. Credit Carnegie Mellon University
  and the University of Edinburgh. [Complete notices](third_party/FLITE-COPYING)
  and [asset provenance](assets/voices/README.md) describe the derivative dialogue/scat.
- `pycparser` is a separately installed host build dependency; see its upstream
  BSD license. Clang, C compiler, Rust/Cargo and FFmpeg are external tools.
- ICON ROMs, QNX, Quantum C, system images and proprietary runtime libraries are
  not included and are not covered by the above open-source licenses.

The retained `src/elks_*` adapters are historical shared-frontend source used by
host regression tests; the two native editions target ICON1 and ICON2 on QNX 2.
Pillow prepares indexed graphics on the host. FFmpeg encodes demonstration
recordings. Both tools are installed separately.
