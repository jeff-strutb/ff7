# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_ito 801B0E70 ito_textures_second
.section .data.ito_textures_second, "aw", @progbits
.globl ito_textures_second
ito_textures_second:
    .incbin "orig/psx-jp/MAGIC/ITO.BIN", 0xE70, 0x4268
.globl ito_textures_first
ito_textures_first:
    .incbin "orig/psx-jp/MAGIC/ITO.BIN", 0x50D8, 0x444
.globl D_801B551C
D_801B551C:
    .incbin "orig/psx-jp/MAGIC/ITO.BIN", 0x551C, 0x34
.globl ito_winding_side
ito_winding_side:
    .incbin "orig/psx-jp/MAGIC/ITO.BIN", 0x5550, 0xC
.globl D_801B555C
D_801B555C:
    .incbin "orig/psx-jp/MAGIC/ITO.BIN", 0x555C, 0xC
.globl D_801B5568
D_801B5568:
    .incbin "orig/psx-jp/MAGIC/ITO.BIN", 0x5568, 0x4
.globl ito_tuft_animations
ito_tuft_animations:
    .incbin "orig/psx-jp/MAGIC/ITO.BIN", 0x556C, 0xC
.globl ito_packet_buffers
ito_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/ITO.BIN", 0x5578, 0x18000
.globl ito_next_packet
ito_next_packet:
    .incbin "orig/psx-jp/MAGIC/ITO.BIN", 0x1D578, 0x4
.globl ito_thread_pieces
ito_thread_pieces:
    .incbin "orig/psx-jp/MAGIC/ITO.BIN", 0x1D57C, 0x2
.globl D_801CD57E
D_801CD57E:
    .incbin "orig/psx-jp/MAGIC/ITO.BIN", 0x1D57E, 0x2
.globl D_801CD580
D_801CD580:
    .incbin "orig/psx-jp/MAGIC/ITO.BIN", 0x1D580, 0xF9C
