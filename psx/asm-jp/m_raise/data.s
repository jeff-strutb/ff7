# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_raise 801B2084 life_2_textures
.section .data.life_2_textures, "aw", @progbits
.globl life_2_textures
life_2_textures:
    .incbin "orig/psx-jp/MAGIC/RAISE.BIN", 0x2084, 0x60BC
.globl life_2_beam_model
life_2_beam_model:
    .incbin "orig/psx-jp/MAGIC/RAISE.BIN", 0x8140, 0x734
.globl life_battle_data
life_battle_data:
    .incbin "orig/psx-jp/MAGIC/RAISE.BIN", 0x8874, 0xB46C
.globl D_801C3CE0
D_801C3CE0:
    .incbin "orig/psx-jp/MAGIC/RAISE.BIN", 0x13CE0, 0xA
.globl D_801C3CEA
D_801C3CEA:
    .incbin "orig/psx-jp/MAGIC/RAISE.BIN", 0x13CEA, 0x6
.globl D_801C3CF0
D_801C3CF0:
    .incbin "orig/psx-jp/MAGIC/RAISE.BIN", 0x13CF0, 0xA
.globl D_801C3CFA
D_801C3CFA:
    .incbin "orig/psx-jp/MAGIC/RAISE.BIN", 0x13CFA, 0x6
.globl D_801C3D00
D_801C3D00:
    .incbin "orig/psx-jp/MAGIC/RAISE.BIN", 0x13D00, 0x1
.globl D_801C3D01
D_801C3D01:
    .incbin "orig/psx-jp/MAGIC/RAISE.BIN", 0x13D01, 0x1
.globl D_801C3D02
D_801C3D02:
    .incbin "orig/psx-jp/MAGIC/RAISE.BIN", 0x13D02, 0x6
.globl revive_first_packet_buffer
revive_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/RAISE.BIN", 0x13D08, 0xC000
.globl revive_second_packet_buffer
revive_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/RAISE.BIN", 0x1FD08, 0xC000
.globl revive_packets
revive_packets:
    .incbin "orig/psx-jp/MAGIC/RAISE.BIN", 0x2BD08, 0x4
.globl revive_packet_task
revive_packet_task:
    .incbin "orig/psx-jp/MAGIC/RAISE.BIN", 0x2BD0C, 0x4
.globl revive_targets
revive_targets:
    .incbin "orig/psx-jp/MAGIC/RAISE.BIN", 0x2BD10, 0x4
.globl life_2_only_target
life_2_only_target:
    .incbin "orig/psx-jp/MAGIC/RAISE.BIN", 0x2BD14, 0x4
.globl revive_caster
revive_caster:
    .incbin "orig/psx-jp/MAGIC/RAISE.BIN", 0x2BD18, 0x4
.globl revive_second_form
revive_second_form:
    .incbin "orig/psx-jp/MAGIC/RAISE.BIN", 0x2BD1C, 0x4
.globl life_2_saved_looks
life_2_saved_looks:
    .incbin "orig/psx-jp/MAGIC/RAISE.BIN", 0x2BD20, 0x2
.globl D_801DBD22
D_801DBD22:
    .incbin "orig/psx-jp/MAGIC/RAISE.BIN", 0x2BD22, 0x2
.globl D_801DBD24
D_801DBD24:
    .incbin "orig/psx-jp/MAGIC/RAISE.BIN", 0x2BD24, 0x1
.globl D_801DBD25
D_801DBD25:
    .incbin "orig/psx-jp/MAGIC/RAISE.BIN", 0x2BD25, 0x1
.globl D_801DBD26
D_801DBD26:
    .incbin "orig/psx-jp/MAGIC/RAISE.BIN", 0x2BD26, 0x4A
