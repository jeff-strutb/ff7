# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_dokufuki 801B0A20 poison_breath_textures
.section .data.poison_breath_textures, "aw", @progbits
.globl poison_breath_textures
poison_breath_textures:
    .incbin "orig/psx-jp/MAGIC/DOKUFUKI.BIN", 0xA20, 0x18084
.globl poison_puff_picture_count
poison_puff_picture_count:
    .incbin "orig/psx-jp/MAGIC/DOKUFUKI.BIN", 0x18AA4, 0x3D4
.globl poison_breath_part
poison_breath_part:
    .incbin "orig/psx-jp/MAGIC/DOKUFUKI.BIN", 0x18E78, 0x4
.globl poison_cloud_request
poison_cloud_request:
    .incbin "orig/psx-jp/MAGIC/DOKUFUKI.BIN", 0x18E7C, 0x4
.globl D_801C8E80
D_801C8E80:
    .incbin "orig/psx-jp/MAGIC/DOKUFUKI.BIN", 0x18E80, 0x1
.globl D_801C8E81
D_801C8E81:
    .incbin "orig/psx-jp/MAGIC/DOKUFUKI.BIN", 0x18E81, 0x1
.globl D_801C8E82
D_801C8E82:
    .incbin "orig/psx-jp/MAGIC/DOKUFUKI.BIN", 0x18E82, 0x2
.globl D_801C8E84
D_801C8E84:
    .incbin "orig/psx-jp/MAGIC/DOKUFUKI.BIN", 0x18E84, 0x4
.globl poison_cloud_sprites
poison_cloud_sprites:
    .incbin "orig/psx-jp/MAGIC/DOKUFUKI.BIN", 0x18E88, 0x10
.globl D_801C8E98
D_801C8E98:
    .incbin "orig/psx-jp/MAGIC/DOKUFUKI.BIN", 0x18E98, 0x4
.globl poison_breath_packet_buffers
poison_breath_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/DOKUFUKI.BIN", 0x18E9C, 0x18000
.globl poison_breath_packets
poison_breath_packets:
    .incbin "orig/psx-jp/MAGIC/DOKUFUKI.BIN", 0x30E9C, 0x4
