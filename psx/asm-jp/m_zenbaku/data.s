# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_zenbaku 801B08E4 full_blast_textures
.section .data.full_blast_textures, "aw", @progbits
.globl full_blast_textures
full_blast_textures:
    .incbin "orig/psx-jp/MAGIC/ZENBAKU.BIN", 0x8E4, 0x10814
.globl full_blast_explosion_request
full_blast_explosion_request:
    .incbin "orig/psx-jp/MAGIC/ZENBAKU.BIN", 0x110F8, 0x8
.globl D_801C1100
D_801C1100:
    .incbin "orig/psx-jp/MAGIC/ZENBAKU.BIN", 0x11100, 0x4
.globl full_blast_smoke_request
full_blast_smoke_request:
    .incbin "orig/psx-jp/MAGIC/ZENBAKU.BIN", 0x11104, 0x8
.globl D_801C110C
D_801C110C:
    .incbin "orig/psx-jp/MAGIC/ZENBAKU.BIN", 0x1110C, 0x4
.globl full_blast_first_packet_buffer
full_blast_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/ZENBAKU.BIN", 0x11110, 0xC000
.globl full_blast_second_packet_buffer
full_blast_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/ZENBAKU.BIN", 0x1D110, 0xC000
.globl full_blast_packet_pointer
full_blast_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/ZENBAKU.BIN", 0x29110, 0x4
.globl full_blast_packet_task
full_blast_packet_task:
    .incbin "orig/psx-jp/MAGIC/ZENBAKU.BIN", 0x29114, 0x4
.globl full_blast_targets
full_blast_targets:
    .incbin "orig/psx-jp/MAGIC/ZENBAKU.BIN", 0x29118, 0x4
.globl full_blast_next_place
full_blast_next_place:
    .incbin "orig/psx-jp/MAGIC/ZENBAKU.BIN", 0x2911C, 0x4
.globl full_blast_places
full_blast_places:
    .incbin "orig/psx-jp/MAGIC/ZENBAKU.BIN", 0x29120, 0x2
.globl D_801D9122
D_801D9122:
    .incbin "orig/psx-jp/MAGIC/ZENBAKU.BIN", 0x29122, 0x2
.globl D_801D9124
D_801D9124:
    .incbin "orig/psx-jp/MAGIC/ZENBAKU.BIN", 0x29124, 0x2
.globl D_801D9126
D_801D9126:
    .incbin "orig/psx-jp/MAGIC/ZENBAKU.BIN", 0x29126, 0xDDA
