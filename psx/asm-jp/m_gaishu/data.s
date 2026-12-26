# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_gaishu 801B09E0 gauntlet_textures
.section .data.gauntlet_textures, "aw", @progbits
.globl gauntlet_textures
gauntlet_textures:
    .incbin "orig/psx-jp/MAGIC/GAISHU.BIN", 0x9E0, 0x2528
.globl gauntlet_movements
gauntlet_movements:
    .incbin "orig/psx-jp/MAGIC/GAISHU.BIN", 0x2F08, 0x4F6
.globl D_801B33FE
D_801B33FE:
    .incbin "orig/psx-jp/MAGIC/GAISHU.BIN", 0x33FE, 0x10
.globl D_801B340E
D_801B340E:
    .incbin "orig/psx-jp/MAGIC/GAISHU.BIN", 0x340E, 0x6
.globl gauntlet_dome_level
gauntlet_dome_level:
    .incbin "orig/psx-jp/MAGIC/GAISHU.BIN", 0x3414, 0x2
.globl gauntlet_dome_size
gauntlet_dome_size:
    .incbin "orig/psx-jp/MAGIC/GAISHU.BIN", 0x3416, 0x4
.globl D_801B341A
D_801B341A:
    .incbin "orig/psx-jp/MAGIC/GAISHU.BIN", 0x341A, 0x10
.globl D_801B342A
D_801B342A:
    .incbin "orig/psx-jp/MAGIC/GAISHU.BIN", 0x342A, 0x6
.globl gauntlet_glow_level
gauntlet_glow_level:
    .incbin "orig/psx-jp/MAGIC/GAISHU.BIN", 0x3430, 0x4
.globl gauntlet_packet_buffers
gauntlet_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/GAISHU.BIN", 0x3434, 0x18000
.globl gauntlet_packets
gauntlet_packets:
    .incbin "orig/psx-jp/MAGIC/GAISHU.BIN", 0x1B434, 0x4
.globl gauntlet_targets
gauntlet_targets:
    .incbin "orig/psx-jp/MAGIC/GAISHU.BIN", 0x1B438, 0x4
.globl gauntlet_center
gauntlet_center:
    .incbin "orig/psx-jp/MAGIC/GAISHU.BIN", 0x1B43C, 0x2
.globl D_801CB43E
D_801CB43E:
    .incbin "orig/psx-jp/MAGIC/GAISHU.BIN", 0x1B43E, 0x2
.globl D_801CB440
D_801CB440:
    .incbin "orig/psx-jp/MAGIC/GAISHU.BIN", 0x1B440, 0x4
