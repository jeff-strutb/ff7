# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_biora 801B0C00 bio2_textures
.section .data.bio2_textures, "aw", @progbits
.globl bio2_textures
bio2_textures:
    .incbin "orig/psx-jp/MAGIC/BIORA.BIN", 0xC00, 0x1C010
.globl bio2_blob_request
bio2_blob_request:
    .incbin "orig/psx-jp/MAGIC/BIORA.BIN", 0x1CC10, 0x10
.globl bio2_blob_models
bio2_blob_models:
    .incbin "orig/psx-jp/MAGIC/BIORA.BIN", 0x1CC20, 0x10
.globl bio2_blob_rest_shapes
bio2_blob_rest_shapes:
    .incbin "orig/psx-jp/MAGIC/BIORA.BIN", 0x1CC30, 0x10
.globl bio2_blob_matrix
bio2_blob_matrix:
    .incbin "orig/psx-jp/MAGIC/BIORA.BIN", 0x1CC40, 0x28
.globl D_801CCC68
D_801CCC68:
    .incbin "orig/psx-jp/MAGIC/BIORA.BIN", 0x1CC68, 0x8
.globl D_801CCC70
D_801CCC70:
    .incbin "orig/psx-jp/MAGIC/BIORA.BIN", 0x1CC70, 0x1
.globl D_801CCC71
D_801CCC71:
    .incbin "orig/psx-jp/MAGIC/BIORA.BIN", 0x1CC71, 0x1
.globl D_801CCC72
D_801CCC72:
    .incbin "orig/psx-jp/MAGIC/BIORA.BIN", 0x1CC72, 0x1
.globl D_801CCC73
D_801CCC73:
    .incbin "orig/psx-jp/MAGIC/BIORA.BIN", 0x1CC73, 0x1
.globl D_801CCC74
D_801CCC74:
    .incbin "orig/psx-jp/MAGIC/BIORA.BIN", 0x1CC74, 0x4
