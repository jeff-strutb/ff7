# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_reito 801B2400 freeze_ray_textures
.section .data.freeze_ray_textures, "aw", @progbits
.globl freeze_ray_textures
freeze_ray_textures:
    .incbin "orig/psx-jp/MAGIC/REITO.BIN", 0x2400, 0x21BE0
.globl freeze_ice_corners_length
freeze_ice_corners_length:
    .incbin "orig/psx-jp/MAGIC/REITO.BIN", 0x23FE0, 0x4
.globl freeze_ice_corners
freeze_ice_corners:
    .incbin "orig/psx-jp/MAGIC/REITO.BIN", 0x23FE4, 0x4
.globl D_801D3FE8
D_801D3FE8:
    .incbin "orig/psx-jp/MAGIC/REITO.BIN", 0x23FE8, 0x834
.globl freeze_hit_burst_frames
freeze_hit_burst_frames:
    .incbin "orig/psx-jp/MAGIC/REITO.BIN", 0x2481C, 0x188
.globl freeze_steam_frames
freeze_steam_frames:
    .incbin "orig/psx-jp/MAGIC/REITO.BIN", 0x249A4, 0xC8
.globl D_801D4A6C
D_801D4A6C:
    .incbin "orig/psx-jp/MAGIC/REITO.BIN", 0x24A6C, 0x6C
.globl D_801D4AD8
D_801D4AD8:
    .incbin "orig/psx-jp/MAGIC/REITO.BIN", 0x24AD8, 0x4
.globl freeze_muzzle_light_turn
freeze_muzzle_light_turn:
    .incbin "orig/psx-jp/MAGIC/REITO.BIN", 0x24ADC, 0x8
.globl freeze_muzzle_light_scale
freeze_muzzle_light_scale:
    .incbin "orig/psx-jp/MAGIC/REITO.BIN", 0x24AE4, 0x18
.globl D_801D4AFC
D_801D4AFC:
    .incbin "orig/psx-jp/MAGIC/REITO.BIN", 0x24AFC, 0xC
.globl D_801D4B08
D_801D4B08:
    .incbin "orig/psx-jp/MAGIC/REITO.BIN", 0x24B08, 0x4
.globl freeze_ice_loose_count
freeze_ice_loose_count:
    .incbin "orig/psx-jp/MAGIC/REITO.BIN", 0x24B0C, 0x4
.globl freeze_ice_turn
freeze_ice_turn:
    .incbin "orig/psx-jp/MAGIC/REITO.BIN", 0x24B10, 0x8
.globl freeze_ice_scale
freeze_ice_scale:
    .incbin "orig/psx-jp/MAGIC/REITO.BIN", 0x24B18, 0x10
.globl freeze_ice_request
freeze_ice_request:
    .incbin "orig/psx-jp/MAGIC/REITO.BIN", 0x24B28, 0x10
.globl freeze_ice_models
freeze_ice_models:
    .incbin "orig/psx-jp/MAGIC/REITO.BIN", 0x24B38, 0x1C
    .word freeze_ice_corners_length
    .incbin "orig/psx-jp/MAGIC/REITO.BIN", 0x24B58, 0x4
.globl freeze_mist_request
freeze_mist_request:
    .incbin "orig/psx-jp/MAGIC/REITO.BIN", 0x24B5C, 0x10
.globl freeze_splinter_scale
freeze_splinter_scale:
    .incbin "orig/psx-jp/MAGIC/REITO.BIN", 0x24B6C, 0x10
.globl freeze_splinter_request
freeze_splinter_request:
    .incbin "orig/psx-jp/MAGIC/REITO.BIN", 0x24B7C, 0x10
.globl freeze_splinter_turn
freeze_splinter_turn:
    .incbin "orig/psx-jp/MAGIC/REITO.BIN", 0x24B8C, 0xC
.globl freeze_ray_packet_buffers
freeze_ray_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/REITO.BIN", 0x24B98, 0x18000
.globl freeze_ray_packets
freeze_ray_packets:
    .incbin "orig/psx-jp/MAGIC/REITO.BIN", 0x3CB98, 0x4
.globl freeze_ice_order
freeze_ice_order:
    .incbin "orig/psx-jp/MAGIC/REITO.BIN", 0x3CB9C, 0x100
.globl freeze_ice_loose
freeze_ice_loose:
    .incbin "orig/psx-jp/MAGIC/REITO.BIN", 0x3CC9C, 0x100
.globl freeze_ice_shifts
freeze_ice_shifts:
    .incbin "orig/psx-jp/MAGIC/REITO.BIN", 0x3CD9C, 0x2
.globl D_801ECD9E
D_801ECD9E:
    .incbin "orig/psx-jp/MAGIC/REITO.BIN", 0x3CD9E, 0x3FE
.globl freeze_ray_matrix
freeze_ray_matrix:
    .incbin "orig/psx-jp/MAGIC/REITO.BIN", 0x3D19C, 0x14
.globl D_801ED1B0
D_801ED1B0:
    .incbin "orig/psx-jp/MAGIC/REITO.BIN", 0x3D1B0, 0x4
.globl D_801ED1B4
D_801ED1B4:
    .incbin "orig/psx-jp/MAGIC/REITO.BIN", 0x3D1B4, 0x4
.globl D_801ED1B8
D_801ED1B8:
    .incbin "orig/psx-jp/MAGIC/REITO.BIN", 0x3D1B8, 0x4
