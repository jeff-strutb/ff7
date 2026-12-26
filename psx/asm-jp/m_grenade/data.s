# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_grenade 801B0FDC grenade_movements
.section .data.grenade_movements, "aw", @progbits
.globl grenade_movements
grenade_movements:
    .incbin "orig/psx-jp/MAGIC/GRENADE.BIN", 0xFDC, 0xE68
.globl grenade_bomb_textures
grenade_bomb_textures:
    .incbin "orig/psx-jp/MAGIC/GRENADE.BIN", 0x1E44, 0x22470
.globl grenade_smoke_frames
grenade_smoke_frames:
    .incbin "orig/psx-jp/MAGIC/GRENADE.BIN", 0x242B4, 0xB3C
.globl grenade_fireball_request_1
grenade_fireball_request_1:
    .incbin "orig/psx-jp/MAGIC/GRENADE.BIN", 0x24DF0, 0xA
.globl D_801D4DFA
D_801D4DFA:
    .incbin "orig/psx-jp/MAGIC/GRENADE.BIN", 0x24DFA, 0x6
.globl grenade_fireball_request_2
grenade_fireball_request_2:
    .incbin "orig/psx-jp/MAGIC/GRENADE.BIN", 0x24E00, 0xA
.globl D_801D4E0A
D_801D4E0A:
    .incbin "orig/psx-jp/MAGIC/GRENADE.BIN", 0x24E0A, 0x6
.globl grenade_fireball_request_3
grenade_fireball_request_3:
    .incbin "orig/psx-jp/MAGIC/GRENADE.BIN", 0x24E10, 0xA
.globl D_801D4E1A
D_801D4E1A:
    .incbin "orig/psx-jp/MAGIC/GRENADE.BIN", 0x24E1A, 0x6
.globl grenade_fireball_third_scale
grenade_fireball_third_scale:
    .incbin "orig/psx-jp/MAGIC/GRENADE.BIN", 0x24E20, 0x10
.globl grenade_glow_request
grenade_glow_request:
    .incbin "orig/psx-jp/MAGIC/GRENADE.BIN", 0x24E30, 0xA
.globl D_801D4E3A
D_801D4E3A:
    .incbin "orig/psx-jp/MAGIC/GRENADE.BIN", 0x24E3A, 0x6
.globl grenade_glow_matrix
grenade_glow_matrix:
    .incbin "orig/psx-jp/MAGIC/GRENADE.BIN", 0x24E40, 0x8
.globl D_801D4E48
D_801D4E48:
    .incbin "orig/psx-jp/MAGIC/GRENADE.BIN", 0x24E48, 0x8
.globl D_801D4E50
D_801D4E50:
    .incbin "orig/psx-jp/MAGIC/GRENADE.BIN", 0x24E50, 0x4
.globl D_801D4E54
D_801D4E54:
    .incbin "orig/psx-jp/MAGIC/GRENADE.BIN", 0x24E54, 0x4
.globl D_801D4E58
D_801D4E58:
    .incbin "orig/psx-jp/MAGIC/GRENADE.BIN", 0x24E58, 0x4
.globl D_801D4E5C
D_801D4E5C:
    .incbin "orig/psx-jp/MAGIC/GRENADE.BIN", 0x24E5C, 0x8
.globl D_801D4E64
D_801D4E64:
    .incbin "orig/psx-jp/MAGIC/GRENADE.BIN", 0x24E64, 0x1
.globl D_801D4E65
D_801D4E65:
    .incbin "orig/psx-jp/MAGIC/GRENADE.BIN", 0x24E65, 0x1
.globl D_801D4E66
D_801D4E66:
    .incbin "orig/psx-jp/MAGIC/GRENADE.BIN", 0x24E66, 0x1
.globl D_801D4E67
D_801D4E67:
    .incbin "orig/psx-jp/MAGIC/GRENADE.BIN", 0x24E67, 0x1
.globl D_801D4E68
D_801D4E68:
    .incbin "orig/psx-jp/MAGIC/GRENADE.BIN", 0x24E68, 0xC
.globl D_801D4E74
D_801D4E74:
    .incbin "orig/psx-jp/MAGIC/GRENADE.BIN", 0x24E74, 0xE
.globl D_801D4E82
D_801D4E82:
    .incbin "orig/psx-jp/MAGIC/GRENADE.BIN", 0x24E82, 0x6
.globl grenade_wave_matrix
grenade_wave_matrix:
    .incbin "orig/psx-jp/MAGIC/GRENADE.BIN", 0x24E88, 0x8
.globl D_801D4E90
D_801D4E90:
    .incbin "orig/psx-jp/MAGIC/GRENADE.BIN", 0x24E90, 0x8
.globl D_801D4E98
D_801D4E98:
    .incbin "orig/psx-jp/MAGIC/GRENADE.BIN", 0x24E98, 0x4
.globl D_801D4E9C
D_801D4E9C:
    .incbin "orig/psx-jp/MAGIC/GRENADE.BIN", 0x24E9C, 0x4
.globl D_801D4EA0
D_801D4EA0:
    .incbin "orig/psx-jp/MAGIC/GRENADE.BIN", 0x24EA0, 0x4
.globl D_801D4EA4
D_801D4EA4:
    .incbin "orig/psx-jp/MAGIC/GRENADE.BIN", 0x24EA4, 0x4
