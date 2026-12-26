# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_jibasiri 801B1100 jibasiri_textures
.section .data.jibasiri_textures, "aw", @progbits
.globl jibasiri_textures
jibasiri_textures:
    .incbin "orig/psx-jp/MAGIC/JIBASIRI.BIN", 0x1100, 0x106C4
.globl jibasiri_dust_picture_count
jibasiri_dust_picture_count:
    .incbin "orig/psx-jp/MAGIC/JIBASIRI.BIN", 0x117C4, 0xC4
.globl jibasiri_explosion_request
jibasiri_explosion_request:
    .incbin "orig/psx-jp/MAGIC/JIBASIRI.BIN", 0x11888, 0x8
.globl D_801C1890
D_801C1890:
    .incbin "orig/psx-jp/MAGIC/JIBASIRI.BIN", 0x11890, 0x4
.globl jibasiri_explosion_animations
jibasiri_explosion_animations:
    .incbin "orig/psx-jp/MAGIC/JIBASIRI.BIN", 0x11894, 0x12
.globl D_801C18A6
D_801C18A6:
    .incbin "orig/psx-jp/MAGIC/JIBASIRI.BIN", 0x118A6, 0xE
.globl D_801C18B4
D_801C18B4:
    .incbin "orig/psx-jp/MAGIC/JIBASIRI.BIN", 0x118B4, 0x8
.globl D_801C18BC
D_801C18BC:
    .incbin "orig/psx-jp/MAGIC/JIBASIRI.BIN", 0x118BC, 0x1
.globl D_801C18BD
D_801C18BD:
    .incbin "orig/psx-jp/MAGIC/JIBASIRI.BIN", 0x118BD, 0x1
.globl D_801C18BE
D_801C18BE:
    .incbin "orig/psx-jp/MAGIC/JIBASIRI.BIN", 0x118BE, 0x1
.globl D_801C18BF
D_801C18BF:
    .incbin "orig/psx-jp/MAGIC/JIBASIRI.BIN", 0x118BF, 0x1
.globl D_801C18C0
D_801C18C0:
    .incbin "orig/psx-jp/MAGIC/JIBASIRI.BIN", 0x118C0, 0x4
.globl jibasiri_burst_turn
jibasiri_burst_turn:
    .incbin "orig/psx-jp/MAGIC/JIBASIRI.BIN", 0x118C4, 0x12
.globl D_801C18D6
D_801C18D6:
    .incbin "orig/psx-jp/MAGIC/JIBASIRI.BIN", 0x118D6, 0x6
.globl jibasiri_red_light
jibasiri_red_light:
    .incbin "orig/psx-jp/MAGIC/JIBASIRI.BIN", 0x118DC, 0x4
.globl jibasiri_whirl_scale
jibasiri_whirl_scale:
    .incbin "orig/psx-jp/MAGIC/JIBASIRI.BIN", 0x118E0, 0x4
.globl D_801C18E4
D_801C18E4:
    .incbin "orig/psx-jp/MAGIC/JIBASIRI.BIN", 0x118E4, 0x4
.globl D_801C18E8
D_801C18E8:
    .incbin "orig/psx-jp/MAGIC/JIBASIRI.BIN", 0x118E8, 0x8
.globl jibasiri_packet_buffers
jibasiri_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/JIBASIRI.BIN", 0x118F0, 0x18000
.globl jibasiri_packet_pointer
jibasiri_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/JIBASIRI.BIN", 0x298F0, 0x4
.globl jibasiri_attacker_place
jibasiri_attacker_place:
    .incbin "orig/psx-jp/MAGIC/JIBASIRI.BIN", 0x298F4, 0x4
.globl D_801D98F8
D_801D98F8:
    .incbin "orig/psx-jp/MAGIC/JIBASIRI.BIN", 0x298F8, 0x4
