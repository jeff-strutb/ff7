# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_resist 801B0000 D_801B0000
.section .data.D_801B0000, "aw", @progbits
.globl D_801B0000
D_801B0000:
    .incbin "orig/psx-jp/MAGIC/RESIST.BIN", 0x0, 0x10

# @data m_resist 801B063C resist_textures
.section .data.resist_textures, "aw", @progbits
.globl resist_textures
resist_textures:
    .incbin "orig/psx-jp/MAGIC/RESIST.BIN", 0x63C, 0x10122
.globl D_801C075E
D_801C075E:
    .incbin "orig/psx-jp/MAGIC/RESIST.BIN", 0x1075E, 0xE
