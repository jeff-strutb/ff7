# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_h_blow 801B1224 hammerblow_textures
.section .data.hammerblow_textures, "aw", @progbits
.globl hammerblow_textures
hammerblow_textures:
    .incbin "orig/psx-jp/MAGIC/H_BLOW.BIN", 0x1224, 0x1166C
.globl D_801C2890
D_801C2890:
    .incbin "orig/psx-jp/MAGIC/H_BLOW.BIN", 0x12890, 0x2AC
.globl hammerblow_movements
hammerblow_movements:
    .incbin "orig/psx-jp/MAGIC/H_BLOW.BIN", 0x12B3C, 0x90C
.globl hammerblow_swirl_request
hammerblow_swirl_request:
    .incbin "orig/psx-jp/MAGIC/H_BLOW.BIN", 0x13448, 0xA
.globl D_801C3452
D_801C3452:
    .incbin "orig/psx-jp/MAGIC/H_BLOW.BIN", 0x13452, 0x6
.globl hammerblow_swirl_work
hammerblow_swirl_work:
    .incbin "orig/psx-jp/MAGIC/H_BLOW.BIN", 0x13458, 0x4
.globl hammerblow_ring_request
hammerblow_ring_request:
    .incbin "orig/psx-jp/MAGIC/H_BLOW.BIN", 0x1345C, 0xA
.globl D_801C3466
D_801C3466:
    .incbin "orig/psx-jp/MAGIC/H_BLOW.BIN", 0x13466, 0x6
.globl hammerblow_ring_work
hammerblow_ring_work:
    .incbin "orig/psx-jp/MAGIC/H_BLOW.BIN", 0x1346C, 0xC
.globl D_801C3478
D_801C3478:
    .incbin "orig/psx-jp/MAGIC/H_BLOW.BIN", 0x13478, 0x4
.globl hammerblow_spark_work
hammerblow_spark_work:
    .incbin "orig/psx-jp/MAGIC/H_BLOW.BIN", 0x1347C, 0x4
.globl hammerblow_shadow_request
hammerblow_shadow_request:
    .incbin "orig/psx-jp/MAGIC/H_BLOW.BIN", 0x13480, 0x10
.globl hammerblow_shadow_matrix
hammerblow_shadow_matrix:
    .incbin "orig/psx-jp/MAGIC/H_BLOW.BIN", 0x13490, 0x10
.globl D_801C34A0
D_801C34A0:
    .incbin "orig/psx-jp/MAGIC/H_BLOW.BIN", 0x134A0, 0x4
.globl D_801C34A4
D_801C34A4:
    .incbin "orig/psx-jp/MAGIC/H_BLOW.BIN", 0x134A4, 0x4
.globl D_801C34A8
D_801C34A8:
    .incbin "orig/psx-jp/MAGIC/H_BLOW.BIN", 0x134A8, 0x4
.globl D_801C34AC
D_801C34AC:
    .incbin "orig/psx-jp/MAGIC/H_BLOW.BIN", 0x134AC, 0x4
.globl hammerblow_throw_work
hammerblow_throw_work:
    .incbin "orig/psx-jp/MAGIC/H_BLOW.BIN", 0x134B0, 0x4
.globl hammerblow_attacker_middle
hammerblow_attacker_middle:
    .incbin "orig/psx-jp/MAGIC/H_BLOW.BIN", 0x134B4, 0x4
