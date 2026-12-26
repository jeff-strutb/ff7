# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_mdance 801B07C8 mog_dance_data
.section .data.mog_dance_data, "aw", @progbits
.globl mog_dance_data
mog_dance_data:
    .incbin "orig/psx-jp/MAGIC/MDANCE.BIN", 0x7C8, 0x5AB0
.globl mog_dance_sparkle_columns
mog_dance_sparkle_columns:
    .incbin "orig/psx-jp/MAGIC/MDANCE.BIN", 0x6278, 0xC
.globl mog_dance_sparkle_palettes
mog_dance_sparkle_palettes:
    .incbin "orig/psx-jp/MAGIC/MDANCE.BIN", 0x6284, 0xC
.globl mog_dance_first_packet_buffer
mog_dance_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/MDANCE.BIN", 0x6290, 0xC000
.globl mog_dance_second_packet_buffer
mog_dance_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/MDANCE.BIN", 0x12290, 0xC000
.globl mog_dance_packet_pointer
mog_dance_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/MDANCE.BIN", 0x1E290, 0x4
.globl mog_dance_packet_task
mog_dance_packet_task:
    .incbin "orig/psx-jp/MAGIC/MDANCE.BIN", 0x1E294, 0x4
.globl mog_dance_targets
mog_dance_targets:
    .incbin "orig/psx-jp/MAGIC/MDANCE.BIN", 0x1E298, 0x4
.globl mog_dance_attacker
mog_dance_attacker:
    .incbin "orig/psx-jp/MAGIC/MDANCE.BIN", 0x1E29C, 0x4
