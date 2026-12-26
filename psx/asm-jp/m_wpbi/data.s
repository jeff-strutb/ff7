# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_wpbi 801B0E90 quicksilver_model
.section .data.quicksilver_model, "aw", @progbits
.globl quicksilver_model
quicksilver_model:
    .incbin "orig/psx-jp/MAGIC/WPBI.BIN", 0xE90, 0x604
.globl shotgun_model
shotgun_model:
    .incbin "orig/psx-jp/MAGIC/WPBI.BIN", 0x1494, 0x97C
.globl shortbarrel_model
shortbarrel_model:
    .incbin "orig/psx-jp/MAGIC/WPBI.BIN", 0x1E10, 0xAA4
.globl lariat_model
lariat_model:
    .incbin "orig/psx-jp/MAGIC/WPBI.BIN", 0x28B4, 0x8D4
.globl winchester_model
winchester_model:
    .incbin "orig/psx-jp/MAGIC/WPBI.BIN", 0x3188, 0xA84
.globl peacemaker_model
peacemaker_model:
    .incbin "orig/psx-jp/MAGIC/WPBI.BIN", 0x3C0C, 0x9B4
.globl buntline_model
buntline_model:
    .incbin "orig/psx-jp/MAGIC/WPBI.BIN", 0x45C0, 0x9B4
.globl long_barrel_r_model
long_barrel_r_model:
    .incbin "orig/psx-jp/MAGIC/WPBI.BIN", 0x4F74, 0xA18
.globl silver_rifle_model
silver_rifle_model:
    .incbin "orig/psx-jp/MAGIC/WPBI.BIN", 0x598C, 0x944
.globl sniper_cr_model
sniper_cr_model:
    .incbin "orig/psx-jp/MAGIC/WPBI.BIN", 0x62D0, 0x8D4
.globl supershot_st_model
supershot_st_model:
    .incbin "orig/psx-jp/MAGIC/WPBI.BIN", 0x6BA4, 0x9C0
.globl outsider_model
outsider_model:
    .incbin "orig/psx-jp/MAGIC/WPBI.BIN", 0x7564, 0xA54
.globl death_penalty_model
death_penalty_model:
    .incbin "orig/psx-jp/MAGIC/WPBI.BIN", 0x7FB8, 0x9E4
.globl vincent_model_axis
vincent_model_axis:
    .incbin "orig/psx-jp/MAGIC/WPBI.BIN", 0x899C, 0x10
.globl vincent_first_packet_buffer
vincent_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/WPBI.BIN", 0x89AC, 0xC000
.globl vincent_second_packet_buffer
vincent_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/WPBI.BIN", 0x149AC, 0xC000
.globl vincent_packet_pointer
vincent_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/WPBI.BIN", 0x209AC, 0x4
.globl vincent_packet_task
vincent_packet_task:
    .incbin "orig/psx-jp/MAGIC/WPBI.BIN", 0x209B0, 0x4
.globl vincent_throw_target_mask
vincent_throw_target_mask:
    .incbin "orig/psx-jp/MAGIC/WPBI.BIN", 0x209B4, 0x4
.globl vincent_throw_target
vincent_throw_target:
    .incbin "orig/psx-jp/MAGIC/WPBI.BIN", 0x209B8, 0x4
.globl vincent_throw_thrower
vincent_throw_thrower:
    .incbin "orig/psx-jp/MAGIC/WPBI.BIN", 0x209BC, 0x4
.globl vincent_throw_target_place
vincent_throw_target_place:
    .incbin "orig/psx-jp/MAGIC/WPBI.BIN", 0x209C0, 0x2
.globl D_801D09C2
D_801D09C2:
    .incbin "orig/psx-jp/MAGIC/WPBI.BIN", 0x209C2, 0x2
.globl D_801D09C4
D_801D09C4:
    .incbin "orig/psx-jp/MAGIC/WPBI.BIN", 0x209C4, 0x4
.globl vincent_throw_start_place
vincent_throw_start_place:
    .incbin "orig/psx-jp/MAGIC/WPBI.BIN", 0x209C8, 0x2
.globl D_801D09CA
D_801D09CA:
    .incbin "orig/psx-jp/MAGIC/WPBI.BIN", 0x209CA, 0x2
.globl D_801D09CC
D_801D09CC:
    .incbin "orig/psx-jp/MAGIC/WPBI.BIN", 0x209CC, 0x2
.globl D_801D09CE
D_801D09CE:
    .incbin "orig/psx-jp/MAGIC/WPBI.BIN", 0x209CE, 0x2
.globl vincent_throw_facing
vincent_throw_facing:
    .incbin "orig/psx-jp/MAGIC/WPBI.BIN", 0x209D0, 0x10
.globl vincent_throw_direction
vincent_throw_direction:
    .incbin "orig/psx-jp/MAGIC/WPBI.BIN", 0x209E0, 0x10
.globl vincent_throw_model
vincent_throw_model:
    .incbin "orig/psx-jp/MAGIC/WPBI.BIN", 0x209F0, 0x4
.globl vincent_throw_motion
vincent_throw_motion:
    .incbin "orig/psx-jp/MAGIC/WPBI.BIN", 0x209F4, 0x4
