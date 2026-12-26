# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_spade1 801B1258 spade_strike_textures
.section .data.spade_strike_textures, "aw", @progbits
.globl spade_strike_textures
spade_strike_textures:
    .incbin "orig/psx-jp/MAGIC/SPADE1.BIN", 0x1258, 0x1AA8
.globl spade_strike_card_model
spade_strike_card_model:
    .incbin "orig/psx-jp/MAGIC/SPADE1.BIN", 0x2D00, 0x5C
.globl spade_strike_forward_axis
spade_strike_forward_axis:
    .incbin "orig/psx-jp/MAGIC/SPADE1.BIN", 0x2D5C, 0x10
.globl spade_strike_swing_axis
spade_strike_swing_axis:
    .incbin "orig/psx-jp/MAGIC/SPADE1.BIN", 0x2D6C, 0x10
.globl spade_strike_first_packet_buffer
spade_strike_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/SPADE1.BIN", 0x2D7C, 0xC000
.globl spade_strike_second_packet_buffer
spade_strike_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/SPADE1.BIN", 0xED7C, 0xC000
.globl spade_strike_packet_pointer
spade_strike_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/SPADE1.BIN", 0x1AD7C, 0x4
.globl spade_strike_packet_task
spade_strike_packet_task:
    .incbin "orig/psx-jp/MAGIC/SPADE1.BIN", 0x1AD80, 0x4
.globl spade_strike_targets
spade_strike_targets:
    .incbin "orig/psx-jp/MAGIC/SPADE1.BIN", 0x1AD84, 0x4
.globl spade_strike_target
spade_strike_target:
    .incbin "orig/psx-jp/MAGIC/SPADE1.BIN", 0x1AD88, 0x4
.globl spade_strike_attacker
spade_strike_attacker:
    .incbin "orig/psx-jp/MAGIC/SPADE1.BIN", 0x1AD8C, 0x4
.globl spade_strike_card_place
spade_strike_card_place:
    .incbin "orig/psx-jp/MAGIC/SPADE1.BIN", 0x1AD90, 0x2
.globl D_801CAD92
D_801CAD92:
    .incbin "orig/psx-jp/MAGIC/SPADE1.BIN", 0x1AD92, 0x4
.globl D_801CAD96
D_801CAD96:
    .incbin "orig/psx-jp/MAGIC/SPADE1.BIN", 0x1AD96, 0x2
.globl spade_strike_turned_forward
spade_strike_turned_forward:
    .incbin "orig/psx-jp/MAGIC/SPADE1.BIN", 0x1AD98, 0x10
.globl spade_strike_turned_swing
spade_strike_turned_swing:
    .incbin "orig/psx-jp/MAGIC/SPADE1.BIN", 0x1ADA8, 0x10
