# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_daichi 801B0BB0 earth_breath_textures
.section .data.earth_breath_textures, "aw", @progbits
.globl earth_breath_textures
earth_breath_textures:
    .incbin "orig/psx-jp/MAGIC/DAICHI.BIN", 0xBB0, 0x6064
.globl D_801B6C14
D_801B6C14:
    .incbin "orig/psx-jp/MAGIC/DAICHI.BIN", 0x6C14, 0xF4
.globl earth_breath_tail_count
earth_breath_tail_count:
    .incbin "orig/psx-jp/MAGIC/DAICHI.BIN", 0x6D08, 0x4
.globl earth_breath_battle_data
earth_breath_battle_data:
    .incbin "orig/psx-jp/MAGIC/DAICHI.BIN", 0x6D0C, 0xA74
.globl D_801B7780
D_801B7780:
    .incbin "orig/psx-jp/MAGIC/DAICHI.BIN", 0x7780, 0x4
.globl earth_breath_tail_work
earth_breath_tail_work:
    .incbin "orig/psx-jp/MAGIC/DAICHI.BIN", 0x7784, 0x4
.globl earth_breath_light_place
earth_breath_light_place:
    .incbin "orig/psx-jp/MAGIC/DAICHI.BIN", 0x7788, 0x4
.globl earth_breath_start_angle
earth_breath_start_angle:
    .incbin "orig/psx-jp/MAGIC/DAICHI.BIN", 0x778C, 0x4
