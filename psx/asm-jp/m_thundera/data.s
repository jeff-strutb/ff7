# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_thundera 801B097C bolt_2_flash_animation
.section .data.bolt_2_flash_animation, "aw", @progbits
.globl bolt_2_flash_animation
bolt_2_flash_animation:
    .incbin "orig/psx-jp/MAGIC/THUNDERA.BIN", 0x97C, 0x34
.globl bolt_2_spark_animation_1
bolt_2_spark_animation_1:
    .incbin "orig/psx-jp/MAGIC/THUNDERA.BIN", 0x9B0, 0xC8
.globl bolt_2_spark_animation_2
bolt_2_spark_animation_2:
    .incbin "orig/psx-jp/MAGIC/THUNDERA.BIN", 0xA78, 0x190
.globl bolt_2_ring_model
bolt_2_ring_model:
    .incbin "orig/psx-jp/MAGIC/THUNDERA.BIN", 0xC08, 0x294
.globl bolt_2_textures
bolt_2_textures:
    .incbin "orig/psx-jp/MAGIC/THUNDERA.BIN", 0xE9C, 0x18228
.globl D_801C90C4
D_801C90C4:
    .incbin "orig/psx-jp/MAGIC/THUNDERA.BIN", 0x190C4, 0x4
.globl bolt_2_spark_matrix
bolt_2_spark_matrix:
    .incbin "orig/psx-jp/MAGIC/THUNDERA.BIN", 0x190C8, 0x8
.globl D_801C90D0
D_801C90D0:
    .incbin "orig/psx-jp/MAGIC/THUNDERA.BIN", 0x190D0, 0xC
.globl D_801C90DC
D_801C90DC:
    .incbin "orig/psx-jp/MAGIC/THUNDERA.BIN", 0x190DC, 0x8
.globl D_801C90E4
D_801C90E4:
    .incbin "orig/psx-jp/MAGIC/THUNDERA.BIN", 0x190E4, 0x4
