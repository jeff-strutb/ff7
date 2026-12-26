# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_geki2 801B19F8 great_ground_shock_textures
.section .data.great_ground_shock_textures, "aw", @progbits
.globl great_ground_shock_textures
great_ground_shock_textures:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x19F8, 0x21E48
.globl great_ground_shock_dust_frames
great_ground_shock_dust_frames:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x23840, 0xC8
.globl great_ground_shock_explosion_frames
great_ground_shock_explosion_frames:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x23908, 0xC4
.globl great_ground_shock_dome_model
great_ground_shock_dome_model:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x239CC, 0x4
.globl D_801D39D0
D_801D39D0:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x239D0, 0x6
.globl D_801D39D6
D_801D39D6:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x239D6, 0x6
.globl great_ground_shock_dome_models
great_ground_shock_dome_models:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x239DC, 0x18
.globl D_801D39F4
D_801D39F4:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x239F4, 0xC
.globl D_801D3A00
D_801D3A00:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x23A00, 0x6
.globl D_801D3A06
D_801D3A06:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x23A06, 0xE
.globl D_801D3A14
D_801D3A14:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x23A14, 0x4
.globl great_ground_shock_wall_turn
great_ground_shock_wall_turn:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x23A18, 0x12
.globl D_801D3A2A
D_801D3A2A:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x23A2A, 0x6
.globl great_ground_shock_ring_size
great_ground_shock_ring_size:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x23A30, 0x8
.globl D_801D3A38
D_801D3A38:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x23A38, 0x8
.globl great_ground_shock_ring_turn
great_ground_shock_ring_turn:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x23A40, 0x12
.globl D_801D3A52
D_801D3A52:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x23A52, 0x6
.globl great_ground_shock_disc_size
great_ground_shock_disc_size:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x23A58, 0x8
.globl D_801D3A60
D_801D3A60:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x23A60, 0x12
.globl D_801D3A72
D_801D3A72:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x23A72, 0x6
.globl great_ground_shock_disc_models
great_ground_shock_disc_models:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x23A78, 0x10
.globl great_ground_shock_disc_turn
great_ground_shock_disc_turn:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x23A88, 0xC
.globl D_801D3A94
D_801D3A94:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x23A94, 0x1
.globl D_801D3A95
D_801D3A95:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x23A95, 0x1
.globl D_801D3A96
D_801D3A96:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x23A96, 0x2
.globl D_801D3A98
D_801D3A98:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x23A98, 0x4
.globl great_ground_shock_pillar_size
great_ground_shock_pillar_size:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x23A9C, 0x4
.globl D_801D3AA0
D_801D3AA0:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x23AA0, 0x4
.globl D_801D3AA4
D_801D3AA4:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x23AA4, 0x12
.globl D_801D3AB6
D_801D3AB6:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x23AB6, 0x6
.globl great_ground_shock_pillar_turn
great_ground_shock_pillar_turn:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x23ABC, 0x8
.globl great_ground_shock_ring_sizes
great_ground_shock_ring_sizes:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x23AC4, 0x10
.globl great_ground_shock_ring_heights
great_ground_shock_ring_heights:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x23AD4, 0x10
.globl great_ground_shock_dome_size
great_ground_shock_dome_size:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x23AE4, 0x4
.globl D_801D3AE8
D_801D3AE8:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x23AE8, 0x4
.globl D_801D3AEC
D_801D3AEC:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x23AEC, 0x8
.globl great_ground_shock_arc_place
great_ground_shock_arc_place:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x23AF4, 0x8
.globl great_ground_shock_wall_size
great_ground_shock_wall_size:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x23AFC, 0x4
.globl D_801D3B00
D_801D3B00:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x23B00, 0x4
.globl D_801D3B04
D_801D3B04:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x23B04, 0x8
.globl great_ground_shock_packet_buffers
great_ground_shock_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x23B0C, 0x18000
.globl great_ground_shock_packets
great_ground_shock_packets:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x3BB0C, 0x4
.globl great_ground_shock_targets
great_ground_shock_targets:
    .incbin "orig/psx-jp/MAGIC/GEKI2.BIN", 0x3BB10, 0x4
