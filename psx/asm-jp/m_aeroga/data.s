# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_aeroga 801B0A64 wind_brightness
.section .data.wind_brightness, "aw", @progbits
.globl wind_brightness
wind_brightness:
    .incbin "orig/psx-jp/MAGIC/AEROGA.BIN", 0xA64, 0x2
.globl wind_over
wind_over:
    .incbin "orig/psx-jp/MAGIC/AEROGA.BIN", 0xA66, 0x2
.globl wind_colours
wind_colours:
    .incbin "orig/psx-jp/MAGIC/AEROGA.BIN", 0xA68, 0x2
.globl D_801B0A6A
D_801B0A6A:
    .incbin "orig/psx-jp/MAGIC/AEROGA.BIN", 0xA6A, 0x2
.globl D_801B0A6C
D_801B0A6C:
    .incbin "orig/psx-jp/MAGIC/AEROGA.BIN", 0xA6C, 0x28
.globl wind_heights
wind_heights:
    .incbin "orig/psx-jp/MAGIC/AEROGA.BIN", 0xA94, 0x14
.globl wind_streaks
wind_streaks:
    .incbin "orig/psx-jp/MAGIC/AEROGA.BIN", 0xAA8, 0xFA0
.globl wind_packet_buffers
wind_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/AEROGA.BIN", 0x1A48, 0x18000
.globl wind_packet_pointer
wind_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/AEROGA.BIN", 0x19A48, 0x4
