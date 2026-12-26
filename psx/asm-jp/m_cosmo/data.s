# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_cosmo 801B1D08 cosmo_textures
.section .data.cosmo_textures, "aw", @progbits
.globl cosmo_textures
cosmo_textures:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x1D08, 0x20694
.globl cosmo_ball_model_1
cosmo_ball_model_1:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2239C, 0x10A4
.globl cosmo_ball_model_2
cosmo_ball_model_2:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x23440, 0x1568
.globl cosmo_wave_still_model
cosmo_wave_still_model:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x249A8, 0x6EC0
.globl cosmo_pillar_still_model
cosmo_pillar_still_model:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2B868, 0x290
.globl cosmo_burst_frames
cosmo_burst_frames:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2BAF8, 0xC4
.globl cosmo_battle_data
cosmo_battle_data:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2BBBC, 0xCE0
.globl cosmo_screen_red
cosmo_screen_red:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2C89C, 0x2
.globl cosmo_screen_green
cosmo_screen_green:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2C89E, 0x2
.globl cosmo_screen_blue
cosmo_screen_blue:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2C8A0, 0xC
.globl D_801DC8AC
D_801DC8AC:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2C8AC, 0x8
.globl D_801DC8B4
D_801DC8B4:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2C8B4, 0x1
.globl D_801DC8B5
D_801DC8B5:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2C8B5, 0x1
.globl D_801DC8B6
D_801DC8B6:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2C8B6, 0x2
.globl D_801DC8B8
D_801DC8B8:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2C8B8, 0x4
.globl cosmo_rock_request
cosmo_rock_request:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2C8BC, 0x10
.globl cosmo_rock_models
cosmo_rock_models:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2C8CC, 0x10
.globl cosmo_flash_turn
cosmo_flash_turn:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2C8DC, 0x12
.globl D_801DC8EE
D_801DC8EE:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2C8EE, 0x6
.globl cosmo_ring_turn
cosmo_ring_turn:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2C8F4, 0x12
.globl D_801DC906
D_801DC906:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2C906, 0x6
.globl cosmo_wave_brightness
cosmo_wave_brightness:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2C90C, 0xE
.globl D_801DC91A
D_801DC91A:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2C91A, 0x6
.globl cosmo_wave_turn
cosmo_wave_turn:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2C920, 0x8
.globl cosmo_wave_models
cosmo_wave_models:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2C928, 0x2A
.globl D_801DC952
D_801DC952:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2C952, 0x6
.globl cosmo_pillar_turn
cosmo_pillar_turn:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2C958, 0x8
.globl cosmo_pillar_models
cosmo_pillar_models:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2C960, 0x20
.globl cosmo_ray_request
cosmo_ray_request:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2C980, 0x10
.globl cosmo_ray_scale
cosmo_ray_scale:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2C990, 0x10
.globl cosmo_ray_turn
cosmo_ray_turn:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2C9A0, 0x8
.globl cosmo_ball_request
cosmo_ball_request:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2C9A8, 0x18
.globl D_801DC9C0
D_801DC9C0:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2C9C0, 0x4
.globl cosmo_ball_turn
cosmo_ball_turn:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2C9C4, 0x8
.globl cosmo_ball_size
cosmo_ball_size:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2C9CC, 0x4
.globl cosmo_light_request
cosmo_light_request:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2C9D0, 0xC
.globl cosmo_lights_size
cosmo_lights_size:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2C9DC, 0x4
.globl cosmo_stars_request
cosmo_stars_request:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2C9E0, 0xA
.globl D_801DC9EA
D_801DC9EA:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2C9EA, 0x14
.globl D_801DC9FE
D_801DC9FE:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2C9FE, 0x6
.globl cosmo_stars_outer_scale
cosmo_stars_outer_scale:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2CA04, 0x10
.globl cosmo_stars_brightness
cosmo_stars_brightness:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2CA14, 0x4
.globl cosmo_aim_matrix
cosmo_aim_matrix:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2CA18, 0x20
.globl cosmo_targets
cosmo_targets:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2CA38, 0x4
.globl cosmo_targets_center
cosmo_targets_center:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2CA3C, 0x2
.globl D_801DCA3E
D_801DCA3E:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2CA3E, 0x2
.globl D_801DCA40
D_801DCA40:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2CA40, 0x4
.globl cosmo_packet_buffers
cosmo_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x2CA44, 0x18000
.globl cosmo_packet_pointer
cosmo_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/COSMO.BIN", 0x44A44, 0x4
