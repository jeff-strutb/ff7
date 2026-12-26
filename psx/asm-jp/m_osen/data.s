# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_osen 801B10DC pollution_textures
.section .data.pollution_textures, "aw", @progbits
.globl pollution_textures
pollution_textures:
    .incbin "orig/psx-jp/MAGIC/OSEN.BIN", 0x10DC, 0x216E0
.globl pollution_explosion_frames
pollution_explosion_frames:
    .incbin "orig/psx-jp/MAGIC/OSEN.BIN", 0x227BC, 0x188
.globl pollution_spark_frames
pollution_spark_frames:
    .incbin "orig/psx-jp/MAGIC/OSEN.BIN", 0x22944, 0xC8
.globl D_801D2A0C
D_801D2A0C:
    .incbin "orig/psx-jp/MAGIC/OSEN.BIN", 0x22A0C, 0x2CC
.globl D_801D2CD8
D_801D2CD8:
    .incbin "orig/psx-jp/MAGIC/OSEN.BIN", 0x22CD8, 0xC
.globl D_801D2CE4
D_801D2CE4:
    .incbin "orig/psx-jp/MAGIC/OSEN.BIN", 0x22CE4, 0x8
.globl D_801D2CEC
D_801D2CEC:
    .incbin "orig/psx-jp/MAGIC/OSEN.BIN", 0x22CEC, 0x1
.globl D_801D2CED
D_801D2CED:
    .incbin "orig/psx-jp/MAGIC/OSEN.BIN", 0x22CED, 0x1
.globl D_801D2CEE
D_801D2CEE:
    .incbin "orig/psx-jp/MAGIC/OSEN.BIN", 0x22CEE, 0x6
.globl pollution_screen_light
pollution_screen_light:
    .incbin "orig/psx-jp/MAGIC/OSEN.BIN", 0x22CF4, 0x8
.globl D_801D2CFC
D_801D2CFC:
    .incbin "orig/psx-jp/MAGIC/OSEN.BIN", 0x22CFC, 0x1
.globl D_801D2CFD
D_801D2CFD:
    .incbin "orig/psx-jp/MAGIC/OSEN.BIN", 0x22CFD, 0x1
.globl D_801D2CFE
D_801D2CFE:
    .incbin "orig/psx-jp/MAGIC/OSEN.BIN", 0x22CFE, 0x2
.globl D_801D2D00
D_801D2D00:
    .incbin "orig/psx-jp/MAGIC/OSEN.BIN", 0x22D00, 0x4
.globl pollution_backdrop_fade
pollution_backdrop_fade:
    .incbin "orig/psx-jp/MAGIC/OSEN.BIN", 0x22D04, 0x8
.globl D_801D2D0C
D_801D2D0C:
    .incbin "orig/psx-jp/MAGIC/OSEN.BIN", 0x22D0C, 0x16
.globl D_801D2D22
D_801D2D22:
    .incbin "orig/psx-jp/MAGIC/OSEN.BIN", 0x22D22, 0x6
.globl pollution_backdrop_matrix
pollution_backdrop_matrix:
    .incbin "orig/psx-jp/MAGIC/OSEN.BIN", 0x22D28, 0x14
.globl D_801D2D3C
D_801D2D3C:
    .incbin "orig/psx-jp/MAGIC/OSEN.BIN", 0x22D3C, 0x4
.globl D_801D2D40
D_801D2D40:
    .incbin "orig/psx-jp/MAGIC/OSEN.BIN", 0x22D40, 0x4
.globl D_801D2D44
D_801D2D44:
    .incbin "orig/psx-jp/MAGIC/OSEN.BIN", 0x22D44, 0x4
.globl pollution_packet_buffers
pollution_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/OSEN.BIN", 0x22D48, 0x18000
.globl pollution_packets
pollution_packets:
    .incbin "orig/psx-jp/MAGIC/OSEN.BIN", 0x3AD48, 0x4
.globl pollution_targets
pollution_targets:
    .incbin "orig/psx-jp/MAGIC/OSEN.BIN", 0x3AD4C, 0x4
