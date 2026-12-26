# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_smkball 801B0310 smoke_bomb_textures
.section .data.smoke_bomb_textures, "aw", @progbits
.globl smoke_bomb_textures
smoke_bomb_textures:
    .incbin "orig/psx-jp/MAGIC/SMKBALL.BIN", 0x310, 0x6044
.globl D_801B6354
D_801B6354:
    .incbin "orig/psx-jp/MAGIC/SMKBALL.BIN", 0x6354, 0x3CC
.globl D_801B6720
D_801B6720:
    .incbin "orig/psx-jp/MAGIC/SMKBALL.BIN", 0x6720, 0x4
.globl D_801B6724
D_801B6724:
    .incbin "orig/psx-jp/MAGIC/SMKBALL.BIN", 0x6724, 0x4
.globl D_801B6728
D_801B6728:
    .incbin "orig/psx-jp/MAGIC/SMKBALL.BIN", 0x6728, 0xC
.globl D_801B6734
D_801B6734:
    .incbin "orig/psx-jp/MAGIC/SMKBALL.BIN", 0x6734, 0x4
