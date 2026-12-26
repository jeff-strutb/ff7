# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_elevator 801B1024 D_801B1024
.section .data.D_801B1024, "aw", @progbits
.globl D_801B1024
D_801B1024:
    .incbin "orig/psx-jp/MAGIC/ELEVATOR.BIN", 0x1024, 0xC8
.globl wall_shot_circle_middle
wall_shot_circle_middle:
    .incbin "orig/psx-jp/MAGIC/ELEVATOR.BIN", 0x10EC, 0x4
.globl D_801B10F0
D_801B10F0:
    .incbin "orig/psx-jp/MAGIC/ELEVATOR.BIN", 0x10F0, 0x4
.globl wall_shot_shard_corner_1
wall_shot_shard_corner_1:
    .incbin "orig/psx-jp/MAGIC/ELEVATOR.BIN", 0x10F4, 0x8
.globl wall_shot_shard_corner_2
wall_shot_shard_corner_2:
    .incbin "orig/psx-jp/MAGIC/ELEVATOR.BIN", 0x10FC, 0x8
.globl wall_shot_shard_corner_3
wall_shot_shard_corner_3:
    .incbin "orig/psx-jp/MAGIC/ELEVATOR.BIN", 0x1104, 0x10
.globl D_801B1114
D_801B1114:
    .incbin "orig/psx-jp/MAGIC/ELEVATOR.BIN", 0x1114, 0x4
.globl wall_shot_star_middle
wall_shot_star_middle:
    .incbin "orig/psx-jp/MAGIC/ELEVATOR.BIN", 0x1118, 0xA
.globl D_801B1122
D_801B1122:
    .incbin "orig/psx-jp/MAGIC/ELEVATOR.BIN", 0x1122, 0x6
.globl wall_shot_shard_speed
wall_shot_shard_speed:
    .incbin "orig/psx-jp/MAGIC/ELEVATOR.BIN", 0x1128, 0x14
.globl wall_shot_sound_given
wall_shot_sound_given:
    .incbin "orig/psx-jp/MAGIC/ELEVATOR.BIN", 0x113C, 0x4
