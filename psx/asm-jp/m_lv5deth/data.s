# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_lv5deth 801B05E0 level5_death_textures
.section .data.level5_death_textures, "aw", @progbits
.globl level5_death_textures
level5_death_textures:
    .incbin "orig/psx-jp/MAGIC/LV5DETH.BIN", 0x5E0, 0x10288
.globl level5_death_light_model
level5_death_light_model:
    .incbin "orig/psx-jp/MAGIC/LV5DETH.BIN", 0x10868, 0x5E0
.globl D_801C0E48
D_801C0E48:
    .incbin "orig/psx-jp/MAGIC/LV5DETH.BIN", 0x10E48, 0x1
.globl D_801C0E49
D_801C0E49:
    .incbin "orig/psx-jp/MAGIC/LV5DETH.BIN", 0x10E49, 0x1
.globl D_801C0E4A
D_801C0E4A:
    .incbin "orig/psx-jp/MAGIC/LV5DETH.BIN", 0x10E4A, 0x2
.globl D_801C0E4C
D_801C0E4C:
    .incbin "orig/psx-jp/MAGIC/LV5DETH.BIN", 0x10E4C, 0x4
.globl level5_death_first_packet_buffer
level5_death_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/LV5DETH.BIN", 0x10E50, 0xC000
.globl level5_death_second_packet_buffer
level5_death_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/LV5DETH.BIN", 0x1CE50, 0xC000
.globl level5_death_packet_pointer
level5_death_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/LV5DETH.BIN", 0x28E50, 0x4
.globl level5_death_packet_task
level5_death_packet_task:
    .incbin "orig/psx-jp/MAGIC/LV5DETH.BIN", 0x28E54, 0x4
.globl level5_death_targets_left
level5_death_targets_left:
    .incbin "orig/psx-jp/MAGIC/LV5DETH.BIN", 0x28E58, 0x4
