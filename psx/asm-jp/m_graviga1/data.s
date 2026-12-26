# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_graviga1 801B14F4 demi_3_textures
.section .data.demi_3_textures, "aw", @progbits
.globl demi_3_textures
demi_3_textures:
    .incbin "orig/psx-jp/MAGIC/GRAVIGA1.BIN", 0x14F4, 0x20290
.globl D_801D1784
D_801D1784:
    .incbin "orig/psx-jp/MAGIC/GRAVIGA1.BIN", 0x21784, 0x4
.globl demi_3_ball_request
demi_3_ball_request:
    .incbin "orig/psx-jp/MAGIC/GRAVIGA1.BIN", 0x21788, 0x8
.globl D_801D1790
D_801D1790:
    .incbin "orig/psx-jp/MAGIC/GRAVIGA1.BIN", 0x21790, 0x1
.globl D_801D1791
D_801D1791:
    .incbin "orig/psx-jp/MAGIC/GRAVIGA1.BIN", 0x21791, 0x1
.globl D_801D1792
D_801D1792:
    .incbin "orig/psx-jp/MAGIC/GRAVIGA1.BIN", 0x21792, 0x6
.globl demi_3_ring_request
demi_3_ring_request:
    .incbin "orig/psx-jp/MAGIC/GRAVIGA1.BIN", 0x21798, 0x8
.globl D_801D17A0
D_801D17A0:
    .incbin "orig/psx-jp/MAGIC/GRAVIGA1.BIN", 0x217A0, 0x1
.globl D_801D17A1
D_801D17A1:
    .incbin "orig/psx-jp/MAGIC/GRAVIGA1.BIN", 0x217A1, 0x1
.globl D_801D17A2
D_801D17A2:
    .incbin "orig/psx-jp/MAGIC/GRAVIGA1.BIN", 0x217A2, 0xA
.globl D_801D17AC
D_801D17AC:
    .incbin "orig/psx-jp/MAGIC/GRAVIGA1.BIN", 0x217AC, 0x1
.globl D_801D17AD
D_801D17AD:
    .incbin "orig/psx-jp/MAGIC/GRAVIGA1.BIN", 0x217AD, 0x1
.globl D_801D17AE
D_801D17AE:
    .incbin "orig/psx-jp/MAGIC/GRAVIGA1.BIN", 0x217AE, 0x2
.globl D_801D17B0
D_801D17B0:
    .incbin "orig/psx-jp/MAGIC/GRAVIGA1.BIN", 0x217B0, 0x4
