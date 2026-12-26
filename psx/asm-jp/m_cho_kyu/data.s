# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_cho_kyu 801B21F0 ultima_beam_textures
.section .data.ultima_beam_textures, "aw", @progbits
.globl ultima_beam_textures
ultima_beam_textures:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x21F0, 0x20240
.globl ultima_beam_wave_model_1
ultima_beam_wave_model_1:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x22430, 0x604
.globl ultima_beam_wave_model_2
ultima_beam_wave_model_2:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x22A34, 0x604
.globl ultima_beam_ball_model_1
ultima_beam_ball_model_1:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x23038, 0xFA4
.globl ultima_beam_ball_model_2
ultima_beam_ball_model_2:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x23FDC, 0xFA4
.globl ultima_beam_ball_model_3
ultima_beam_ball_model_3:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x24F80, 0x1228
.globl ultima_beam_muzzle_model_1
ultima_beam_muzzle_model_1:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x261A8, 0x6A4
.globl ultima_beam_muzzle_model_2
ultima_beam_muzzle_model_2:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x2684C, 0x6E0
.globl D_801D6F2C
D_801D6F2C:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x26F2C, 0x238
.globl D_801D7164
D_801D7164:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x27164, 0x1BC
.globl ultima_beam_screen_glow
ultima_beam_screen_glow:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x27320, 0xC
.globl D_801D732C
D_801D732C:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x2732C, 0xE
.globl D_801D733A
D_801D733A:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x2733A, 0x6
.globl ultima_beam_flash_turn
ultima_beam_flash_turn:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x27340, 0xC
.globl D_801D734C
D_801D734C:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x2734C, 0x1
.globl D_801D734D
D_801D734D:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x2734D, 0x1
.globl D_801D734E
D_801D734E:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x2734E, 0x1
.globl D_801D734F
D_801D734F:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x2734F, 0x1
.globl D_801D7350
D_801D7350:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x27350, 0x4
.globl ultima_beam_rock_scale
ultima_beam_rock_scale:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x27354, 0x1A
.globl D_801D736E
D_801D736E:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x2736E, 0x6
.globl ultima_beam_rock_models
ultima_beam_rock_models:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x27374, 0x10
.globl ultima_beam_muzzle_flash_turn
ultima_beam_muzzle_flash_turn:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x27384, 0x12
.globl D_801D7396
D_801D7396:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x27396, 0x6
.globl ultima_beam_ring_turn
ultima_beam_ring_turn:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x2739C, 0x12
.globl D_801D73AE
D_801D73AE:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x273AE, 0xE
.globl D_801D73BC
D_801D73BC:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x273BC, 0xC
.globl D_801D73C8
D_801D73C8:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x273C8, 0x4
.globl ultima_beam_muzzle_model_request
ultima_beam_muzzle_model_request:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x273CC, 0x14
.globl D_801D73E0
D_801D73E0:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x273E0, 0x4
.globl ultima_beam_wave_brightness
ultima_beam_wave_brightness:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x273E4, 0xE
.globl D_801D73F2
D_801D73F2:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x273F2, 0x6
.globl ultima_beam_wave_turn
ultima_beam_wave_turn:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x273F8, 0x8
.globl ultima_beam_ball_brightness
ultima_beam_ball_brightness:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x27400, 0x4
.globl ultima_beam_ball_scale
ultima_beam_ball_scale:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x27404, 0x1A
.globl D_801D741E
D_801D741E:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x2741E, 0xA
.globl D_801D7428
D_801D7428:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x27428, 0x1
.globl D_801D7429
D_801D7429:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x27429, 0x1
.globl D_801D742A
D_801D742A:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x2742A, 0x2
.globl D_801D742C
D_801D742C:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x2742C, 0x4
.globl ultima_beam_ball_turn
ultima_beam_ball_turn:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x27430, 0x10
.globl D_801D7440
D_801D7440:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x27440, 0x18
.globl ultima_beam_muzzle_scale
ultima_beam_muzzle_scale:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x27458, 0x4
.globl D_801D745C
D_801D745C:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x2745C, 0x4
.globl D_801D7460
D_801D7460:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x27460, 0x8
.globl ultima_beam_random_angle
ultima_beam_random_angle:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x27468, 0x4
.globl ultima_beam_aim_matrix
ultima_beam_aim_matrix:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x2746C, 0x14
.globl D_801D7480
D_801D7480:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x27480, 0x4
.globl D_801D7484
D_801D7484:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x27484, 0x4
.globl D_801D7488
D_801D7488:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x27488, 0x4
.globl ultima_beam_targets
ultima_beam_targets:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x2748C, 0x4
.globl ultima_beam_target_center
ultima_beam_target_center:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x27490, 0x2
.globl D_801D7492
D_801D7492:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x27492, 0x2
.globl D_801D7494
D_801D7494:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x27494, 0x4
.globl ultima_beam_packet_buffers
ultima_beam_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x27498, 0x18000
.globl ultima_beam_packet_pointer
ultima_beam_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/CHO_KYU.BIN", 0x3F498, 0x4
