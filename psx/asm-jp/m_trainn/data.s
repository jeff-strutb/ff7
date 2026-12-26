# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_trainn 801B06F0 trine_textures
.section .data.trine_textures, "aw", @progbits
.globl trine_textures
trine_textures:
    .incbin "orig/psx-jp/MAGIC/TRAINN.BIN", 0x6F0, 0x10120
.globl trine_model
trine_model:
    .incbin "orig/psx-jp/MAGIC/TRAINN.BIN", 0x10810, 0x924
.globl trine_first_packet_buffer
trine_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/TRAINN.BIN", 0x11134, 0xC000
.globl trine_second_packet_buffer
trine_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/TRAINN.BIN", 0x1D134, 0xC000
.globl trine_packet_pointer
trine_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/TRAINN.BIN", 0x29134, 0x4
.globl trine_packet_buffer_task
trine_packet_buffer_task:
    .incbin "orig/psx-jp/MAGIC/TRAINN.BIN", 0x29138, 0x4
.globl trine_targets
trine_targets:
    .incbin "orig/psx-jp/MAGIC/TRAINN.BIN", 0x2913C, 0x4
