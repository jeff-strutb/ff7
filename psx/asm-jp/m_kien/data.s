# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_kien 801B09C4 kiengiri_textures
.section .data.kiengiri_textures, "aw", @progbits
.globl kiengiri_textures
kiengiri_textures:
    .incbin "orig/psx-jp/MAGIC/KIEN.BIN", 0x9C4, 0x11608
.globl kiengiri_flash_animation
kiengiri_flash_animation:
    .incbin "orig/psx-jp/MAGIC/KIEN.BIN", 0x11FCC, 0xCC
.globl D_801C2098
D_801C2098:
    .incbin "orig/psx-jp/MAGIC/KIEN.BIN", 0x12098, 0x8
.globl D_801C20A0
D_801C20A0:
    .incbin "orig/psx-jp/MAGIC/KIEN.BIN", 0x120A0, 0x4
.globl D_801C20A4
D_801C20A4:
    .incbin "orig/psx-jp/MAGIC/KIEN.BIN", 0x120A4, 0x14
.globl D_801C20B8
D_801C20B8:
    .incbin "orig/psx-jp/MAGIC/KIEN.BIN", 0x120B8, 0x4
.globl kiengiri_spark_animations
kiengiri_spark_animations:
    .incbin "orig/psx-jp/MAGIC/KIEN.BIN", 0x120BC, 0x20
.globl D_801C20DC
D_801C20DC:
    .incbin "orig/psx-jp/MAGIC/KIEN.BIN", 0x120DC, 0x4
.globl kiengiri_blade_fade
kiengiri_blade_fade:
    .incbin "orig/psx-jp/MAGIC/KIEN.BIN", 0x120E0, 0x8
.globl D_801C20E8
D_801C20E8:
    .incbin "orig/psx-jp/MAGIC/KIEN.BIN", 0x120E8, 0x6
.globl D_801C20EE
D_801C20EE:
    .incbin "orig/psx-jp/MAGIC/KIEN.BIN", 0x120EE, 0x6
.globl kiengiri_picture_own_matrix
kiengiri_picture_own_matrix:
    .incbin "orig/psx-jp/MAGIC/KIEN.BIN", 0x120F4, 0x20
.globl kiengiri_packet_buffers
kiengiri_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/KIEN.BIN", 0x12114, 0x18000
.globl kiengiri_packet_pointer
kiengiri_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/KIEN.BIN", 0x2A114, 0x4
