# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_hikari 801B072C hikari_textures_1
.section .data.hikari_textures_1, "aw", @progbits
.globl hikari_textures_1
hikari_textures_1:
    .incbin "orig/psx-jp/MAGIC/HIKARI.BIN", 0x72C, 0x4044
.globl hikari_flash_frames
hikari_flash_frames:
    .incbin "orig/psx-jp/MAGIC/HIKARI.BIN", 0x4770, 0x94
.globl hikari_textures_2
hikari_textures_2:
    .incbin "orig/psx-jp/MAGIC/HIKARI.BIN", 0x4804, 0x4044
.globl hikari_explosion_pictures
hikari_explosion_pictures:
    .incbin "orig/psx-jp/MAGIC/HIKARI.BIN", 0x8848, 0xCC
.globl D_801B8914
D_801B8914:
    .incbin "orig/psx-jp/MAGIC/HIKARI.BIN", 0x8914, 0xC
.globl D_801B8920
D_801B8920:
    .incbin "orig/psx-jp/MAGIC/HIKARI.BIN", 0x8920, 0x4
.globl hikari_packet_buffers
hikari_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/HIKARI.BIN", 0x8924, 0x18000
.globl hikari_packet_pointer
hikari_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/HIKARI.BIN", 0x20924, 0x4
.globl hikari_display_flags
hikari_display_flags:
    .incbin "orig/psx-jp/MAGIC/HIKARI.BIN", 0x20928, 0x14
