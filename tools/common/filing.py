#!/usr/bin/env python3
"""filing.py: the filing rules, checked on what a commit adds or changes.

Every finished function carries one header, directly above its definition:

    WHAT IT DOES:                     its purpose, in game terms
    HOW:                              how it does it
    Entry:  Exit:                     its inputs and its outputs
    @implements 0x0041FB14 ff7 Name   where it lies in ff7.exe 1.00

A function tagged @behaves was assembly in the original; its C++ does the same.
A function tagged @draft is still being written, and only its tag is checked.
A function is filed by responsibility (src/<area>/), never in a file named for
an address, a lot or a range, and it is tagged once in the tree.

The source is symbolic: a number that is an address of the program is not cast
to a pointer. A long list of numbers is the game's data and does not belong in
the source.

No byte of the game is committed: build/, orig/, reference/ and the staged
toolchain, disc images, programs, archives and any other binary file but a
picture are refused.

The hook judges only the files a commit adds or changes, so a backlog never
blocks an unrelated commit.

    filing.py              the index (pre-commit hook)
    filing.py FILE...      these files of the work tree
Exit 1 when anything is found.
"""
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
TAG = re.compile(r'@(implements|behaves|draft)\b[ \t]*(\S*)[ \t]*(\S*)[ \t]*(\S*)')
NEED = ('WHAT IT DOES:', 'HOW:', 'Entry:', 'Exit:')
ADDR_NAME = re.compile(r'(?i)(^|[^0-9a-f])(0x)?00[4-9ab][0-9a-f]{5}([^0-9a-f]|$)|^(func|fun|sub|fn)_[0-9a-f]{4,}|'
                       r'^(slice|batch|bank|chunk|lot|part|object|segment|file|misc)_?\d+\.\w+$')
CODE_DIRS = ('src/', 'include/')
CODE_EXT = ('.cpp', '.c', '.h')
NEVER_DIRS = ('build/', 'orig/', 'reference/', 'tools/wine/', 'tools/msvc')
NEVER_EXT = ('.exe', '.dll', '.obj', '.lib', '.pdb', '.idb', '.iso', '.bin', '.cue', '.lgp', '.cab', '.mid', '.avi', '.tex', '.ff7')
PICTURES = ('.png', '.jpg', '.jpeg', '.gif')
RAW = re.compile(r'\*\s*\)\s*\(?\s*(0x0*(?:4[0-9A-Fa-f]{5}|[5-9A-Aa][0-9A-Fa-f]{5}|[Bb][0-4][0-9A-Fa-f]{4}))\b')
NUMBERS = re.compile(r'\{((?:\s*[-+]?(?:0[xX][0-9A-Fa-f]+|\d+(?:\.\d*)?)[uUlLfF]*\s*,){48,})')
CCOMMENT = re.compile(r'/\*.*?\*/|//[^\n]*', re.S)


def git(*a):
    return subprocess.run(['git', '-C', ROOT] + list(a), capture_output=True).stdout


def spaces(m):
    return re.sub(r'[^\n]', ' ', m.group(0))


def header(text, at):
    """the comments that stand together around the tag at this offset"""
    spans = [m.span() for m in CCOMMENT.finditer(text)]
    k = next((i for i, (a, b) in enumerate(spans) if a <= at < b), None)
    if k is None:
        return None
    a, b = spans[k]
    while k and not text[spans[k - 1][1]:a].strip() and not TAG.search(text[spans[k - 1][0]:spans[k - 1][1]]):
        k -= 1
        a = spans[k][0]
    return text[a:b]


def check(rel, data, added):
    if rel.startswith(NEVER_DIRS):
        return ['%s: %s is never committed' % (rel, next(d for d in NEVER_DIRS if rel.startswith(d)))]
    ext = os.path.splitext(rel)[1].lower()
    if ext in NEVER_EXT:
        return ['%s: a program, disc image or game file is never committed' % rel]
    if b'\0' in data and ext not in PICTURES:
        return ['%s: a binary file; the game\'s data stays on the user\'s disc' % rel]
    if not rel.startswith(CODE_DIRS):
        return []
    bad = []
    if added and ADDR_NAME.search(os.path.basename(rel)):
        bad.append('%s: named for an address or a lot; file by responsibility' % rel)
    if ext not in CODE_EXT:
        return bad
    text, seen = data.decode('utf-8', 'replace'), {}
    code = CCOMMENT.sub(spaces, text)
    line = lambda at: text.count('\n', 0, at) + 1
    m = NUMBERS.search(code)
    if m:
        bad.append('%s:%d: a long list of numbers; the game\'s data stays on the user\'s disc' % (rel, line(m.start())))
    for m in RAW.finditer(code):
        bad.append('%s:%d: raw address %s: name the global' % (rel, line(m.start()), m.group(1)))
    for m in TAG.finditer(text):
        tag, va, game, name = m.groups()
        where = '%s:%d' % (rel, line(m.start()))
        block = header(text, m.start())
        if block is None:
            continue
        if not re.fullmatch(r'0x[0-9A-F]{8}', va) or game != 'ff7' or not re.fullmatch(r'[A-Za-z_~][\w:~]*', name):
            bad.append('%s: write @%s 0x0041FB14 ff7 Name: eight capital hex digits, then the name' % (where, tag))
            continue
        if va in seen:
            bad.append('%s: %s is also tagged at line %d' % (where, va, seen[va]))
        seen[va] = line(m.start())
        if tag in ('implements', 'behaves'):
            bad += ['%s: %s %s has no %s' % (where, va, name, need) for need in NEED if need not in block]
    return bad


def main(argv):
    bad = []
    if argv:
        for p in argv:
            bad += check(os.path.relpath(os.path.abspath(p), ROOT), open(p, 'rb').read(), True)
    else:
        def names(f):
            return [p for p in git('diff', '--cached', '--name-only', '--diff-filter=' + f, '-z').decode().split('\0') if p]
        added = set(names('AR'))
        for rel in names('ACMR'):
            bad += check(rel, git('show', ':' + rel), rel in added)
    for b in bad:
        print(b)
    if bad:
        print('filing: %d finding(s)' % len(bad), file=sys.stderr)
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
