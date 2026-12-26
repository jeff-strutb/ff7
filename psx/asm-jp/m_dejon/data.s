# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_dejon 801B0E24 remove_textures
.section .data.remove_textures, "aw", @progbits
.globl remove_textures
remove_textures:
    .incbin "orig/psx-jp/MAGIC/DEJON.BIN", 0xE24, 0x16
.globl remove_hole_colours
remove_hole_colours:
    .incbin "orig/psx-jp/MAGIC/DEJON.BIN", 0xE3A, 0x15D76
.globl remove_hole_top_request
remove_hole_top_request:
    .incbin "orig/psx-jp/MAGIC/DEJON.BIN", 0x16BB0, 0xC
.globl remove_hole_request
remove_hole_request:
    .incbin "orig/psx-jp/MAGIC/DEJON.BIN", 0x16BBC, 0xC
.globl remove_hole_matrix
remove_hole_matrix:
    .incbin "orig/psx-jp/MAGIC/DEJON.BIN", 0x16BC8, 0xA
.globl D_801C6BD2
D_801C6BD2:
    .incbin "orig/psx-jp/MAGIC/DEJON.BIN", 0x16BD2, 0x4
.globl D_801C6BD6
D_801C6BD6:
    .incbin "orig/psx-jp/MAGIC/DEJON.BIN", 0x16BD6, 0x6
.globl D_801C6BDC
D_801C6BDC:
    .incbin "orig/psx-jp/MAGIC/DEJON.BIN", 0x16BDC, 0x4
.globl D_801C6BE0
D_801C6BE0:
    .incbin "orig/psx-jp/MAGIC/DEJON.BIN", 0x16BE0, 0x4
.globl D_801C6BE4
D_801C6BE4:
    .incbin "orig/psx-jp/MAGIC/DEJON.BIN", 0x16BE4, 0x4
.globl remove_palette_area
remove_palette_area:
    .incbin "orig/psx-jp/MAGIC/DEJON.BIN", 0x16BE8, 0x8
.globl remove_spark_request
remove_spark_request:
    .incbin "orig/psx-jp/MAGIC/DEJON.BIN", 0x16BF0, 0x8
.globl D_801C6BF8
D_801C6BF8:
    .incbin "orig/psx-jp/MAGIC/DEJON.BIN", 0x16BF8, 0x1
.globl D_801C6BF9
D_801C6BF9:
    .incbin "orig/psx-jp/MAGIC/DEJON.BIN", 0x16BF9, 0x1
.globl D_801C6BFA
D_801C6BFA:
    .incbin "orig/psx-jp/MAGIC/DEJON.BIN", 0x16BFA, 0x8
.globl D_801C6C02
D_801C6C02:
    .incbin "orig/psx-jp/MAGIC/DEJON.BIN", 0x16C02, 0x6
.globl remove_vortex_scale
remove_vortex_scale:
    .incbin "orig/psx-jp/MAGIC/DEJON.BIN", 0x16C08, 0x8
.globl D_801C6C10
D_801C6C10:
    .incbin "orig/psx-jp/MAGIC/DEJON.BIN", 0x16C10, 0x8
.globl remove_vortex_request
remove_vortex_request:
    .incbin "orig/psx-jp/MAGIC/DEJON.BIN", 0x16C18, 0xA
.globl D_801C6C22
D_801C6C22:
    .incbin "orig/psx-jp/MAGIC/DEJON.BIN", 0x16C22, 0x6
