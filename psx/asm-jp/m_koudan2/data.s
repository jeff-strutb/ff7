# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_koudan2 801B106C koudan2_textures
.section .data.koudan2_textures, "aw", @progbits
.globl koudan2_textures
koudan2_textures:
    .incbin "orig/psx-jp/MAGIC/KOUDAN2.BIN", 0x106C, 0x1A4F4
.globl koudan2_ball_head
koudan2_ball_head:
    .incbin "orig/psx-jp/MAGIC/KOUDAN2.BIN", 0x1B560, 0x20
.globl koudan2_ball_swinging
koudan2_ball_swinging:
    .incbin "orig/psx-jp/MAGIC/KOUDAN2.BIN", 0x1B580, 0x20
.globl koudan2_ball_second_core
koudan2_ball_second_core:
    .incbin "orig/psx-jp/MAGIC/KOUDAN2.BIN", 0x1B5A0, 0x20
.globl koudan2_ball_second_shell
koudan2_ball_second_shell:
    .incbin "orig/psx-jp/MAGIC/KOUDAN2.BIN", 0x1B5C0, 0x5C
.globl koudan2_ball_tail_first
koudan2_ball_tail_first:
    .incbin "orig/psx-jp/MAGIC/KOUDAN2.BIN", 0x1B61C, 0x20
.globl koudan2_ball_tail_second
koudan2_ball_tail_second:
    .incbin "orig/psx-jp/MAGIC/KOUDAN2.BIN", 0x1B63C, 0x20
.globl koudan2_ball_tail_third
koudan2_ball_tail_third:
    .incbin "orig/psx-jp/MAGIC/KOUDAN2.BIN", 0x1B65C, 0x20
.globl koudan2_ball_tail_fourth
koudan2_ball_tail_fourth:
    .incbin "orig/psx-jp/MAGIC/KOUDAN2.BIN", 0x1B67C, 0x20
.globl koudan2_ball_tail_fifth
koudan2_ball_tail_fifth:
    .incbin "orig/psx-jp/MAGIC/KOUDAN2.BIN", 0x1B69C, 0x20
.globl koudan2_ball_tail_sixth
koudan2_ball_tail_sixth:
    .incbin "orig/psx-jp/MAGIC/KOUDAN2.BIN", 0x1B6BC, 0x20
.globl koudan2_ball_tail_seventh
koudan2_ball_tail_seventh:
    .incbin "orig/psx-jp/MAGIC/KOUDAN2.BIN", 0x1B6DC, 0x20
.globl koudan2_ball_tail_eighth
koudan2_ball_tail_eighth:
    .incbin "orig/psx-jp/MAGIC/KOUDAN2.BIN", 0x1B6FC, 0x20
.globl koudan2_ball_tail_ninth
koudan2_ball_tail_ninth:
    .incbin "orig/psx-jp/MAGIC/KOUDAN2.BIN", 0x1B71C, 0x20
.globl koudan2_ball_tail_unused
koudan2_ball_tail_unused:
    .incbin "orig/psx-jp/MAGIC/KOUDAN2.BIN", 0x1B73C, 0x2D8
.globl D_801CBA14
D_801CBA14:
    .incbin "orig/psx-jp/MAGIC/KOUDAN2.BIN", 0x1BA14, 0x1
.globl D_801CBA15
D_801CBA15:
    .incbin "orig/psx-jp/MAGIC/KOUDAN2.BIN", 0x1BA15, 0x1
.globl D_801CBA16
D_801CBA16:
    .incbin "orig/psx-jp/MAGIC/KOUDAN2.BIN", 0x1BA16, 0x2
.globl D_801CBA18
D_801CBA18:
    .incbin "orig/psx-jp/MAGIC/KOUDAN2.BIN", 0x1BA18, 0xC
.globl D_801CBA24
D_801CBA24:
    .incbin "orig/psx-jp/MAGIC/KOUDAN2.BIN", 0x1BA24, 0x4
.globl koudan2_spark_animations
koudan2_spark_animations:
    .incbin "orig/psx-jp/MAGIC/KOUDAN2.BIN", 0x1BA28, 0xC
.globl koudan2_ball_request
koudan2_ball_request:
    .incbin "orig/psx-jp/MAGIC/KOUDAN2.BIN", 0x1BA34, 0x16
.globl D_801CBA4A
D_801CBA4A:
    .incbin "orig/psx-jp/MAGIC/KOUDAN2.BIN", 0x1BA4A, 0x6
.globl koudan2_flash_turn
koudan2_flash_turn:
    .incbin "orig/psx-jp/MAGIC/KOUDAN2.BIN", 0x1BA50, 0x1C
.globl koudan2_packet_buffers
koudan2_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/KOUDAN2.BIN", 0x1BA6C, 0x18000
.globl koudan2_packet_pointer
koudan2_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/KOUDAN2.BIN", 0x33A6C, 0x4
