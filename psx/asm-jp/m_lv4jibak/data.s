# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_lv4jibak 801B1904 level4_suicide_textures
.section .data.level4_suicide_textures, "aw", @progbits
.globl level4_suicide_textures
level4_suicide_textures:
    .incbin "orig/psx-jp/MAGIC/LV4JIBAK.BIN", 0x1904, 0x63FC
.globl level4_suicide_section_way
level4_suicide_section_way:
    .incbin "orig/psx-jp/MAGIC/LV4JIBAK.BIN", 0x7D00, 0x28
.globl D_801B7D28
D_801B7D28:
    .incbin "orig/psx-jp/MAGIC/LV4JIBAK.BIN", 0x7D28, 0x4
.globl level4_suicide_first_packet_buffer
level4_suicide_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/LV4JIBAK.BIN", 0x7D2C, 0xC000
.globl level4_suicide_second_packet_buffer
level4_suicide_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/LV4JIBAK.BIN", 0x13D2C, 0xC000
.globl level4_suicide_packet_pointer
level4_suicide_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/LV4JIBAK.BIN", 0x1FD2C, 0x4
.globl level4_suicide_packet_task
level4_suicide_packet_task:
    .incbin "orig/psx-jp/MAGIC/LV4JIBAK.BIN", 0x1FD30, 0x4
.globl level4_suicide_origin
level4_suicide_origin:
    .incbin "orig/psx-jp/MAGIC/LV4JIBAK.BIN", 0x1FD34, 0x2
.globl D_801CFD36
D_801CFD36:
    .incbin "orig/psx-jp/MAGIC/LV4JIBAK.BIN", 0x1FD36, 0x2
.globl D_801CFD38
D_801CFD38:
    .incbin "orig/psx-jp/MAGIC/LV4JIBAK.BIN", 0x1FD38, 0x2
.globl D_801CFD3A
D_801CFD3A:
    .incbin "orig/psx-jp/MAGIC/LV4JIBAK.BIN", 0x1FD3A, 0x2
.globl level4_suicide_fuse_count
level4_suicide_fuse_count:
    .incbin "orig/psx-jp/MAGIC/LV4JIBAK.BIN", 0x1FD3C, 0x4
.globl level4_suicide_fuses
level4_suicide_fuses:
    .incbin "orig/psx-jp/MAGIC/LV4JIBAK.BIN", 0x1FD40, 0x20E8
