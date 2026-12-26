# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_onsen 801B084C hot_spring_textures
.section .data.hot_spring_textures, "aw", @progbits
.globl hot_spring_textures
hot_spring_textures:
    .incbin "orig/psx-jp/MAGIC/ONSEN.BIN", 0x84C, 0x4E4
.globl D_801B0D30
D_801B0D30:
    .incbin "orig/psx-jp/MAGIC/ONSEN.BIN", 0xD30, 0x8
.globl hot_spring_light
hot_spring_light:
    .incbin "orig/psx-jp/MAGIC/ONSEN.BIN", 0xD38, 0x4
.globl hot_spring_place
hot_spring_place:
    .incbin "orig/psx-jp/MAGIC/ONSEN.BIN", 0xD3C, 0x8
.globl hot_spring_packet_buffers
hot_spring_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/ONSEN.BIN", 0xD44, 0x18000
.globl hot_spring_packet_pointer
hot_spring_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/ONSEN.BIN", 0x18D44, 0x4
.globl hot_spring_drops
hot_spring_drops:
    .incbin "orig/psx-jp/MAGIC/ONSEN.BIN", 0x18D48, 0x2
.globl D_801C8D4A
D_801C8D4A:
    .incbin "orig/psx-jp/MAGIC/ONSEN.BIN", 0x18D4A, 0x2
.globl D_801C8D4C
D_801C8D4C:
    .incbin "orig/psx-jp/MAGIC/ONSEN.BIN", 0x18D4C, 0x4
.globl D_801C8D50
D_801C8D50:
    .incbin "orig/psx-jp/MAGIC/ONSEN.BIN", 0x18D50, 0x1C18
