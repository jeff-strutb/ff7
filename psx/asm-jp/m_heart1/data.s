# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_heart1 801B1608 heart_card_textures
.section .data.heart_card_textures, "aw", @progbits
.globl heart_card_textures
heart_card_textures:
    .incbin "orig/psx-jp/MAGIC/HEART1.BIN", 0x1608, 0x1AA8
.globl heart_card_model
heart_card_model:
    .incbin "orig/psx-jp/MAGIC/HEART1.BIN", 0x30B0, 0x5C
.globl heart_card_forward_axis
heart_card_forward_axis:
    .incbin "orig/psx-jp/MAGIC/HEART1.BIN", 0x310C, 0x10
.globl heart_card_swing_axis
heart_card_swing_axis:
    .incbin "orig/psx-jp/MAGIC/HEART1.BIN", 0x311C, 0x10
.globl heart_sparkle_columns
heart_sparkle_columns:
    .incbin "orig/psx-jp/MAGIC/HEART1.BIN", 0x312C, 0xC
.globl heart_card_first_packet_buffer
heart_card_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/HEART1.BIN", 0x3138, 0xC000
.globl heart_card_second_packet_buffer
heart_card_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/HEART1.BIN", 0xF138, 0xC000
.globl heart_card_packet_pointer
heart_card_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/HEART1.BIN", 0x1B138, 0x4
.globl heart_card_packet_task
heart_card_packet_task:
    .incbin "orig/psx-jp/MAGIC/HEART1.BIN", 0x1B13C, 0x4
.globl heart_sparkle_targets
heart_sparkle_targets:
    .incbin "orig/psx-jp/MAGIC/HEART1.BIN", 0x1B140, 0x4
.globl heart_card_target
heart_card_target:
    .incbin "orig/psx-jp/MAGIC/HEART1.BIN", 0x1B144, 0x4
.globl heart_card_attacker
heart_card_attacker:
    .incbin "orig/psx-jp/MAGIC/HEART1.BIN", 0x1B148, 0x4
.globl heart_card_place
heart_card_place:
    .incbin "orig/psx-jp/MAGIC/HEART1.BIN", 0x1B14C, 0x2
.globl D_801CB14E
D_801CB14E:
    .incbin "orig/psx-jp/MAGIC/HEART1.BIN", 0x1B14E, 0x4
.globl D_801CB152
D_801CB152:
    .incbin "orig/psx-jp/MAGIC/HEART1.BIN", 0x1B152, 0x2
.globl heart_card_turned_forward
heart_card_turned_forward:
    .incbin "orig/psx-jp/MAGIC/HEART1.BIN", 0x1B154, 0x10
.globl heart_card_turned_swing
heart_card_turned_swing:
    .incbin "orig/psx-jp/MAGIC/HEART1.BIN", 0x1B164, 0x10
