# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_gravide 801B07A0 demi_textures
.section .data.demi_textures, "aw", @progbits
.globl demi_textures
demi_textures:
    .incbin "orig/psx-jp/MAGIC/GRAVIDE.BIN", 0x7A0, 0x202A8
.globl D_801D0A48
D_801D0A48:
    .incbin "orig/psx-jp/MAGIC/GRAVIDE.BIN", 0x20A48, 0x4
.globl demi_ball_request
demi_ball_request:
    .incbin "orig/psx-jp/MAGIC/GRAVIDE.BIN", 0x20A4C, 0x14
.globl D_801D0A60
D_801D0A60:
    .incbin "orig/psx-jp/MAGIC/GRAVIDE.BIN", 0x20A60, 0x4
