# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_gravira 801B0C80 demi_2_textures
.section .data.demi_2_textures, "aw", @progbits
.globl demi_2_textures
demi_2_textures:
    .incbin "orig/psx-jp/MAGIC/GRAVIRA.BIN", 0xC80, 0x20290
.globl D_801D0F10
D_801D0F10:
    .incbin "orig/psx-jp/MAGIC/GRAVIRA.BIN", 0x20F10, 0x4
.globl demi_2_ball_request
demi_2_ball_request:
    .incbin "orig/psx-jp/MAGIC/GRAVIRA.BIN", 0x20F14, 0x8
.globl D_801D0F1C
D_801D0F1C:
    .incbin "orig/psx-jp/MAGIC/GRAVIRA.BIN", 0x20F1C, 0x1
.globl D_801D0F1D
D_801D0F1D:
    .incbin "orig/psx-jp/MAGIC/GRAVIRA.BIN", 0x20F1D, 0x1
.globl D_801D0F1E
D_801D0F1E:
    .incbin "orig/psx-jp/MAGIC/GRAVIRA.BIN", 0x20F1E, 0x6
.globl demi_2_ring_request
demi_2_ring_request:
    .incbin "orig/psx-jp/MAGIC/GRAVIRA.BIN", 0x20F24, 0x8
.globl D_801D0F2C
D_801D0F2C:
    .incbin "orig/psx-jp/MAGIC/GRAVIRA.BIN", 0x20F2C, 0x1
.globl D_801D0F2D
D_801D0F2D:
    .incbin "orig/psx-jp/MAGIC/GRAVIRA.BIN", 0x20F2D, 0x1
.globl D_801D0F2E
D_801D0F2E:
    .incbin "orig/psx-jp/MAGIC/GRAVIRA.BIN", 0x20F2E, 0xA
.globl D_801D0F38
D_801D0F38:
    .incbin "orig/psx-jp/MAGIC/GRAVIRA.BIN", 0x20F38, 0x1
.globl D_801D0F39
D_801D0F39:
    .incbin "orig/psx-jp/MAGIC/GRAVIRA.BIN", 0x20F39, 0x1
.globl D_801D0F3A
D_801D0F3A:
    .incbin "orig/psx-jp/MAGIC/GRAVIRA.BIN", 0x20F3A, 0x2
.globl D_801D0F3C
D_801D0F3C:
    .incbin "orig/psx-jp/MAGIC/GRAVIRA.BIN", 0x20F3C, 0x4
