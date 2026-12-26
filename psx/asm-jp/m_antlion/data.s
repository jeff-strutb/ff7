# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_antlion 801B3DE4 whirlsand_textures
.section .data.whirlsand_textures, "aw", @progbits
.globl whirlsand_textures
whirlsand_textures:
    .incbin "orig/psx-jp/MAGIC/ANTLION.BIN", 0x3DE4, 0x30120
.globl whirlsand_turn
whirlsand_turn:
    .incbin "orig/psx-jp/MAGIC/ANTLION.BIN", 0x33F04, 0x2
.globl D_801E3F06
D_801E3F06:
    .incbin "orig/psx-jp/MAGIC/ANTLION.BIN", 0x33F06, 0x6
.globl whirlsand_space
whirlsand_space:
    .incbin "orig/psx-jp/MAGIC/ANTLION.BIN", 0x33F0C, 0x1C
.globl D_801E3F28
D_801E3F28:
    .incbin "orig/psx-jp/MAGIC/ANTLION.BIN", 0x33F28, 0x4
.globl whirlsand_picture_request
whirlsand_picture_request:
    .incbin "orig/psx-jp/MAGIC/ANTLION.BIN", 0x33F2C, 0x1C
.globl D_801E3F48
D_801E3F48:
    .incbin "orig/psx-jp/MAGIC/ANTLION.BIN", 0x33F48, 0x2
.globl D_801E3F4A
D_801E3F4A:
    .incbin "orig/psx-jp/MAGIC/ANTLION.BIN", 0x33F4A, 0x12
.globl D_801E3F5C
D_801E3F5C:
    .incbin "orig/psx-jp/MAGIC/ANTLION.BIN", 0x33F5C, 0xA
.globl D_801E3F66
D_801E3F66:
    .incbin "orig/psx-jp/MAGIC/ANTLION.BIN", 0x33F66, 0x6
.globl D_801E3F6C
D_801E3F6C:
    .incbin "orig/psx-jp/MAGIC/ANTLION.BIN", 0x33F6C, 0x2
.globl D_801E3F6E
D_801E3F6E:
    .incbin "orig/psx-jp/MAGIC/ANTLION.BIN", 0x33F6E, 0x6
.globl whirlsand_camera_script
whirlsand_camera_script:
    .incbin "orig/psx-jp/MAGIC/ANTLION.BIN", 0x33F74, 0x54
.globl whirlsand_pit
whirlsand_pit:
    .word whirlsand_textures
.globl ground_picture_view
ground_picture_view:
    .incbin "orig/psx-jp/MAGIC/ANTLION.BIN", 0x33FCC, 0x20
.globl ground_picture_place
ground_picture_place:
    .incbin "orig/psx-jp/MAGIC/ANTLION.BIN", 0x33FEC, 0x10
.globl D_801E3FFC
D_801E3FFC:
    .incbin "orig/psx-jp/MAGIC/ANTLION.BIN", 0x33FFC, 0xC
.globl D_801E4008
D_801E4008:
    .incbin "orig/psx-jp/MAGIC/ANTLION.BIN", 0x34008, 0x4
.globl ground_picture_area
ground_picture_area:
    .incbin "orig/psx-jp/MAGIC/ANTLION.BIN", 0x3400C, 0x8
.globl whirlsand_ground_side
whirlsand_ground_side:
    .incbin "orig/psx-jp/MAGIC/ANTLION.BIN", 0x34014, 0x4
.globl whirlsand_ground_work
whirlsand_ground_work:
    .incbin "orig/psx-jp/MAGIC/ANTLION.BIN", 0x34018, 0x8
.globl whirlsand_sand_side
whirlsand_sand_side:
    .incbin "orig/psx-jp/MAGIC/ANTLION.BIN", 0x34020, 0x4
.globl whirlsand_sand_work
whirlsand_sand_work:
    .incbin "orig/psx-jp/MAGIC/ANTLION.BIN", 0x34024, 0x4
.globl whirlsand_sand_turn_a
whirlsand_sand_turn_a:
    .incbin "orig/psx-jp/MAGIC/ANTLION.BIN", 0x34028, 0x2
.globl D_801E402A
D_801E402A:
    .incbin "orig/psx-jp/MAGIC/ANTLION.BIN", 0x3402A, 0x6
.globl whirlsand_sand_turn_b
whirlsand_sand_turn_b:
    .incbin "orig/psx-jp/MAGIC/ANTLION.BIN", 0x34030, 0x2
.globl D_801E4032
D_801E4032:
    .incbin "orig/psx-jp/MAGIC/ANTLION.BIN", 0x34032, 0x6
.globl whirlsand_shadow_request
whirlsand_shadow_request:
    .incbin "orig/psx-jp/MAGIC/ANTLION.BIN", 0x34038, 0x10
.globl whirlsand_shadow_work
whirlsand_shadow_work:
    .incbin "orig/psx-jp/MAGIC/ANTLION.BIN", 0x34048, 0x6
.globl D_801E404E
D_801E404E:
    .incbin "orig/psx-jp/MAGIC/ANTLION.BIN", 0x3404E, 0x6
.globl whirlsand_victim_work
whirlsand_victim_work:
    .incbin "orig/psx-jp/MAGIC/ANTLION.BIN", 0x34054, 0x4
.globl whirlsand_grain_colour
whirlsand_grain_colour:
    .incbin "orig/psx-jp/MAGIC/ANTLION.BIN", 0x34058, 0x4
.globl whirlsand_grain_work
whirlsand_grain_work:
    .incbin "orig/psx-jp/MAGIC/ANTLION.BIN", 0x3405C, 0x4
.globl whirlsand_grain_amount
whirlsand_grain_amount:
    .incbin "orig/psx-jp/MAGIC/ANTLION.BIN", 0x34060, 0x24
