# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_m_break 801B0AC4 mindblow_data
.section .data.mindblow_data, "aw", @progbits
.globl mindblow_data
mindblow_data:
    .incbin "orig/psx-jp/MAGIC/M_BREAK.BIN", 0xAC4, 0x96C
.globl mindblow_textures
mindblow_textures:
    .incbin "orig/psx-jp/MAGIC/M_BREAK.BIN", 0x1430, 0x44E4
.globl mindblow_ball_matrix
mindblow_ball_matrix:
    .incbin "orig/psx-jp/MAGIC/M_BREAK.BIN", 0x5914, 0x24
.globl D_801B5938
D_801B5938:
    .incbin "orig/psx-jp/MAGIC/M_BREAK.BIN", 0x5938, 0xC
.globl mindblow_inner_ball_turn
mindblow_inner_ball_turn:
    .incbin "orig/psx-jp/MAGIC/M_BREAK.BIN", 0x5944, 0x4
.globl D_801B5948
D_801B5948:
    .incbin "orig/psx-jp/MAGIC/M_BREAK.BIN", 0x5948, 0x4
.globl mindblow_outer_ball_turn
mindblow_outer_ball_turn:
    .incbin "orig/psx-jp/MAGIC/M_BREAK.BIN", 0x594C, 0x4
.globl D_801B5950
D_801B5950:
    .incbin "orig/psx-jp/MAGIC/M_BREAK.BIN", 0x5950, 0x8
.globl mindblow_outer_ball_scale
mindblow_outer_ball_scale:
    .incbin "orig/psx-jp/MAGIC/M_BREAK.BIN", 0x5958, 0x14
.globl D_801B596C
D_801B596C:
    .incbin "orig/psx-jp/MAGIC/M_BREAK.BIN", 0x596C, 0x1
.globl D_801B596D
D_801B596D:
    .incbin "orig/psx-jp/MAGIC/M_BREAK.BIN", 0x596D, 0x1
.globl D_801B596E
D_801B596E:
    .incbin "orig/psx-jp/MAGIC/M_BREAK.BIN", 0x596E, 0x2
.globl D_801B5970
D_801B5970:
    .incbin "orig/psx-jp/MAGIC/M_BREAK.BIN", 0x5970, 0x8
.globl D_801B5978
D_801B5978:
    .incbin "orig/psx-jp/MAGIC/M_BREAK.BIN", 0x5978, 0x1
.globl D_801B5979
D_801B5979:
    .incbin "orig/psx-jp/MAGIC/M_BREAK.BIN", 0x5979, 0x1
.globl D_801B597A
D_801B597A:
    .incbin "orig/psx-jp/MAGIC/M_BREAK.BIN", 0x597A, 0x2
.globl D_801B597C
D_801B597C:
    .incbin "orig/psx-jp/MAGIC/M_BREAK.BIN", 0x597C, 0x4
