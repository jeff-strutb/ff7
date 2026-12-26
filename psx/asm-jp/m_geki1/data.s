# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_geki1 801B0EF4 ground_shock_textures
.section .data.ground_shock_textures, "aw", @progbits
.globl ground_shock_textures
ground_shock_textures:
    .incbin "orig/psx-jp/MAGIC/GEKI1.BIN", 0xEF4, 0xC4D0
.globl ground_shock_smoke_pictures
ground_shock_smoke_pictures:
    .incbin "orig/psx-jp/MAGIC/GEKI1.BIN", 0xD3C4, 0xC4
.globl ground_shock_explosion_sprite
ground_shock_explosion_sprite:
    .incbin "orig/psx-jp/MAGIC/GEKI1.BIN", 0xD488, 0x8
.globl D_801BD490
D_801BD490:
    .incbin "orig/psx-jp/MAGIC/GEKI1.BIN", 0xD490, 0x4
.globl ground_shock_explosion_animations
ground_shock_explosion_animations:
    .incbin "orig/psx-jp/MAGIC/GEKI1.BIN", 0xD494, 0x10
.globl D_801BD4A4
D_801BD4A4:
    .incbin "orig/psx-jp/MAGIC/GEKI1.BIN", 0xD4A4, 0x8
.globl D_801BD4AC
D_801BD4AC:
    .incbin "orig/psx-jp/MAGIC/GEKI1.BIN", 0xD4AC, 0x1
.globl D_801BD4AD
D_801BD4AD:
    .incbin "orig/psx-jp/MAGIC/GEKI1.BIN", 0xD4AD, 0x1
.globl D_801BD4AE
D_801BD4AE:
    .incbin "orig/psx-jp/MAGIC/GEKI1.BIN", 0xD4AE, 0x1
.globl D_801BD4AF
D_801BD4AF:
    .incbin "orig/psx-jp/MAGIC/GEKI1.BIN", 0xD4AF, 0x1
.globl D_801BD4B0
D_801BD4B0:
    .incbin "orig/psx-jp/MAGIC/GEKI1.BIN", 0xD4B0, 0x4
.globl ground_shock_flare_turn
ground_shock_flare_turn:
    .incbin "orig/psx-jp/MAGIC/GEKI1.BIN", 0xD4B4, 0x12
.globl D_801BD4C6
D_801BD4C6:
    .incbin "orig/psx-jp/MAGIC/GEKI1.BIN", 0xD4C6, 0x6
.globl ground_shock_packet_buffers
ground_shock_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/GEKI1.BIN", 0xD4CC, 0x18000
.globl ground_shock_packets
ground_shock_packets:
    .incbin "orig/psx-jp/MAGIC/GEKI1.BIN", 0x254CC, 0x4
.globl ground_shock_start_place
ground_shock_start_place:
    .incbin "orig/psx-jp/MAGIC/GEKI1.BIN", 0x254D0, 0x4
.globl D_801D54D4
D_801D54D4:
    .incbin "orig/psx-jp/MAGIC/GEKI1.BIN", 0x254D4, 0x4
