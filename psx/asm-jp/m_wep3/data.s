# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_wep3 801B22F8 emerald_beam_textures
.section .data.emerald_beam_textures, "aw", @progbits
.globl emerald_beam_textures
emerald_beam_textures:
    .incbin "orig/psx-jp/MAGIC/WEP3.BIN", 0x22F8, 0x30
    .word ApplySupportMateria
    .incbin "orig/psx-jp/MAGIC/WEP3.BIN", 0x232C, 0x20340
.globl emerald_flash_model
emerald_flash_model:
    .incbin "orig/psx-jp/MAGIC/WEP3.BIN", 0x2266C, 0x5BC
.globl emerald_ring_model
emerald_ring_model:
    .incbin "orig/psx-jp/MAGIC/WEP3.BIN", 0x22C28, 0x3D4
.globl emerald_ball_model
emerald_ball_model:
    .incbin "orig/psx-jp/MAGIC/WEP3.BIN", 0x22FFC, 0x664
.globl emerald_ring_axis
emerald_ring_axis:
    .incbin "orig/psx-jp/MAGIC/WEP3.BIN", 0x23660, 0x10
.globl emerald_line_axis
emerald_line_axis:
    .incbin "orig/psx-jp/MAGIC/WEP3.BIN", 0x23670, 0x18
.globl D_801D3688
D_801D3688:
    .incbin "orig/psx-jp/MAGIC/WEP3.BIN", 0x23688, 0x4
.globl emerald_shot_request
emerald_shot_request:
    .incbin "orig/psx-jp/MAGIC/WEP3.BIN", 0x2368C, 0xC
.globl emerald_line_request
emerald_line_request:
    .incbin "orig/psx-jp/MAGIC/WEP3.BIN", 0x23698, 0x10
.globl D_801D36A8
D_801D36A8:
    .incbin "orig/psx-jp/MAGIC/WEP3.BIN", 0x236A8, 0x1
.globl D_801D36A9
D_801D36A9:
    .incbin "orig/psx-jp/MAGIC/WEP3.BIN", 0x236A9, 0x1
.globl D_801D36AA
D_801D36AA:
    .incbin "orig/psx-jp/MAGIC/WEP3.BIN", 0x236AA, 0x6
.globl emerald_beam_first_packet_buffer
emerald_beam_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/WEP3.BIN", 0x236B0, 0xC000
.globl emerald_beam_second_packet_buffer
emerald_beam_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/WEP3.BIN", 0x2F6B0, 0xC000
.globl emerald_beam_packets
emerald_beam_packets:
    .incbin "orig/psx-jp/MAGIC/WEP3.BIN", 0x3B6B0, 0x4
.globl emerald_beam_packet_task
emerald_beam_packet_task:
    .incbin "orig/psx-jp/MAGIC/WEP3.BIN", 0x3B6B4, 0x4
.globl emerald_beam_targets
emerald_beam_targets:
    .incbin "orig/psx-jp/MAGIC/WEP3.BIN", 0x3B6B8, 0x4
.globl emerald_beam_user
emerald_beam_user:
    .incbin "orig/psx-jp/MAGIC/WEP3.BIN", 0x3B6BC, 0x4
.globl emerald_beam_target_center
emerald_beam_target_center:
    .incbin "orig/psx-jp/MAGIC/WEP3.BIN", 0x3B6C0, 0x2
.globl D_801EB6C2
D_801EB6C2:
    .incbin "orig/psx-jp/MAGIC/WEP3.BIN", 0x3B6C2, 0x2
.globl D_801EB6C4
D_801EB6C4:
    .incbin "orig/psx-jp/MAGIC/WEP3.BIN", 0x3B6C4, 0x4
.globl emerald_beam_eye
emerald_beam_eye:
    .incbin "orig/psx-jp/MAGIC/WEP3.BIN", 0x3B6C8, 0x2
.globl D_801EB6CA
D_801EB6CA:
    .incbin "orig/psx-jp/MAGIC/WEP3.BIN", 0x3B6CA, 0x2
.globl D_801EB6CC
D_801EB6CC:
    .incbin "orig/psx-jp/MAGIC/WEP3.BIN", 0x3B6CC, 0x2
.globl D_801EB6CE
D_801EB6CE:
    .incbin "orig/psx-jp/MAGIC/WEP3.BIN", 0x3B6CE, 0x2
.globl emerald_ball_center
emerald_ball_center:
    .incbin "orig/psx-jp/MAGIC/WEP3.BIN", 0x3B6D0, 0x2
.globl D_801EB6D2
D_801EB6D2:
    .incbin "orig/psx-jp/MAGIC/WEP3.BIN", 0x3B6D2, 0x2
.globl D_801EB6D4
D_801EB6D4:
    .incbin "orig/psx-jp/MAGIC/WEP3.BIN", 0x3B6D4, 0x4
.globl emerald_beam_direction
emerald_beam_direction:
    .incbin "orig/psx-jp/MAGIC/WEP3.BIN", 0x3B6D8, 0x4
.globl D_801EB6DC
D_801EB6DC:
    .incbin "orig/psx-jp/MAGIC/WEP3.BIN", 0x3B6DC, 0x4
.globl D_801EB6E0
D_801EB6E0:
    .incbin "orig/psx-jp/MAGIC/WEP3.BIN", 0x3B6E0, 0x8
.globl emerald_shot_tails
emerald_shot_tails:
    .incbin "orig/psx-jp/MAGIC/WEP3.BIN", 0x3B6E8, 0xC
.globl D_801EB6F4
D_801EB6F4:
    .incbin "orig/psx-jp/MAGIC/WEP3.BIN", 0x3B6F4, 0x4
.globl D_801EB6F8
D_801EB6F8:
    .incbin "orig/psx-jp/MAGIC/WEP3.BIN", 0x3B6F8, 0x1F0
.globl emerald_shot_places
emerald_shot_places:
    .incbin "orig/psx-jp/MAGIC/WEP3.BIN", 0x3B8E8, 0x280
