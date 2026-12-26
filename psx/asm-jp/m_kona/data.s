# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_kona 801B0DA8 kona_textures
.section .data.kona_textures, "aw", @progbits
.globl kona_textures
kona_textures:
    .incbin "orig/psx-jp/MAGIC/KONA.BIN", 0xDA8, 0x18258
.globl kona_puff_length
kona_puff_length:
    .incbin "orig/psx-jp/MAGIC/KONA.BIN", 0x19000, 0x188
.globl kona_puff_circle_length
kona_puff_circle_length:
    .incbin "orig/psx-jp/MAGIC/KONA.BIN", 0x19188, 0x2B4
.globl kona_done
kona_done:
    .incbin "orig/psx-jp/MAGIC/KONA.BIN", 0x1943C, 0x2
.globl kona_tint
kona_tint:
    .incbin "orig/psx-jp/MAGIC/KONA.BIN", 0x1943E, 0xA
.globl D_801C9448
D_801C9448:
    .incbin "orig/psx-jp/MAGIC/KONA.BIN", 0x19448, 0x4
.globl kona_flake_animations
kona_flake_animations:
    .incbin "orig/psx-jp/MAGIC/KONA.BIN", 0x1944C, 0x12
.globl D_801C945E
D_801C945E:
    .incbin "orig/psx-jp/MAGIC/KONA.BIN", 0x1945E, 0x6
.globl kona_burst_turn
kona_burst_turn:
    .incbin "orig/psx-jp/MAGIC/KONA.BIN", 0x19464, 0x10
.globl D_801C9474
D_801C9474:
    .incbin "orig/psx-jp/MAGIC/KONA.BIN", 0x19474, 0xC
.globl D_801C9480
D_801C9480:
    .incbin "orig/psx-jp/MAGIC/KONA.BIN", 0x19480, 0x18
.globl kona_packet_buffers
kona_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/KONA.BIN", 0x19498, 0x18000
.globl kona_packet_pointer
kona_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/KONA.BIN", 0x31498, 0x4
.globl kona_puffs
kona_puffs:
    .incbin "orig/psx-jp/MAGIC/KONA.BIN", 0x3149C, 0x12C0
.globl kona_puff_number
kona_puff_number:
    .incbin "orig/psx-jp/MAGIC/KONA.BIN", 0x3275C, 0x4
