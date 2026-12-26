#!/usr/bin/env python3
"""Fills comment paragraphs again whose lines have become too long, as they do when names take the place of addresses.

    python3 psx/tools/wrap.py             every source file that is not a made copy; clone.py does the copies itself
    python3 psx/tools/wrap.py FILE...

Only paragraphs with a line of more than 150 characters change. Code stays as it is.
"""
import glob
import os
import re
import sys
import textwrap

MOST = 150
BLOCK = re.compile(r'^([ \t]*)/\*.*?\*/', re.S | re.M)
LABEL = re.compile(r'^ \* (?:@\w+|WHAT IT DOES:|HOW:|Entry:|Exit:)')


def paragraph(lines):
    """the lines of one paragraph of a comment -> the same words in lines that fit"""
    if max(map(len, lines)) <= MOST or LABEL.match(lines[0]) and lines[0].startswith(' * @'):
        return lines
    first = re.match(r'\s*(?:/\*|\*)\s*', lines[0]).group(0)
    if len(lines) > 1:
        rest = re.match(r'\s*\*?\s*', lines[1]).group(0)
    else:
        rest = ' *      ' if LABEL.match(lines[0]) else re.sub(r'\S', lambda m: ' ' if m.group(0) == '/' else '*', first)
    words = ' '.join(re.sub(r'^\s*(?:/\*|\*(?!/))?\s*', '', x) for x in lines)
    return textwrap.wrap(words, MOST, initial_indent=first, subsequent_indent=rest, break_long_words=False, break_on_hyphens=False)


def block(m):
    s = m.group(0)
    if all(len(x) <= MOST for x in s.split('\n')):
        return s
    out, part = [], []
    for x in s.split('\n'):
        if part and (LABEL.match(x) or x.strip() in ('*', '*/', '/*') or part[-1].strip() in ('*', '/*')):
            out += paragraph(part)
            part = []
        part.append(x)
    return '\n'.join(out + paragraph(part))


def wrapped(text):
    return BLOCK.sub(block, text)


def main():
    import clone
    import rom
    paths = sys.argv[1:] or [p for p in glob.glob(os.path.join(rom.SRC, '**', '*.[ch]'), recursive=True) if clone.MARK.split('%')[0] not in open(p, encoding='utf-8').read(200)]
    n = 0
    for p in paths:
        t = open(p, encoding='utf-8').read()
        u = wrapped(t)
        if u != t:
            with open(p + '.new', 'w', encoding='utf-8') as f:
                f.write(u)
            os.replace(p + '.new', p)
            n += 1
    print('%d files filled again' % n)


if __name__ == '__main__':
    main()
