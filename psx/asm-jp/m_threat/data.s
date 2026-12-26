# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_threat 801B0410 smoke_shot_textures
.section .data.smoke_shot_textures, "aw", @progbits
.globl smoke_shot_textures
smoke_shot_textures:
    .incbin "orig/psx-jp/MAGIC/THREAT.BIN", 0x410, 0x8044
.globl D_801B8454
D_801B8454:
    .incbin "orig/psx-jp/MAGIC/THREAT.BIN", 0x8454, 0xFC
.globl D_801B8550
D_801B8550:
    .incbin "orig/psx-jp/MAGIC/THREAT.BIN", 0x8550, 0x4
