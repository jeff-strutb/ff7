# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_cbreath 801B0000 D_801B0000
.section .data.D_801B0000, "aw", @progbits
.globl D_801B0000
D_801B0000:
    .incbin "orig/psx-jp/MAGIC/CBREATH.BIN", 0x0, 0x20

# @data m_cbreath 801B0FC8 D_801B0FC8
.section .data.D_801B0FC8, "aw", @progbits
.globl D_801B0FC8
D_801B0FC8:
    .incbin "orig/psx-jp/MAGIC/CBREATH.BIN", 0xFC8, 0x8E8
.globl snow_breath_textures
snow_breath_textures:
    .incbin "orig/psx-jp/MAGIC/CBREATH.BIN", 0x18B0, 0x10064
.globl snow_breath_hit_length
snow_breath_hit_length:
    .incbin "orig/psx-jp/MAGIC/CBREATH.BIN", 0x11914, 0x18C
.globl D_801C1AA0
D_801C1AA0:
    .incbin "orig/psx-jp/MAGIC/CBREATH.BIN", 0x11AA0, 0x4
.globl snow_swirl_light
snow_swirl_light:
    .incbin "orig/psx-jp/MAGIC/CBREATH.BIN", 0x11AA4, 0x8
.globl D_801C1AAC
D_801C1AAC:
    .incbin "orig/psx-jp/MAGIC/CBREATH.BIN", 0x11AAC, 0x4
.globl D_801C1AB0
D_801C1AB0:
    .incbin "orig/psx-jp/MAGIC/CBREATH.BIN", 0x11AB0, 0x12
.globl D_801C1AC2
D_801C1AC2:
    .incbin "orig/psx-jp/MAGIC/CBREATH.BIN", 0x11AC2, 0x6
.globl snow_ice_fade_steps
snow_ice_fade_steps:
    .incbin "orig/psx-jp/MAGIC/CBREATH.BIN", 0x11AC8, 0xE
.globl D_801C1AD6
D_801C1AD6:
    .incbin "orig/psx-jp/MAGIC/CBREATH.BIN", 0x11AD6, 0x6
.globl snow_breath_turn
snow_breath_turn:
    .incbin "orig/psx-jp/MAGIC/CBREATH.BIN", 0x11ADC, 0x4
.globl snow_flakes
snow_flakes:
    .incbin "orig/psx-jp/MAGIC/CBREATH.BIN", 0x11AE0, 0x2
.globl D_801C1AE2
D_801C1AE2:
    .incbin "orig/psx-jp/MAGIC/CBREATH.BIN", 0x11AE2, 0x2
.globl D_801C1AE4
D_801C1AE4:
    .incbin "orig/psx-jp/MAGIC/CBREATH.BIN", 0x11AE4, 0x2
.globl D_801C1AE6
D_801C1AE6:
    .incbin "orig/psx-jp/MAGIC/CBREATH.BIN", 0x11AE6, 0x63A
.globl snow_breath_packet_buffers
snow_breath_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/CBREATH.BIN", 0x12120, 0x18000
.globl snow_breath_packet
snow_breath_packet:
    .incbin "orig/psx-jp/MAGIC/CBREATH.BIN", 0x2A120, 0x4
