# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_club1 801B14E4 club_quake_textures
.section .data.club_quake_textures, "aw", @progbits
.globl club_quake_textures
club_quake_textures:
    .incbin "orig/psx-jp/MAGIC/CLUB1.BIN", 0x14E4, 0x1BA80
.globl club_quake_card_model
club_quake_card_model:
    .incbin "orig/psx-jp/MAGIC/CLUB1.BIN", 0x1CF64, 0x5C
.globl club_quake_block_model
club_quake_block_model:
    .incbin "orig/psx-jp/MAGIC/CLUB1.BIN", 0x1CFC0, 0x6DC
.globl club_quake_forward_axis
club_quake_forward_axis:
    .incbin "orig/psx-jp/MAGIC/CLUB1.BIN", 0x1D69C, 0x10
.globl club_quake_swing_axis
club_quake_swing_axis:
    .incbin "orig/psx-jp/MAGIC/CLUB1.BIN", 0x1D6AC, 0x10
.globl club_quake_first_packet_buffer
club_quake_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/CLUB1.BIN", 0x1D6BC, 0xC000
.globl club_quake_second_packet_buffer
club_quake_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/CLUB1.BIN", 0x296BC, 0xC000
.globl club_quake_packet_pointer
club_quake_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/CLUB1.BIN", 0x356BC, 0x4
.globl club_quake_packet_task
club_quake_packet_task:
    .incbin "orig/psx-jp/MAGIC/CLUB1.BIN", 0x356C0, 0x4
.globl club_quake_targets
club_quake_targets:
    .incbin "orig/psx-jp/MAGIC/CLUB1.BIN", 0x356C4, 0x4
.globl club_quake_target
club_quake_target:
    .incbin "orig/psx-jp/MAGIC/CLUB1.BIN", 0x356C8, 0x4
.globl club_quake_attacker
club_quake_attacker:
    .incbin "orig/psx-jp/MAGIC/CLUB1.BIN", 0x356CC, 0x4
.globl club_quake_card_place
club_quake_card_place:
    .incbin "orig/psx-jp/MAGIC/CLUB1.BIN", 0x356D0, 0x2
.globl D_801E56D2
D_801E56D2:
    .incbin "orig/psx-jp/MAGIC/CLUB1.BIN", 0x356D2, 0x4
.globl D_801E56D6
D_801E56D6:
    .incbin "orig/psx-jp/MAGIC/CLUB1.BIN", 0x356D6, 0x2
.globl club_quake_turned_forward
club_quake_turned_forward:
    .incbin "orig/psx-jp/MAGIC/CLUB1.BIN", 0x356D8, 0x10
.globl club_quake_turned_swing
club_quake_turned_swing:
    .incbin "orig/psx-jp/MAGIC/CLUB1.BIN", 0x356E8, 0x10
