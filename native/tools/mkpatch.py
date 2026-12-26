#!/usr/bin/env python3
"""Records a change to one made core file as native/patch/<file>.patch.
    mkpatch.py src/a/b.cpp OLD NEW [OLD NEW ...]    each OLD must stand exactly once in the file
Works from the file as nativize makes it without its patch, so the patch always holds every change."""
import difflib, os, subprocess, sys
os.chdir(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
f, subs = sys.argv[1], sys.argv[2:]
made, p = 'native/' + f, 'native/patch/' + f + '.patch'
new = open(made).read()
base = new
if os.path.exists(p):
    base = subprocess.run(['patch', '-s', '-R', '-F0', '-o', '-', made, p], capture_output=True, text=True, check=True).stdout
for old, to in zip(subs[::2], subs[1::2]):
    if new.count(old) != 1:
        sys.exit('mkpatch: %d times in %s: %s' % (new.count(old), f, old))
    new = new.replace(old, to)
os.makedirs(os.path.dirname(p), exist_ok=True)
with open(p, 'w') as o:
    o.writelines(difflib.unified_diff(base.splitlines(1), new.splitlines(1), 'a/' + f, 'b/' + f))
with open(made, 'w') as o:
    o.write(new)
