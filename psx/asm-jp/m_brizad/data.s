# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_brizad 801B03F0 D_801B03F0
.section .data.D_801B03F0, "aw", @progbits
.globl D_801B03F0
D_801B03F0:
    .incbin "orig/psx-jp/MAGIC/BRIZAD.BIN", 0x3F0, 0xC1E
.globl D_801B100E
D_801B100E:
    .incbin "orig/psx-jp/MAGIC/BRIZAD.BIN", 0x100E, 0x6
