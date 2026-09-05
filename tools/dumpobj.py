import sys; sys.path.insert(0, 'poc')
from score import find_func
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
nm, code, relocs = find_func(sys.argv[1], sys.argv[2])
md = Cs(CS_ARCH_X86, CS_MODE_32)
print(nm, len(code), 'B; relocs:', {hex(k): v[0] for k, v in relocs.items()})
for ins in md.disasm(code, 0): print(f"+{ins.address:04x}: {ins.mnemonic} {ins.op_str}")
