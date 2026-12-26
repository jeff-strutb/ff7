# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_heatbu 801B0774 heatbu_textures
.section .data.heatbu_textures, "aw", @progbits
.globl heatbu_textures
heatbu_textures:
    .incbin "orig/psx-jp/MAGIC/HEATBU.BIN", 0x774, 0x10270
.globl D_801C09E4
D_801C09E4:
    .incbin "orig/psx-jp/MAGIC/HEATBU.BIN", 0x109E4, 0x1
.globl D_801C09E5
D_801C09E5:
    .incbin "orig/psx-jp/MAGIC/HEATBU.BIN", 0x109E5, 0x1
.globl D_801C09E6
D_801C09E6:
    .incbin "orig/psx-jp/MAGIC/HEATBU.BIN", 0x109E6, 0x6
.globl heatbu_first_packet_buffer
heatbu_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/HEATBU.BIN", 0x109EC, 0xC000
.globl heatbu_second_packet_buffer
heatbu_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/HEATBU.BIN", 0x1C9EC, 0xC000
.globl heatbu_packet_pointer
heatbu_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/HEATBU.BIN", 0x289EC, 0x4
.globl heatbu_packet_task
heatbu_packet_task:
    .incbin "orig/psx-jp/MAGIC/HEATBU.BIN", 0x289F0, 0x4
.globl heatbu_targets
heatbu_targets:
    .incbin "orig/psx-jp/MAGIC/HEATBU.BIN", 0x289F4, 0x4
.globl heatbu_attacker
heatbu_attacker:
    .incbin "orig/psx-jp/MAGIC/HEATBU.BIN", 0x289F8, 0x4
.globl heatbu_mouth
heatbu_mouth:
    .incbin "orig/psx-jp/MAGIC/HEATBU.BIN", 0x289FC, 0x8
