# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_thunder2 801B151C ground_lightning_textures
.section .data.ground_lightning_textures, "aw", @progbits
.globl ground_lightning_textures
ground_lightning_textures:
    .incbin "orig/psx-jp/MAGIC/THUNDER2.BIN", 0x151C, 0x20C58
.globl ground_lightning_explosion_request
ground_lightning_explosion_request:
    .incbin "orig/psx-jp/MAGIC/THUNDER2.BIN", 0x22174, 0x8
.globl D_801D217C
D_801D217C:
    .incbin "orig/psx-jp/MAGIC/THUNDER2.BIN", 0x2217C, 0x4
.globl ground_lightning_explosion_animations
ground_lightning_explosion_animations:
    .incbin "orig/psx-jp/MAGIC/THUNDER2.BIN", 0x22180, 0x14
.globl D_801D2194
D_801D2194:
    .incbin "orig/psx-jp/MAGIC/THUNDER2.BIN", 0x22194, 0x1
.globl D_801D2195
D_801D2195:
    .incbin "orig/psx-jp/MAGIC/THUNDER2.BIN", 0x22195, 0x1
.globl D_801D2196
D_801D2196:
    .incbin "orig/psx-jp/MAGIC/THUNDER2.BIN", 0x22196, 0x2
.globl D_801D2198
D_801D2198:
    .incbin "orig/psx-jp/MAGIC/THUNDER2.BIN", 0x22198, 0x8
.globl D_801D21A0
D_801D21A0:
    .incbin "orig/psx-jp/MAGIC/THUNDER2.BIN", 0x221A0, 0x1
.globl D_801D21A1
D_801D21A1:
    .incbin "orig/psx-jp/MAGIC/THUNDER2.BIN", 0x221A1, 0x1
.globl D_801D21A2
D_801D21A2:
    .incbin "orig/psx-jp/MAGIC/THUNDER2.BIN", 0x221A2, 0x1
.globl D_801D21A3
D_801D21A3:
    .incbin "orig/psx-jp/MAGIC/THUNDER2.BIN", 0x221A3, 0x1
.globl D_801D21A4
D_801D21A4:
    .incbin "orig/psx-jp/MAGIC/THUNDER2.BIN", 0x221A4, 0x8
.globl D_801D21AC
D_801D21AC:
    .incbin "orig/psx-jp/MAGIC/THUNDER2.BIN", 0x221AC, 0x1
.globl D_801D21AD
D_801D21AD:
    .incbin "orig/psx-jp/MAGIC/THUNDER2.BIN", 0x221AD, 0x1
.globl D_801D21AE
D_801D21AE:
    .incbin "orig/psx-jp/MAGIC/THUNDER2.BIN", 0x221AE, 0xA
.globl D_801D21B8
D_801D21B8:
    .incbin "orig/psx-jp/MAGIC/THUNDER2.BIN", 0x221B8, 0x1
.globl D_801D21B9
D_801D21B9:
    .incbin "orig/psx-jp/MAGIC/THUNDER2.BIN", 0x221B9, 0x1
.globl D_801D21BA
D_801D21BA:
    .incbin "orig/psx-jp/MAGIC/THUNDER2.BIN", 0x221BA, 0x2
.globl D_801D21BC
D_801D21BC:
    .incbin "orig/psx-jp/MAGIC/THUNDER2.BIN", 0x221BC, 0x4
.globl ground_lightning_bolt_turn
ground_lightning_bolt_turn:
    .incbin "orig/psx-jp/MAGIC/THUNDER2.BIN", 0x221C0, 0x8
.globl ground_lightning_flash_turn
ground_lightning_flash_turn:
    .incbin "orig/psx-jp/MAGIC/THUNDER2.BIN", 0x221C8, 0x12
.globl D_801D21DA
D_801D21DA:
    .incbin "orig/psx-jp/MAGIC/THUNDER2.BIN", 0x221DA, 0x10
.globl D_801D21EA
D_801D21EA:
    .incbin "orig/psx-jp/MAGIC/THUNDER2.BIN", 0x221EA, 0x12
.globl ground_lightning_shock_wave_scale
ground_lightning_shock_wave_scale:
    .incbin "orig/psx-jp/MAGIC/THUNDER2.BIN", 0x221FC, 0x4
.globl D_801D2200
D_801D2200:
    .incbin "orig/psx-jp/MAGIC/THUNDER2.BIN", 0x22200, 0x4
.globl D_801D2204
D_801D2204:
    .incbin "orig/psx-jp/MAGIC/THUNDER2.BIN", 0x22204, 0x8
.globl ground_lightning_packet_buffers
ground_lightning_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/THUNDER2.BIN", 0x2220C, 0x18000
.globl ground_lightning_packet_pointer
ground_lightning_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/THUNDER2.BIN", 0x3A20C, 0x4
.globl ground_lightning_start_place
ground_lightning_start_place:
    .incbin "orig/psx-jp/MAGIC/THUNDER2.BIN", 0x3A210, 0x2
.globl D_801EA212
D_801EA212:
    .incbin "orig/psx-jp/MAGIC/THUNDER2.BIN", 0x3A212, 0x2
.globl D_801EA214
D_801EA214:
    .incbin "orig/psx-jp/MAGIC/THUNDER2.BIN", 0x3A214, 0x4
