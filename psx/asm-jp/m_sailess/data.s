# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_sailess 801B0498 silence_textures
.section .data.silence_textures, "aw", @progbits
.globl silence_textures
silence_textures:
    .incbin "orig/psx-jp/MAGIC/SAILESS.BIN", 0x498, 0x8040
.globl silence_sign_model
silence_sign_model:
    .incbin "orig/psx-jp/MAGIC/SAILESS.BIN", 0x84D8, 0x9A4
.globl silence_first_packet_buffer
silence_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/SAILESS.BIN", 0x8E7C, 0xC000
.globl silence_second_packet_buffer
silence_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/SAILESS.BIN", 0x14E7C, 0xC000
.globl silence_packet_pointer
silence_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/SAILESS.BIN", 0x20E7C, 0x4
.globl silence_packet_buffer_task
silence_packet_buffer_task:
    .incbin "orig/psx-jp/MAGIC/SAILESS.BIN", 0x20E80, 0x4
