# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_to_seki 801B1ADC rock_toss_textures
.section .data.rock_toss_textures, "aw", @progbits
.globl rock_toss_textures
rock_toss_textures:
    .incbin "orig/psx-jp/MAGIC/TO_SEKI.BIN", 0x1ADC, 0x8218
.globl D_801B9CF4
D_801B9CF4:
    .incbin "orig/psx-jp/MAGIC/TO_SEKI.BIN", 0x9CF4, 0xCC
.globl D_801B9DC0
D_801B9DC0:
    .incbin "orig/psx-jp/MAGIC/TO_SEKI.BIN", 0x9DC0, 0x4
.globl rock_toss_rock_request
rock_toss_rock_request:
    .incbin "orig/psx-jp/MAGIC/TO_SEKI.BIN", 0x9DC4, 0x4
.globl D_801B9DC8
D_801B9DC8:
    .incbin "orig/psx-jp/MAGIC/TO_SEKI.BIN", 0x9DC8, 0x6
.globl D_801B9DCE
D_801B9DCE:
    .incbin "orig/psx-jp/MAGIC/TO_SEKI.BIN", 0x9DCE, 0x6
.globl rock_toss_rock_scale
rock_toss_rock_scale:
    .incbin "orig/psx-jp/MAGIC/TO_SEKI.BIN", 0x9DD4, 0x10
.globl rock_toss_rock_turn
rock_toss_rock_turn:
    .incbin "orig/psx-jp/MAGIC/TO_SEKI.BIN", 0x9DE4, 0x8
.globl rock_toss_piece_turn
rock_toss_piece_turn:
    .incbin "orig/psx-jp/MAGIC/TO_SEKI.BIN", 0x9DEC, 0x8
.globl rock_toss_piece_places
rock_toss_piece_places:
    .incbin "orig/psx-jp/MAGIC/TO_SEKI.BIN", 0x9DF4, 0x2
.globl D_801B9DF6
D_801B9DF6:
    .incbin "orig/psx-jp/MAGIC/TO_SEKI.BIN", 0x9DF6, 0x2
.globl D_801B9DF8
D_801B9DF8:
    .incbin "orig/psx-jp/MAGIC/TO_SEKI.BIN", 0x9DF8, 0x9C
.globl rock_toss_piece_steps
rock_toss_piece_steps:
    .incbin "orig/psx-jp/MAGIC/TO_SEKI.BIN", 0x9E94, 0x2
.globl D_801B9E96
D_801B9E96:
    .incbin "orig/psx-jp/MAGIC/TO_SEKI.BIN", 0x9E96, 0x2
.globl D_801B9E98
D_801B9E98:
    .incbin "orig/psx-jp/MAGIC/TO_SEKI.BIN", 0x9E98, 0x9C
.globl rock_toss_packet_buffers
rock_toss_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/TO_SEKI.BIN", 0x9F34, 0x8000
.globl rock_toss_packet_pointer
rock_toss_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/TO_SEKI.BIN", 0x11F34, 0x4
