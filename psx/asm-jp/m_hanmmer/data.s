# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_hanmmer 801B087C magic_hammer_model
.section .data.magic_hammer_model, "aw", @progbits
.globl magic_hammer_model
magic_hammer_model:
    .incbin "orig/psx-jp/MAGIC/HANMMER.BIN", 0x87C, 0x1368
.globl D_801B1BE4
D_801B1BE4:
    .incbin "orig/psx-jp/MAGIC/HANMMER.BIN", 0x1BE4, 0xC
.globl magic_hammer_first_packet_buffer
magic_hammer_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/HANMMER.BIN", 0x1BF0, 0xC000
.globl magic_hammer_second_packet_buffer
magic_hammer_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/HANMMER.BIN", 0xDBF0, 0xC000
.globl magic_hammer_packet_pointer
magic_hammer_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/HANMMER.BIN", 0x19BF0, 0x4
.globl magic_hammer_packet_task
magic_hammer_packet_task:
    .incbin "orig/psx-jp/MAGIC/HANMMER.BIN", 0x19BF4, 0x4
