# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_dise 801B1700 dice_textures
.section .data.dice_textures, "aw", @progbits
.globl dice_textures
dice_textures:
    .incbin "orig/psx-jp/MAGIC/DISE.BIN", 0x1700, 0x4060
.globl die_model
die_model:
    .incbin "orig/psx-jp/MAGIC/DISE.BIN", 0x5760, 0x204
.globl dice_battle_data
dice_battle_data:
    .incbin "orig/psx-jp/MAGIC/DISE.BIN", 0x5964, 0x6BC
.globl die_face_directions
die_face_directions:
    .incbin "orig/psx-jp/MAGIC/DISE.BIN", 0x6020, 0x100
.globl die_up_direction
die_up_direction:
    .incbin "orig/psx-jp/MAGIC/DISE.BIN", 0x6120, 0x10
.globl die_throw_direction
die_throw_direction:
    .incbin "orig/psx-jp/MAGIC/DISE.BIN", 0x6130, 0x10
.globl dice_first_packet_buffer
dice_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/DISE.BIN", 0x6140, 0xC000
.globl dice_second_packet_buffer
dice_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/DISE.BIN", 0x12140, 0xC000
.globl dice_packet_pointer
dice_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/DISE.BIN", 0x1E140, 0x4
.globl dice_buffer_task
dice_buffer_task:
    .incbin "orig/psx-jp/MAGIC/DISE.BIN", 0x1E144, 0x4
.globl dice_targets
dice_targets:
    .incbin "orig/psx-jp/MAGIC/DISE.BIN", 0x1E148, 0x4
.globl dice_target
dice_target:
    .incbin "orig/psx-jp/MAGIC/DISE.BIN", 0x1E14C, 0x4
.globl dice_attacker
dice_attacker:
    .incbin "orig/psx-jp/MAGIC/DISE.BIN", 0x1E150, 0x4
.globl thrown_dice
thrown_dice:
    .incbin "orig/psx-jp/MAGIC/DISE.BIN", 0x1E154, 0x2
.globl D_801CE156
D_801CE156:
    .incbin "orig/psx-jp/MAGIC/DISE.BIN", 0x1E156, 0x2
.globl D_801CE158
D_801CE158:
    .incbin "orig/psx-jp/MAGIC/DISE.BIN", 0x1E158, 0x2
.globl D_801CE15A
D_801CE15A:
    .incbin "orig/psx-jp/MAGIC/DISE.BIN", 0x1E15A, 0x2
.globl D_801CE15C
D_801CE15C:
    .incbin "orig/psx-jp/MAGIC/DISE.BIN", 0x1E15C, 0x2
.globl D_801CE15E
D_801CE15E:
    .incbin "orig/psx-jp/MAGIC/DISE.BIN", 0x1E15E, 0x4
.globl D_801CE162
D_801CE162:
    .incbin "orig/psx-jp/MAGIC/DISE.BIN", 0x1E162, 0x6
.globl D_801CE168
D_801CE168:
    .incbin "orig/psx-jp/MAGIC/DISE.BIN", 0x1E168, 0x16C
.globl thrown_dice_places
thrown_dice_places:
    .incbin "orig/psx-jp/MAGIC/DISE.BIN", 0x1E2D4, 0x2
.globl D_801CE2D6
D_801CE2D6:
    .incbin "orig/psx-jp/MAGIC/DISE.BIN", 0x1E2D6, 0x1
.globl D_801CE2D7
D_801CE2D7:
    .incbin "orig/psx-jp/MAGIC/DISE.BIN", 0x1E2D7, 0x1
.globl D_801CE2D8
D_801CE2D8:
    .incbin "orig/psx-jp/MAGIC/DISE.BIN", 0x1E2D8, 0x2
.globl D_801CE2DA
D_801CE2DA:
    .incbin "orig/psx-jp/MAGIC/DISE.BIN", 0x1E2DA, 0x1
.globl D_801CE2DB
D_801CE2DB:
    .incbin "orig/psx-jp/MAGIC/DISE.BIN", 0x1E2DB, 0x29
