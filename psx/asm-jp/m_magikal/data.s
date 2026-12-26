# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_magikal 801B0734 magic_breath_textures
.section .data.magic_breath_textures, "aw", @progbits
.globl magic_breath_textures
magic_breath_textures:
    .incbin "orig/psx-jp/MAGIC/MAGIKAL.BIN", 0x734, 0x10270
.globl D_801C09A4
D_801C09A4:
    .incbin "orig/psx-jp/MAGIC/MAGIKAL.BIN", 0x109A4, 0x1
.globl D_801C09A5
D_801C09A5:
    .incbin "orig/psx-jp/MAGIC/MAGIKAL.BIN", 0x109A5, 0x1
.globl D_801C09A6
D_801C09A6:
    .incbin "orig/psx-jp/MAGIC/MAGIKAL.BIN", 0x109A6, 0x6
.globl magic_breath_first_packet_buffer
magic_breath_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/MAGIKAL.BIN", 0x109AC, 0xC000
.globl magic_breath_second_packet_buffer
magic_breath_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/MAGIKAL.BIN", 0x1C9AC, 0xC000
.globl magic_breath_packet_pointer
magic_breath_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/MAGIKAL.BIN", 0x289AC, 0x4
.globl magic_breath_packet_task
magic_breath_packet_task:
    .incbin "orig/psx-jp/MAGIC/MAGIKAL.BIN", 0x289B0, 0x4
.globl magic_breath_targets
magic_breath_targets:
    .incbin "orig/psx-jp/MAGIC/MAGIKAL.BIN", 0x289B4, 0x4
.globl magic_breath_attacker
magic_breath_attacker:
    .incbin "orig/psx-jp/MAGIC/MAGIKAL.BIN", 0x289B8, 0x4
.globl magic_breath_mouth
magic_breath_mouth:
    .incbin "orig/psx-jp/MAGIC/MAGIKAL.BIN", 0x289BC, 0x8
