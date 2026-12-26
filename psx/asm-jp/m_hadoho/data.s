# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_hadoho 801B1B40 cannon_textures
.section .data.cannon_textures, "aw", @progbits
.globl cannon_textures
cannon_textures:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x1B40, 0x20100
.globl cannon_beam_model_1
cannon_beam_model_1:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x21C40, 0x604
.globl cannon_beam_model_2
cannon_beam_model_2:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x22244, 0x604
.globl cannon_ball_model_1
cannon_ball_model_1:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x22848, 0xFA4
.globl cannon_ball_model_2
cannon_ball_model_2:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x237EC, 0xFA4
.globl cannon_ball_model_3
cannon_ball_model_3:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x24790, 0x9E4
.globl D_801D5174
D_801D5174:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x25174, 0x238
.globl D_801D53AC
D_801D53AC:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x253AC, 0x184
.globl cannon_screen_glow
cannon_screen_glow:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x25530, 0xC
.globl D_801D553C
D_801D553C:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x2553C, 0x8
.globl D_801D5544
D_801D5544:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x25544, 0x1
.globl D_801D5545
D_801D5545:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x25545, 0x1
.globl D_801D5546
D_801D5546:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x25546, 0x1
.globl D_801D5547
D_801D5547:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x25547, 0x1
.globl D_801D5548
D_801D5548:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x25548, 0x4
.globl cannon_rock_scale
cannon_rock_scale:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x2554C, 0x1A
.globl D_801D5566
D_801D5566:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x25566, 0x6
.globl cannon_rock_models
cannon_rock_models:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x2556C, 0x10
.globl cannon_flash_turn
cannon_flash_turn:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x2557C, 0x12
.globl D_801D558E
D_801D558E:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x2558E, 0x6
.globl cannon_trail_ring_turn
cannon_trail_ring_turn:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x25594, 0x12
.globl D_801D55A6
D_801D55A6:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x255A6, 0xE
.globl D_801D55B4
D_801D55B4:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x255B4, 0xC
.globl D_801D55C0
D_801D55C0:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x255C0, 0x4
.globl cannon_beam_brightness
cannon_beam_brightness:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x255C4, 0xE
.globl D_801D55D2
D_801D55D2:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x255D2, 0x6
.globl cannon_beam_turn
cannon_beam_turn:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x255D8, 0x8
.globl cannon_ball_brightness
cannon_ball_brightness:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x255E0, 0x4
.globl cannon_ball_scale
cannon_ball_scale:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x255E4, 0x1A
.globl D_801D55FE
D_801D55FE:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x255FE, 0xA
.globl D_801D5608
D_801D5608:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x25608, 0x1
.globl D_801D5609
D_801D5609:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x25609, 0x1
.globl D_801D560A
D_801D560A:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x2560A, 0x2
.globl D_801D560C
D_801D560C:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x2560C, 0x4
.globl cannon_ball_turn
cannon_ball_turn:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x25610, 0x8
.globl cannon_fragment_angle
cannon_fragment_angle:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x25618, 0x4
.globl cannon_aim_matrix
cannon_aim_matrix:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x2561C, 0x20
.globl cannon_targets
cannon_targets:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x2563C, 0x4
.globl cannon_target_center
cannon_target_center:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x25640, 0x2
.globl D_801D5642
D_801D5642:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x25642, 0x2
.globl D_801D5644
D_801D5644:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x25644, 0x4
.globl cannon_packet_buffers
cannon_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x25648, 0x18000
.globl cannon_packet_pointer
cannon_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/HADOHO.BIN", 0x3D648, 0x4
