# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_joker1 801B140C joker1_textures
.section .data.joker1_textures, "aw", @progbits
.globl joker1_textures
joker1_textures:
    .incbin "orig/psx-jp/MAGIC/JOKER1.BIN", 0x140C, 0x1AA8
.globl joker1_card_model
joker1_card_model:
    .incbin "orig/psx-jp/MAGIC/JOKER1.BIN", 0x2EB4, 0x5C
.globl joker1_data
joker1_data:
    .incbin "orig/psx-jp/MAGIC/JOKER1.BIN", 0x2F10, 0x4A6C
.globl joker1_forward_axis
joker1_forward_axis:
    .incbin "orig/psx-jp/MAGIC/JOKER1.BIN", 0x797C, 0x10
.globl joker1_swing_axis
joker1_swing_axis:
    .incbin "orig/psx-jp/MAGIC/JOKER1.BIN", 0x798C, 0x10
.globl joker1_first_packet_buffer
joker1_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/JOKER1.BIN", 0x799C, 0xC000
.globl joker1_second_packet_buffer
joker1_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/JOKER1.BIN", 0x1399C, 0xC000
.globl joker1_packet_pointer
joker1_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/JOKER1.BIN", 0x1F99C, 0x4
.globl joker1_packet_task
joker1_packet_task:
    .incbin "orig/psx-jp/MAGIC/JOKER1.BIN", 0x1F9A0, 0x4
.globl joker1_targets
joker1_targets:
    .incbin "orig/psx-jp/MAGIC/JOKER1.BIN", 0x1F9A4, 0x4
.globl joker1_target
joker1_target:
    .incbin "orig/psx-jp/MAGIC/JOKER1.BIN", 0x1F9A8, 0x4
.globl joker1_attacker
joker1_attacker:
    .incbin "orig/psx-jp/MAGIC/JOKER1.BIN", 0x1F9AC, 0x4
.globl joker1_card_place
joker1_card_place:
    .incbin "orig/psx-jp/MAGIC/JOKER1.BIN", 0x1F9B0, 0x2
.globl D_801CF9B2
D_801CF9B2:
    .incbin "orig/psx-jp/MAGIC/JOKER1.BIN", 0x1F9B2, 0x4
.globl D_801CF9B6
D_801CF9B6:
    .incbin "orig/psx-jp/MAGIC/JOKER1.BIN", 0x1F9B6, 0x2
.globl joker1_turned_forward
joker1_turned_forward:
    .incbin "orig/psx-jp/MAGIC/JOKER1.BIN", 0x1F9B8, 0x10
.globl joker1_turned_swing
joker1_turned_swing:
    .incbin "orig/psx-jp/MAGIC/JOKER1.BIN", 0x1F9C8, 0x10
