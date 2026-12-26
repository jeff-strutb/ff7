# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_oil 801B0B40 oil_textures
.section .data.oil_textures, "aw", @progbits
.globl oil_textures
oil_textures:
    .incbin "orig/psx-jp/MAGIC/OIL.BIN", 0xB40, 0x23BCC
.globl D_801D470C
D_801D470C:
    .incbin "orig/psx-jp/MAGIC/OIL.BIN", 0x2470C, 0x1
.globl D_801D470D
D_801D470D:
    .incbin "orig/psx-jp/MAGIC/OIL.BIN", 0x2470D, 0x1
.globl D_801D470E
D_801D470E:
    .incbin "orig/psx-jp/MAGIC/OIL.BIN", 0x2470E, 0x2
.globl D_801D4710
D_801D4710:
    .incbin "orig/psx-jp/MAGIC/OIL.BIN", 0x24710, 0x4
.globl oil_splash_animations
oil_splash_animations:
    .incbin "orig/psx-jp/MAGIC/OIL.BIN", 0x24714, 0x8
.globl oil_jet_request
oil_jet_request:
    .incbin "orig/psx-jp/MAGIC/OIL.BIN", 0x2471C, 0x14
.globl D_801D4730
D_801D4730:
    .incbin "orig/psx-jp/MAGIC/OIL.BIN", 0x24730, 0x4
.globl D_801D4734
D_801D4734:
    .incbin "orig/psx-jp/MAGIC/OIL.BIN", 0x24734, 0x8
.globl oil_jet_turn
oil_jet_turn:
    .incbin "orig/psx-jp/MAGIC/OIL.BIN", 0x2473C, 0x8
.globl oil_jet_quarters
oil_jet_quarters:
    .incbin "orig/psx-jp/MAGIC/OIL.BIN", 0x24744, 0x2
.globl oil_puddle_fade
oil_puddle_fade:
    .incbin "orig/psx-jp/MAGIC/OIL.BIN", 0x24746, 0x2
.globl oil_puddle_request
oil_puddle_request:
    .incbin "orig/psx-jp/MAGIC/OIL.BIN", 0x24748, 0xA
.globl D_801D4752
D_801D4752:
    .incbin "orig/psx-jp/MAGIC/OIL.BIN", 0x24752, 0x6
.globl oil_puddle_models
oil_puddle_models:
    .incbin "orig/psx-jp/MAGIC/OIL.BIN", 0x24758, 0x20
.globl oil_packet_buffers
oil_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/OIL.BIN", 0x24778, 0x18000
.globl oil_packets
oil_packets:
    .incbin "orig/psx-jp/MAGIC/OIL.BIN", 0x3C778, 0x4
