# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_dokueki 801B08DC poison_fluid_textures
.section .data.poison_fluid_textures, "aw", @progbits
.globl poison_fluid_textures
poison_fluid_textures:
    .incbin "orig/psx-jp/MAGIC/DOKUEKI.BIN", 0x8DC, 0x10064
.globl D_801C0940
D_801C0940:
    .incbin "orig/psx-jp/MAGIC/DOKUEKI.BIN", 0x10940, 0x3D8
.globl D_801C0D18
D_801C0D18:
    .incbin "orig/psx-jp/MAGIC/DOKUEKI.BIN", 0x10D18, 0x1
.globl D_801C0D19
D_801C0D19:
    .incbin "orig/psx-jp/MAGIC/DOKUEKI.BIN", 0x10D19, 0x1
.globl D_801C0D1A
D_801C0D1A:
    .incbin "orig/psx-jp/MAGIC/DOKUEKI.BIN", 0x10D1A, 0x2
.globl D_801C0D1C
D_801C0D1C:
    .incbin "orig/psx-jp/MAGIC/DOKUEKI.BIN", 0x10D1C, 0x4
.globl poison_fluid_splash_animations
poison_fluid_splash_animations:
    .incbin "orig/psx-jp/MAGIC/DOKUEKI.BIN", 0x10D20, 0x10
.globl D_801C0D30
D_801C0D30:
    .incbin "orig/psx-jp/MAGIC/DOKUEKI.BIN", 0x10D30, 0x4
.globl poison_fluid_packet_buffers
poison_fluid_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/DOKUEKI.BIN", 0x10D34, 0x18000
.globl poison_fluid_packet_pointer
poison_fluid_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/DOKUEKI.BIN", 0x28D34, 0x4
