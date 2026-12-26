# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_minimam 801B05B8 mini_textures
.section .data.mini_textures, "aw", @progbits
.globl mini_textures
mini_textures:
    .incbin "orig/psx-jp/MAGIC/MINIMAM.BIN", 0x5B8, 0x42E8
.globl mini_star_request
mini_star_request:
    .incbin "orig/psx-jp/MAGIC/MINIMAM.BIN", 0x48A0, 0x8
.globl D_801B48A8
D_801B48A8:
    .incbin "orig/psx-jp/MAGIC/MINIMAM.BIN", 0x48A8, 0x4
.globl mini_first_packet_buffer
mini_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/MINIMAM.BIN", 0x48AC, 0xC000
.globl mini_second_packet_buffer
mini_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/MINIMAM.BIN", 0x108AC, 0xC000
.globl mini_packet_pointer
mini_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/MINIMAM.BIN", 0x1C8AC, 0x4
.globl mini_packet_task
mini_packet_task:
    .incbin "orig/psx-jp/MAGIC/MINIMAM.BIN", 0x1C8B0, 0x4
.globl mini_next_star
mini_next_star:
    .incbin "orig/psx-jp/MAGIC/MINIMAM.BIN", 0x1C8B4, 0x4
.globl mini_stars
mini_stars:
    .incbin "orig/psx-jp/MAGIC/MINIMAM.BIN", 0x1C8B8, 0x2
.globl D_801CC8BA
D_801CC8BA:
    .incbin "orig/psx-jp/MAGIC/MINIMAM.BIN", 0x1C8BA, 0x2
.globl D_801CC8BC
D_801CC8BC:
    .incbin "orig/psx-jp/MAGIC/MINIMAM.BIN", 0x1C8BC, 0x2
.globl D_801CC8BE
D_801CC8BE:
    .incbin "orig/psx-jp/MAGIC/MINIMAM.BIN", 0x1C8BE, 0xDDA
