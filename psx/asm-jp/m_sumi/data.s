# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_sumi 801B0C3C ink_textures
.section .data.ink_textures, "aw", @progbits
.globl ink_textures
ink_textures:
    .incbin "orig/psx-jp/MAGIC/SUMI.BIN", 0xC3C, 0x43E0
.globl ink_way
ink_way:
    .incbin "orig/psx-jp/MAGIC/SUMI.BIN", 0x501C, 0xC
.globl D_801B5028
D_801B5028:
    .incbin "orig/psx-jp/MAGIC/SUMI.BIN", 0x5028, 0x4
.globl ink_drop_animations
ink_drop_animations:
    .incbin "orig/psx-jp/MAGIC/SUMI.BIN", 0x502C, 0x18
.globl D_801B5044
D_801B5044:
    .incbin "orig/psx-jp/MAGIC/SUMI.BIN", 0x5044, 0x4
.globl ink_lump_request
ink_lump_request:
    .incbin "orig/psx-jp/MAGIC/SUMI.BIN", 0x5048, 0xC
.globl ink_lump_sizes
ink_lump_sizes:
    .incbin "orig/psx-jp/MAGIC/SUMI.BIN", 0x5054, 0xC
.globl ink_packet_buffers
ink_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/SUMI.BIN", 0x5060, 0x18000
.globl ink_packet_pointer
ink_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/SUMI.BIN", 0x1D060, 0x4
