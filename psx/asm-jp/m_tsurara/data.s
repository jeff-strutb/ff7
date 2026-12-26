# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_tsurara 801B0CDC icicle_textures
.section .data.icicle_textures, "aw", @progbits
.globl icicle_textures
icicle_textures:
    .incbin "orig/psx-jp/MAGIC/TSURARA.BIN", 0xCDC, 0x20BE8
.globl D_801D18C4
D_801D18C4:
    .incbin "orig/psx-jp/MAGIC/TSURARA.BIN", 0x218C4, 0x1C4
.globl icicle_splinter_request
icicle_splinter_request:
    .incbin "orig/psx-jp/MAGIC/TSURARA.BIN", 0x21A88, 0xC
.globl icicle_splinter_animations
icicle_splinter_animations:
    .incbin "orig/psx-jp/MAGIC/TSURARA.BIN", 0x21A94, 0x10
.globl D_801D1AA4
D_801D1AA4:
    .incbin "orig/psx-jp/MAGIC/TSURARA.BIN", 0x21AA4, 0x8
.globl icicle_scale
icicle_scale:
    .incbin "orig/psx-jp/MAGIC/TSURARA.BIN", 0x21AAC, 0x10
.globl icicle_request
icicle_request:
    .incbin "orig/psx-jp/MAGIC/TSURARA.BIN", 0x21ABC, 0x10
.globl icicle_models
icicle_models:
    .incbin "orig/psx-jp/MAGIC/TSURARA.BIN", 0x21ACC, 0x10
.globl icicle_ring_matrix
icicle_ring_matrix:
    .incbin "orig/psx-jp/MAGIC/TSURARA.BIN", 0x21ADC, 0x8
.globl D_801D1AE4
D_801D1AE4:
    .incbin "orig/psx-jp/MAGIC/TSURARA.BIN", 0x21AE4, 0x8
.globl D_801D1AEC
D_801D1AEC:
    .incbin "orig/psx-jp/MAGIC/TSURARA.BIN", 0x21AEC, 0x4
.globl D_801D1AF0
D_801D1AF0:
    .incbin "orig/psx-jp/MAGIC/TSURARA.BIN", 0x21AF0, 0x4
.globl D_801D1AF4
D_801D1AF4:
    .incbin "orig/psx-jp/MAGIC/TSURARA.BIN", 0x21AF4, 0x4
.globl D_801D1AF8
D_801D1AF8:
    .incbin "orig/psx-jp/MAGIC/TSURARA.BIN", 0x21AF8, 0xE
.globl D_801D1B06
D_801D1B06:
    .incbin "orig/psx-jp/MAGIC/TSURARA.BIN", 0x21B06, 0x6
.globl icicle_sprite_matrix
icicle_sprite_matrix:
    .incbin "orig/psx-jp/MAGIC/TSURARA.BIN", 0x21B0C, 0x8
.globl D_801D1B14
D_801D1B14:
    .incbin "orig/psx-jp/MAGIC/TSURARA.BIN", 0x21B14, 0x8
.globl D_801D1B1C
D_801D1B1C:
    .incbin "orig/psx-jp/MAGIC/TSURARA.BIN", 0x21B1C, 0x4
.globl D_801D1B20
D_801D1B20:
    .incbin "orig/psx-jp/MAGIC/TSURARA.BIN", 0x21B20, 0x2C
.globl icicle_packet_buffers
icicle_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/TSURARA.BIN", 0x21B4C, 0x18000
.globl icicle_packet_pointer
icicle_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/TSURARA.BIN", 0x39B4C, 0x4
