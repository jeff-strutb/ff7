# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_wpcu 801B0E0C buster_sword_model
.section .data.buster_sword_model, "aw", @progbits
.globl buster_sword_model
buster_sword_model:
    .incbin "orig/psx-jp/MAGIC/WPCU.BIN", 0xE0C, 0x9E0
.globl hardedge_model
hardedge_model:
    .incbin "orig/psx-jp/MAGIC/WPCU.BIN", 0x17EC, 0x940
.globl butterfly_edge_model
butterfly_edge_model:
    .incbin "orig/psx-jp/MAGIC/WPCU.BIN", 0x212C, 0xA6C
.globl enhance_sword_model
enhance_sword_model:
    .incbin "orig/psx-jp/MAGIC/WPCU.BIN", 0x2B98, 0xB4C
.globl organics_model
organics_model:
    .incbin "orig/psx-jp/MAGIC/WPCU.BIN", 0x36E4, 0xB1C
.globl crystal_sword_model
crystal_sword_model:
    .incbin "orig/psx-jp/MAGIC/WPCU.BIN", 0x4200, 0xB54
.globl force_stealer_model
force_stealer_model:
    .incbin "orig/psx-jp/MAGIC/WPCU.BIN", 0x4D54, 0xDF4
.globl rune_blade_model
rune_blade_model:
    .incbin "orig/psx-jp/MAGIC/WPCU.BIN", 0x5B48, 0xBD0
.globl murasame_model
murasame_model:
    .incbin "orig/psx-jp/MAGIC/WPCU.BIN", 0x6718, 0x7C0
.globl nail_bat_model
nail_bat_model:
    .incbin "orig/psx-jp/MAGIC/WPCU.BIN", 0x6ED8, 0xA24
.globl yoshiyuki_model
yoshiyuki_model:
    .incbin "orig/psx-jp/MAGIC/WPCU.BIN", 0x78FC, 0x87C
.globl apocalypse_model
apocalypse_model:
    .incbin "orig/psx-jp/MAGIC/WPCU.BIN", 0x8178, 0xDDC
.globl heavens_cloud_model
heavens_cloud_model:
    .incbin "orig/psx-jp/MAGIC/WPCU.BIN", 0x8F54, 0x9DC
.globl ragnarok_model
ragnarok_model:
    .incbin "orig/psx-jp/MAGIC/WPCU.BIN", 0x9930, 0xB94
.globl ultima_weapon_model
ultima_weapon_model:
    .incbin "orig/psx-jp/MAGIC/WPCU.BIN", 0xA4C4, 0xD14
.globl cloud_model_axis
cloud_model_axis:
    .incbin "orig/psx-jp/MAGIC/WPCU.BIN", 0xB1D8, 0x10
.globl cloud_first_packet_buffer
cloud_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/WPCU.BIN", 0xB1E8, 0xC000
.globl cloud_second_packet_buffer
cloud_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/WPCU.BIN", 0x171E8, 0xC000
.globl cloud_packet_pointer
cloud_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/WPCU.BIN", 0x231E8, 0x4
.globl cloud_packet_task
cloud_packet_task:
    .incbin "orig/psx-jp/MAGIC/WPCU.BIN", 0x231EC, 0x4
.globl cloud_throw_target_mask
cloud_throw_target_mask:
    .incbin "orig/psx-jp/MAGIC/WPCU.BIN", 0x231F0, 0x4
.globl cloud_throw_target
cloud_throw_target:
    .incbin "orig/psx-jp/MAGIC/WPCU.BIN", 0x231F4, 0x4
.globl cloud_throw_thrower
cloud_throw_thrower:
    .incbin "orig/psx-jp/MAGIC/WPCU.BIN", 0x231F8, 0x4
.globl cloud_throw_target_place
cloud_throw_target_place:
    .incbin "orig/psx-jp/MAGIC/WPCU.BIN", 0x231FC, 0x2
.globl D_801D31FE
D_801D31FE:
    .incbin "orig/psx-jp/MAGIC/WPCU.BIN", 0x231FE, 0x2
.globl D_801D3200
D_801D3200:
    .incbin "orig/psx-jp/MAGIC/WPCU.BIN", 0x23200, 0x4
.globl cloud_throw_start_place
cloud_throw_start_place:
    .incbin "orig/psx-jp/MAGIC/WPCU.BIN", 0x23204, 0x2
.globl D_801D3206
D_801D3206:
    .incbin "orig/psx-jp/MAGIC/WPCU.BIN", 0x23206, 0x2
.globl D_801D3208
D_801D3208:
    .incbin "orig/psx-jp/MAGIC/WPCU.BIN", 0x23208, 0x2
.globl D_801D320A
D_801D320A:
    .incbin "orig/psx-jp/MAGIC/WPCU.BIN", 0x2320A, 0x2
.globl cloud_throw_facing
cloud_throw_facing:
    .incbin "orig/psx-jp/MAGIC/WPCU.BIN", 0x2320C, 0x10
.globl cloud_throw_direction
cloud_throw_direction:
    .incbin "orig/psx-jp/MAGIC/WPCU.BIN", 0x2321C, 0x10
.globl cloud_throw_model
cloud_throw_model:
    .incbin "orig/psx-jp/MAGIC/WPCU.BIN", 0x2322C, 0x4
.globl cloud_throw_motion
cloud_throw_motion:
    .incbin "orig/psx-jp/MAGIC/WPCU.BIN", 0x23230, 0x4
