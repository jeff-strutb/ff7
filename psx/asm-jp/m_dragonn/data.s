# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_dragonn 801B0B20 dragon_force_textures
.section .data.dragon_force_textures, "aw", @progbits
.globl dragon_force_textures
dragon_force_textures:
    .incbin "orig/psx-jp/MAGIC/DRAGONN.BIN", 0xB20, 0x11BDC
.globl dragon_force_light_model
dragon_force_light_model:
    .incbin "orig/psx-jp/MAGIC/DRAGONN.BIN", 0x126FC, 0x21C
.globl dragon_force_light_request
dragon_force_light_request:
    .incbin "orig/psx-jp/MAGIC/DRAGONN.BIN", 0x12918, 0xC
.globl dragon_force_closing_models
dragon_force_closing_models:
    .incbin "orig/psx-jp/MAGIC/DRAGONN.BIN", 0x12924, 0x10
.globl dragon_force_opening_models
dragon_force_opening_models:
    .incbin "orig/psx-jp/MAGIC/DRAGONN.BIN", 0x12934, 0x10
.globl dragon_force_ring_starts
dragon_force_ring_starts:
    .incbin "orig/psx-jp/MAGIC/DRAGONN.BIN", 0x12944, 0x10
.globl dragon_force_first_packet_buffer
dragon_force_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/DRAGONN.BIN", 0x12954, 0xC000
.globl dragon_force_second_packet_buffer
dragon_force_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/DRAGONN.BIN", 0x1E954, 0xC000
.globl dragon_force_packets
dragon_force_packets:
    .incbin "orig/psx-jp/MAGIC/DRAGONN.BIN", 0x2A954, 0x4
.globl dragon_force_buffer_task
dragon_force_buffer_task:
    .incbin "orig/psx-jp/MAGIC/DRAGONN.BIN", 0x2A958, 0x4
.globl dragon_force_target
dragon_force_target:
    .incbin "orig/psx-jp/MAGIC/DRAGONN.BIN", 0x2A95C, 0x4
