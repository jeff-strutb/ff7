# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_gesui 801B0E9C sewage_wave_textures
.section .data.sewage_wave_textures, "aw", @progbits
.globl sewage_wave_textures
sewage_wave_textures:
    .incbin "orig/psx-jp/MAGIC/GESUI.BIN", 0xE9C, 0x10250
.globl sewage_wave_direction
sewage_wave_direction:
    .incbin "orig/psx-jp/MAGIC/GESUI.BIN", 0x110EC, 0xC
.globl D_801C10F8
D_801C10F8:
    .incbin "orig/psx-jp/MAGIC/GESUI.BIN", 0x110F8, 0x4
.globl sewage_wave_splash_animations
sewage_wave_splash_animations:
    .incbin "orig/psx-jp/MAGIC/GESUI.BIN", 0x110FC, 0x8
.globl sewage_wave_light
sewage_wave_light:
    .incbin "orig/psx-jp/MAGIC/GESUI.BIN", 0x11104, 0x2
.globl sewage_wave_speed
sewage_wave_speed:
    .incbin "orig/psx-jp/MAGIC/GESUI.BIN", 0x11106, 0x2
.globl sewage_wave_packet_buffers
sewage_wave_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/GESUI.BIN", 0x11108, 0x18000
.globl sewage_wave_packets
sewage_wave_packets:
    .incbin "orig/psx-jp/MAGIC/GESUI.BIN", 0x29108, 0x4
.globl sewage_wave_sines
sewage_wave_sines:
    .incbin "orig/psx-jp/MAGIC/GESUI.BIN", 0x2910C, 0x200
.globl D_801D930C
D_801D930C:
    .incbin "orig/psx-jp/MAGIC/GESUI.BIN", 0x2930C, 0x1E00
.globl sewage_wave_targets
sewage_wave_targets:
    .incbin "orig/psx-jp/MAGIC/GESUI.BIN", 0x2B10C, 0x4
