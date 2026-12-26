# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_laser 801B0764 short_laser_textures
.section .data.short_laser_textures, "aw", @progbits
.globl short_laser_textures
short_laser_textures:
    .incbin "orig/psx-jp/MAGIC/LASER.BIN", 0x764, 0x18180
.globl D_801C88E4
D_801C88E4:
    .incbin "orig/psx-jp/MAGIC/LASER.BIN", 0x188E4, 0xC
.globl D_801C88F0
D_801C88F0:
    .incbin "orig/psx-jp/MAGIC/LASER.BIN", 0x188F0, 0x4
