# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_iyashi 801B0E3C healing_wind_movements
.section .data.healing_wind_movements, "aw", @progbits
.globl healing_wind_movements
healing_wind_movements:
    .incbin "orig/psx-jp/MAGIC/IYASHI.BIN", 0xE3C, 0xEE0
.globl healing_wind_textures
healing_wind_textures:
    .incbin "orig/psx-jp/MAGIC/IYASHI.BIN", 0x1D1C, 0x648C
.globl healing_wind_twinkle_odd
healing_wind_twinkle_odd:
    .incbin "orig/psx-jp/MAGIC/IYASHI.BIN", 0x81A8, 0xB0
.globl healing_wind_twinkle_even
healing_wind_twinkle_even:
    .incbin "orig/psx-jp/MAGIC/IYASHI.BIN", 0x8258, 0xDC
.globl healing_wind_hand_offset
healing_wind_hand_offset:
    .incbin "orig/psx-jp/MAGIC/IYASHI.BIN", 0x8334, 0x8
.globl healing_wind_light_request
healing_wind_light_request:
    .incbin "orig/psx-jp/MAGIC/IYASHI.BIN", 0x833C, 0x10
.globl healing_wind_twinkle_request
healing_wind_twinkle_request:
    .incbin "orig/psx-jp/MAGIC/IYASHI.BIN", 0x834C, 0x8
.globl D_801B8354
D_801B8354:
    .incbin "orig/psx-jp/MAGIC/IYASHI.BIN", 0x8354, 0x6
.globl D_801B835A
D_801B835A:
    .incbin "orig/psx-jp/MAGIC/IYASHI.BIN", 0x835A, 0xA
.globl D_801B8364
D_801B8364:
    .incbin "orig/psx-jp/MAGIC/IYASHI.BIN", 0x8364, 0xE
.globl D_801B8372
D_801B8372:
    .incbin "orig/psx-jp/MAGIC/IYASHI.BIN", 0x8372, 0x6
