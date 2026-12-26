# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_ranto 801B0830 big_brawl_textures
.section .data.big_brawl_textures, "aw", @progbits
.globl big_brawl_textures
big_brawl_textures:
    .incbin "orig/psx-jp/MAGIC/RANTO.BIN", 0x830, 0x6044
.globl D_801B6874
D_801B6874:
    .incbin "orig/psx-jp/MAGIC/RANTO.BIN", 0x6874, 0x3B8
.globl big_brawl_movements
big_brawl_movements:
    .incbin "orig/psx-jp/MAGIC/RANTO.BIN", 0x6C2C, 0x2A24
.globl D_801B9650
D_801B9650:
    .incbin "orig/psx-jp/MAGIC/RANTO.BIN", 0x9650, 0x4
.globl big_brawl_blow
big_brawl_blow:
    .incbin "orig/psx-jp/MAGIC/RANTO.BIN", 0x9654, 0x4
.globl big_brawl_blow_frames
big_brawl_blow_frames:
    .incbin "orig/psx-jp/MAGIC/RANTO.BIN", 0x9658, 0x10
.globl big_brawl_packet_buffers
big_brawl_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/RANTO.BIN", 0x9668, 0x10000
.globl big_brawl_next_packet
big_brawl_next_packet:
    .incbin "orig/psx-jp/MAGIC/RANTO.BIN", 0x19668, 0x4
.globl big_brawl_targets
big_brawl_targets:
    .incbin "orig/psx-jp/MAGIC/RANTO.BIN", 0x1966C, 0x4
.globl big_brawl_middle
big_brawl_middle:
    .incbin "orig/psx-jp/MAGIC/RANTO.BIN", 0x19670, 0x8
