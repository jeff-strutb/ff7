# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_hakugek2 801B11E8 single_mortar_textures
.section .data.single_mortar_textures, "aw", @progbits
.globl single_mortar_textures
single_mortar_textures:
    .incbin "orig/psx-jp/MAGIC/HAKUGEK2.BIN", 0x11E8, 0x200A0
.globl single_mortar_cloud_model
single_mortar_cloud_model:
    .incbin "orig/psx-jp/MAGIC/HAKUGEK2.BIN", 0x21288, 0x36C
.globl single_mortar_cover_model
single_mortar_cover_model:
    .incbin "orig/psx-jp/MAGIC/HAKUGEK2.BIN", 0x215F4, 0x40C
.globl single_mortar_ring_model
single_mortar_ring_model:
    .incbin "orig/psx-jp/MAGIC/HAKUGEK2.BIN", 0x21A00, 0x5D0
.globl single_mortar_flash_model
single_mortar_flash_model:
    .incbin "orig/psx-jp/MAGIC/HAKUGEK2.BIN", 0x21FD0, 0x888
.globl single_mortar_muzzle_frames
single_mortar_muzzle_frames:
    .incbin "orig/psx-jp/MAGIC/HAKUGEK2.BIN", 0x22858, 0xCC
.globl D_801D2924
D_801D2924:
    .incbin "orig/psx-jp/MAGIC/HAKUGEK2.BIN", 0x22924, 0x8
.globl D_801D292C
D_801D292C:
    .incbin "orig/psx-jp/MAGIC/HAKUGEK2.BIN", 0x2292C, 0x1
.globl D_801D292D
D_801D292D:
    .incbin "orig/psx-jp/MAGIC/HAKUGEK2.BIN", 0x2292D, 0x1
.globl D_801D292E
D_801D292E:
    .incbin "orig/psx-jp/MAGIC/HAKUGEK2.BIN", 0x2292E, 0x2
.globl D_801D2930
D_801D2930:
    .incbin "orig/psx-jp/MAGIC/HAKUGEK2.BIN", 0x22930, 0x4
.globl single_mortar_fragment_animations
single_mortar_fragment_animations:
    .incbin "orig/psx-jp/MAGIC/HAKUGEK2.BIN", 0x22934, 0x16
.globl D_801D294A
D_801D294A:
    .incbin "orig/psx-jp/MAGIC/HAKUGEK2.BIN", 0x2294A, 0xA
.globl D_801D2954
D_801D2954:
    .incbin "orig/psx-jp/MAGIC/HAKUGEK2.BIN", 0x22954, 0x6
.globl D_801D295A
D_801D295A:
    .incbin "orig/psx-jp/MAGIC/HAKUGEK2.BIN", 0x2295A, 0x6
.globl single_mortar_ring_widths
single_mortar_ring_widths:
    .incbin "orig/psx-jp/MAGIC/HAKUGEK2.BIN", 0x22960, 0xC
.globl single_mortar_packet_buffers
single_mortar_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/HAKUGEK2.BIN", 0x2296C, 0x18000
.globl single_mortar_packet_pointer
single_mortar_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/HAKUGEK2.BIN", 0x3A96C, 0x4
