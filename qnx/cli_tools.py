"""Locate externally installed emulator clients without checkout-relative paths."""
import os
import pathlib
import shutil


def find_tool(name):
    key = name.upper().replace('-', '_')
    candidate = os.environ.get(key) or shutil.which(name)
    if not candidate or not pathlib.Path(candidate).is_file():
        raise SystemExit('Install icon-emu separately and set %s or add %s to PATH.' % (key, name))
    return str(pathlib.Path(candidate).resolve())
