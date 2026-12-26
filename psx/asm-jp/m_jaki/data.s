# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_jaki 801B0C2C seal_evil_next_matrix
.section .data.seal_evil_next_matrix, "aw", @progbits
.globl seal_evil_next_matrix
seal_evil_next_matrix:
    .incbin "orig/psx-jp/MAGIC/JAKI.BIN", 0xC2C, 0x4
.globl seal_evil_textures
seal_evil_textures:
    .incbin "orig/psx-jp/MAGIC/JAKI.BIN", 0xC30, 0xBF8
.globl seal_evil_movements
seal_evil_movements:
    .incbin "orig/psx-jp/MAGIC/JAKI.BIN", 0x1828, 0xC00
.globl D_801B2428
D_801B2428:
    .incbin "orig/psx-jp/MAGIC/JAKI.BIN", 0x2428, 0x1
.globl D_801B2429
D_801B2429:
    .incbin "orig/psx-jp/MAGIC/JAKI.BIN", 0x2429, 0x1
.globl D_801B242A
D_801B242A:
    .incbin "orig/psx-jp/MAGIC/JAKI.BIN", 0x242A, 0x2
.globl D_801B242C
D_801B242C:
    .incbin "orig/psx-jp/MAGIC/JAKI.BIN", 0x242C, 0x4
.globl seal_evil_streak_request
seal_evil_streak_request:
    .incbin "orig/psx-jp/MAGIC/JAKI.BIN", 0x2430, 0x4
.globl D_801B2434
D_801B2434:
    .incbin "orig/psx-jp/MAGIC/JAKI.BIN", 0x2434, 0x1
.globl D_801B2435
D_801B2435:
    .incbin "orig/psx-jp/MAGIC/JAKI.BIN", 0x2435, 0x1
.globl D_801B2436
D_801B2436:
    .incbin "orig/psx-jp/MAGIC/JAKI.BIN", 0x2436, 0x6
.globl seal_evil_streak_turn
seal_evil_streak_turn:
    .incbin "orig/psx-jp/MAGIC/JAKI.BIN", 0x243C, 0x44
