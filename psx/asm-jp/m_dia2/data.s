# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_dia2 801B15B0 diamond_silence_textures
.section .data.diamond_silence_textures, "aw", @progbits
.globl diamond_silence_textures
diamond_silence_textures:
    .incbin "orig/psx-jp/MAGIC/DIA2.BIN", 0x15B0, 0x1BC80
.globl diamond_silence_card_model
diamond_silence_card_model:
    .incbin "orig/psx-jp/MAGIC/DIA2.BIN", 0x1D230, 0x5C
.globl diamond_silence_model
diamond_silence_model:
    .incbin "orig/psx-jp/MAGIC/DIA2.BIN", 0x1D28C, 0x9A4
.globl diamond_silence_forward_axis
diamond_silence_forward_axis:
    .incbin "orig/psx-jp/MAGIC/DIA2.BIN", 0x1DC30, 0x10
.globl diamond_silence_swing_axis
diamond_silence_swing_axis:
    .incbin "orig/psx-jp/MAGIC/DIA2.BIN", 0x1DC40, 0x10
.globl diamond_silence_first_packet_buffer
diamond_silence_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/DIA2.BIN", 0x1DC50, 0xC000
.globl diamond_silence_second_packet_buffer
diamond_silence_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/DIA2.BIN", 0x29C50, 0xC000
.globl diamond_silence_packet_pointer
diamond_silence_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/DIA2.BIN", 0x35C50, 0x4
.globl diamond_silence_buffer_task
diamond_silence_buffer_task:
    .incbin "orig/psx-jp/MAGIC/DIA2.BIN", 0x35C54, 0x4
.globl diamond_silence_targets
diamond_silence_targets:
    .incbin "orig/psx-jp/MAGIC/DIA2.BIN", 0x35C58, 0x4
.globl diamond_silence_target
diamond_silence_target:
    .incbin "orig/psx-jp/MAGIC/DIA2.BIN", 0x35C5C, 0x4
.globl diamond_silence_attacker
diamond_silence_attacker:
    .incbin "orig/psx-jp/MAGIC/DIA2.BIN", 0x35C60, 0x4
.globl diamond_silence_card_place
diamond_silence_card_place:
    .incbin "orig/psx-jp/MAGIC/DIA2.BIN", 0x35C64, 0x2
.globl D_801E5C66
D_801E5C66:
    .incbin "orig/psx-jp/MAGIC/DIA2.BIN", 0x35C66, 0x4
.globl D_801E5C6A
D_801E5C6A:
    .incbin "orig/psx-jp/MAGIC/DIA2.BIN", 0x35C6A, 0x2
.globl diamond_silence_turned_forward
diamond_silence_turned_forward:
    .incbin "orig/psx-jp/MAGIC/DIA2.BIN", 0x35C6C, 0x10
.globl diamond_silence_turned_swing
diamond_silence_turned_swing:
    .incbin "orig/psx-jp/MAGIC/DIA2.BIN", 0x35C7C, 0x10
