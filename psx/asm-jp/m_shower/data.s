# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_shower 801B0DC4 poison_shower_textures
.section .data.poison_shower_textures, "aw", @progbits
.globl poison_shower_textures
poison_shower_textures:
    .incbin "orig/psx-jp/MAGIC/SHOWER.BIN", 0xDC4, 0x12278
.globl poison_shower_bubble_frames
poison_shower_bubble_frames:
    .incbin "orig/psx-jp/MAGIC/SHOWER.BIN", 0x1303C, 0x3BC
.globl D_801C33F8
D_801C33F8:
    .incbin "orig/psx-jp/MAGIC/SHOWER.BIN", 0x133F8, 0x4
.globl poison_shower_splash_animations
poison_shower_splash_animations:
    .incbin "orig/psx-jp/MAGIC/SHOWER.BIN", 0x133FC, 0x8
.globl poison_shower_drop_request
poison_shower_drop_request:
    .incbin "orig/psx-jp/MAGIC/SHOWER.BIN", 0x13404, 0x4
.globl D_801C3408
D_801C3408:
    .incbin "orig/psx-jp/MAGIC/SHOWER.BIN", 0x13408, 0x12
.globl D_801C341A
D_801C341A:
    .incbin "orig/psx-jp/MAGIC/SHOWER.BIN", 0x1341A, 0x6
.globl poison_shower_light_turn
poison_shower_light_turn:
    .incbin "orig/psx-jp/MAGIC/SHOWER.BIN", 0x13420, 0x10
.globl D_801C3430
D_801C3430:
    .incbin "orig/psx-jp/MAGIC/SHOWER.BIN", 0x13430, 0x4
.globl poison_shower_second_bubble_request
poison_shower_second_bubble_request:
    .incbin "orig/psx-jp/MAGIC/SHOWER.BIN", 0x13434, 0x20
.globl poison_shower_packet_buffers
poison_shower_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/SHOWER.BIN", 0x13454, 0x18000
.globl poison_shower_packets
poison_shower_packets:
    .incbin "orig/psx-jp/MAGIC/SHOWER.BIN", 0x2B454, 0x4
