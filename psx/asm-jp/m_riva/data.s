# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_riva 801B3268 leviathan_textures
.section .data.leviathan_textures, "aw", @progbits
.globl leviathan_textures
leviathan_textures:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x3268, 0x180C0
.globl leviathan_ball_point_bytes
leviathan_ball_point_bytes:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x1B328, 0x4
.globl leviathan_ball_points
leviathan_ball_points:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x1B32C, 0x6608
.globl leviathan_tidal_wave_points
leviathan_tidal_wave_points:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x21934, 0xB844
.globl leviathan_tidal_wave_shapes
leviathan_tidal_wave_shapes:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x2D178, 0x20
.globl leviathan_splash_frames
leviathan_splash_frames:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x2D198, 0xC4
.globl leviathan_tidal_wave_steps
leviathan_tidal_wave_steps:
    .word leviathan_textures
.globl leviathan_burst_drops
leviathan_burst_drops:
    .word leviathan_textures
.globl leviathan_turn
leviathan_turn:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x2D264, 0x2
.globl D_801DD266
D_801DD266:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x2D266, 0x6
.globl leviathan_battle_data
leviathan_battle_data:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x2D26C, 0x16110
.globl leviathan_camera_script
leviathan_camera_script:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x4337C, 0xC8
.globl leviathan_other_camera_script
leviathan_other_camera_script:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x43444, 0xD4
.globl leviathan_billboard_matrix
leviathan_billboard_matrix:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x43518, 0x8
.globl D_801F3520
D_801F3520:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x43520, 0x8
.globl D_801F3528
D_801F3528:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x43528, 0x8
.globl D_801F3530
D_801F3530:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x43530, 0x4
.globl D_801F3534
D_801F3534:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x43534, 0x4
.globl leviathan_ball_turn
leviathan_ball_turn:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x43538, 0x2
.globl D_801F353A
D_801F353A:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x4353A, 0x2
.globl D_801F353C
D_801F353C:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x4353C, 0x4
.globl leviathan_ball_other_turn
leviathan_ball_other_turn:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x43540, 0x2
.globl D_801F3542
D_801F3542:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x43542, 0x2
.globl D_801F3544
D_801F3544:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x43544, 0x4
    .word leviathan_ball_point_bytes
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x4354C, 0x6
.globl D_801F3552
D_801F3552:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x43552, 0x6
    .word leviathan_ball_point_bytes
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x4355C, 0x6
.globl D_801F3562
D_801F3562:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x43562, 0xA
.globl leviathan_gathering_drop_request
leviathan_gathering_drop_request:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x4356C, 0x8
.globl D_801F3574
D_801F3574:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x43574, 0x8
.globl leviathan_gathering_drop_matrix
leviathan_gathering_drop_matrix:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x4357C, 0x8
.globl D_801F3584
D_801F3584:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x43584, 0x18
.globl leviathan_burst_drop_request
leviathan_burst_drop_request:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x4359C, 0x10
.globl leviathan_burst_drop_matrix
leviathan_burst_drop_matrix:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x435AC, 0x8
.globl D_801F35B4
D_801F35B4:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x435B4, 0x18
.globl leviathan_pulsing_model_request
leviathan_pulsing_model_request:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x435CC, 0x4
.globl D_801F35D0
D_801F35D0:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x435D0, 0x6
.globl D_801F35D6
D_801F35D6:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x435D6, 0x6
.globl leviathan_pulsing_model_matrix
leviathan_pulsing_model_matrix:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x435DC, 0x8
.globl D_801F35E4
D_801F35E4:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x435E4, 0x8
.globl D_801F35EC
D_801F35EC:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x435EC, 0x10
.globl leviathan_turning_wave_request
leviathan_turning_wave_request:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x435FC, 0x10
.globl leviathan_standing_wave_request
leviathan_standing_wave_request:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x4360C, 0x10
.globl leviathan_turning_wave_turn
leviathan_turning_wave_turn:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x4361C, 0x8
.globl leviathan_standing_wave_turn
leviathan_standing_wave_turn:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x43624, 0x8
.globl leviathan_rising_wave_middle
leviathan_rising_wave_middle:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x4362C, 0x8
.globl leviathan_tidal_wave_request
leviathan_tidal_wave_request:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x43634, 0x4
.globl D_801F3638
D_801F3638:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x43638, 0x6
.globl D_801F363E
D_801F363E:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x4363E, 0x6
.globl leviathan_tidal_wave_turn
leviathan_tidal_wave_turn:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x43644, 0x20
.globl D_801F3664
D_801F3664:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x43664, 0x4
.globl leviathan_drop_turn
leviathan_drop_turn:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x43668, 0x8
.globl leviathan_drop_offset
leviathan_drop_offset:
    .incbin "orig/psx-jp/MAGIC/RIVA.BIN", 0x43670, 0x8
