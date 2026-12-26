# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_todo 801B058C toad_textures
.section .data.toad_textures, "aw", @progbits
.globl toad_textures
toad_textures:
    .incbin "orig/psx-jp/MAGIC/TODO.BIN", 0x58C, 0x63FC
.globl toad_puff_request
toad_puff_request:
    .incbin "orig/psx-jp/MAGIC/TODO.BIN", 0x6988, 0x8
.globl D_801B6990
D_801B6990:
    .incbin "orig/psx-jp/MAGIC/TODO.BIN", 0x6990, 0x4
.globl toad_first_packet_buffer
toad_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/TODO.BIN", 0x6994, 0xC000
.globl toad_second_packet_buffer
toad_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/TODO.BIN", 0x12994, 0xC000
.globl toad_packet
toad_packet:
    .incbin "orig/psx-jp/MAGIC/TODO.BIN", 0x1E994, 0x4
.globl toad_packet_task
toad_packet_task:
    .incbin "orig/psx-jp/MAGIC/TODO.BIN", 0x1E998, 0x4
.globl toad_next_puff
toad_next_puff:
    .incbin "orig/psx-jp/MAGIC/TODO.BIN", 0x1E99C, 0x4
.globl toad_puffs
toad_puffs:
    .incbin "orig/psx-jp/MAGIC/TODO.BIN", 0x1E9A0, 0x2
.globl D_801CE9A2
D_801CE9A2:
    .incbin "orig/psx-jp/MAGIC/TODO.BIN", 0x1E9A2, 0x2
.globl D_801CE9A4
D_801CE9A4:
    .incbin "orig/psx-jp/MAGIC/TODO.BIN", 0x1E9A4, 0x2
.globl D_801CE9A6
D_801CE9A6:
    .incbin "orig/psx-jp/MAGIC/TODO.BIN", 0x1E9A6, 0xDDA
