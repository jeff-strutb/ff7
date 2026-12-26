# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_jinrai 801B0310 greased_lightning_textures
.section .data.greased_lightning_textures, "aw", @progbits
.globl greased_lightning_textures
greased_lightning_textures:
    .incbin "orig/psx-jp/MAGIC/JINRAI.BIN", 0x310, 0x3044
.globl greased_lightning_cut_frames
greased_lightning_cut_frames:
    .incbin "orig/psx-jp/MAGIC/JINRAI.BIN", 0x3354, 0x11C
.globl greased_lightning_data
greased_lightning_data:
    .incbin "orig/psx-jp/MAGIC/JINRAI.BIN", 0x3470, 0x1DB8
.globl D_801B5228
D_801B5228:
    .incbin "orig/psx-jp/MAGIC/JINRAI.BIN", 0x5228, 0x4
