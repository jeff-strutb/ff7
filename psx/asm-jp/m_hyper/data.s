# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_hyper 801B25E8 hyper_jump_textures
.section .data.hyper_jump_textures, "aw", @progbits
.globl hyper_jump_textures
hyper_jump_textures:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x25E8, 0x1BAD8
.globl hyper_jump_dome_model
hyper_jump_dome_model:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x1E0C0, 0x73C
.globl hyper_jump_dome_mesh_1
hyper_jump_dome_mesh_1:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x1E7FC, 0xF24
.globl hyper_jump_dome_mesh_2
hyper_jump_dome_mesh_2:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x1F720, 0x4
.globl D_801CF724
D_801CF724:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x1F724, 0x1D44
.globl hyper_jump_dome_1_from
hyper_jump_dome_1_from:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x21468, 0x390
.globl hyper_jump_dome_1_to
hyper_jump_dome_1_to:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x217F8, 0x390
.globl hyper_jump_dome_2_from
hyper_jump_dome_2_from:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x21B88, 0x390
.globl hyper_jump_dome_2_to
hyper_jump_dome_2_to:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x21F18, 0x394
.globl D_801D22AC
D_801D22AC:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x222AC, 0xC8
.globl hyper_jump_explosion_pictures
hyper_jump_explosion_pictures:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x22374, 0xCC
.globl hyper_jump_movements
hyper_jump_movements:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x22440, 0x2264
.globl D_801D46A4
D_801D46A4:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x246A4, 0xC
.globl D_801D46B0
D_801D46B0:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x246B0, 0x4
.globl hyper_jump_ring_turn
hyper_jump_ring_turn:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x246B4, 0x12
.globl D_801D46C6
D_801D46C6:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x246C6, 0x6
.globl hyper_jump_ring_models
hyper_jump_ring_models:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x246CC, 0x8
.globl hyper_jump_ray_request
hyper_jump_ray_request:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x246D4, 0xA
.globl D_801D46DE
D_801D46DE:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x246DE, 0xA
.globl D_801D46E8
D_801D46E8:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x246E8, 0x16
.globl D_801D46FE
D_801D46FE:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x246FE, 0x6
.globl hyper_jump_shards_scale
hyper_jump_shards_scale:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x24704, 0x10
.globl hyper_jump_shards_turn
hyper_jump_shards_turn:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x24714, 0x8
.globl hyper_jump_dome_scale
hyper_jump_dome_scale:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x2471C, 0x4
.globl D_801D4720
D_801D4720:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x24720, 0x4
.globl D_801D4724
D_801D4724:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x24724, 0x8
.globl hyper_jump_dome_turn
hyper_jump_dome_turn:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x2472C, 0x8
.globl hyper_jump_dome_request
hyper_jump_dome_request:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x24734, 0x1C
.globl hyper_jump_force_scale
hyper_jump_force_scale:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x24750, 0x10
.globl hyper_jump_force_turn
hyper_jump_force_turn:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x24760, 0x8
.globl hyper_jump_force_request
hyper_jump_force_request:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x24768, 0x10
.globl hyper_jump_ring_heights
hyper_jump_ring_heights:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x24778, 0x8
.globl hyper_jump_packet_buffers
hyper_jump_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x24780, 0x18000
.globl hyper_jump_packet_pointer
hyper_jump_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x3C780, 0x4
.globl hyper_jump_targets
hyper_jump_targets:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x3C784, 0x4
.globl hyper_jump_targets_centre
hyper_jump_targets_centre:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x3C788, 0x8
.globl hyper_jump_last_place
hyper_jump_last_place:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x3C790, 0x2
.globl D_801EC792
D_801EC792:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x3C792, 0x2
.globl D_801EC794
D_801EC794:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x3C794, 0x4
.globl hyper_jump_way
hyper_jump_way:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x3C798, 0x2
.globl D_801EC79A
D_801EC79A:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x3C79A, 0x2
.globl D_801EC79C
D_801EC79C:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x3C79C, 0x4
.globl hyper_jump_shard_places
hyper_jump_shard_places:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x3C7A0, 0x2
.globl D_801EC7A2
D_801EC7A2:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x3C7A2, 0x2
.globl D_801EC7A4
D_801EC7A4:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x3C7A4, 0x57C
.globl hyper_jump_shard_steps
hyper_jump_shard_steps:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x3CD20, 0x2
.globl D_801ECD22
D_801ECD22:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x3CD22, 0x2
.globl D_801ECD24
D_801ECD24:
    .incbin "orig/psx-jp/MAGIC/HYPER.BIN", 0x3CD24, 0x57C
