# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_mabaria 801B05B4 D_801B05B4
.section .data.D_801B05B4, "aw", @progbits
.globl D_801B05B4
D_801B05B4:
    .incbin "orig/psx-jp/MAGIC/MABARIA.BIN", 0x5B4, 0x6E6
.globl D_801B0C9A
D_801B0C9A:
    .incbin "orig/psx-jp/MAGIC/MABARIA.BIN", 0xC9A, 0x6
