# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_beam 801B1630 emerald_laser_textures
.section .data.emerald_laser_textures, "aw", @progbits
.globl emerald_laser_textures
emerald_laser_textures:
    .incbin "orig/psx-jp/MAGIC/BEAM.BIN", 0x1630, 0x14348
.globl emerald_beam_model
emerald_beam_model:
    .incbin "orig/psx-jp/MAGIC/BEAM.BIN", 0x15978, 0xA6C
.globl emerald_beam_model_second_colour
emerald_beam_model_second_colour:
    .incbin "orig/psx-jp/MAGIC/BEAM.BIN", 0x163E4, 0xA6C
.globl emerald_light_model
emerald_light_model:
    .incbin "orig/psx-jp/MAGIC/BEAM.BIN", 0x16E50, 0x5BC
.globl emerald_light_model_second_colour
emerald_light_model_second_colour:
    .incbin "orig/psx-jp/MAGIC/BEAM.BIN", 0x1740C, 0x5BC
.globl emerald_beam_flat_side
emerald_beam_flat_side:
    .incbin "orig/psx-jp/MAGIC/BEAM.BIN", 0x179C8, 0x10
.globl emerald_beam_axis
emerald_beam_axis:
    .incbin "orig/psx-jp/MAGIC/BEAM.BIN", 0x179D8, 0x14
.globl D_801C79EC
D_801C79EC:
    .incbin "orig/psx-jp/MAGIC/BEAM.BIN", 0x179EC, 0x1
.globl D_801C79ED
D_801C79ED:
    .incbin "orig/psx-jp/MAGIC/BEAM.BIN", 0x179ED, 0x1
.globl D_801C79EE
D_801C79EE:
    .incbin "orig/psx-jp/MAGIC/BEAM.BIN", 0x179EE, 0xA
.globl D_801C79F8
D_801C79F8:
    .incbin "orig/psx-jp/MAGIC/BEAM.BIN", 0x179F8, 0x1
.globl D_801C79F9
D_801C79F9:
    .incbin "orig/psx-jp/MAGIC/BEAM.BIN", 0x179F9, 0x1
.globl D_801C79FA
D_801C79FA:
    .incbin "orig/psx-jp/MAGIC/BEAM.BIN", 0x179FA, 0x2
.globl D_801C79FC
D_801C79FC:
    .incbin "orig/psx-jp/MAGIC/BEAM.BIN", 0x179FC, 0x4
.globl emerald_first_packet_buffer
emerald_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/BEAM.BIN", 0x17A00, 0xC000
.globl emerald_second_packet_buffer
emerald_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/BEAM.BIN", 0x23A00, 0xC000
.globl emerald_packet_pointer
emerald_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/BEAM.BIN", 0x2FA00, 0x4
.globl emerald_packet_task
emerald_packet_task:
    .incbin "orig/psx-jp/MAGIC/BEAM.BIN", 0x2FA04, 0x4
.globl emerald_targets
emerald_targets:
    .incbin "orig/psx-jp/MAGIC/BEAM.BIN", 0x2FA08, 0x4
.globl emerald_target
emerald_target:
    .incbin "orig/psx-jp/MAGIC/BEAM.BIN", 0x2FA0C, 0x4
.globl emerald_attacker
emerald_attacker:
    .incbin "orig/psx-jp/MAGIC/BEAM.BIN", 0x2FA10, 0x4
.globl emerald_target_place
emerald_target_place:
    .incbin "orig/psx-jp/MAGIC/BEAM.BIN", 0x2FA14, 0x2
.globl D_801DFA16
D_801DFA16:
    .incbin "orig/psx-jp/MAGIC/BEAM.BIN", 0x2FA16, 0x2
.globl D_801DFA18
D_801DFA18:
    .incbin "orig/psx-jp/MAGIC/BEAM.BIN", 0x2FA18, 0x2
.globl D_801DFA1A
D_801DFA1A:
    .incbin "orig/psx-jp/MAGIC/BEAM.BIN", 0x2FA1A, 0x2
.globl emerald_attacker_place
emerald_attacker_place:
    .incbin "orig/psx-jp/MAGIC/BEAM.BIN", 0x2FA1C, 0x2
.globl D_801DFA1E
D_801DFA1E:
    .incbin "orig/psx-jp/MAGIC/BEAM.BIN", 0x2FA1E, 0x2
.globl D_801DFA20
D_801DFA20:
    .incbin "orig/psx-jp/MAGIC/BEAM.BIN", 0x2FA20, 0x2
.globl D_801DFA22
D_801DFA22:
    .incbin "orig/psx-jp/MAGIC/BEAM.BIN", 0x2FA22, 0x2
.globl emerald_direction
emerald_direction:
    .incbin "orig/psx-jp/MAGIC/BEAM.BIN", 0x2FA24, 0x4
.globl D_801DFA28
D_801DFA28:
    .incbin "orig/psx-jp/MAGIC/BEAM.BIN", 0x2FA28, 0x4
.globl D_801DFA2C
D_801DFA2C:
    .incbin "orig/psx-jp/MAGIC/BEAM.BIN", 0x2FA2C, 0x8
.globl emerald_second_colour
emerald_second_colour:
    .incbin "orig/psx-jp/MAGIC/BEAM.BIN", 0x2FA34, 0x4
