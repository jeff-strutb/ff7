#!/usr/bin/env python3
"""Keep the files of a finished lot safe while others write beside them.

    python3 psx/tools/keep.py LOT...     make them read-only and put a copy in build/psx/kept/LOT
    python3 psx/tools/keep.py --open     make every kept file writable again
"""
import os
import shutil
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import rom  # noqa: E402

KEPT = os.path.join(rom.BUILD, 'kept')


def files(lot):
    for line in open(os.path.join(rom.BUILD, 'lots', lot + '.files'), encoding='utf-8'):
        if line.strip():
            yield os.path.join(rom.ROOT, line.strip())


def main(a):
    if a == ['--open']:
        for lot in os.listdir(KEPT):
            for p in files(lot):
                if os.path.exists(p):
                    os.chmod(p, 0o644)
        return 0
    bad = 0
    for lot in a:
        for p in files(lot):
            if not os.path.exists(p):
                print(lot, 'missing:', os.path.relpath(p, rom.ROOT))
                bad = 1
                continue
            q = os.path.join(KEPT, lot, os.path.relpath(p, rom.SRC))
            os.makedirs(os.path.dirname(q), exist_ok=True)
            shutil.copyfile(p, q)
            os.chmod(p, 0o444)
    return bad


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
