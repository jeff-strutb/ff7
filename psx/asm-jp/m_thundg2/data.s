# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_thundg2 801B0000 D_801B0000
.section .data.D_801B0000, "aw", @progbits
.globl D_801B0000
D_801B0000:
    .incbin "orig/psx-jp/MAGIC/THUNDG2.BIN", 0x0, 0xC

# @data m_thundg2 801B0FDC bolt_3_all_textures
.section .data.bolt_3_all_textures, "aw", @progbits
.globl bolt_3_all_textures
bolt_3_all_textures:
    .incbin "orig/psx-jp/MAGIC/THUNDG2.BIN", 0xFDC, 0x2075C
.globl D_801D1738
D_801D1738:
    .incbin "orig/psx-jp/MAGIC/THUNDG2.BIN", 0x21738, 0xAC
.globl bolt_3_all_screen_sparks_animation_1
bolt_3_all_screen_sparks_animation_1:
    .incbin "orig/psx-jp/MAGIC/THUNDG2.BIN", 0x217E4, 0x60
.globl bolt_3_all_screen_sparks_animation_2
bolt_3_all_screen_sparks_animation_2:
    .incbin "orig/psx-jp/MAGIC/THUNDG2.BIN", 0x21844, 0x574
.globl bolt_3_all_stroke_matrix
bolt_3_all_stroke_matrix:
    .incbin "orig/psx-jp/MAGIC/THUNDG2.BIN", 0x21DB8, 0x20
.globl bolt_3_all_stone_request
bolt_3_all_stone_request:
    .incbin "orig/psx-jp/MAGIC/THUNDG2.BIN", 0x21DD8, 0x4
.globl D_801D1DDC
D_801D1DDC:
    .incbin "orig/psx-jp/MAGIC/THUNDG2.BIN", 0x21DDC, 0x6
.globl D_801D1DE2
D_801D1DE2:
    .incbin "orig/psx-jp/MAGIC/THUNDG2.BIN", 0x21DE2, 0x10
.globl D_801D1DF2
D_801D1DF2:
    .incbin "orig/psx-jp/MAGIC/THUNDG2.BIN", 0x21DF2, 0x1A
.globl D_801D1E0C
D_801D1E0C:
    .incbin "orig/psx-jp/MAGIC/THUNDG2.BIN", 0x21E0C, 0x4
.globl D_801D1E10
D_801D1E10:
    .incbin "orig/psx-jp/MAGIC/THUNDG2.BIN", 0x21E10, 0x4
.globl D_801D1E14
D_801D1E14:
    .incbin "orig/psx-jp/MAGIC/THUNDG2.BIN", 0x21E14, 0x4
.globl bolt_3_all_screen_sparks_request
bolt_3_all_screen_sparks_request:
    .word bolt_3_all_screen_sparks_animation_1
.globl D_801D1E1C
D_801D1E1C:
    .incbin "orig/psx-jp/MAGIC/THUNDG2.BIN", 0x21E1C, 0x1
.globl D_801D1E1D
D_801D1E1D:
    .incbin "orig/psx-jp/MAGIC/THUNDG2.BIN", 0x21E1D, 0x1
.globl D_801D1E1E
D_801D1E1E:
    .incbin "orig/psx-jp/MAGIC/THUNDG2.BIN", 0x21E1E, 0x2
.globl D_801D1E20
D_801D1E20:
    .incbin "orig/psx-jp/MAGIC/THUNDG2.BIN", 0x21E20, 0x4
.globl bolt_3_all_screen_sparks_matrix
bolt_3_all_screen_sparks_matrix:
    .incbin "orig/psx-jp/MAGIC/THUNDG2.BIN", 0x21E24, 0x1C
.globl D_801D1E40
D_801D1E40:
    .incbin "orig/psx-jp/MAGIC/THUNDG2.BIN", 0x21E40, 0xC
.globl D_801D1E4C
D_801D1E4C:
    .incbin "orig/psx-jp/MAGIC/THUNDG2.BIN", 0x21E4C, 0x4
.globl bolt_3_all_ring_request
bolt_3_all_ring_request:
    .incbin "orig/psx-jp/MAGIC/THUNDG2.BIN", 0x21E50, 0xA
.globl D_801D1E5A
D_801D1E5A:
    .incbin "orig/psx-jp/MAGIC/THUNDG2.BIN", 0x21E5A, 0x6
.globl bolt_3_all_ring_matrix
bolt_3_all_ring_matrix:
    .incbin "orig/psx-jp/MAGIC/THUNDG2.BIN", 0x21E60, 0xA
.globl D_801D1E6A
D_801D1E6A:
    .incbin "orig/psx-jp/MAGIC/THUNDG2.BIN", 0x21E6A, 0x4
.globl D_801D1E6E
D_801D1E6E:
    .incbin "orig/psx-jp/MAGIC/THUNDG2.BIN", 0x21E6E, 0x6
.globl D_801D1E74
D_801D1E74:
    .incbin "orig/psx-jp/MAGIC/THUNDG2.BIN", 0x21E74, 0x4
.globl D_801D1E78
D_801D1E78:
    .incbin "orig/psx-jp/MAGIC/THUNDG2.BIN", 0x21E78, 0x4
.globl D_801D1E7C
D_801D1E7C:
    .incbin "orig/psx-jp/MAGIC/THUNDG2.BIN", 0x21E7C, 0x4
