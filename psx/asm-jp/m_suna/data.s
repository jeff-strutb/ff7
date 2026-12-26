# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_suna 801B0E04 D_801B0E04
.section .data.D_801B0E04, "aw", @progbits
.globl D_801B0E04
D_801B0E04:
    .incbin "orig/psx-jp/MAGIC/SUNA.BIN", 0xE04, 0x444
.globl sand_blast_textures
sand_blast_textures:
    .incbin "orig/psx-jp/MAGIC/SUNA.BIN", 0x1248, 0x8040
.globl sand_blast_more_textures
sand_blast_more_textures:
    .incbin "orig/psx-jp/MAGIC/SUNA.BIN", 0x9288, 0x1368
.globl D_801BA5F0
D_801BA5F0:
    .incbin "orig/psx-jp/MAGIC/SUNA.BIN", 0xA5F0, 0x4
.globl sand_spark_animations
sand_spark_animations:
    .incbin "orig/psx-jp/MAGIC/SUNA.BIN", 0xA5F4, 0x10
.globl sand_cloud_fade
sand_cloud_fade:
    .incbin "orig/psx-jp/MAGIC/SUNA.BIN", 0xA604, 0x8
.globl D_801BA60C
D_801BA60C:
    .incbin "orig/psx-jp/MAGIC/SUNA.BIN", 0xA60C, 0x4
.globl D_801BA610
D_801BA610:
    .incbin "orig/psx-jp/MAGIC/SUNA.BIN", 0xA610, 0x12
.globl D_801BA622
D_801BA622:
    .incbin "orig/psx-jp/MAGIC/SUNA.BIN", 0xA622, 0x6
.globl sand_grains
sand_grains:
    .incbin "orig/psx-jp/MAGIC/SUNA.BIN", 0xA628, 0x2
.globl D_801BA62A
D_801BA62A:
    .incbin "orig/psx-jp/MAGIC/SUNA.BIN", 0xA62A, 0x2
.globl D_801BA62C
D_801BA62C:
    .incbin "orig/psx-jp/MAGIC/SUNA.BIN", 0xA62C, 0x2
.globl D_801BA62E
D_801BA62E:
    .incbin "orig/psx-jp/MAGIC/SUNA.BIN", 0xA62E, 0x63A
.globl sand_blast_targets
sand_blast_targets:
    .incbin "orig/psx-jp/MAGIC/SUNA.BIN", 0xAC68, 0x4
.globl sand_blast_packet_buffers
sand_blast_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/SUNA.BIN", 0xAC6C, 0x18000
.globl sand_blast_packet_pointer
sand_blast_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/SUNA.BIN", 0x22C6C, 0x4
