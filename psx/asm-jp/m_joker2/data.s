# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_joker2 801B1F6C joker2_textures
.section .data.joker2_textures, "aw", @progbits
.globl joker2_textures
joker2_textures:
    .incbin "orig/psx-jp/MAGIC/JOKER2.BIN", 0x1F6C, 0xDE80
.globl joker2_card_model
joker2_card_model:
    .incbin "orig/psx-jp/MAGIC/JOKER2.BIN", 0xFDEC, 0x5C
.globl joker2_ring_model
joker2_ring_model:
    .incbin "orig/psx-jp/MAGIC/JOKER2.BIN", 0xFE48, 0x5C
.globl joker2_core_model
joker2_core_model:
    .incbin "orig/psx-jp/MAGIC/JOKER2.BIN", 0xFEA4, 0x2A4
.globl joker2_rim_model
joker2_rim_model:
    .incbin "orig/psx-jp/MAGIC/JOKER2.BIN", 0x10148, 0xDC
.globl joker2_forward_axis
joker2_forward_axis:
    .incbin "orig/psx-jp/MAGIC/JOKER2.BIN", 0x10224, 0x10
.globl joker2_swing_axis
joker2_swing_axis:
    .incbin "orig/psx-jp/MAGIC/JOKER2.BIN", 0x10234, 0x10
.globl joker2_ring_copy_angles
joker2_ring_copy_angles:
    .incbin "orig/psx-jp/MAGIC/JOKER2.BIN", 0x10244, 0x8
.globl joker2_ring_copy_fades
joker2_ring_copy_fades:
    .incbin "orig/psx-jp/MAGIC/JOKER2.BIN", 0x1024C, 0x8
.globl joker2_first_packet_buffer
joker2_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/JOKER2.BIN", 0x10254, 0xC000
.globl joker2_second_packet_buffer
joker2_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/JOKER2.BIN", 0x1C254, 0xC000
.globl joker2_packet_pointer
joker2_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/JOKER2.BIN", 0x28254, 0x4
.globl joker2_packet_task
joker2_packet_task:
    .incbin "orig/psx-jp/MAGIC/JOKER2.BIN", 0x28258, 0x4
.globl joker2_targets
joker2_targets:
    .incbin "orig/psx-jp/MAGIC/JOKER2.BIN", 0x2825C, 0x4
.globl joker2_target
joker2_target:
    .incbin "orig/psx-jp/MAGIC/JOKER2.BIN", 0x28260, 0x4
.globl joker2_attacker
joker2_attacker:
    .incbin "orig/psx-jp/MAGIC/JOKER2.BIN", 0x28264, 0x4
.globl joker2_card_place
joker2_card_place:
    .incbin "orig/psx-jp/MAGIC/JOKER2.BIN", 0x28268, 0x2
.globl D_801D826A
D_801D826A:
    .incbin "orig/psx-jp/MAGIC/JOKER2.BIN", 0x2826A, 0x4
.globl D_801D826E
D_801D826E:
    .incbin "orig/psx-jp/MAGIC/JOKER2.BIN", 0x2826E, 0x2
.globl joker2_turned_forward
joker2_turned_forward:
    .incbin "orig/psx-jp/MAGIC/JOKER2.BIN", 0x28270, 0x10
.globl joker2_turned_swing
joker2_turned_swing:
    .incbin "orig/psx-jp/MAGIC/JOKER2.BIN", 0x28280, 0x10
