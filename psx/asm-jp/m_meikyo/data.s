# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_meikyo 801B0B28 clear_tranquil_textures
.section .data.clear_tranquil_textures, "aw", @progbits
.globl clear_tranquil_textures
clear_tranquil_textures:
    .incbin "orig/psx-jp/MAGIC/MEIKYO.BIN", 0xB28, 0x10060
.globl clear_tranquil_disc_model_1
clear_tranquil_disc_model_1:
    .incbin "orig/psx-jp/MAGIC/MEIKYO.BIN", 0x10B88, 0xDE4
.globl clear_tranquil_disc_model_2
clear_tranquil_disc_model_2:
    .incbin "orig/psx-jp/MAGIC/MEIKYO.BIN", 0x1196C, 0x544
.globl clear_tranquil_data
clear_tranquil_data:
    .incbin "orig/psx-jp/MAGIC/MEIKYO.BIN", 0x11EB0, 0x1B08
.globl D_801C39B8
D_801C39B8:
    .incbin "orig/psx-jp/MAGIC/MEIKYO.BIN", 0x139B8, 0x1
.globl D_801C39B9
D_801C39B9:
    .incbin "orig/psx-jp/MAGIC/MEIKYO.BIN", 0x139B9, 0x1
.globl D_801C39BA
D_801C39BA:
    .incbin "orig/psx-jp/MAGIC/MEIKYO.BIN", 0x139BA, 0x10
.globl D_801C39CA
D_801C39CA:
    .incbin "orig/psx-jp/MAGIC/MEIKYO.BIN", 0x139CA, 0x6
.globl clear_tranquil_disc_turn
clear_tranquil_disc_turn:
    .incbin "orig/psx-jp/MAGIC/MEIKYO.BIN", 0x139D0, 0x8
.globl clear_tranquil_packet_buffers
clear_tranquil_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/MEIKYO.BIN", 0x139D8, 0x18000
.globl clear_tranquil_packet_pointer
clear_tranquil_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/MEIKYO.BIN", 0x2B9D8, 0x4
.globl clear_tranquil_particles
clear_tranquil_particles:
    .incbin "orig/psx-jp/MAGIC/MEIKYO.BIN", 0x2B9DC, 0x2
.globl D_801DB9DE
D_801DB9DE:
    .incbin "orig/psx-jp/MAGIC/MEIKYO.BIN", 0x2B9DE, 0x176E
.globl clear_tranquil_targets
clear_tranquil_targets:
    .incbin "orig/psx-jp/MAGIC/MEIKYO.BIN", 0x2D14C, 0x4
