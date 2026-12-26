# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_napalm 801B18F0 napalm_textures
.section .data.napalm_textures, "aw", @progbits
.globl napalm_textures
napalm_textures:
    .incbin "orig/psx-jp/MAGIC/NAPALM.BIN", 0x18F0, 0x20828
.globl napalm_dome_first_corners
napalm_dome_first_corners:
    .incbin "orig/psx-jp/MAGIC/NAPALM.BIN", 0x22118, 0x1DA4
.globl napalm_dome_last_corners
napalm_dome_last_corners:
    .incbin "orig/psx-jp/MAGIC/NAPALM.BIN", 0x23EBC, 0x1DA0
.globl napalm_dome_model
napalm_dome_model:
    .incbin "orig/psx-jp/MAGIC/NAPALM.BIN", 0x25C5C, 0x1DA4
.globl napalm_dome_inner_model
napalm_dome_inner_model:
    .incbin "orig/psx-jp/MAGIC/NAPALM.BIN", 0x27A00, 0x144
.globl napalm_dome_shade_model
napalm_dome_shade_model:
    .incbin "orig/psx-jp/MAGIC/NAPALM.BIN", 0x27B44, 0xAA0
.globl napalm_black_smoke_picture_count
napalm_black_smoke_picture_count:
    .incbin "orig/psx-jp/MAGIC/NAPALM.BIN", 0x285E4, 0x214
.globl D_801D87F8
D_801D87F8:
    .incbin "orig/psx-jp/MAGIC/NAPALM.BIN", 0x287F8, 0x4
.globl napalm_smoke_animations
napalm_smoke_animations:
    .incbin "orig/psx-jp/MAGIC/NAPALM.BIN", 0x287FC, 0x8
.globl napalm_smoke_sizes
napalm_smoke_sizes:
    .incbin "orig/psx-jp/MAGIC/NAPALM.BIN", 0x28804, 0x8
.globl D_801D880C
D_801D880C:
    .incbin "orig/psx-jp/MAGIC/NAPALM.BIN", 0x2880C, 0x1
.globl D_801D880D
D_801D880D:
    .incbin "orig/psx-jp/MAGIC/NAPALM.BIN", 0x2880D, 0x1
.globl D_801D880E
D_801D880E:
    .incbin "orig/psx-jp/MAGIC/NAPALM.BIN", 0x2880E, 0x2
.globl D_801D8810
D_801D8810:
    .incbin "orig/psx-jp/MAGIC/NAPALM.BIN", 0x28810, 0x4
.globl napalm_missile_scale
napalm_missile_scale:
    .incbin "orig/psx-jp/MAGIC/NAPALM.BIN", 0x28814, 0x10
.globl napalm_missile_request
napalm_missile_request:
    .incbin "orig/psx-jp/MAGIC/NAPALM.BIN", 0x28824, 0x10
.globl napalm_missile_turn
napalm_missile_turn:
    .incbin "orig/psx-jp/MAGIC/NAPALM.BIN", 0x28834, 0x2
.globl D_801D8836
D_801D8836:
    .incbin "orig/psx-jp/MAGIC/NAPALM.BIN", 0x28836, 0x2
.globl D_801D8838
D_801D8838:
    .incbin "orig/psx-jp/MAGIC/NAPALM.BIN", 0x28838, 0xC
.globl D_801D8844
D_801D8844:
    .incbin "orig/psx-jp/MAGIC/NAPALM.BIN", 0x28844, 0xC
.globl D_801D8850
D_801D8850:
    .incbin "orig/psx-jp/MAGIC/NAPALM.BIN", 0x28850, 0x8
.globl D_801D8858
D_801D8858:
    .incbin "orig/psx-jp/MAGIC/NAPALM.BIN", 0x28858, 0x1
.globl D_801D8859
D_801D8859:
    .incbin "orig/psx-jp/MAGIC/NAPALM.BIN", 0x28859, 0x1
.globl D_801D885A
D_801D885A:
    .incbin "orig/psx-jp/MAGIC/NAPALM.BIN", 0x2885A, 0x1
.globl D_801D885B
D_801D885B:
    .incbin "orig/psx-jp/MAGIC/NAPALM.BIN", 0x2885B, 0x1
.globl D_801D885C
D_801D885C:
    .incbin "orig/psx-jp/MAGIC/NAPALM.BIN", 0x2885C, 0x4
.globl napalm_ring_turn
napalm_ring_turn:
    .incbin "orig/psx-jp/MAGIC/NAPALM.BIN", 0x28860, 0x12
.globl D_801D8872
D_801D8872:
    .incbin "orig/psx-jp/MAGIC/NAPALM.BIN", 0x28872, 0x6
.globl napalm_dome_light
napalm_dome_light:
    .incbin "orig/psx-jp/MAGIC/NAPALM.BIN", 0x28878, 0x4
    .word napalm_dome_model
.globl D_801D8880
D_801D8880:
    .incbin "orig/psx-jp/MAGIC/NAPALM.BIN", 0x28880, 0x6
.globl D_801D8886
D_801D8886:
    .incbin "orig/psx-jp/MAGIC/NAPALM.BIN", 0x28886, 0x6
.globl napalm_packet_buffers
napalm_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/NAPALM.BIN", 0x2888C, 0x18000
.globl napalm_packet_pointer
napalm_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/NAPALM.BIN", 0x4088C, 0x4
