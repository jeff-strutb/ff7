# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_wall 801B0830 D_801B0830
.section .data.D_801B0830, "aw", @progbits
.globl D_801B0830
D_801B0830:
    .incbin "orig/psx-jp/MAGIC/WALL.BIN", 0x830, 0xEC6
.globl D_801B16F6
D_801B16F6:
    .incbin "orig/psx-jp/MAGIC/WALL.BIN", 0x16F6, 0x10
.globl D_801B1706
D_801B1706:
    .incbin "orig/psx-jp/MAGIC/WALL.BIN", 0x1706, 0x6
