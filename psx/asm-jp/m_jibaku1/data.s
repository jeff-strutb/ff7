# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_jibaku1 801B03B4 jibaku1_textures
.section .data.jibaku1_textures, "aw", @progbits
.globl jibaku1_textures
jibaku1_textures:
    .incbin "orig/psx-jp/MAGIC/JIBAKU1.BIN", 0x3B4, 0x8044
.globl jibaku1_blast_picture_count
jibaku1_blast_picture_count:
    .incbin "orig/psx-jp/MAGIC/JIBAKU1.BIN", 0x83F8, 0x18C
.globl D_801B8584
D_801B8584:
    .incbin "orig/psx-jp/MAGIC/JIBAKU1.BIN", 0x8584, 0x4
.globl jibaku1_packet_buffers
jibaku1_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/JIBAKU1.BIN", 0x8588, 0x18000
.globl jibaku1_packet_pointer
jibaku1_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/JIBAKU1.BIN", 0x20588, 0x4
