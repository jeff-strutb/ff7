# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_daionpa 801B0E98 great_sound_wave_textures
.section .data.great_sound_wave_textures, "aw", @progbits
.globl great_sound_wave_textures
great_sound_wave_textures:
    .incbin "orig/psx-jp/MAGIC/DAIONPA.BIN", 0xE98, 0x23580
.globl D_801D4418
D_801D4418:
    .incbin "orig/psx-jp/MAGIC/DAIONPA.BIN", 0x24418, 0x4
.globl great_sound_wave_spark_animations
great_sound_wave_spark_animations:
    .incbin "orig/psx-jp/MAGIC/DAIONPA.BIN", 0x2441C, 0x22
.globl D_801D443E
D_801D443E:
    .incbin "orig/psx-jp/MAGIC/DAIONPA.BIN", 0x2443E, 0x6
.globl great_sound_wave_light_turn
great_sound_wave_light_turn:
    .incbin "orig/psx-jp/MAGIC/DAIONPA.BIN", 0x24444, 0x8
.globl great_sound_wave_rainbow_brightness
great_sound_wave_rainbow_brightness:
    .incbin "orig/psx-jp/MAGIC/DAIONPA.BIN", 0x2444C, 0x8
.globl D_801D4454
D_801D4454:
    .incbin "orig/psx-jp/MAGIC/DAIONPA.BIN", 0x24454, 0x16
.globl D_801D446A
D_801D446A:
    .incbin "orig/psx-jp/MAGIC/DAIONPA.BIN", 0x2446A, 0x6
.globl great_sound_wave_ring_request
great_sound_wave_ring_request:
    .incbin "orig/psx-jp/MAGIC/DAIONPA.BIN", 0x24470, 0x4
.globl D_801D4474
D_801D4474:
    .incbin "orig/psx-jp/MAGIC/DAIONPA.BIN", 0x24474, 0x1
.globl D_801D4475
D_801D4475:
    .incbin "orig/psx-jp/MAGIC/DAIONPA.BIN", 0x24475, 0x1
.globl D_801D4476
D_801D4476:
    .incbin "orig/psx-jp/MAGIC/DAIONPA.BIN", 0x24476, 0x6
.globl great_sound_wave_ring_animations
great_sound_wave_ring_animations:
    .incbin "orig/psx-jp/MAGIC/DAIONPA.BIN", 0x2447C, 0x30
.globl great_sound_wave_kept_middle_x
great_sound_wave_kept_middle_x:
    .incbin "orig/psx-jp/MAGIC/DAIONPA.BIN", 0x244AC, 0x4
.globl great_sound_wave_kept_middle_y
great_sound_wave_kept_middle_y:
    .incbin "orig/psx-jp/MAGIC/DAIONPA.BIN", 0x244B0, 0x4
.globl great_sound_wave_packet_buffers
great_sound_wave_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/DAIONPA.BIN", 0x244B4, 0x18000
.globl great_sound_wave_packet_pointer
great_sound_wave_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/DAIONPA.BIN", 0x3C4B4, 0x4
.globl great_sound_wave_targets
great_sound_wave_targets:
    .incbin "orig/psx-jp/MAGIC/DAIONPA.BIN", 0x3C4B8, 0x4
