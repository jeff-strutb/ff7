# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_brand 801B0000 D_801B0000
.section .data.D_801B0000, "aw", @progbits
.globl D_801B0000
D_801B0000:
    .incbin "orig/psx-jp/MAGIC/BRAND.BIN", 0x0, 0x20

# @data m_brand 801B0CD0 fury_brand_textures
.section .data.fury_brand_textures, "aw", @progbits
.globl fury_brand_textures
fury_brand_textures:
    .incbin "orig/psx-jp/MAGIC/BRAND.BIN", 0xCD0, 0x42E8
.globl fury_brand_spark_animation_first
fury_brand_spark_animation_first:
    .incbin "orig/psx-jp/MAGIC/BRAND.BIN", 0x4FB8, 0x4
.globl D_801B4FBC
D_801B4FBC:
    .incbin "orig/psx-jp/MAGIC/BRAND.BIN", 0x4FBC, 0xC4
.globl fury_brand_spark_animation_second
fury_brand_spark_animation_second:
    .incbin "orig/psx-jp/MAGIC/BRAND.BIN", 0x5080, 0xC8
.globl fury_brand_battle_data
fury_brand_battle_data:
    .incbin "orig/psx-jp/MAGIC/BRAND.BIN", 0x5148, 0x1C50
.globl D_801B6D98
D_801B6D98:
    .incbin "orig/psx-jp/MAGIC/BRAND.BIN", 0x6D98, 0x1
.globl D_801B6D99
D_801B6D99:
    .incbin "orig/psx-jp/MAGIC/BRAND.BIN", 0x6D99, 0x1
.globl D_801B6D9A
D_801B6D9A:
    .incbin "orig/psx-jp/MAGIC/BRAND.BIN", 0x6D9A, 0x1
.globl D_801B6D9B
D_801B6D9B:
    .incbin "orig/psx-jp/MAGIC/BRAND.BIN", 0x6D9B, 0x1
.globl D_801B6D9C
D_801B6D9C:
    .incbin "orig/psx-jp/MAGIC/BRAND.BIN", 0x6D9C, 0x4
.globl fury_brand_mark_size
fury_brand_mark_size:
    .incbin "orig/psx-jp/MAGIC/BRAND.BIN", 0x6DA0, 0x10
.globl fury_brand_spark_request
fury_brand_spark_request:
    .word fury_brand_spark_animation_first
    .incbin "orig/psx-jp/MAGIC/BRAND.BIN", 0x6DB4, 0x4
.globl D_801B6DB8
D_801B6DB8:
    .incbin "orig/psx-jp/MAGIC/BRAND.BIN", 0x6DB8, 0xE
.globl D_801B6DC6
D_801B6DC6:
    .incbin "orig/psx-jp/MAGIC/BRAND.BIN", 0x6DC6, 0x6
.globl fury_brand_wave_request
fury_brand_wave_request:
    .incbin "orig/psx-jp/MAGIC/BRAND.BIN", 0x6DCC, 0xA
.globl D_801B6DD6
D_801B6DD6:
    .incbin "orig/psx-jp/MAGIC/BRAND.BIN", 0x6DD6, 0x6
.globl fury_brand_wave_matrix
fury_brand_wave_matrix:
    .incbin "orig/psx-jp/MAGIC/BRAND.BIN", 0x6DDC, 0x8
.globl D_801B6DE4
D_801B6DE4:
    .incbin "orig/psx-jp/MAGIC/BRAND.BIN", 0x6DE4, 0x8
.globl D_801B6DEC
D_801B6DEC:
    .incbin "orig/psx-jp/MAGIC/BRAND.BIN", 0x6DEC, 0x4
.globl D_801B6DF0
D_801B6DF0:
    .incbin "orig/psx-jp/MAGIC/BRAND.BIN", 0x6DF0, 0x8
.globl D_801B6DF8
D_801B6DF8:
    .incbin "orig/psx-jp/MAGIC/BRAND.BIN", 0x6DF8, 0x4
