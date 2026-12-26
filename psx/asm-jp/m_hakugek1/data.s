# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_hakugek1 801B12FC twin_mortar_textures
.section .data.twin_mortar_textures, "aw", @progbits
.globl twin_mortar_textures
twin_mortar_textures:
    .incbin "orig/psx-jp/MAGIC/HAKUGEK1.BIN", 0x12FC, 0x200A0
.globl twin_mortar_cloud_model
twin_mortar_cloud_model:
    .incbin "orig/psx-jp/MAGIC/HAKUGEK1.BIN", 0x2139C, 0x36C
.globl twin_mortar_cover_model
twin_mortar_cover_model:
    .incbin "orig/psx-jp/MAGIC/HAKUGEK1.BIN", 0x21708, 0x40C
.globl twin_mortar_ring_model
twin_mortar_ring_model:
    .incbin "orig/psx-jp/MAGIC/HAKUGEK1.BIN", 0x21B14, 0x5D0
.globl twin_mortar_flash_model
twin_mortar_flash_model:
    .incbin "orig/psx-jp/MAGIC/HAKUGEK1.BIN", 0x220E4, 0x888
.globl twin_mortar_muzzle_frames
twin_mortar_muzzle_frames:
    .incbin "orig/psx-jp/MAGIC/HAKUGEK1.BIN", 0x2296C, 0xCC
.globl D_801D2A38
D_801D2A38:
    .incbin "orig/psx-jp/MAGIC/HAKUGEK1.BIN", 0x22A38, 0x8
.globl D_801D2A40
D_801D2A40:
    .incbin "orig/psx-jp/MAGIC/HAKUGEK1.BIN", 0x22A40, 0x1
.globl D_801D2A41
D_801D2A41:
    .incbin "orig/psx-jp/MAGIC/HAKUGEK1.BIN", 0x22A41, 0x1
.globl D_801D2A42
D_801D2A42:
    .incbin "orig/psx-jp/MAGIC/HAKUGEK1.BIN", 0x22A42, 0x2
.globl D_801D2A44
D_801D2A44:
    .incbin "orig/psx-jp/MAGIC/HAKUGEK1.BIN", 0x22A44, 0x4
.globl twin_mortar_fragment_animations
twin_mortar_fragment_animations:
    .incbin "orig/psx-jp/MAGIC/HAKUGEK1.BIN", 0x22A48, 0x16
.globl D_801D2A5E
D_801D2A5E:
    .incbin "orig/psx-jp/MAGIC/HAKUGEK1.BIN", 0x22A5E, 0xA
.globl D_801D2A68
D_801D2A68:
    .incbin "orig/psx-jp/MAGIC/HAKUGEK1.BIN", 0x22A68, 0x6
.globl D_801D2A6E
D_801D2A6E:
    .incbin "orig/psx-jp/MAGIC/HAKUGEK1.BIN", 0x22A6E, 0x6
.globl twin_mortar_ring_widths
twin_mortar_ring_widths:
    .incbin "orig/psx-jp/MAGIC/HAKUGEK1.BIN", 0x22A74, 0xC
.globl twin_mortar_packet_buffers
twin_mortar_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/HAKUGEK1.BIN", 0x22A80, 0x18000
.globl twin_mortar_packet_pointer
twin_mortar_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/HAKUGEK1.BIN", 0x3AA80, 0x4
