# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_toboe 801B089C war_cry_textures
.section .data.war_cry_textures, "aw", @progbits
.globl war_cry_textures
war_cry_textures:
    .incbin "orig/psx-jp/MAGIC/TOBOE.BIN", 0x89C, 0xCCC
.globl D_801B1568
D_801B1568:
    .incbin "orig/psx-jp/MAGIC/TOBOE.BIN", 0x1568, 0x1
.globl D_801B1569
D_801B1569:
    .incbin "orig/psx-jp/MAGIC/TOBOE.BIN", 0x1569, 0x1
.globl D_801B156A
D_801B156A:
    .incbin "orig/psx-jp/MAGIC/TOBOE.BIN", 0x156A, 0x6
.globl war_cry_wave_request
war_cry_wave_request:
    .incbin "orig/psx-jp/MAGIC/TOBOE.BIN", 0x1570, 0x10
.globl war_cry_wave_turn
war_cry_wave_turn:
    .incbin "orig/psx-jp/MAGIC/TOBOE.BIN", 0x1580, 0x12
.globl D_801B1592
D_801B1592:
    .incbin "orig/psx-jp/MAGIC/TOBOE.BIN", 0x1592, 0x6
.globl war_cry_light_turn
war_cry_light_turn:
    .incbin "orig/psx-jp/MAGIC/TOBOE.BIN", 0x1598, 0x18
.globl war_cry_packet_buffers
war_cry_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/TOBOE.BIN", 0x15B0, 0x18000
.globl war_cry_packet
war_cry_packet:
    .incbin "orig/psx-jp/MAGIC/TOBOE.BIN", 0x195B0, 0x4
