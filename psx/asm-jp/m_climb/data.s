# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_climb 801B0BBC climhazzard_textures
.section .data.climhazzard_textures, "aw", @progbits
.globl climhazzard_textures
climhazzard_textures:
    .incbin "orig/psx-jp/MAGIC/CLIMB.BIN", 0xBBC, 0x4044
.globl D_801B4C00
D_801B4C00:
    .incbin "orig/psx-jp/MAGIC/CLIMB.BIN", 0x4C00, 0x1FC
.globl climhazzard_battle_data
climhazzard_battle_data:
    .incbin "orig/psx-jp/MAGIC/CLIMB.BIN", 0x4DFC, 0x18C4
.globl climhazzard_trail_colour
climhazzard_trail_colour:
    .incbin "orig/psx-jp/MAGIC/CLIMB.BIN", 0x66C0, 0x4
.globl climhazzard_blade_ends
climhazzard_blade_ends:
    .incbin "orig/psx-jp/MAGIC/CLIMB.BIN", 0x66C4, 0x10
.globl climhazzard_trail_work
climhazzard_trail_work:
    .incbin "orig/psx-jp/MAGIC/CLIMB.BIN", 0x66D4, 0xC
.globl D_801B66E0
D_801B66E0:
    .incbin "orig/psx-jp/MAGIC/CLIMB.BIN", 0x66E0, 0x4
.globl climhazzard_flash_work
climhazzard_flash_work:
    .incbin "orig/psx-jp/MAGIC/CLIMB.BIN", 0x66E4, 0x4
