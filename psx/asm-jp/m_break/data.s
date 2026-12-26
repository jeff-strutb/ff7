# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_break 801B08DC break_textures
.section .data.break_textures, "aw", @progbits
.globl break_textures
break_textures:
    .incbin "orig/psx-jp/MAGIC/BREAK.BIN", 0x8DC, 0x1C9D4
.globl break_whirl_turn
break_whirl_turn:
    .incbin "orig/psx-jp/MAGIC/BREAK.BIN", 0x1D2B0, 0x2
.globl D_801CD2B2
D_801CD2B2:
    .incbin "orig/psx-jp/MAGIC/BREAK.BIN", 0x1D2B2, 0x6
.globl break_whirl_request
break_whirl_request:
    .incbin "orig/psx-jp/MAGIC/BREAK.BIN", 0x1D2B8, 0xA
.globl D_801CD2C2
D_801CD2C2:
    .incbin "orig/psx-jp/MAGIC/BREAK.BIN", 0x1D2C2, 0x6
.globl break_stone_request
break_stone_request:
    .incbin "orig/psx-jp/MAGIC/BREAK.BIN", 0x1D2C8, 0x4
.globl D_801CD2CC
D_801CD2CC:
    .incbin "orig/psx-jp/MAGIC/BREAK.BIN", 0x1D2CC, 0x6
.globl D_801CD2D2
D_801CD2D2:
    .incbin "orig/psx-jp/MAGIC/BREAK.BIN", 0x1D2D2, 0x1A
.globl D_801CD2EC
D_801CD2EC:
    .incbin "orig/psx-jp/MAGIC/BREAK.BIN", 0x1D2EC, 0x8
.globl D_801CD2F4
D_801CD2F4:
    .incbin "orig/psx-jp/MAGIC/BREAK.BIN", 0x1D2F4, 0x4
.globl break_gust_matrix
break_gust_matrix:
    .incbin "orig/psx-jp/MAGIC/BREAK.BIN", 0x1D2F8, 0x10
.globl D_801CD308
D_801CD308:
    .incbin "orig/psx-jp/MAGIC/BREAK.BIN", 0x1D308, 0x4
.globl D_801CD30C
D_801CD30C:
    .incbin "orig/psx-jp/MAGIC/BREAK.BIN", 0x1D30C, 0x8
.globl D_801CD314
D_801CD314:
    .incbin "orig/psx-jp/MAGIC/BREAK.BIN", 0x1D314, 0x4
.globl break_gust_request
break_gust_request:
    .incbin "orig/psx-jp/MAGIC/BREAK.BIN", 0x1D318, 0xA
.globl D_801CD322
D_801CD322:
    .incbin "orig/psx-jp/MAGIC/BREAK.BIN", 0x1D322, 0x6
