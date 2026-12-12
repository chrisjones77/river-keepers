#!/usr/bin/env python3
"""Install the archived Quantum C tools into a NEW copy of an ICON disk.
Download/extract https://archive.org/details/qnx_2.21_86box separately.
Never modifies either input disk. Does not create or distribute a remote fork.
"""
import argparse, hashlib, json, pathlib, shutil, subprocess
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--icon-cli',required=True,type=pathlib.Path)
p.add_argument('--base',required=True,type=pathlib.Path)
p.add_argument('--toolchain-image',required=True,type=pathlib.Path)
p.add_argument('--output',required=True,type=pathlib.Path)
a=p.parse_args()
if a.output.exists():p.error('output already exists; choose a new image')
for f in (a.base,a.toolchain_image,a.icon_cli):
 if not f.is_file():p.error('missing input: '+str(f))
def digest(f):
 h=hashlib.sha256()
 with f.open('rb') as stream:
  for b in iter(lambda:stream.read(1024*1024),b''):h.update(b)
 return h.hexdigest()
original=digest(a.base)
a.output.parent.mkdir(parents=True,exist_ok=True)
shutil.copy2(a.base,a.output)
for name in ('cc','cc1','cc2','asm','link','linklib','linkobj'):
 subprocess.run([str(a.icon_cli),'disk',str(a.toolchain_image),'cp','/cmds/'+name,str(a.output),'/cmds','--replace'],check=True)
for name in ('lib','mathlib','mathlib8087'):
 subprocess.run([str(a.icon_cli),'disk',str(a.toolchain_image),'cp','/'+name,str(a.output),'/','--replace'],check=True)
subprocess.run([str(a.icon_cli),'disk',str(a.output),'check'],check=True)
assert digest(a.base)==original,'base image changed unexpectedly'
a.output.with_suffix('.provenance.json').write_text(json.dumps(dict(base_sha256=original,toolchain_image_sha256=digest(a.toolchain_image),toolchain_archive='https://archive.org/details/qnx_2.21_86box'),indent=2)+'\n')
print('Prepared separate development image:',a.output)
