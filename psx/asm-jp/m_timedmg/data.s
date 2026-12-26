# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_timedmg 801B1834 time_damage_textures
.section .data.time_damage_textures, "aw", @progbits
.globl time_damage_textures
time_damage_textures:
    .incbin "orig/psx-jp/MAGIC/TIMEDMG.BIN", 0x1834, 0x192C
.globl time_damage_disc_width
time_damage_disc_width:
    .incbin "orig/psx-jp/MAGIC/TIMEDMG.BIN", 0x3160, 0x4
.globl time_damage_disc_radius
time_damage_disc_radius:
    .incbin "orig/psx-jp/MAGIC/TIMEDMG.BIN", 0x3164, 0x20
.globl D_801B3184
D_801B3184:
    .incbin "orig/psx-jp/MAGIC/TIMEDMG.BIN", 0x3184, 0x4
.globl time_damage_light_request
time_damage_light_request:
    .incbin "orig/psx-jp/MAGIC/TIMEDMG.BIN", 0x3188, 0x4
.globl D_801B318C
D_801B318C:
    .incbin "orig/psx-jp/MAGIC/TIMEDMG.BIN", 0x318C, 0x1
.globl D_801B318D
D_801B318D:
    .incbin "orig/psx-jp/MAGIC/TIMEDMG.BIN", 0x318D, 0x1
.globl D_801B318E
D_801B318E:
    .incbin "orig/psx-jp/MAGIC/TIMEDMG.BIN", 0x318E, 0xE
.globl time_damage_light_matrix
time_damage_light_matrix:
    .incbin "orig/psx-jp/MAGIC/TIMEDMG.BIN", 0x319C, 0x20
.globl time_damage_hand_request
time_damage_hand_request:
    .incbin "orig/psx-jp/MAGIC/TIMEDMG.BIN", 0x31BC, 0x4
.globl D_801B31C0
D_801B31C0:
    .incbin "orig/psx-jp/MAGIC/TIMEDMG.BIN", 0x31C0, 0x1
.globl D_801B31C1
D_801B31C1:
    .incbin "orig/psx-jp/MAGIC/TIMEDMG.BIN", 0x31C1, 0x1
.globl D_801B31C2
D_801B31C2:
    .incbin "orig/psx-jp/MAGIC/TIMEDMG.BIN", 0x31C2, 0x1
.globl D_801B31C3
D_801B31C3:
    .incbin "orig/psx-jp/MAGIC/TIMEDMG.BIN", 0x31C3, 0x5
.globl time_damage_long_hand_scale
time_damage_long_hand_scale:
    .incbin "orig/psx-jp/MAGIC/TIMEDMG.BIN", 0x31C8, 0x10
.globl time_damage_hour_hand_scale
time_damage_hour_hand_scale:
    .incbin "orig/psx-jp/MAGIC/TIMEDMG.BIN", 0x31D8, 0x10
