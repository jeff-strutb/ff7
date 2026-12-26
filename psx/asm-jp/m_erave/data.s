# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_erave 801B22F8 earth_rave_textures
.section .data.earth_rave_textures, "aw", @progbits
.globl earth_rave_textures
earth_rave_textures:
    .incbin "orig/psx-jp/MAGIC/ERAVE.BIN", 0x22F8, 0x189D8
.globl earth_rave_whirl_model
earth_rave_whirl_model:
    .incbin "orig/psx-jp/MAGIC/ERAVE.BIN", 0x1ACD0, 0x10A4
.globl earth_rave_movements
earth_rave_movements:
    .incbin "orig/psx-jp/MAGIC/ERAVE.BIN", 0x1BD74, 0x55CC
.globl earth_rave_smoke_up
earth_rave_smoke_up:
    .incbin "orig/psx-jp/MAGIC/ERAVE.BIN", 0x21340, 0x20
.globl earth_rave_rock_models
earth_rave_rock_models:
    .incbin "orig/psx-jp/MAGIC/ERAVE.BIN", 0x21360, 0x14
.globl D_801D1374
D_801D1374:
    .incbin "orig/psx-jp/MAGIC/ERAVE.BIN", 0x21374, 0x10
.globl D_801D1384
D_801D1384:
    .incbin "orig/psx-jp/MAGIC/ERAVE.BIN", 0x21384, 0x4
.globl earth_rave_step_frames
earth_rave_step_frames:
    .incbin "orig/psx-jp/MAGIC/ERAVE.BIN", 0x21388, 0x14
.globl earth_rave_blow_frames
earth_rave_blow_frames:
    .incbin "orig/psx-jp/MAGIC/ERAVE.BIN", 0x2139C, 0x14
.globl earth_rave_dust_frames
earth_rave_dust_frames:
    .incbin "orig/psx-jp/MAGIC/ERAVE.BIN", 0x213B0, 0x28
.globl earth_rave_sound_frames
earth_rave_sound_frames:
    .incbin "orig/psx-jp/MAGIC/ERAVE.BIN", 0x213D8, 0x20
.globl earth_rave_sounds
earth_rave_sounds:
    .incbin "orig/psx-jp/MAGIC/ERAVE.BIN", 0x213F8, 0x20
.globl earth_rave_first_packet_buffer
earth_rave_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/ERAVE.BIN", 0x21418, 0xC000
.globl earth_rave_second_packet_buffer
earth_rave_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/ERAVE.BIN", 0x2D418, 0xC000
.globl earth_rave_packets
earth_rave_packets:
    .incbin "orig/psx-jp/MAGIC/ERAVE.BIN", 0x39418, 0x4
.globl earth_rave_buffer_task
earth_rave_buffer_task:
    .incbin "orig/psx-jp/MAGIC/ERAVE.BIN", 0x3941C, 0x4
.globl earth_rave_targets
earth_rave_targets:
    .incbin "orig/psx-jp/MAGIC/ERAVE.BIN", 0x39420, 0x4
.globl earth_rave_attacker
earth_rave_attacker:
    .incbin "orig/psx-jp/MAGIC/ERAVE.BIN", 0x39424, 0x4
.globl earth_rave_lava_drops
earth_rave_lava_drops:
    .incbin "orig/psx-jp/MAGIC/ERAVE.BIN", 0x39428, 0x2EE0
.globl earth_rave_place
earth_rave_place:
    .incbin "orig/psx-jp/MAGIC/ERAVE.BIN", 0x3C308, 0x4
.globl D_801EC30C
D_801EC30C:
    .incbin "orig/psx-jp/MAGIC/ERAVE.BIN", 0x3C30C, 0x4
.globl earth_rave_goal
earth_rave_goal:
    .incbin "orig/psx-jp/MAGIC/ERAVE.BIN", 0x3C310, 0x4
.globl D_801EC314
D_801EC314:
    .incbin "orig/psx-jp/MAGIC/ERAVE.BIN", 0x3C314, 0x2
.globl D_801EC316
D_801EC316:
    .incbin "orig/psx-jp/MAGIC/ERAVE.BIN", 0x3C316, 0x2
.globl earth_rave_step
earth_rave_step:
    .incbin "orig/psx-jp/MAGIC/ERAVE.BIN", 0x3C318, 0x4
.globl D_801EC31C
D_801EC31C:
    .incbin "orig/psx-jp/MAGIC/ERAVE.BIN", 0x3C31C, 0x4
.globl earth_rave_home
earth_rave_home:
    .incbin "orig/psx-jp/MAGIC/ERAVE.BIN", 0x3C320, 0x4
.globl D_801EC324
D_801EC324:
    .incbin "orig/psx-jp/MAGIC/ERAVE.BIN", 0x3C324, 0x4
.globl earth_rave_home_turn
earth_rave_home_turn:
    .incbin "orig/psx-jp/MAGIC/ERAVE.BIN", 0x3C328, 0x8
