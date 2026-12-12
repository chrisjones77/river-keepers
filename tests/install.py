"""Exercise the installer against a fake icon-ci, without guest media."""
from pathlib import Path
import runpy
import shutil
import sys
import tempfile
import unittest
from unittest.mock import patch

qnx = Path(__file__).resolve().parents[1] / 'qnx'
sys.path.insert(0, str(qnx))


class InstallTest(unittest.TestCase):
    def install(self, fault):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            build = root / 'build/qnx'
            build.mkdir(parents=True)
            (root / 'qnx').mkdir()
            script = shutil.copy(qnx / 'install.py', root / 'qnx')
            (root / 'qnx/run').write_bytes(b'run\n')
            (build / 'voices').write_bytes(b'voices')
            (build / 'songs').write_bytes(b'songs')
            (build / 'plant').write_bytes(b'previous')
            guest = {'/tmp/plant': b'new'}

            def client(args, **kwargs):
                command, *params = args[3:]
                if command == 'floppy-new':
                    for name in list(guest):
                        if name.startswith('2:'):
                            del guest[name]
                elif command == 'put':
                    guest['2:' + params[2]] = params[1].read_bytes()
                elif command == 'get':
                    params[2].write_bytes(guest['2:' + params[1]])
                elif command == 'run' and params[-1].startswith('copy '):
                    _, src, dst = params[-1].split()
                    if fault == 'copy' and dst == '/plant/voices':
                        return 'bad pathname\n'
                    guest[dst] = b'corrupted' if dst == fault else guest[src]
                return ''

            with patch.object(sys, 'argv', [script]), patch('cli_tools.find_tool', return_value='icon-ci'), \
                    patch('subprocess.check_output', client):
                try:
                    runpy.run_path(script, run_name='__main__')
                finally:
                    self.assertEqual((build / 'plant').read_bytes(), b'previous' if fault else b'new')

    def test_verified_install(self):
        self.install(None)

    def test_zero_exit_copy_error(self):
        with self.assertRaisesRegex(SystemExit, 'Copy failed.*bad pathname'):
            self.install('copy')

    def test_corrupt_readback(self):
        for path in ('/plant/songs', '/plant/plant'):
            with self.subTest(path=path), self.assertRaisesRegex(SystemExit, 'Verification failed for ' + path):
                self.install(path)


if __name__ == '__main__':
    unittest.main()
