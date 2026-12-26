# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_hakai 801B04C4 crackle_textures
.section .data.crackle_textures, "aw", @progbits
.globl crackle_textures
crackle_textures:
    .incbin "orig/psx-jp/MAGIC/HAKAI.BIN", 0x4C4, 0x6290
.globl crackle_spark_request
crackle_spark_request:
    .incbin "orig/psx-jp/MAGIC/HAKAI.BIN", 0x6754, 0x8
.globl D_801B675C
D_801B675C:
    .incbin "orig/psx-jp/MAGIC/HAKAI.BIN", 0x675C, 0x4
.globl crackle_spark_animations
crackle_spark_animations:
    .incbin "orig/psx-jp/MAGIC/HAKAI.BIN", 0x6760, 0x8
.globl crackle_packet_buffers
crackle_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/HAKAI.BIN", 0x6768, 0x18000
.globl crackle_packet_pointer
crackle_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/HAKAI.BIN", 0x1E768, 0x4
