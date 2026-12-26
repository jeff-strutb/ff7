# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_hmoon 801B11CC howling_moon_textures
.section .data.howling_moon_textures, "aw", @progbits
.globl howling_moon_textures
howling_moon_textures:
    .incbin "orig/psx-jp/MAGIC/HMOON.BIN", 0x11CC, 0x18208
.globl howling_moon_movements
howling_moon_movements:
    .incbin "orig/psx-jp/MAGIC/HMOON.BIN", 0x193D4, 0x2344
.globl D_801CB718
D_801CB718:
    .incbin "orig/psx-jp/MAGIC/HMOON.BIN", 0x1B718, 0x1
.globl D_801CB719
D_801CB719:
    .incbin "orig/psx-jp/MAGIC/HMOON.BIN", 0x1B719, 0x1
.globl D_801CB71A
D_801CB71A:
    .incbin "orig/psx-jp/MAGIC/HMOON.BIN", 0x1B71A, 0x2
.globl D_801CB71C
D_801CB71C:
    .incbin "orig/psx-jp/MAGIC/HMOON.BIN", 0x1B71C, 0x10
.globl howling_moon_front
howling_moon_front:
    .incbin "orig/psx-jp/MAGIC/HMOON.BIN", 0x1B72C, 0x10
.globl howling_moon_first_packet_buffer
howling_moon_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/HMOON.BIN", 0x1B73C, 0xC000
.globl howling_moon_second_packet_buffer
howling_moon_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/HMOON.BIN", 0x2773C, 0xC000
.globl howling_moon_packet_pointer
howling_moon_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/HMOON.BIN", 0x3373C, 0x4
.globl howling_moon_packet_task
howling_moon_packet_task:
    .incbin "orig/psx-jp/MAGIC/HMOON.BIN", 0x33740, 0x4
.globl howling_moon_targets
howling_moon_targets:
    .incbin "orig/psx-jp/MAGIC/HMOON.BIN", 0x33744, 0x4
.globl howling_moon_attacker
howling_moon_attacker:
    .incbin "orig/psx-jp/MAGIC/HMOON.BIN", 0x33748, 0x4
.globl howling_moon_level_way
howling_moon_level_way:
    .incbin "orig/psx-jp/MAGIC/HMOON.BIN", 0x3374C, 0x4
.globl D_801E3750
D_801E3750:
    .incbin "orig/psx-jp/MAGIC/HMOON.BIN", 0x33750, 0x4
.globl D_801E3754
D_801E3754:
    .incbin "orig/psx-jp/MAGIC/HMOON.BIN", 0x33754, 0x8
.globl howling_moon_matrix
howling_moon_matrix:
    .incbin "orig/psx-jp/MAGIC/HMOON.BIN", 0x3375C, 0x20
