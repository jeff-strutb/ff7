# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_aqua 801B0720 aqualung_textures
.section .data.aqualung_textures, "aw", @progbits
.globl aqualung_textures
aqualung_textures:
    .incbin "orig/psx-jp/MAGIC/AQUA.BIN", 0x720, 0x1026C
.globl aqualung_bubble_request
aqualung_bubble_request:
    .incbin "orig/psx-jp/MAGIC/AQUA.BIN", 0x1098C, 0xC
.globl aqualung_first_packet_buffer
aqualung_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/AQUA.BIN", 0x10998, 0xC000
.globl aqualung_second_packet_buffer
aqualung_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/AQUA.BIN", 0x1C998, 0xC000
.globl aqualung_packet
aqualung_packet:
    .incbin "orig/psx-jp/MAGIC/AQUA.BIN", 0x28998, 0x4
.globl aqualung_buffer_task
aqualung_buffer_task:
    .incbin "orig/psx-jp/MAGIC/AQUA.BIN", 0x2899C, 0x4
.globl aqualung_targets
aqualung_targets:
    .incbin "orig/psx-jp/MAGIC/AQUA.BIN", 0x289A0, 0x4
.globl aqualung_next_bubble
aqualung_next_bubble:
    .incbin "orig/psx-jp/MAGIC/AQUA.BIN", 0x289A4, 0x4
.globl aqualung_bubbles
aqualung_bubbles:
    .incbin "orig/psx-jp/MAGIC/AQUA.BIN", 0x289A8, 0x2
.globl D_801D89AA
D_801D89AA:
    .incbin "orig/psx-jp/MAGIC/AQUA.BIN", 0x289AA, 0x2
.globl D_801D89AC
D_801D89AC:
    .incbin "orig/psx-jp/MAGIC/AQUA.BIN", 0x289AC, 0x4
.globl D_801D89B0
D_801D89B0:
    .incbin "orig/psx-jp/MAGIC/AQUA.BIN", 0x289B0, 0x2
.globl D_801D89B2
D_801D89B2:
    .incbin "orig/psx-jp/MAGIC/AQUA.BIN", 0x289B2, 0x2
.globl D_801D89B4
D_801D89B4:
    .incbin "orig/psx-jp/MAGIC/AQUA.BIN", 0x289B4, 0x2
.globl D_801D89B6
D_801D89B6:
    .incbin "orig/psx-jp/MAGIC/AQUA.BIN", 0x289B6, 0xDD2
