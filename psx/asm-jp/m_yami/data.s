# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_yami 801B0DD8 confu_missile_textures
.section .data.confu_missile_textures, "aw", @progbits
.globl confu_missile_textures
confu_missile_textures:
    .incbin "orig/psx-jp/MAGIC/YAMI.BIN", 0xDD8, 0x24C4C
.globl confu_missile_jet_frames
confu_missile_jet_frames:
    .incbin "orig/psx-jp/MAGIC/YAMI.BIN", 0x25A24, 0xE8
.globl confu_missile_explosion_frames
confu_missile_explosion_frames:
    .incbin "orig/psx-jp/MAGIC/YAMI.BIN", 0x25B0C, 0x188
.globl confu_missile_hit_mark_frames
confu_missile_hit_mark_frames:
    .incbin "orig/psx-jp/MAGIC/YAMI.BIN", 0x25C94, 0xCC
.globl D_801D5D60
D_801D5D60:
    .incbin "orig/psx-jp/MAGIC/YAMI.BIN", 0x25D60, 0xC
.globl D_801D5D6C
D_801D5D6C:
    .incbin "orig/psx-jp/MAGIC/YAMI.BIN", 0x25D6C, 0x4
.globl confu_missile_scale
confu_missile_scale:
    .incbin "orig/psx-jp/MAGIC/YAMI.BIN", 0x25D70, 0x10
.globl confu_missile_model_request
confu_missile_model_request:
    .incbin "orig/psx-jp/MAGIC/YAMI.BIN", 0x25D80, 0x18
.globl D_801D5D98
D_801D5D98:
    .incbin "orig/psx-jp/MAGIC/YAMI.BIN", 0x25D98, 0xC
.globl D_801D5DA4
D_801D5DA4:
    .incbin "orig/psx-jp/MAGIC/YAMI.BIN", 0x25DA4, 0x4
.globl confu_missile_models
confu_missile_models:
    .incbin "orig/psx-jp/MAGIC/YAMI.BIN", 0x25DA8, 0x2C
.globl confu_missile_packet_buffers
confu_missile_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/YAMI.BIN", 0x25DD4, 0x18000
.globl confu_missile_packet_pointer
confu_missile_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/YAMI.BIN", 0x3DDD4, 0x4
