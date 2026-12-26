# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_spade2 801B160C spade_heal_textures
.section .data.spade_heal_textures, "aw", @progbits
.globl spade_heal_textures
spade_heal_textures:
    .incbin "orig/psx-jp/MAGIC/SPADE2.BIN", 0x160C, 0x1B90
.globl spade_heal_card_model
spade_heal_card_model:
    .incbin "orig/psx-jp/MAGIC/SPADE2.BIN", 0x319C, 0x5C
.globl spade_heal_forward_axis
spade_heal_forward_axis:
    .incbin "orig/psx-jp/MAGIC/SPADE2.BIN", 0x31F8, 0x10
.globl spade_heal_swing_axis
spade_heal_swing_axis:
    .incbin "orig/psx-jp/MAGIC/SPADE2.BIN", 0x3208, 0x10
.globl heal_sparkle_columns
heal_sparkle_columns:
    .incbin "orig/psx-jp/MAGIC/SPADE2.BIN", 0x3218, 0xC
.globl spade_heal_first_packet_buffer
spade_heal_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/SPADE2.BIN", 0x3224, 0xC000
.globl spade_heal_second_packet_buffer
spade_heal_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/SPADE2.BIN", 0xF224, 0xC000
.globl spade_heal_packet_pointer
spade_heal_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/SPADE2.BIN", 0x1B224, 0x4
.globl spade_heal_packet_task
spade_heal_packet_task:
    .incbin "orig/psx-jp/MAGIC/SPADE2.BIN", 0x1B228, 0x4
.globl spade_heal_targets
spade_heal_targets:
    .incbin "orig/psx-jp/MAGIC/SPADE2.BIN", 0x1B22C, 0x4
.globl spade_heal_target
spade_heal_target:
    .incbin "orig/psx-jp/MAGIC/SPADE2.BIN", 0x1B230, 0x4
.globl spade_heal_attacker
spade_heal_attacker:
    .incbin "orig/psx-jp/MAGIC/SPADE2.BIN", 0x1B234, 0x4
.globl spade_heal_card_place
spade_heal_card_place:
    .incbin "orig/psx-jp/MAGIC/SPADE2.BIN", 0x1B238, 0x2
.globl D_801CB23A
D_801CB23A:
    .incbin "orig/psx-jp/MAGIC/SPADE2.BIN", 0x1B23A, 0x4
.globl D_801CB23E
D_801CB23E:
    .incbin "orig/psx-jp/MAGIC/SPADE2.BIN", 0x1B23E, 0x2
.globl spade_heal_turned_forward
spade_heal_turned_forward:
    .incbin "orig/psx-jp/MAGIC/SPADE2.BIN", 0x1B240, 0x10
.globl spade_heal_turned_swing
spade_heal_turned_swing:
    .incbin "orig/psx-jp/MAGIC/SPADE2.BIN", 0x1B250, 0x10
