# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_jibaku2 801B16D8 jibaku2_textures
.section .data.jibaku2_textures, "aw", @progbits
.globl jibaku2_textures
jibaku2_textures:
    .incbin "orig/psx-jp/MAGIC/JIBAKU2.BIN", 0x16D8, 0x20E04
.globl jibaku2_blast_request
jibaku2_blast_request:
    .incbin "orig/psx-jp/MAGIC/JIBAKU2.BIN", 0x224DC, 0x8
.globl D_801D24E4
D_801D24E4:
    .incbin "orig/psx-jp/MAGIC/JIBAKU2.BIN", 0x224E4, 0x4
.globl jibaku2_blast_animations
jibaku2_blast_animations:
    .incbin "orig/psx-jp/MAGIC/JIBAKU2.BIN", 0x224E8, 0x20
.globl D_801D2508
D_801D2508:
    .incbin "orig/psx-jp/MAGIC/JIBAKU2.BIN", 0x22508, 0x1
.globl D_801D2509
D_801D2509:
    .incbin "orig/psx-jp/MAGIC/JIBAKU2.BIN", 0x22509, 0x1
.globl D_801D250A
D_801D250A:
    .incbin "orig/psx-jp/MAGIC/JIBAKU2.BIN", 0x2250A, 0x2
.globl D_801D250C
D_801D250C:
    .incbin "orig/psx-jp/MAGIC/JIBAKU2.BIN", 0x2250C, 0x8
.globl D_801D2514
D_801D2514:
    .incbin "orig/psx-jp/MAGIC/JIBAKU2.BIN", 0x22514, 0x1
.globl D_801D2515
D_801D2515:
    .incbin "orig/psx-jp/MAGIC/JIBAKU2.BIN", 0x22515, 0x1
.globl D_801D2516
D_801D2516:
    .incbin "orig/psx-jp/MAGIC/JIBAKU2.BIN", 0x22516, 0x1
.globl D_801D2517
D_801D2517:
    .incbin "orig/psx-jp/MAGIC/JIBAKU2.BIN", 0x22517, 0x1
.globl D_801D2518
D_801D2518:
    .incbin "orig/psx-jp/MAGIC/JIBAKU2.BIN", 0x22518, 0x8
.globl D_801D2520
D_801D2520:
    .incbin "orig/psx-jp/MAGIC/JIBAKU2.BIN", 0x22520, 0x1
.globl D_801D2521
D_801D2521:
    .incbin "orig/psx-jp/MAGIC/JIBAKU2.BIN", 0x22521, 0x1
.globl D_801D2522
D_801D2522:
    .incbin "orig/psx-jp/MAGIC/JIBAKU2.BIN", 0x22522, 0x10
.globl D_801D2532
D_801D2532:
    .incbin "orig/psx-jp/MAGIC/JIBAKU2.BIN", 0x22532, 0x6
.globl jibaku2_whirl_scale
jibaku2_whirl_scale:
    .incbin "orig/psx-jp/MAGIC/JIBAKU2.BIN", 0x22538, 0x4
.globl D_801D253C
D_801D253C:
    .incbin "orig/psx-jp/MAGIC/JIBAKU2.BIN", 0x2253C, 0x4
.globl D_801D2540
D_801D2540:
    .incbin "orig/psx-jp/MAGIC/JIBAKU2.BIN", 0x22540, 0x8
.globl jibaku2_packet_buffers
jibaku2_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/JIBAKU2.BIN", 0x22548, 0x18000
.globl jibaku2_packet_pointer
jibaku2_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/JIBAKU2.BIN", 0x3A548, 0x4
