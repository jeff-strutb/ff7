# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_fire 801B039C fire_textures
.section .data.fire_textures, "aw", @progbits
.globl fire_textures
fire_textures:
    .incbin "orig/psx-jp/MAGIC/FIRE.BIN", 0x39C, 0x10264
.globl D_801C0600
D_801C0600:
    .incbin "orig/psx-jp/MAGIC/FIRE.BIN", 0x10600, 0x4
