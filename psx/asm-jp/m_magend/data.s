# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_magend 801B04B4 magend_textures
.section .data.magend_textures, "aw", @progbits
.globl magend_textures
magend_textures:
    .incbin "orig/psx-jp/MAGIC/MAGEND.BIN", 0x4B4, 0x127C
.globl magend_piece_landed
magend_piece_landed:
    .incbin "orig/psx-jp/MAGIC/MAGEND.BIN", 0x1730, 0x4
.globl magend_piece_request
magend_piece_request:
    .incbin "orig/psx-jp/MAGIC/MAGEND.BIN", 0x1734, 0xC
.globl magend_piece_step
magend_piece_step:
    .incbin "orig/psx-jp/MAGIC/MAGEND.BIN", 0x1740, 0x8
.globl magend_packet_buffers
magend_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/MAGEND.BIN", 0x1748, 0x10000
.globl magend_packet_pointer
magend_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/MAGEND.BIN", 0x11748, 0x4
