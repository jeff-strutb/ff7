# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_angermax 801B0C60 angermax_textures
.section .data.angermax_textures, "aw", @progbits
.globl angermax_textures
angermax_textures:
    .incbin "orig/psx-jp/MAGIC/ANGERMAX.BIN", 0xC60, 0xC83C
.globl D_801BD49C
D_801BD49C:
    .incbin "orig/psx-jp/MAGIC/ANGERMAX.BIN", 0xD49C, 0x218
.globl angermax_battle_data
angermax_battle_data:
    .incbin "orig/psx-jp/MAGIC/ANGERMAX.BIN", 0xD6B4, 0x710
.globl angermax_flash_request
angermax_flash_request:
    .incbin "orig/psx-jp/MAGIC/ANGERMAX.BIN", 0xDDC4, 0x18
.globl D_801BDDDC
D_801BDDDC:
    .incbin "orig/psx-jp/MAGIC/ANGERMAX.BIN", 0xDDDC, 0x8
.globl angermax_spark_work
angermax_spark_work:
    .incbin "orig/psx-jp/MAGIC/ANGERMAX.BIN", 0xDDE4, 0x4
.globl angermax_hit_work
angermax_hit_work:
    .incbin "orig/psx-jp/MAGIC/ANGERMAX.BIN", 0xDDE8, 0x4
.globl angermax_glow_corner_0
angermax_glow_corner_0:
    .incbin "orig/psx-jp/MAGIC/ANGERMAX.BIN", 0xDDEC, 0x8
.globl angermax_glow_corner_1
angermax_glow_corner_1:
    .incbin "orig/psx-jp/MAGIC/ANGERMAX.BIN", 0xDDF4, 0x8
.globl angermax_glow_corner_2
angermax_glow_corner_2:
    .incbin "orig/psx-jp/MAGIC/ANGERMAX.BIN", 0xDDFC, 0x8
.globl angermax_glow_corner_3
angermax_glow_corner_3:
    .incbin "orig/psx-jp/MAGIC/ANGERMAX.BIN", 0xDE04, 0x8
.globl angermax_glow_matrix
angermax_glow_matrix:
    .incbin "orig/psx-jp/MAGIC/ANGERMAX.BIN", 0xDE0C, 0x14
.globl D_801BDE20
D_801BDE20:
    .incbin "orig/psx-jp/MAGIC/ANGERMAX.BIN", 0xDE20, 0x8
.globl D_801BDE28
D_801BDE28:
    .incbin "orig/psx-jp/MAGIC/ANGERMAX.BIN", 0xDE28, 0x6
.globl D_801BDE2E
D_801BDE2E:
    .incbin "orig/psx-jp/MAGIC/ANGERMAX.BIN", 0xDE2E, 0x6
.globl angermax_glow_place
angermax_glow_place:
    .incbin "orig/psx-jp/MAGIC/ANGERMAX.BIN", 0xDE34, 0x8
.globl angermax_glow_work
angermax_glow_work:
    .incbin "orig/psx-jp/MAGIC/ANGERMAX.BIN", 0xDE3C, 0x4
.globl angermax_muzzle_matrix_a
angermax_muzzle_matrix_a:
    .incbin "orig/psx-jp/MAGIC/ANGERMAX.BIN", 0xDE40, 0x20
.globl angermax_muzzle_matrix_b
angermax_muzzle_matrix_b:
    .incbin "orig/psx-jp/MAGIC/ANGERMAX.BIN", 0xDE60, 0x20
.globl angermax_muzzle_request_a
angermax_muzzle_request_a:
    .incbin "orig/psx-jp/MAGIC/ANGERMAX.BIN", 0xDE80, 0x10
.globl angermax_muzzle_request_b
angermax_muzzle_request_b:
    .incbin "orig/psx-jp/MAGIC/ANGERMAX.BIN", 0xDE90, 0x10
.globl angermax_muzzle_work
angermax_muzzle_work:
    .incbin "orig/psx-jp/MAGIC/ANGERMAX.BIN", 0xDEA0, 0x4
.globl angermax_shot_target
angermax_shot_target:
    .incbin "orig/psx-jp/MAGIC/ANGERMAX.BIN", 0xDEA4, 0x8
.globl angermax_shot_frames
angermax_shot_frames:
    .incbin "orig/psx-jp/MAGIC/ANGERMAX.BIN", 0xDEAC, 0x26
