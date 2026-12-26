# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_hakou 801B0000 D_801B0000
.section .data.D_801B0000, "aw", @progbits
.globl D_801B0000
D_801B0000:
    .incbin "orig/psx-jp/MAGIC/HAKOU.BIN", 0x0, 0x8
.globl D_801B0008
D_801B0008:
    .incbin "orig/psx-jp/MAGIC/HAKOU.BIN", 0x8, 0x8

# @data m_hakou 801B1D24 blade_beam_textures
.section .data.blade_beam_textures, "aw", @progbits
.globl blade_beam_textures
blade_beam_textures:
    .incbin "orig/psx-jp/MAGIC/HAKOU.BIN", 0x1D24, 0x3048
.globl D_801B4D6C
D_801B4D6C:
    .incbin "orig/psx-jp/MAGIC/HAKOU.BIN", 0x4D6C, 0x148
.globl blade_beam_first_target
blade_beam_first_target:
    .incbin "orig/psx-jp/MAGIC/HAKOU.BIN", 0x4EB4, 0x4
.globl blade_beam_packet_task
blade_beam_packet_task:
    .incbin "orig/psx-jp/MAGIC/HAKOU.BIN", 0x4EB8, 0x4
.globl blade_beam_over
blade_beam_over:
    .incbin "orig/psx-jp/MAGIC/HAKOU.BIN", 0x4EBC, 0x4
.globl blade_beam_movements
blade_beam_movements:
    .incbin "orig/psx-jp/MAGIC/HAKOU.BIN", 0x4EC0, 0xF6C
.globl D_801B5E2C
D_801B5E2C:
    .incbin "orig/psx-jp/MAGIC/HAKOU.BIN", 0x5E2C, 0xC
.globl D_801B5E38
D_801B5E38:
    .incbin "orig/psx-jp/MAGIC/HAKOU.BIN", 0x5E38, 0x4
.globl blade_beam_shred_turn
blade_beam_shred_turn:
    .incbin "orig/psx-jp/MAGIC/HAKOU.BIN", 0x5E3C, 0x12
.globl D_801B5E4E
D_801B5E4E:
    .incbin "orig/psx-jp/MAGIC/HAKOU.BIN", 0x5E4E, 0x6
.globl blade_beam_flash_request
blade_beam_flash_request:
    .incbin "orig/psx-jp/MAGIC/HAKOU.BIN", 0x5E54, 0x4
.globl D_801B5E58
D_801B5E58:
    .incbin "orig/psx-jp/MAGIC/HAKOU.BIN", 0x5E58, 0x1
.globl D_801B5E59
D_801B5E59:
    .incbin "orig/psx-jp/MAGIC/HAKOU.BIN", 0x5E59, 0x1
.globl D_801B5E5A
D_801B5E5A:
    .incbin "orig/psx-jp/MAGIC/HAKOU.BIN", 0x5E5A, 0xA
.globl D_801B5E64
D_801B5E64:
    .incbin "orig/psx-jp/MAGIC/HAKOU.BIN", 0x5E64, 0x1
.globl D_801B5E65
D_801B5E65:
    .incbin "orig/psx-jp/MAGIC/HAKOU.BIN", 0x5E65, 0x1
.globl D_801B5E66
D_801B5E66:
    .incbin "orig/psx-jp/MAGIC/HAKOU.BIN", 0x5E66, 0x2
.globl D_801B5E68
D_801B5E68:
    .incbin "orig/psx-jp/MAGIC/HAKOU.BIN", 0x5E68, 0xC
.globl D_801B5E74
D_801B5E74:
    .incbin "orig/psx-jp/MAGIC/HAKOU.BIN", 0x5E74, 0x4
.globl blade_beam_ring_scale
blade_beam_ring_scale:
    .incbin "orig/psx-jp/MAGIC/HAKOU.BIN", 0x5E78, 0x10
.globl blade_beam_ring_matrix
blade_beam_ring_matrix:
    .incbin "orig/psx-jp/MAGIC/HAKOU.BIN", 0x5E88, 0x4
