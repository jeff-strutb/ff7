# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_hvshot 801B10AC big_shot_movements
.section .data.big_shot_movements, "aw", @progbits
.globl big_shot_movements
big_shot_movements:
    .incbin "orig/psx-jp/MAGIC/HVSHOT.BIN", 0x10AC, 0x96C
.globl big_shot_textures
big_shot_textures:
    .incbin "orig/psx-jp/MAGIC/HVSHOT.BIN", 0x1A18, 0x389C
.globl big_shot_ball_matrix
big_shot_ball_matrix:
    .incbin "orig/psx-jp/MAGIC/HVSHOT.BIN", 0x52B4, 0x24
.globl D_801B52D8
D_801B52D8:
    .incbin "orig/psx-jp/MAGIC/HVSHOT.BIN", 0x52D8, 0xC
.globl big_shot_ball_turn
big_shot_ball_turn:
    .incbin "orig/psx-jp/MAGIC/HVSHOT.BIN", 0x52E4, 0x4
.globl D_801B52E8
D_801B52E8:
    .incbin "orig/psx-jp/MAGIC/HVSHOT.BIN", 0x52E8, 0x4
.globl big_shot_ball_light_turn
big_shot_ball_light_turn:
    .incbin "orig/psx-jp/MAGIC/HVSHOT.BIN", 0x52EC, 0x4
.globl D_801B52F0
D_801B52F0:
    .incbin "orig/psx-jp/MAGIC/HVSHOT.BIN", 0x52F0, 0x8
.globl big_shot_ball_light_scale
big_shot_ball_light_scale:
    .incbin "orig/psx-jp/MAGIC/HVSHOT.BIN", 0x52F8, 0x10
.globl big_shot_charge_spark_requests
big_shot_charge_spark_requests:
    .incbin "orig/psx-jp/MAGIC/HVSHOT.BIN", 0x5308, 0x8
.globl D_801B5310
D_801B5310:
    .incbin "orig/psx-jp/MAGIC/HVSHOT.BIN", 0x5310, 0x28
.globl big_shot_fragment_requests
big_shot_fragment_requests:
    .incbin "orig/psx-jp/MAGIC/HVSHOT.BIN", 0x5338, 0x8
.globl D_801B5340
D_801B5340:
    .incbin "orig/psx-jp/MAGIC/HVSHOT.BIN", 0x5340, 0x3
.globl D_801B5343
D_801B5343:
    .incbin "orig/psx-jp/MAGIC/HVSHOT.BIN", 0x5343, 0x25
.globl big_shot_spark_requests
big_shot_spark_requests:
    .incbin "orig/psx-jp/MAGIC/HVSHOT.BIN", 0x5368, 0x8
.globl D_801B5370
D_801B5370:
    .incbin "orig/psx-jp/MAGIC/HVSHOT.BIN", 0x5370, 0x28
