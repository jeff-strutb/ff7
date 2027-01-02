#!/usr/bin/env python3
"""test_setup.py: a release's setup, tried on the program as players get it, without a window.

    test_setup.py macos DOWNLOAD.zip WORK
    test_setup.py linux DOWNLOAD.tar.gz WORK user@host [ssh options]
    test_setup.py windows DOWNLOAD.zip WORK user@host [ssh options]

It unpacks the download in WORK, a folder of its own on that machine (on this Mac for macos), copies the player's files from
reference/ there, and goes through what a player can come upon: the first start, saves of the versions before, an update in
place, a copy in a new folder, a folder that cannot be written, a setup that was cut off, damaged data, files added later.
FF7_HOMEDIR gives the program a home folder in WORK, so nobody's own saves are read or written. WORK is deleted at the
end, with the copies of the player's files (KEEP=1 leaves it).

DOWNLOAD can also be a folder with the unpacked game in it. ONLY=name,name runs only those tests.
"""
import os
import re
import shlex
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
REF = os.environ.get('FF7_REFERENCES', os.path.join(ROOT, 'reference'))
P = 'psx/Final Fantasy VII%s/Final Fantasy VII%s.bin'
FILES = {'pc': 'FF7INSTALL.iso', 'japan': P % ((' International (Japan) (Disc 1)',) * 2)}
VARIANTS = ('short', 'changed')         # other images of the PC's disc, which variant() makes
FILES.update(('usa%d' % n, P % ((' (USA) (Disc %d)' % n,) * 2)) for n in (1, 2, 3))
ALL = ('pc', 'usa1', 'usa2', 'usa3')


def variant(kind, to):
    """the PC's disc without its long names, two of them cut as some programs do; or with a changed picture in a battle"""
    with open(os.path.join(REF, FILES['pc']), 'rb') as f:
        b = bytearray(f.read())
    if kind == 'short':
        b[17 * 2048] = 255
        for was, now in ((b'SNOWBO_1.LGP;1', b'SNOWBO~1.LGP;1'), (b'HIGH_US.LGP;1', b'HIGH-US.LGP;1')):
            at = b.index(was)
            b[at:at + len(was)] = now
    else:
        at = int.from_bytes(b[b.index(b'RAIN7.TEX;1') - 31:b.index(b'RAIN7.TEX;1') - 27], 'little') * 2048
        b[at + 5000] ^= 1
    with open(to, 'wb') as f:
        f.write(b)


class Posix:
    sep = '/'

    def __init__(self, work, host):
        self.work, self.host = work, host

    def sh(self, line, check=True):
        cmd = ['ssh', *self.host[1:], self.host[0], line] if self.host else ['sh', '-c', line]
        r = subprocess.run(cmd, capture_output=True, text=True, stdin=subprocess.DEVNULL)
        if check and r.returncode:
            sys.exit('%s\n%s%s' % (line, r.stdout, r.stderr))
        return r.returncode, r.stdout + r.stderr

    q = staticmethod(shlex.quote)

    def put(self, local, to):
        if self.host:
            subprocess.run(['scp', '-q', '-r', *self.host[1:], local, '%s:%s' % (self.host[0], to)], check=True)
        else:
            subprocess.run(['cp', '-Rc', local, to], check=True)

    def mkdir(self, p): self.sh('mkdir -p %s' % self.q(p))
    def write(self, p, text): self.sh('mkdir -p %s && printf %%s %s > %s' % (self.q(os.path.dirname(p)), self.q(text), self.q(p)))
    def read(self, p): return self.sh('cat %s 2>/dev/null' % self.q(p), False)[1].strip()
    def exists(self, p): return self.sh('test -e %s' % self.q(p), False)[0] == 0
    def names(self, p): return sorted(self.sh('ls -A %s 2>/dev/null' % self.q(p), False)[1].split('\n')[:-1])
    def copy(self, a, b): self.sh('mkdir -p %s && cp -Rp %s %s' % (self.q(os.path.dirname(b)), self.q(a), self.q(b)))
    def move(self, a, b): self.sh('mv %s %s' % (self.q(a), self.q(b)))
    def delete(self, p): self.sh('chmod -R u+w %s 2>/dev/null; rm -rf %s' % (self.q(p), self.q(p)))
    def lock(self, p): self.sh('chmod 555 %s' % self.q(p))
    def unlock(self, p): self.sh('chmod 755 %s' % self.q(p))

    def run(self, program, home, args, cut=None):
        """cut: a folder: the program is stopped the moment there is something in it"""
        line = 'FF7_HOMEDIR=%s %s %s' % (self.q(home), self.q(program), ' '.join(self.q(a) for a in args))
        if cut:
            line = ('%s > /dev/null 2>&1 & p=$!; while kill -0 $p 2>/dev/null && [ -z "$(ls -A %s 2>/dev/null)" ]; do sleep 0.01; done; '
                    'kill -9 $p; wait $p' % (line, self.q(cut)))
        return self.sh(line, False)


class Windows(Posix):
    sep = '\\'

    @staticmethod
    def q(p): return '"%s"' % p.replace('/', '\\')

    def mkdir(self, p): self.sh('if not exist %s mkdir %s' % (self.q(p), self.q(p)))
    def write(self, p, text): self.mkdir(os.path.dirname(p)); self.sh('>%s echo %s' % (self.q(p), text))
    def read(self, p): return self.sh('type %s 2>nul' % self.q(p), False)[1].strip()
    def exists(self, p): return self.sh('if exist %s (exit 0) else (exit 1)' % self.q(p), False)[0] == 0
    def names(self, p): return sorted(n.strip() for n in self.sh('dir /b /a %s 2>nul' % self.q(p), False)[1].split('\n') if n.strip())
    def copy(self, a, b):
        self.mkdir(os.path.dirname(b))
        self.sh('robocopy %s %s /E /NFL /NDL /NJH /NJS /NP >nul & if errorlevel 8 (exit 1) else (exit 0)' % (self.q(a), self.q(b)))
    def move(self, a, b): self.sh('move %s %s >nul' % (self.q(a), self.q(b)))
    def delete(self, p): self.sh('if exist %s (rmdir /s /q %s 2>nul || del /q %s)' % (self.q(p), self.q(p), self.q(p)))
    def lock(self, p): self.sh('icacls %s /deny "%%USERNAME%%:(WD,AD)" >nul' % self.q(p))
    def unlock(self, p): self.sh('icacls %s /remove:d "%%USERNAME%%" >nul' % self.q(p))

    def run(self, program, home, args, cut=None):
        out = self.q(home + '-out.txt')
        if cut:
            line = ('powershell -NoProfile -Command "$env:FF7_HOMEDIR=\'%s\'; $p = Start-Process -PassThru -FilePath \'%s\' -ArgumentList \'%s\'; '
                    'while (-not $p.HasExited -and -not (Test-Path \'%s\\*\')) { Start-Sleep -Milliseconds 10 }; $p.Kill()"' % (home.replace('/', '\\'), program.replace('/', '\\'),
                                                    ' '.join('\\"%s\\"' % a.replace('/', '\\') for a in args), cut.replace('/', '\\')))
            return self.sh(line, False)
        line = 'set "FF7_HOMEDIR=%s"& start "" /b /wait %s %s > %s 2>&1 & call echo status %%^errorlevel%%' % (
            home.replace('/', '\\'), self.q(program), ' '.join(self.q(a) if not a.startswith('-') else a for a in args), out)
        said = self.sh(line, False)[1]
        return int(re.search(r'status (-?\d+)', said).group(1)), self.sh('type %s' % out, False)[1]


SYSTEM = {'macos': 'Library/Application Support/Final Fantasy VII', 'linux': '.local/share/Final Fantasy VII',
          'windows': 'AppData/Roaming/Final Fantasy VII'}
PROGRAM = {'macos': 'Final Fantasy VII.app/Contents/MacOS/ff7', 'linux': 'ff7', 'windows': 'ff7.exe'}
# where the games that the Builder made kept their saves, beside them
OLD = {'macos': 'Final Fantasy VII Saves', 'linux': 'save', 'windows': 'save'}


class Copy:
    """a copy of the game on the machine, with a home folder"""

    def __init__(self, t, name, home=None, unpack=True):
        self.t, self.m = t, t.m
        self.folder = t.at(name)
        self.home = home or t.at(name + '-home')
        self.beside = self.folder + ('/Final Fantasy VII Data' if t.system == 'macos' else '')
        self.place = self.home + '/' + SYSTEM[t.system]
        if unpack:
            t.m.copy(t.game, self.folder)

    def setup(self, *files, also=(), cut=None):
        args = ['--setup']
        for f in files:
            args += ['--file', self.t.files.get(f, f)]
        status, said = self.m.run(self.folder + '/' + PROGRAM[self.t.system], self.home, args + list(also), cut)
        self.said = said
        return status

    def todo(self):
        found = re.search(r'^todo (\w+)', self.said, re.M)
        return found.group(1) if found else None


class Tests:
    """each test has folders of its own, so some go at once: what one says is kept until it is over"""

    def __init__(self, system, work, m):
        self.system, self.work, self.m, self.lines = system, work, m, []
        self.game = work + '/unpacked/' + 'Final Fantasy VII'
        self.files = {k: work + '/files/' + os.path.basename(v) for k, v in FILES.items()}
        self.files.update((k, work + '/files/%s.iso' % k) for k in VARIANTS)
        self.failed = 0

    def at(self, name): return self.work + '/' + name

    def that(self, what, ok, said=''):
        self.lines.append('    %s %s' % ('ok  ' if ok else 'FAIL', what))
        if not ok:
            self.failed += 1
            if said:
                self.lines.append('        ' + said.strip().replace('\n', '\n        '))

    def saves(self, c, folder, name, text, what):
        got = c.m.read(folder + '/' + name)
        self.that(what, got == text, 'it has %r' % got)

    # ----
    def test_first(self):
        """the first start; wrong files; a later start"""
        c = Copy(self, 'first')
        self.that('images in the wrong order find their own', c.setup('usa3', 'pc', 'usa1', 'usa2') == 0 and c.todo() == 'ask', c.said)
        self.that('the stamp is there', self.m.read(c.beside + '/data/setup.txt').startswith('ff7 1'))
        self.that('without Japanese', 'japanese no' in self.m.read(c.beside + '/data/setup.txt'))
        self.that('nothing half written is there', self.m.names(c.beside) in (['data', 'saves'], sorted(self.m.names(c.folder))) and
                  not [n for n in self.m.names(c.beside) if n.startswith('data.')], str(self.m.names(c.beside)))
        self.that('the next start is straight to the game', c.setup() == 0 and c.todo() == 'ready', c.said)
        self.that('nothing in the system but the note', self.m.names(c.place) in ([], ['last-played.txt']), str(self.m.names(c.place)))

    def test_wrong(self):
        """wrong files, and too few"""
        d = Copy(self, 'wrong')
        self.m.write(self.at('wrong.bin'), 'this is no disc')
        self.that('a wrong file is refused', d.setup(self.at('wrong.bin')) == 1 and 'none of the files' in d.said, d.said)
        self.that('one disc is not enough', d.setup('usa1') == 1 and 'has to be chosen' in d.said, d.said)
        self.that('and leaves no data', not self.m.exists(d.beside + '/data'), str(self.m.names(d.beside)))

    def test_short_names(self):
        """an image of the PC's disc without its long names"""
        c = Copy(self, 'short')
        self.that('it is taken, and gives the same data', c.setup('short', *ALL[1:]) == 0, c.said)
        self.that('with the whole names', self.m.exists(c.beside + '/data/minigame/snowboard-us.lgp') and
                  self.m.exists(c.beside + '/data/minigame/high-us.lgp'))
        self.that('unmarked', not self.m.exists(c.beside + '/data/unverified.txt'))

    def test_anyway(self):
        """an image that does not match"""
        c = Copy(self, 'anyway')
        self.that('it is refused', c.setup('changed', *ALL[1:]) == 1 and 'You can try it anyway' in c.said, c.said)
        self.that('and leaves no data', not self.m.exists(c.beside + '/data'), str(self.m.names(c.beside)))
        self.that('it is taken if that is wanted', c.setup('changed', *ALL[1:], also=['--anyway']) == 0, c.said)
        self.that('and marked', 'not as expected' in self.m.read(c.beside + '/data/unverified.txt'))
        self.that('it is ready', c.setup() == 0 and c.todo() == 'ready', c.said)
        self.that('the Japanese disc alone is not added to it', c.setup('japan') == 1, c.said)
        self.that('the right images make it anew', c.setup(*ALL) == 0, c.said)
        self.that('unmarked', not self.m.exists(c.beside + '/data/unverified.txt') and c.setup() == 0 and c.todo() == 'ready', c.said)
        self.that('right images are not marked with --anyway', c.setup('japan', also=['--anyway']) == 0 and
                  not self.m.exists(c.beside + '/data/unverified.txt'), c.said)

    def test_old_saves(self):
        """the saves of the games that the Builder made"""
        c = Copy(self, 'old')
        self.m.write(c.place + '/save00.ff7', 'old save')
        self.m.write(c.place + '/settings.txt', 'old settings')
        c.setup(*ALL)
        self.saves(c, c.beside + '/saves', 'save00.ff7', 'old save', 'they are copied')
        self.saves(c, c.beside + '/saves', 'settings.txt', 'old settings', 'the settings too')
        self.saves(c, c.place, 'save00.ff7', 'old save', 'the old ones are where they were')
        self.m.write(c.beside + '/saves/save00.ff7', 'played on')
        c.setup()
        self.saves(c, c.beside + '/saves', 'save00.ff7', 'played on', 'they are copied once only')

    def test_old_beside(self):
        """those of the Builder's games that kept them beside the game"""
        c = Copy(self, 'beside')
        self.m.write(c.folder + '/' + OLD[self.system] + '/save00.ff7', 'save beside')
        c.setup('usa1')
        self.saves(c, c.beside + '/saves', 'save00.ff7', 'save beside', 'they are copied')
        self.saves(c, c.folder + '/' + OLD[self.system], 'save00.ff7', 'save beside', 'the old ones are where they were')

    def test_update(self):
        """a new version over the old one"""
        c = Copy(self, 'update')
        c.setup(*ALL)
        self.m.write(c.beside + '/saves/save00.ff7', 'mine')
        if self.system == 'macos':
            self.m.delete(c.folder + '/Final Fantasy VII.app')
            self.m.copy(self.game + '/Final Fantasy VII.app', c.folder + '/Final Fantasy VII.app')
        else:
            self.m.copy(self.game + ('/.' if self.system == 'linux' else ''), c.folder)
        self.that('nothing is asked', c.setup() == 0 and c.todo() == 'ready', c.said)
        self.saves(c, c.beside + '/saves', 'save00.ff7', 'mine', 'the saves are there')

    def test_new_folder(self):
        """a new version in another folder"""
        a = Copy(self, 'one')
        a.setup(*ALL, 'japan')
        self.m.write(a.beside + '/saves/save00.ff7', 'first')
        self.m.write(a.place + '/last-played.txt', a.beside)
        b = Copy(self, 'two', a.home)
        self.that('it takes the data', b.setup() == 0 and b.todo() == 'renew', b.said)
        self.that('all of it', 'japanese no' not in self.m.read(b.beside + '/data/setup.txt'))
        self.saves(b, b.beside + '/saves', 'save00.ff7', 'first', 'and the saves')
        self.saves(a, a.beside + '/saves', 'save00.ff7', 'first', 'the first copy has its own still')
        self.m.delete(a.folder)
        self.that('the first can be deleted', b.setup() == 0 and b.todo() == 'ready', b.said)
        self.saves(b, b.beside + '/saves', 'save00.ff7', 'first', 'the second has its own')

    def test_locked(self):
        """a folder that cannot be written"""
        c = Copy(self, 'locked')
        self.m.write(c.place + '/save00.ff7', 'old save')
        self.m.lock(c.folder)
        self.that('it is set up in the system', c.setup(*ALL) == 0, c.said)
        self.saves(c, c.place + '/saves', 'save00.ff7', 'old save', 'with the saves')
        self.that('nothing is beside the game', not self.m.exists(c.folder + '/data') and not self.m.exists(c.folder + '/Final Fantasy VII Data'))
        self.m.write(c.place + '/saves/save00.ff7', 'played there')
        self.m.unlock(c.folder)
        self.that('once it can be, the data is brought', c.setup() == 0 and c.todo() == 'renew', c.said)
        self.saves(c, c.beside + '/saves', 'save00.ff7', 'played there', 'and the saves')
        self.saves(c, c.place, 'save00.ff7', 'old save', 'what was there stays')
        self.that('it is ready there', c.setup() == 0 and c.todo() == 'ready' and c.beside.split('/')[-1] in c.said, c.said)

    def test_cut_off(self):
        """a setup that was cut off, and damaged data"""
        c = Copy(self, 'cut')
        c.setup(*ALL, cut=c.beside + '/data.new')
        self.that('there is no data', not self.m.exists(c.beside + '/data'), str(self.m.names(c.beside)))
        self.that('the next start asks', c.setup() == 1 and c.todo() == 'ask', c.said)
        self.that('and goes through', c.setup(*ALL) == 0, c.said)
        self.m.write(c.beside + '/data/program.bin', 'damaged')
        self.that('damaged data is asked for', c.setup() == 1 and c.todo() == 'ask', c.said)
        self.that('and made anew', c.setup(*ALL) == 0 and c.setup() == 0 and c.todo() == 'ready', c.said)

    def test_added(self):
        """the Japanese disc, added later"""
        c = Copy(self, 'added')
        c.setup(*ALL)
        self.that('it goes by itself', c.setup('japan') == 0, c.said)
        self.that('and is there', 'japanese no' not in self.m.read(c.beside + '/data/setup.txt') and self.m.exists(c.beside + '/data/ja/field.bin'))
        self.that('it is ready', c.setup() == 0 and c.todo() == 'ready', c.said)


def main():
    if len(sys.argv) < 4 or sys.argv[1] not in SYSTEM:
        sys.exit(__doc__)
    system, download, work, host = sys.argv[1], os.path.abspath(sys.argv[2]), sys.argv[3], sys.argv[4:]
    m = (Windows if system == 'windows' else Posix)(work, host)
    if m.exists(work):
        sys.exit('%s is there already: test_setup.py wants a folder of its own' % work)
    t = Tests(system, work, m)
    names, failed = [], 0

    def one(name):
        own = Tests(system, work, m)
        getattr(own, name)()
        print('%s: %s\n%s' % (name[5:], getattr(own, name).__doc__, '\n'.join(own.lines)), flush=True)
        return own

    only = [n for n in os.environ.get('ONLY', '').split(',') if n]
    try:
        m.mkdir(work + '/files')
        m.mkdir(work + '/unpacked')
        for f in FILES.values():
            m.put(os.path.join(REF, f), work + '/files/' + (os.path.basename(f) if not host else ''))
        with tempfile.TemporaryDirectory() as d:
            for k in VARIANTS:
                variant(k, os.path.join(d, k + '.iso'))
                m.put(os.path.join(d, k + '.iso'), work + '/files/' + (k + '.iso' if not host else ''))
        if os.path.isdir(download):
            m.put(download, work + '/unpacked/Final Fantasy VII' if not host else work + '/unpacked/')
        else:
            there = work + '/' + os.path.basename(download)
            m.put(download, there)
            if system == 'macos':
                m.sh('ditto -x -k %s %s' % (m.q(there), m.q(work + '/unpacked/Final Fantasy VII')))
            elif system == 'linux':
                m.sh('tar -xzf %s -C %s' % (m.q(there), m.q(work + '/unpacked')))
            else:
                m.sh('tar -xf %s -C %s' % (m.q(there), m.q(work + '/unpacked')))
        for name in [n for n in dir(t) if n.startswith('test_')]:
            if not only or name[5:] in only:
                names.append(name)
        with ThreadPoolExecutor(int(os.environ.get('JOBS', '3'))) as pool:
            for own in pool.map(one, names):
                failed += own.failed
    finally:
        if not os.environ.get('KEEP'):
            m.delete(work)
    if failed:
        sys.exit('test_setup: %d failed' % failed)
    print('test_setup: all as it should be')


if __name__ == '__main__':
    main()
