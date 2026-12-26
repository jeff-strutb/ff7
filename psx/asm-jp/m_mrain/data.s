# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_mrain 801B2928 meteorain_textures
.section .data.meteorain_textures, "aw", @progbits
.globl meteorain_textures
meteorain_textures:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x2928, 0x20104
.globl D_801D2A2C
D_801D2A2C:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x22A2C, 0xC4
.globl meteorain_wind_model
meteorain_wind_model:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x22AF0, 0x374
.globl meteorain_outer_blast_model
meteorain_outer_blast_model:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x22E64, 0x55C
.globl meteorain_inner_blast_model
meteorain_inner_blast_model:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x233C0, 0x254
.globl meteorain_blast_flash_model
meteorain_blast_flash_model:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x23614, 0x294
.globl meteorain_flash_model
meteorain_flash_model:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x238A8, 0xADC
.globl meteorain_data
meteorain_data:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x24384, 0x140C
.globl meteorain_rock_request
meteorain_rock_request:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x25790, 0x10
.globl meteorain_fire_request
meteorain_fire_request:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x257A0, 0x8
.globl D_801D57A8
D_801D57A8:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x257A8, 0x8
.globl meteorain_rock_turn
meteorain_rock_turn:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x257B0, 0x2
.globl D_801D57B2
D_801D57B2:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x257B2, 0x2
.globl D_801D57B4
D_801D57B4:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x257B4, 0x4
.globl meteorain_rock_scale
meteorain_rock_scale:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x257B8, 0x4
.globl D_801D57BC
D_801D57BC:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x257BC, 0x4
.globl D_801D57C0
D_801D57C0:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x257C0, 0x8
.globl meteorain_shadow_matrix
meteorain_shadow_matrix:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x257C8, 0x8
.globl D_801D57D0
D_801D57D0:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x257D0, 0x8
.globl D_801D57D8
D_801D57D8:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x257D8, 0x4
.globl D_801D57DC
D_801D57DC:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x257DC, 0x8
.globl D_801D57E4
D_801D57E4:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x257E4, 0x4
.globl meteorain_shadow_request
meteorain_shadow_request:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x257E8, 0x18
.globl D_801D5800
D_801D5800:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x25800, 0xC
.globl D_801D580C
D_801D580C:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x2580C, 0x8
.globl D_801D5814
D_801D5814:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x25814, 0xC
.globl meteorain_first_packet_buffer
meteorain_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x25820, 0xC000
.globl meteorain_second_packet_buffer
meteorain_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x31820, 0xC000
.globl meteorain_packet_pointer
meteorain_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x3D820, 0x4
.globl meteorain_packet_task
meteorain_packet_task:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x3D824, 0x4
.globl meteorain_targets
meteorain_targets:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x3D828, 0x4
.globl meteorain_attacker
meteorain_attacker:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x3D82C, 0x4
.globl meteorain_origin
meteorain_origin:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x3D830, 0x6
.globl D_801ED836
D_801ED836:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x3D836, 0x2
.globl meteorain_smoke_puffs
meteorain_smoke_puffs:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x3D838, 0x2400
.globl meteorain_wind_face_order
meteorain_wind_face_order:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x3FC38, 0x2
.globl D_801EFC3A
D_801EFC3A:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x3FC3A, 0x1
.globl D_801EFC3B
D_801EFC3B:
    .incbin "orig/psx-jp/MAGIC/MRAIN.BIN", 0x3FC3B, 0x5D
