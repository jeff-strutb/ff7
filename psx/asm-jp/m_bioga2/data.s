# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_bioga2 801B0B50 bio3_all_textures
.section .data.bio3_all_textures, "aw", @progbits
.globl bio3_all_textures
bio3_all_textures:
    .incbin "orig/psx-jp/MAGIC/BIOGA2.BIN", 0xB50, 0x7060
.globl bio3_all_more_textures
bio3_all_more_textures:
    .incbin "orig/psx-jp/MAGIC/BIOGA2.BIN", 0x7BB0, 0x10124
.globl bio3_all_mass_points
bio3_all_mass_points:
    .incbin "orig/psx-jp/MAGIC/BIOGA2.BIN", 0x17CD4, 0x1B948
.globl bio3_all_mass_shapes
bio3_all_mass_shapes:
    .incbin "orig/psx-jp/MAGIC/BIOGA2.BIN", 0x3361C, 0x184
.globl bio3_all_mass_request
bio3_all_mass_request:
    .incbin "orig/psx-jp/MAGIC/BIOGA2.BIN", 0x337A0, 0xA
.globl D_801E37AA
D_801E37AA:
    .incbin "orig/psx-jp/MAGIC/BIOGA2.BIN", 0x337AA, 0x6
.globl bio3_all_mass_matrix
bio3_all_mass_matrix:
    .incbin "orig/psx-jp/MAGIC/BIOGA2.BIN", 0x337B0, 0x8
.globl D_801E37B8
D_801E37B8:
    .incbin "orig/psx-jp/MAGIC/BIOGA2.BIN", 0x337B8, 0x8
.globl D_801E37C0
D_801E37C0:
    .incbin "orig/psx-jp/MAGIC/BIOGA2.BIN", 0x337C0, 0x4
.globl D_801E37C4
D_801E37C4:
    .incbin "orig/psx-jp/MAGIC/BIOGA2.BIN", 0x337C4, 0x8
.globl D_801E37CC
D_801E37CC:
    .incbin "orig/psx-jp/MAGIC/BIOGA2.BIN", 0x337CC, 0x8
.globl D_801E37D4
D_801E37D4:
    .incbin "orig/psx-jp/MAGIC/BIOGA2.BIN", 0x337D4, 0x1
.globl D_801E37D5
D_801E37D5:
    .incbin "orig/psx-jp/MAGIC/BIOGA2.BIN", 0x337D5, 0x1
.globl D_801E37D6
D_801E37D6:
    .incbin "orig/psx-jp/MAGIC/BIOGA2.BIN", 0x337D6, 0x1
.globl D_801E37D7
D_801E37D7:
    .incbin "orig/psx-jp/MAGIC/BIOGA2.BIN", 0x337D7, 0x1
.globl D_801E37D8
D_801E37D8:
    .incbin "orig/psx-jp/MAGIC/BIOGA2.BIN", 0x337D8, 0xC
.globl D_801E37E4
D_801E37E4:
    .incbin "orig/psx-jp/MAGIC/BIOGA2.BIN", 0x337E4, 0x4
