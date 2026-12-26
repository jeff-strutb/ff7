# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_energy 801B19FC energy_shot_textures
.section .data.energy_shot_textures, "aw", @progbits
.globl energy_shot_textures
energy_shot_textures:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x19FC, 0x20764
.globl energy_shot_beam_model_1
energy_shot_beam_model_1:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x22160, 0x564
.globl energy_shot_beam_model_2
energy_shot_beam_model_2:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x226C4, 0x564
.globl energy_shot_ball_model_1
energy_shot_ball_model_1:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x22C28, 0xFA4
.globl energy_shot_ball_model_2
energy_shot_ball_model_2:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x23BCC, 0xFA4
.globl energy_shot_ball_model_3
energy_shot_ball_model_3:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x24B70, 0x338
.globl energy_shot_dome_model
energy_shot_dome_model:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x24EA8, 0x1DA4
.globl energy_shot_dome_shade_model
energy_shot_dome_shade_model:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x26C4C, 0x210
.globl D_801D6E5C
D_801D6E5C:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x26E5C, 0x178
.globl energy_shot_explosion_picture_count
energy_shot_explosion_picture_count:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x26FD4, 0x18C
.globl D_801D7160
D_801D7160:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x27160, 0x8
.globl D_801D7168
D_801D7168:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x27168, 0x1
.globl D_801D7169
D_801D7169:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x27169, 0x1
.globl D_801D716A
D_801D716A:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x2716A, 0x1
.globl D_801D716B
D_801D716B:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x2716B, 0x1
.globl D_801D716C
D_801D716C:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x2716C, 0x4
.globl energy_shot_ring_turn
energy_shot_ring_turn:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x27170, 0x12
.globl D_801D7182
D_801D7182:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x27182, 0x6
.globl energy_shot_dome_light
energy_shot_dome_light:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x27188, 0x4
    .word energy_shot_dome_model
.globl D_801D7190
D_801D7190:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x27190, 0x6
.globl D_801D7196
D_801D7196:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x27196, 0xE
.globl D_801D71A4
D_801D71A4:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x271A4, 0x8
.globl D_801D71AC
D_801D71AC:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x271AC, 0x1
.globl D_801D71AD
D_801D71AD:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x271AD, 0x1
.globl D_801D71AE
D_801D71AE:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x271AE, 0x2
.globl D_801D71B0
D_801D71B0:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x271B0, 0x4
.globl energy_shot_beam_light
energy_shot_beam_light:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x271B4, 0xE
.globl D_801D71C2
D_801D71C2:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x271C2, 0x6
.globl energy_shot_beam_turn
energy_shot_beam_turn:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x271C8, 0x8
.globl energy_shot_ball_light
energy_shot_ball_light:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x271D0, 0x4
.globl energy_shot_ball_scale
energy_shot_ball_scale:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x271D4, 0x1A
.globl D_801D71EE
D_801D71EE:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x271EE, 0xA
.globl D_801D71F8
D_801D71F8:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x271F8, 0x1
.globl D_801D71F9
D_801D71F9:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x271F9, 0x1
.globl D_801D71FA
D_801D71FA:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x271FA, 0x2
.globl D_801D71FC
D_801D71FC:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x271FC, 0x4
.globl energy_shot_ball_turn
energy_shot_ball_turn:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x27200, 0x8
.globl energy_shot_ball_place
energy_shot_ball_place:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x27208, 0x2
.globl D_801D720A
D_801D720A:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x2720A, 0x2
.globl D_801D720C
D_801D720C:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x2720C, 0x8
.globl energy_shot_matrix
energy_shot_matrix:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x27214, 0x14
.globl D_801D7228
D_801D7228:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x27228, 0x4
.globl D_801D722C
D_801D722C:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x2722C, 0x4
.globl D_801D7230
D_801D7230:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x27230, 0x4
.globl energy_shot_packet_buffers
energy_shot_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x27234, 0x18000
.globl energy_shot_packets
energy_shot_packets:
    .incbin "orig/psx-jp/MAGIC/ENERGY.BIN", 0x3F234, 0x4
