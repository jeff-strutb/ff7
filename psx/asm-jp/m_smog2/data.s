# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_smog2 801B0F00 smog_textures
.section .data.smog_textures, "aw", @progbits
.globl smog_textures
smog_textures:
    .incbin "orig/psx-jp/MAGIC/SMOG2.BIN", 0xF00, 0x20AD0
.globl D_801D19D0
D_801D19D0:
    .incbin "orig/psx-jp/MAGIC/SMOG2.BIN", 0x219D0, 0x4
.globl smog_burst_sizes
smog_burst_sizes:
    .incbin "orig/psx-jp/MAGIC/SMOG2.BIN", 0x219D4, 0x10
.globl smog_burst_animations
smog_burst_animations:
    .incbin "orig/psx-jp/MAGIC/SMOG2.BIN", 0x219E4, 0x20
.globl D_801D1A04
D_801D1A04:
    .incbin "orig/psx-jp/MAGIC/SMOG2.BIN", 0x21A04, 0x1
.globl D_801D1A05
D_801D1A05:
    .incbin "orig/psx-jp/MAGIC/SMOG2.BIN", 0x21A05, 0x1
.globl D_801D1A06
D_801D1A06:
    .incbin "orig/psx-jp/MAGIC/SMOG2.BIN", 0x21A06, 0x6
.globl smog_puff_sizes
smog_puff_sizes:
    .incbin "orig/psx-jp/MAGIC/SMOG2.BIN", 0x21A0C, 0xC
.globl smog_packet_buffers
smog_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/SMOG2.BIN", 0x21A18, 0x18000
.globl smog_packet_pointer
smog_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/SMOG2.BIN", 0x39A18, 0x4
