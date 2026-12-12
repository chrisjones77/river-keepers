#!/usr/bin/env python3
"""Install and read back the native payload on a running development guest."""
import argparse
from pathlib import Path
import subprocess
import tempfile

from cli_tools import find_tool

root = Path(__file__).resolve().parents[1]
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--socket')
parser.add_argument('--target', choices=('icon1', 'icon2'), default='icon1')
args = parser.parse_args()
icon2 = args.target == 'icon2'
build = root / ('build/qnx-icon2' if icon2 else 'build/qnx')
socket = args.socket or ('/tmp/river-keepers-icon2.sock' if icon2 else '/tmp/river-keepers.sock')
client = [find_tool('icon-ci'), '--socket', socket]


def run(*words):
    return subprocess.check_output([*client, *words], text=True).strip()


def copy_guest(source, destination):
    # The CLI can return success even when the guest shell printed a copy error.
    message = run('run', '--timeout', '30', f'copy {source} {destination}')
    if message:
        raise SystemExit(f'Copy failed ({source} to {destination}): {message}')


def read_back(source, destination, text=False):
    # Ask QNX itself to read the file, including any cached writes. Use a
    # fresh filename on the scratch disk so an old copy cannot pass the check.
    name = '/' + destination.name
    copy_guest(source, '2:' + name)
    run('get', 'fd', name, destination, *(['--text'] if text else []))
    return destination.read_bytes()


def install_group(names, scratch):
    run('floppy-new')
    for name in names:
        text = name == 'run'
        source = root / 'qnx/run' if text else build / name
        run('put', 'fd', source, '/' + name, *(['--text'] if text else []))
        copy_guest('2:/' + name, '/plant/' + name)
    run('floppy-new')
    for name in names:
        source = root / 'qnx/run' if name == 'run' else build / name
        if read_back('/plant/' + name, scratch / name, name == 'run') != source.read_bytes():
            raise SystemExit(f'Verification failed for /plant/{name}')
    print(f'Verified {len(names)} files', flush=True)


assets = ['run', 'voices', 'songs']
views = []
if icon2:
    views = (build / 'gallery_files').read_text().splitlines()
    assets.extend(['pumpart', 'titleart', 'mapart', 'bandlab', 'bandair', 'bandoffice', 'pumpband'])
for name in views + assets:
    if name != 'run' and not (build / name).is_file():
        raise SystemExit(f'Missing {build / name}. Prepare {args.target} first.')

with tempfile.TemporaryDirectory(dir=build) as directory:
    scratch = Path(directory)
    run('floppy-new')
    executable = read_back('/tmp/plant', scratch / 'original')
    if not executable:
        raise SystemExit('Empty /tmp/plant. Build the guest first.')
    run('run', '--timeout', '20', 'mkdir /plant')
    if views:
        install_group(views, scratch)
    install_group(assets, scratch)
    copy_guest('/tmp/plant', '/plant/plant')
    if read_back('/plant/plant', scratch / 'plant') != executable:
        raise SystemExit('Verification failed for /plant/plant')
    (scratch / 'plant').replace(build / 'plant')
print('Verified /plant/plant. On a logged-in workstation: sh /plant/run')
