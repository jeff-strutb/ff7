# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_flame 801B134C flame_thrower_textures
.section .data.flame_thrower_textures, "aw", @progbits
.globl flame_thrower_textures
flame_thrower_textures:
    .incbin "orig/psx-jp/MAGIC/FLAME.BIN", 0x134C, 0xC4F8
.globl D_801BD844
D_801BD844:
    .incbin "orig/psx-jp/MAGIC/FLAME.BIN", 0xD844, 0x2
.globl D_801BD846
D_801BD846:
    .incbin "orig/psx-jp/MAGIC/FLAME.BIN", 0xD846, 0x2
.globl flame_bit_place
flame_bit_place:
    .incbin "orig/psx-jp/MAGIC/FLAME.BIN", 0xD848, 0x4
.globl mixed_flame_palette
mixed_flame_palette:
    .incbin "orig/psx-jp/MAGIC/FLAME.BIN", 0xD84C, 0x4
.globl twin_flames_work
twin_flames_work:
    .incbin "orig/psx-jp/MAGIC/FLAME.BIN", 0xD850, 0x4
.globl bone_flames_first_point
bone_flames_first_point:
    .incbin "orig/psx-jp/MAGIC/FLAME.BIN", 0xD854, 0x8
.globl bone_flames_second_point
bone_flames_second_point:
    .incbin "orig/psx-jp/MAGIC/FLAME.BIN", 0xD85C, 0x8
.globl bone_flames_work
bone_flames_work:
    .incbin "orig/psx-jp/MAGIC/FLAME.BIN", 0xD864, 0x4
