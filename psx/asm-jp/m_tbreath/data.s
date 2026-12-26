# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_tbreath 801B1934 electric_blast_textures
.section .data.electric_blast_textures, "aw", @progbits
.globl electric_blast_textures
electric_blast_textures:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x1934, 0x20180
.globl electric_blast_upper_ring_model
electric_blast_upper_ring_model:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x21AB4, 0x1F4
.globl electric_blast_ground_ring_model
electric_blast_ground_ring_model:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x21CA8, 0x1F4
.globl electric_blast_ball_shell_model
electric_blast_ball_shell_model:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x21E9C, 0x45FC
.globl electric_blast_dome_model_1
electric_blast_dome_model_1:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x26498, 0x2A4
.globl electric_blast_dome_model_2
electric_blast_dome_model_2:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x2673C, 0x288
.globl electric_blast_dust_frames
electric_blast_dust_frames:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x269C4, 0x798
.globl electric_blast_packet_buffers
electric_blast_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x2715C, 0x4
    .word electric_blast_textures
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x27164, 0x8
.globl D_801D716C
D_801D716C:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x2716C, 0x4
.globl electric_blast_bolt_animations
electric_blast_bolt_animations:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x27170, 0x8
.globl electric_blast_blue
electric_blast_blue:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x27178, 0xE
.globl D_801D7186
D_801D7186:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x27186, 0x6
.globl electric_blast_dome_light_request
electric_blast_dome_light_request:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x2718C, 0x14
.globl D_801D71A0
D_801D71A0:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x271A0, 0x4
.globl electric_blast_lightning_animations
electric_blast_lightning_animations:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x271A4, 0x8
.globl electric_blast_lightning_pictures
electric_blast_lightning_pictures:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x271AC, 0x38
.globl electric_blast_ball_request
electric_blast_ball_request:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x271E4, 0x4
.globl D_801D71E8
D_801D71E8:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x271E8, 0x6
.globl D_801D71EE
D_801D71EE:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x271EE, 0x6
.globl electric_blast_ball_models
electric_blast_ball_models:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x271F4, 0x24
.globl D_801D7218
D_801D7218:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x27218, 0x1
.globl D_801D7219
D_801D7219:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x27219, 0x1
.globl D_801D721A
D_801D721A:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x2721A, 0x6
.globl electric_blast_bolt_turns
electric_blast_bolt_turns:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x27220, 0x18
.globl electric_blast_ball_brightness
electric_blast_ball_brightness:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x27238, 0xC
.globl D_801D7244
D_801D7244:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x27244, 0xE
.globl D_801D7252
D_801D7252:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x27252, 0x6
.globl electric_blast_stone_models
electric_blast_stone_models:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x27258, 0x14
.globl D_801D726C
D_801D726C:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x2726C, 0x1
.globl D_801D726D
D_801D726D:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x2726D, 0x1
.globl D_801D726E
D_801D726E:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x2726E, 0x2
.globl D_801D7270
D_801D7270:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x27270, 0x4
    .word electric_blast_upper_ring_model
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x27278, 0x6
.globl D_801D727E
D_801D727E:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x2727E, 0x6
.globl electric_blast_ring_turn
electric_blast_ring_turn:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x27284, 0x2
.globl D_801D7286
D_801D7286:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x27286, 0x2
.globl D_801D7288
D_801D7288:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x27288, 0x4
.globl electric_blast_dome_brightness
electric_blast_dome_brightness:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x2728C, 0x4
.globl electric_blast_dome_scale
electric_blast_dome_scale:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x27290, 0x4
.globl D_801D7294
D_801D7294:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x27294, 0x4
.globl D_801D7298
D_801D7298:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x27298, 0x8
.globl electric_blast_ball_scale
electric_blast_ball_scale:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x272A0, 0x4
.globl D_801D72A4
D_801D72A4:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x272A4, 0x4
.globl D_801D72A8
D_801D72A8:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x272A8, 0x8
.globl electric_blast_stone_scale
electric_blast_stone_scale:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x272B0, 0x4
.globl D_801D72B4
D_801D72B4:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x272B4, 0x4
.globl D_801D72B8
D_801D72B8:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x272B8, 0x8
.globl electric_blast_ring_scale
electric_blast_ring_scale:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x272C0, 0x4
.globl D_801D72C4
D_801D72C4:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x272C4, 0x4
.globl D_801D72C8
D_801D72C8:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x272C8, 0x10008
.globl electric_blast_packet_pointer
electric_blast_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x372D0, 0x4
.globl electric_blast_targets
electric_blast_targets:
    .incbin "orig/psx-jp/MAGIC/TBREATH.BIN", 0x372D4, 0x4
