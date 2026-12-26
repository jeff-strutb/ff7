# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_flea 801B1698 flare_textures
.section .data.flare_textures, "aw", @progbits
.globl flare_textures
flare_textures:
    .incbin "orig/psx-jp/MAGIC/FLEA.BIN", 0x1698, 0x209C0
.globl flare_shell_model
flare_shell_model:
    .incbin "orig/psx-jp/MAGIC/FLEA.BIN", 0x22058, 0x1224
.globl flare_ground_fire_model
flare_ground_fire_model:
    .incbin "orig/psx-jp/MAGIC/FLEA.BIN", 0x2327C, 0x254
.globl flare_flicker_pictures
flare_flicker_pictures:
    .incbin "orig/psx-jp/MAGIC/FLEA.BIN", 0x234D0, 0x1C
.globl D_801D34EC
D_801D34EC:
    .incbin "orig/psx-jp/MAGIC/FLEA.BIN", 0x234EC, 0x1
.globl D_801D34ED
D_801D34ED:
    .incbin "orig/psx-jp/MAGIC/FLEA.BIN", 0x234ED, 0x1
.globl D_801D34EE
D_801D34EE:
    .incbin "orig/psx-jp/MAGIC/FLEA.BIN", 0x234EE, 0x2
.globl D_801D34F0
D_801D34F0:
    .incbin "orig/psx-jp/MAGIC/FLEA.BIN", 0x234F0, 0x8
.globl D_801D34F8
D_801D34F8:
    .incbin "orig/psx-jp/MAGIC/FLEA.BIN", 0x234F8, 0x1
.globl D_801D34F9
D_801D34F9:
    .incbin "orig/psx-jp/MAGIC/FLEA.BIN", 0x234F9, 0x1
.globl D_801D34FA
D_801D34FA:
    .incbin "orig/psx-jp/MAGIC/FLEA.BIN", 0x234FA, 0x2
.globl D_801D34FC
D_801D34FC:
    .incbin "orig/psx-jp/MAGIC/FLEA.BIN", 0x234FC, 0xC
.globl D_801D3508
D_801D3508:
    .incbin "orig/psx-jp/MAGIC/FLEA.BIN", 0x23508, 0x4
.globl flare_light_request
flare_light_request:
    .incbin "orig/psx-jp/MAGIC/FLEA.BIN", 0x2350C, 0x4
.globl D_801D3510
D_801D3510:
    .incbin "orig/psx-jp/MAGIC/FLEA.BIN", 0x23510, 0x1
.globl D_801D3511
D_801D3511:
    .incbin "orig/psx-jp/MAGIC/FLEA.BIN", 0x23511, 0x1
.globl D_801D3512
D_801D3512:
    .incbin "orig/psx-jp/MAGIC/FLEA.BIN", 0x23512, 0x2
.globl D_801D3514
D_801D3514:
    .incbin "orig/psx-jp/MAGIC/FLEA.BIN", 0x23514, 0x4
.globl flare_light_pitches
flare_light_pitches:
    .incbin "orig/psx-jp/MAGIC/FLEA.BIN", 0x23518, 0x60
.globl flare_light_directions
flare_light_directions:
    .incbin "orig/psx-jp/MAGIC/FLEA.BIN", 0x23578, 0x60
.globl flare_first_packet_buffer
flare_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/FLEA.BIN", 0x235D8, 0xC000
.globl flare_second_packet_buffer
flare_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/FLEA.BIN", 0x2F5D8, 0xC000
.globl flare_packet_pointer
flare_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/FLEA.BIN", 0x3B5D8, 0x4
.globl flare_packet_task
flare_packet_task:
    .incbin "orig/psx-jp/MAGIC/FLEA.BIN", 0x3B5DC, 0x4
.globl flare_target
flare_target:
    .incbin "orig/psx-jp/MAGIC/FLEA.BIN", 0x3B5E0, 0x4
