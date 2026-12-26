# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_mizu 801B0B54 mizu_textures
.section .data.mizu_textures, "aw", @progbits
.globl mizu_textures
mizu_textures:
    .incbin "orig/psx-jp/MAGIC/MIZU.BIN", 0xB54, 0x11D14
.globl D_801C2868
D_801C2868:
    .incbin "orig/psx-jp/MAGIC/MIZU.BIN", 0x12868, 0x1
.globl D_801C2869
D_801C2869:
    .incbin "orig/psx-jp/MAGIC/MIZU.BIN", 0x12869, 0x1
.globl D_801C286A
D_801C286A:
    .incbin "orig/psx-jp/MAGIC/MIZU.BIN", 0x1286A, 0x2
.globl D_801C286C
D_801C286C:
    .incbin "orig/psx-jp/MAGIC/MIZU.BIN", 0x1286C, 0x4
.globl mizu_splash_animations
mizu_splash_animations:
    .incbin "orig/psx-jp/MAGIC/MIZU.BIN", 0x12870, 0x8
.globl mizu_jet_request
mizu_jet_request:
    .incbin "orig/psx-jp/MAGIC/MIZU.BIN", 0x12878, 0x14
.globl D_801C288C
D_801C288C:
    .incbin "orig/psx-jp/MAGIC/MIZU.BIN", 0x1288C, 0x4
.globl D_801C2890
D_801C2890:
    .incbin "orig/psx-jp/MAGIC/MIZU.BIN", 0x12890, 0x8
.globl mizu_jet_turn
mizu_jet_turn:
    .incbin "orig/psx-jp/MAGIC/MIZU.BIN", 0x12898, 0x8
.globl mizu_jet_quarters
mizu_jet_quarters:
    .incbin "orig/psx-jp/MAGIC/MIZU.BIN", 0x128A0, 0x4
.globl mizu_packet_buffers
mizu_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/MIZU.BIN", 0x128A4, 0x18000
.globl mizu_packet_pointer
mizu_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/MIZU.BIN", 0x2A8A4, 0x4
