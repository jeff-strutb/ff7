# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_mizufuki 801B149C mizufuki_textures
.section .data.mizufuki_textures, "aw", @progbits
.globl mizufuki_textures
mizufuki_textures:
    .incbin "orig/psx-jp/MAGIC/MIZUFUKI.BIN", 0x149C, 0x20288
.globl mizufuki_burst_picture_count
mizufuki_burst_picture_count:
    .incbin "orig/psx-jp/MAGIC/MIZUFUKI.BIN", 0x21724, 0x1F0
.globl D_801D1914
D_801D1914:
    .incbin "orig/psx-jp/MAGIC/MIZUFUKI.BIN", 0x21914, 0x424
.globl D_801D1D38
D_801D1D38:
    .incbin "orig/psx-jp/MAGIC/MIZUFUKI.BIN", 0x21D38, 0x4
.globl mizufuki_splash_animations
mizufuki_splash_animations:
    .incbin "orig/psx-jp/MAGIC/MIZUFUKI.BIN", 0x21D3C, 0x10
.globl D_801D1D4C
D_801D1D4C:
    .incbin "orig/psx-jp/MAGIC/MIZUFUKI.BIN", 0x21D4C, 0xC
.globl D_801D1D58
D_801D1D58:
    .incbin "orig/psx-jp/MAGIC/MIZUFUKI.BIN", 0x21D58, 0x4
.globl mizufuki_swirl_request
mizufuki_swirl_request:
    .incbin "orig/psx-jp/MAGIC/MIZUFUKI.BIN", 0x21D5C, 0xC
.globl mizufuki_swirl_animations
mizufuki_swirl_animations:
    .incbin "orig/psx-jp/MAGIC/MIZUFUKI.BIN", 0x21D68, 0xC
.globl D_801D1D74
D_801D1D74:
    .incbin "orig/psx-jp/MAGIC/MIZUFUKI.BIN", 0x21D74, 0x1
.globl D_801D1D75
D_801D1D75:
    .incbin "orig/psx-jp/MAGIC/MIZUFUKI.BIN", 0x21D75, 0x1
.globl D_801D1D76
D_801D1D76:
    .incbin "orig/psx-jp/MAGIC/MIZUFUKI.BIN", 0x21D76, 0x6
.globl mizufuki_fountain_scale
mizufuki_fountain_scale:
    .incbin "orig/psx-jp/MAGIC/MIZUFUKI.BIN", 0x21D7C, 0x1A
.globl D_801D1D96
D_801D1D96:
    .incbin "orig/psx-jp/MAGIC/MIZUFUKI.BIN", 0x21D96, 0x6
.globl mizufuki_fountain_light
mizufuki_fountain_light:
    .incbin "orig/psx-jp/MAGIC/MIZUFUKI.BIN", 0x21D9C, 0x4
.globl mizufuki_water_request
mizufuki_water_request:
    .incbin "orig/psx-jp/MAGIC/MIZUFUKI.BIN", 0x21DA0, 0xC
.globl mizufuki_packet_buffers
mizufuki_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/MIZUFUKI.BIN", 0x21DAC, 0x18000
.globl mizufuki_packet_pointer
mizufuki_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/MIZUFUKI.BIN", 0x39DAC, 0x4
.globl mizufuki_arrival_frame
mizufuki_arrival_frame:
    .incbin "orig/psx-jp/MAGIC/MIZUFUKI.BIN", 0x39DB0, 0x4
.globl mizufuki_target
mizufuki_target:
    .incbin "orig/psx-jp/MAGIC/MIZUFUKI.BIN", 0x39DB4, 0x4
