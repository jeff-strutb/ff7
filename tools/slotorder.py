import sys, re, os
sys.path.insert(0, os.path.dirname(__file__))
from score import find_func
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
md = Cs(CS_ARCH_X86, CS_MODE_32)
obj, fn, names = sys.argv[1], sys.argv[2], sys.argv[3].split(',')
nm, code, relocs = find_func(obj, fn)
slots = []
for ins in md.disasm(code, 0):
    m = re.match(r'(dword|word|byte) ptr \[ebp - (0x[0-9a-f]+|\d+)\], (e?[a-d][xl])', ins.op_str)
    if ins.mnemonic == 'mov' and m:
        slots.append(int(m.group(2), 16) if m.group(2).startswith('0x') else int(m.group(2)))
order = sorted(range(len(names)), key=lambda i: slots[i])
print(fn, "frame order (nearest ebp first):", " ".join(f"{names[i]}@-{slots[i]:x}" for i in order))
