# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_awa 801B11DC D_801B11DC
.section .data.D_801B11DC, "aw", @progbits
.globl D_801B11DC
D_801B11DC:
    .incbin "orig/psx-jp/MAGIC/AWA.BIN", 0x11DC, 0x444
.globl foam_textures
foam_textures:
    .incbin "orig/psx-jp/MAGIC/AWA.BIN", 0x1620, 0x180E4
.globl foam_splash_length
foam_splash_length:
    .incbin "orig/psx-jp/MAGIC/AWA.BIN", 0x19704, 0x12C
.globl D_801C9830
D_801C9830:
    .incbin "orig/psx-jp/MAGIC/AWA.BIN", 0x19830, 0x4
.globl foam_water_light
foam_water_light:
    .incbin "orig/psx-jp/MAGIC/AWA.BIN", 0x19834, 0x2
.globl foam_water_size
foam_water_size:
    .incbin "orig/psx-jp/MAGIC/AWA.BIN", 0x19836, 0x6
.globl D_801C983C
D_801C983C:
    .incbin "orig/psx-jp/MAGIC/AWA.BIN", 0x1983C, 0x8
.globl foam_swirl_light
foam_swirl_light:
    .incbin "orig/psx-jp/MAGIC/AWA.BIN", 0x19844, 0x8
.globl D_801C984C
D_801C984C:
    .incbin "orig/psx-jp/MAGIC/AWA.BIN", 0x1984C, 0x4
.globl D_801C9850
D_801C9850:
    .incbin "orig/psx-jp/MAGIC/AWA.BIN", 0x19850, 0x12
.globl D_801C9862
D_801C9862:
    .incbin "orig/psx-jp/MAGIC/AWA.BIN", 0x19862, 0x6
.globl foam_bubbles
foam_bubbles:
    .incbin "orig/psx-jp/MAGIC/AWA.BIN", 0x19868, 0x2
.globl D_801C986A
D_801C986A:
    .incbin "orig/psx-jp/MAGIC/AWA.BIN", 0x1986A, 0x2
.globl D_801C986C
D_801C986C:
    .incbin "orig/psx-jp/MAGIC/AWA.BIN", 0x1986C, 0x2
.globl D_801C986E
D_801C986E:
    .incbin "orig/psx-jp/MAGIC/AWA.BIN", 0x1986E, 0x63A
.globl foam_packet_buffers
foam_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/AWA.BIN", 0x19EA8, 0x18000
.globl foam_packet
foam_packet:
    .incbin "orig/psx-jp/MAGIC/AWA.BIN", 0x31EA8, 0x4
