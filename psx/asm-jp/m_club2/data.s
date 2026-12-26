# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_club2 801B2EC0 club_beam_textures
.section .data.club_beam_textures, "aw", @progbits
.globl club_beam_textures
club_beam_textures:
    .incbin "orig/psx-jp/MAGIC/CLUB2.BIN", 0x2EC0, 0x1FD20
.globl club_beam_card_model
club_beam_card_model:
    .incbin "orig/psx-jp/MAGIC/CLUB2.BIN", 0x22BE0, 0x2AC
.globl club_beam_burst_model
club_beam_burst_model:
    .incbin "orig/psx-jp/MAGIC/CLUB2.BIN", 0x22E8C, 0x144
.globl club_beam_lightning_model
club_beam_lightning_model:
    .incbin "orig/psx-jp/MAGIC/CLUB2.BIN", 0x22FD0, 0xD08
.globl club_beam_ball_model
club_beam_ball_model:
    .incbin "orig/psx-jp/MAGIC/CLUB2.BIN", 0x23CD8, 0x4A90
.globl club_beam_stone_models
club_beam_stone_models:
    .incbin "orig/psx-jp/MAGIC/CLUB2.BIN", 0x28768, 0x18
.globl club_beam_glow_models
club_beam_glow_models:
    .incbin "orig/psx-jp/MAGIC/CLUB2.BIN", 0x28780, 0x28
.globl club_beam_ray_axis
club_beam_ray_axis:
    .incbin "orig/psx-jp/MAGIC/CLUB2.BIN", 0x287A8, 0x10
.globl club_beam_facing_axis
club_beam_facing_axis:
    .incbin "orig/psx-jp/MAGIC/CLUB2.BIN", 0x287B8, 0x10
.globl club_beam_forward_axis
club_beam_forward_axis:
    .incbin "orig/psx-jp/MAGIC/CLUB2.BIN", 0x287C8, 0x10
.globl club_beam_swing_axis
club_beam_swing_axis:
    .incbin "orig/psx-jp/MAGIC/CLUB2.BIN", 0x287D8, 0x14
.globl D_801D87EC
D_801D87EC:
    .incbin "orig/psx-jp/MAGIC/CLUB2.BIN", 0x287EC, 0x1
.globl D_801D87ED
D_801D87ED:
    .incbin "orig/psx-jp/MAGIC/CLUB2.BIN", 0x287ED, 0x1
.globl D_801D87EE
D_801D87EE:
    .incbin "orig/psx-jp/MAGIC/CLUB2.BIN", 0x287EE, 0x2
.globl D_801D87F0
D_801D87F0:
    .incbin "orig/psx-jp/MAGIC/CLUB2.BIN", 0x287F0, 0x8
.globl D_801D87F8
D_801D87F8:
    .incbin "orig/psx-jp/MAGIC/CLUB2.BIN", 0x287F8, 0x1
.globl D_801D87F9
D_801D87F9:
    .incbin "orig/psx-jp/MAGIC/CLUB2.BIN", 0x287F9, 0x1
.globl D_801D87FA
D_801D87FA:
    .incbin "orig/psx-jp/MAGIC/CLUB2.BIN", 0x287FA, 0x2
.globl D_801D87FC
D_801D87FC:
    .incbin "orig/psx-jp/MAGIC/CLUB2.BIN", 0x287FC, 0xC
.globl D_801D8808
D_801D8808:
    .incbin "orig/psx-jp/MAGIC/CLUB2.BIN", 0x28808, 0x4
.globl club_beam_first_packet_buffer
club_beam_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/CLUB2.BIN", 0x2880C, 0xC000
.globl club_beam_second_packet_buffer
club_beam_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/CLUB2.BIN", 0x3480C, 0xC000
.globl club_beam_packet_pointer
club_beam_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/CLUB2.BIN", 0x4080C, 0x4
.globl club_beam_buffer_task
club_beam_buffer_task:
    .incbin "orig/psx-jp/MAGIC/CLUB2.BIN", 0x40810, 0x4
.globl club_beam_targets
club_beam_targets:
    .incbin "orig/psx-jp/MAGIC/CLUB2.BIN", 0x40814, 0x4
.globl club_beam_target
club_beam_target:
    .incbin "orig/psx-jp/MAGIC/CLUB2.BIN", 0x40818, 0x4
.globl club_beam_attacker
club_beam_attacker:
    .incbin "orig/psx-jp/MAGIC/CLUB2.BIN", 0x4081C, 0x4
.globl club_beam_source
club_beam_source:
    .incbin "orig/psx-jp/MAGIC/CLUB2.BIN", 0x40820, 0x2
.globl D_801F0822
D_801F0822:
    .incbin "orig/psx-jp/MAGIC/CLUB2.BIN", 0x40822, 0x2
.globl D_801F0824
D_801F0824:
    .incbin "orig/psx-jp/MAGIC/CLUB2.BIN", 0x40824, 0x2
.globl D_801F0826
D_801F0826:
    .incbin "orig/psx-jp/MAGIC/CLUB2.BIN", 0x40826, 0x2
.globl club_beam_ray_matrix
club_beam_ray_matrix:
    .incbin "orig/psx-jp/MAGIC/CLUB2.BIN", 0x40828, 0x20
.globl club_beam_turned_forward
club_beam_turned_forward:
    .incbin "orig/psx-jp/MAGIC/CLUB2.BIN", 0x40848, 0x10
.globl club_beam_turned_swing
club_beam_turned_swing:
    .incbin "orig/psx-jp/MAGIC/CLUB2.BIN", 0x40858, 0x10
