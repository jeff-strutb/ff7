# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_kaen 801B0000 D_801B0000
.section .data.D_801B0000, "aw", @progbits
.globl D_801B0000
D_801B0000:
    .incbin "orig/psx-jp/MAGIC/KAEN.BIN", 0x0, 0x10

# @data m_kaen 801B0FE8 kaen_textures
.section .data.kaen_textures, "aw", @progbits
.globl kaen_textures
kaen_textures:
    .incbin "orig/psx-jp/MAGIC/KAEN.BIN", 0xFE8, 0x22EE0
.globl kaen_flame_request
kaen_flame_request:
    .incbin "orig/psx-jp/MAGIC/KAEN.BIN", 0x23EC8, 0x8
.globl D_801D3ED0
D_801D3ED0:
    .incbin "orig/psx-jp/MAGIC/KAEN.BIN", 0x23ED0, 0x4
.globl kaen_flame_animations
kaen_flame_animations:
    .incbin "orig/psx-jp/MAGIC/KAEN.BIN", 0x23ED4, 0x10
.globl D_801D3EE4
D_801D3EE4:
    .incbin "orig/psx-jp/MAGIC/KAEN.BIN", 0x23EE4, 0x1
.globl D_801D3EE5
D_801D3EE5:
    .incbin "orig/psx-jp/MAGIC/KAEN.BIN", 0x23EE5, 0x1
.globl D_801D3EE6
D_801D3EE6:
    .incbin "orig/psx-jp/MAGIC/KAEN.BIN", 0x23EE6, 0x1
.globl D_801D3EE7
D_801D3EE7:
    .incbin "orig/psx-jp/MAGIC/KAEN.BIN", 0x23EE7, 0x1
.globl D_801D3EE8
D_801D3EE8:
    .incbin "orig/psx-jp/MAGIC/KAEN.BIN", 0x23EE8, 0x4
.globl kaen_ball_turn
kaen_ball_turn:
    .incbin "orig/psx-jp/MAGIC/KAEN.BIN", 0x23EEC, 0x8
.globl kaen_ball_model_request
kaen_ball_model_request:
    .incbin "orig/psx-jp/MAGIC/KAEN.BIN", 0x23EF4, 0x10
.globl kaen_ball_glow_request
kaen_ball_glow_request:
    .incbin "orig/psx-jp/MAGIC/KAEN.BIN", 0x23F04, 0xC
.globl kaen_ball_models
kaen_ball_models:
    .incbin "orig/psx-jp/MAGIC/KAEN.BIN", 0x23F10, 0x20
.globl kaen_packet_buffers
kaen_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/KAEN.BIN", 0x23F30, 0x18000
.globl kaen_packet_pointer
kaen_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/KAEN.BIN", 0x3BF30, 0x4
