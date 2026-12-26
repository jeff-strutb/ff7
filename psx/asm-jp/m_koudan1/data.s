# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_koudan1 801B0B6C koudan1_textures
.section .data.koudan1_textures, "aw", @progbits
.globl koudan1_textures
koudan1_textures:
    .incbin "orig/psx-jp/MAGIC/KOUDAN1.BIN", 0xB6C, 0x1A414
.globl koudan1_ball_head
koudan1_ball_head:
    .incbin "orig/psx-jp/MAGIC/KOUDAN1.BIN", 0x1AF80, 0x20
.globl koudan1_ball_swinging
koudan1_ball_swinging:
    .incbin "orig/psx-jp/MAGIC/KOUDAN1.BIN", 0x1AFA0, 0x20
.globl koudan1_ball_second_core
koudan1_ball_second_core:
    .incbin "orig/psx-jp/MAGIC/KOUDAN1.BIN", 0x1AFC0, 0x20
.globl koudan1_ball_second_shell
koudan1_ball_second_shell:
    .incbin "orig/psx-jp/MAGIC/KOUDAN1.BIN", 0x1AFE0, 0x5C
.globl koudan1_ball_tail_first
koudan1_ball_tail_first:
    .incbin "orig/psx-jp/MAGIC/KOUDAN1.BIN", 0x1B03C, 0x20
.globl koudan1_ball_tail_second
koudan1_ball_tail_second:
    .incbin "orig/psx-jp/MAGIC/KOUDAN1.BIN", 0x1B05C, 0x20
.globl koudan1_ball_tail_third
koudan1_ball_tail_third:
    .incbin "orig/psx-jp/MAGIC/KOUDAN1.BIN", 0x1B07C, 0x20
.globl koudan1_ball_tail_fourth
koudan1_ball_tail_fourth:
    .incbin "orig/psx-jp/MAGIC/KOUDAN1.BIN", 0x1B09C, 0x20
.globl koudan1_ball_tail_fifth
koudan1_ball_tail_fifth:
    .incbin "orig/psx-jp/MAGIC/KOUDAN1.BIN", 0x1B0BC, 0x20
.globl koudan1_ball_tail_sixth
koudan1_ball_tail_sixth:
    .incbin "orig/psx-jp/MAGIC/KOUDAN1.BIN", 0x1B0DC, 0x20
.globl koudan1_ball_tail_seventh
koudan1_ball_tail_seventh:
    .incbin "orig/psx-jp/MAGIC/KOUDAN1.BIN", 0x1B0FC, 0x20
.globl koudan1_ball_tail_eighth
koudan1_ball_tail_eighth:
    .incbin "orig/psx-jp/MAGIC/KOUDAN1.BIN", 0x1B11C, 0x20
.globl koudan1_ball_tail_ninth
koudan1_ball_tail_ninth:
    .incbin "orig/psx-jp/MAGIC/KOUDAN1.BIN", 0x1B13C, 0x20
.globl koudan1_ball_tail_unused
koudan1_ball_tail_unused:
    .incbin "orig/psx-jp/MAGIC/KOUDAN1.BIN", 0x1B15C, 0x22C
.globl D_801CB388
D_801CB388:
    .incbin "orig/psx-jp/MAGIC/KOUDAN1.BIN", 0x1B388, 0x4
.globl koudan1_spark_animations
koudan1_spark_animations:
    .incbin "orig/psx-jp/MAGIC/KOUDAN1.BIN", 0x1B38C, 0xC
.globl koudan1_ball_request
koudan1_ball_request:
    .incbin "orig/psx-jp/MAGIC/KOUDAN1.BIN", 0x1B398, 0x16
.globl D_801CB3AE
D_801CB3AE:
    .incbin "orig/psx-jp/MAGIC/KOUDAN1.BIN", 0x1B3AE, 0x6
.globl koudan1_flash_turn
koudan1_flash_turn:
    .incbin "orig/psx-jp/MAGIC/KOUDAN1.BIN", 0x1B3B4, 0x1C
.globl koudan1_packet_buffers
koudan1_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/KOUDAN1.BIN", 0x1B3D0, 0x18000
.globl koudan1_packet_pointer
koudan1_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/KOUDAN1.BIN", 0x333D0, 0x4
.globl koudan1_running_targets
koudan1_running_targets:
    .incbin "orig/psx-jp/MAGIC/KOUDAN1.BIN", 0x333D4, 0x4
