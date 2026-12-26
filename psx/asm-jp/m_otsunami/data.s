# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_otsunami 801B0D20 big_wave_textures
.section .data.big_wave_textures, "aw", @progbits
.globl big_wave_textures
big_wave_textures:
    .incbin "orig/psx-jp/MAGIC/OTSUNAMI.BIN", 0xD20, 0x10250
.globl big_wave_direction
big_wave_direction:
    .incbin "orig/psx-jp/MAGIC/OTSUNAMI.BIN", 0x10F70, 0xC
.globl D_801C0F7C
D_801C0F7C:
    .incbin "orig/psx-jp/MAGIC/OTSUNAMI.BIN", 0x10F7C, 0x4
.globl big_wave_splash_animations
big_wave_splash_animations:
    .incbin "orig/psx-jp/MAGIC/OTSUNAMI.BIN", 0x10F80, 0x8
.globl big_wave_light
big_wave_light:
    .incbin "orig/psx-jp/MAGIC/OTSUNAMI.BIN", 0x10F88, 0x2
.globl big_wave_speed
big_wave_speed:
    .incbin "orig/psx-jp/MAGIC/OTSUNAMI.BIN", 0x10F8A, 0x2
.globl big_wave_packet_buffers
big_wave_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/OTSUNAMI.BIN", 0x10F8C, 0x18000
.globl big_wave_packet_pointer
big_wave_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/OTSUNAMI.BIN", 0x28F8C, 0x4
.globl big_wave_sines
big_wave_sines:
    .incbin "orig/psx-jp/MAGIC/OTSUNAMI.BIN", 0x28F90, 0x200
.globl D_801D9190
D_801D9190:
    .incbin "orig/psx-jp/MAGIC/OTSUNAMI.BIN", 0x29190, 0x1E00
.globl big_wave_targets
big_wave_targets:
    .incbin "orig/psx-jp/MAGIC/OTSUNAMI.BIN", 0x2AF90, 0x4
