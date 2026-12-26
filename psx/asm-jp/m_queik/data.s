# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_queik 801B03CC quake1_textures
.section .data.quake1_textures, "aw", @progbits
.globl quake1_textures
quake1_textures:
    .incbin "orig/psx-jp/MAGIC/QUEIK.BIN", 0x3CC, 0x8040
.globl quake1_block_model
quake1_block_model:
    .incbin "orig/psx-jp/MAGIC/QUEIK.BIN", 0x840C, 0x6DC
.globl quake1_first_packet_buffer
quake1_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/QUEIK.BIN", 0x8AE8, 0xC000
.globl quake1_second_packet_buffer
quake1_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/QUEIK.BIN", 0x14AE8, 0xC000
.globl quake1_packet_pointer
quake1_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/QUEIK.BIN", 0x20AE8, 0x4
.globl quake1_packet_task
quake1_packet_task:
    .incbin "orig/psx-jp/MAGIC/QUEIK.BIN", 0x20AEC, 0x4
