# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_dethfo 801B0B5C death_force_textures
.section .data.death_force_textures, "aw", @progbits
.globl death_force_textures
death_force_textures:
    .incbin "orig/psx-jp/MAGIC/DETHFO.BIN", 0xB5C, 0x64A8
.globl death_force_sine_less_half
death_force_sine_less_half:
    .incbin "orig/psx-jp/MAGIC/DETHFO.BIN", 0x7004, 0x91C
.globl death_force_light_model
death_force_light_model:
    .incbin "orig/psx-jp/MAGIC/DETHFO.BIN", 0x7920, 0x6E4
.globl death_force_quarter_sine
death_force_quarter_sine:
    .incbin "orig/psx-jp/MAGIC/DETHFO.BIN", 0x8004, 0x808
.globl D_801B880C
D_801B880C:
    .incbin "orig/psx-jp/MAGIC/DETHFO.BIN", 0x880C, 0xC
.globl death_force_first_packet_buffer
death_force_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/DETHFO.BIN", 0x8818, 0xC000
.globl death_force_second_packet_buffer
death_force_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/DETHFO.BIN", 0x14818, 0xC000
.globl death_force_packet_pointer
death_force_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/DETHFO.BIN", 0x20818, 0x4
.globl death_force_packet_task
death_force_packet_task:
    .incbin "orig/psx-jp/MAGIC/DETHFO.BIN", 0x2081C, 0x4
.globl death_force_target
death_force_target:
    .incbin "orig/psx-jp/MAGIC/DETHFO.BIN", 0x20820, 0x4
