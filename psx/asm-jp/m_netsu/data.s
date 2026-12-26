# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_netsu 801B0DCC heat_wave_textures
.section .data.heat_wave_textures, "aw", @progbits
.globl heat_wave_textures
heat_wave_textures:
    .incbin "orig/psx-jp/MAGIC/NETSU.BIN", 0xDCC, 0x202A4
.globl heat_wave_ball_shell_model
heat_wave_ball_shell_model:
    .incbin "orig/psx-jp/MAGIC/NETSU.BIN", 0x21070, 0x4FAC
.globl heat_wave_dust_cloud_picture_count
heat_wave_dust_cloud_picture_count:
    .incbin "orig/psx-jp/MAGIC/NETSU.BIN", 0x2601C, 0x140
.globl heat_wave_red_level
heat_wave_red_level:
    .incbin "orig/psx-jp/MAGIC/NETSU.BIN", 0x2615C, 0x4
.globl heat_wave_ball_request
heat_wave_ball_request:
    .incbin "orig/psx-jp/MAGIC/NETSU.BIN", 0x26160, 0x4
.globl D_801D6164
D_801D6164:
    .incbin "orig/psx-jp/MAGIC/NETSU.BIN", 0x26164, 0x6
.globl D_801D616A
D_801D616A:
    .incbin "orig/psx-jp/MAGIC/NETSU.BIN", 0x2616A, 0x6
.globl heat_wave_ball_models
heat_wave_ball_models:
    .incbin "orig/psx-jp/MAGIC/NETSU.BIN", 0x26170, 0x2C
.globl D_801D619C
D_801D619C:
    .incbin "orig/psx-jp/MAGIC/NETSU.BIN", 0x2619C, 0x1
.globl D_801D619D
D_801D619D:
    .incbin "orig/psx-jp/MAGIC/NETSU.BIN", 0x2619D, 0x1
.globl D_801D619E
D_801D619E:
    .incbin "orig/psx-jp/MAGIC/NETSU.BIN", 0x2619E, 0x6
.globl heat_wave_ball_light
heat_wave_ball_light:
    .incbin "orig/psx-jp/MAGIC/NETSU.BIN", 0x261A4, 0xC
.globl D_801D61B0
D_801D61B0:
    .incbin "orig/psx-jp/MAGIC/NETSU.BIN", 0x261B0, 0x4
.globl heat_wave_stone_scale
heat_wave_stone_scale:
    .incbin "orig/psx-jp/MAGIC/NETSU.BIN", 0x261B4, 0x1A
.globl D_801D61CE
D_801D61CE:
    .incbin "orig/psx-jp/MAGIC/NETSU.BIN", 0x261CE, 0x6
.globl heat_wave_stone_models
heat_wave_stone_models:
    .incbin "orig/psx-jp/MAGIC/NETSU.BIN", 0x261D4, 0x14
.globl D_801D61E8
D_801D61E8:
    .incbin "orig/psx-jp/MAGIC/NETSU.BIN", 0x261E8, 0x1
.globl D_801D61E9
D_801D61E9:
    .incbin "orig/psx-jp/MAGIC/NETSU.BIN", 0x261E9, 0x1
.globl D_801D61EA
D_801D61EA:
    .incbin "orig/psx-jp/MAGIC/NETSU.BIN", 0x261EA, 0x2
.globl D_801D61EC
D_801D61EC:
    .incbin "orig/psx-jp/MAGIC/NETSU.BIN", 0x261EC, 0xE
.globl D_801D61FA
D_801D61FA:
    .incbin "orig/psx-jp/MAGIC/NETSU.BIN", 0x261FA, 0xA
.globl D_801D6204
D_801D6204:
    .incbin "orig/psx-jp/MAGIC/NETSU.BIN", 0x26204, 0x1
.globl D_801D6205
D_801D6205:
    .incbin "orig/psx-jp/MAGIC/NETSU.BIN", 0x26205, 0x1
.globl D_801D6206
D_801D6206:
    .incbin "orig/psx-jp/MAGIC/NETSU.BIN", 0x26206, 0x6
.globl heat_wave_ball_scale
heat_wave_ball_scale:
    .incbin "orig/psx-jp/MAGIC/NETSU.BIN", 0x2620C, 0x4
.globl D_801D6210
D_801D6210:
    .incbin "orig/psx-jp/MAGIC/NETSU.BIN", 0x26210, 0x4
.globl D_801D6214
D_801D6214:
    .incbin "orig/psx-jp/MAGIC/NETSU.BIN", 0x26214, 0x8
.globl heat_wave_packet_buffers
heat_wave_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/NETSU.BIN", 0x2621C, 0x18000
.globl heat_wave_packet_pointer
heat_wave_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/NETSU.BIN", 0x3E21C, 0x4
.globl heat_wave_targets
heat_wave_targets:
    .incbin "orig/psx-jp/MAGIC/NETSU.BIN", 0x3E220, 0x4
