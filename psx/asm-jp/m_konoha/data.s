# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_konoha 801B07DC konoha_textures
.section .data.konoha_textures, "aw", @progbits
.globl konoha_textures
konoha_textures:
    .incbin "orig/psx-jp/MAGIC/KONOHA.BIN", 0x7DC, 0xD29C
.globl konoha_light
konoha_light:
    .incbin "orig/psx-jp/MAGIC/KONOHA.BIN", 0xDA78, 0x4
.globl konoha_leaf_scale
konoha_leaf_scale:
    .incbin "orig/psx-jp/MAGIC/KONOHA.BIN", 0xDA7C, 0x14
.globl D_801BDA90
D_801BDA90:
    .incbin "orig/psx-jp/MAGIC/KONOHA.BIN", 0xDA90, 0x6
.globl D_801BDA96
D_801BDA96:
    .incbin "orig/psx-jp/MAGIC/KONOHA.BIN", 0xDA96, 0x6
.globl konoha_leaf_models
konoha_leaf_models:
    .incbin "orig/psx-jp/MAGIC/KONOHA.BIN", 0xDA9C, 0xC
.globl konoha_packet_buffers
konoha_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/KONOHA.BIN", 0xDAA8, 0x18000
.globl konoha_packet_pointer
konoha_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/KONOHA.BIN", 0x25AA8, 0x4
.globl konoha_targets
konoha_targets:
    .incbin "orig/psx-jp/MAGIC/KONOHA.BIN", 0x25AAC, 0x4
