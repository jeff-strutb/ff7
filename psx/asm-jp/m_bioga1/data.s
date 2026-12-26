# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_bioga1 801B0DA4 bio3_textures
.section .data.bio3_textures, "aw", @progbits
.globl bio3_textures
bio3_textures:
    .incbin "orig/psx-jp/MAGIC/BIOGA1.BIN", 0xDA4, 0x94
.globl bio3_fade_colours
bio3_fade_colours:
    .incbin "orig/psx-jp/MAGIC/BIOGA1.BIN", 0xE38, 0x20050
.globl bio3_mass_points
bio3_mass_points:
    .incbin "orig/psx-jp/MAGIC/BIOGA1.BIN", 0x20E88, 0xCF00
.globl bio3_mass_shapes
bio3_mass_shapes:
    .incbin "orig/psx-jp/MAGIC/BIOGA1.BIN", 0x2DD88, 0x3ED8
.globl bio3_blob_request
bio3_blob_request:
    .incbin "orig/psx-jp/MAGIC/BIOGA1.BIN", 0x31C60, 0x10
.globl bio3_blob_models
bio3_blob_models:
    .incbin "orig/psx-jp/MAGIC/BIOGA1.BIN", 0x31C70, 0x10
.globl bio3_blob_rest_models
bio3_blob_rest_models:
    .incbin "orig/psx-jp/MAGIC/BIOGA1.BIN", 0x31C80, 0x10
.globl bio3_blob_matrix
bio3_blob_matrix:
    .incbin "orig/psx-jp/MAGIC/BIOGA1.BIN", 0x31C90, 0x8
.globl D_801E1C98
D_801E1C98:
    .incbin "orig/psx-jp/MAGIC/BIOGA1.BIN", 0x31C98, 0x18
.globl bio3_mass_request
bio3_mass_request:
    .incbin "orig/psx-jp/MAGIC/BIOGA1.BIN", 0x31CB0, 0x24
.globl D_801E1CD4
D_801E1CD4:
    .incbin "orig/psx-jp/MAGIC/BIOGA1.BIN", 0x31CD4, 0x4
.globl D_801E1CD8
D_801E1CD8:
    .incbin "orig/psx-jp/MAGIC/BIOGA1.BIN", 0x31CD8, 0x4
.globl D_801E1CDC
D_801E1CDC:
    .incbin "orig/psx-jp/MAGIC/BIOGA1.BIN", 0x31CDC, 0x10
.globl D_801E1CEC
D_801E1CEC:
    .incbin "orig/psx-jp/MAGIC/BIOGA1.BIN", 0x31CEC, 0x1
.globl D_801E1CED
D_801E1CED:
    .incbin "orig/psx-jp/MAGIC/BIOGA1.BIN", 0x31CED, 0x1
.globl D_801E1CEE
D_801E1CEE:
    .incbin "orig/psx-jp/MAGIC/BIOGA1.BIN", 0x31CEE, 0x1
.globl D_801E1CEF
D_801E1CEF:
    .incbin "orig/psx-jp/MAGIC/BIOGA1.BIN", 0x31CEF, 0x1
.globl D_801E1CF0
D_801E1CF0:
    .incbin "orig/psx-jp/MAGIC/BIOGA1.BIN", 0x31CF0, 0x4
