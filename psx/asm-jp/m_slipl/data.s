# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_slipl 801B08C0 sleepel_textures
.section .data.sleepel_textures, "aw", @progbits
.globl sleepel_textures
sleepel_textures:
    .incbin "orig/psx-jp/MAGIC/SLIPL.BIN", 0x8C0, 0x80A0
.globl sleepel_sign_model
sleepel_sign_model:
    .incbin "orig/psx-jp/MAGIC/SLIPL.BIN", 0x8960, 0x4D8
.globl D_801B8E38
D_801B8E38:
    .incbin "orig/psx-jp/MAGIC/SLIPL.BIN", 0x8E38, 0xC
.globl sleepel_sparkle_matrix
sleepel_sparkle_matrix:
    .incbin "orig/psx-jp/MAGIC/SLIPL.BIN", 0x8E44, 0x8
.globl D_801B8E4C
D_801B8E4C:
    .incbin "orig/psx-jp/MAGIC/SLIPL.BIN", 0x8E4C, 0x18
.globl sleepel_first_packet_buffer
sleepel_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/SLIPL.BIN", 0x8E64, 0xC000
.globl sleepel_second_packet_buffer
sleepel_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/SLIPL.BIN", 0x14E64, 0xC000
.globl sleepel_packet_pointer
sleepel_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/SLIPL.BIN", 0x20E64, 0x4
.globl sleepel_packet_task
sleepel_packet_task:
    .incbin "orig/psx-jp/MAGIC/SLIPL.BIN", 0x20E68, 0x4
