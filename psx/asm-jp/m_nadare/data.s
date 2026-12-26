# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_nadare 801B2118 nadare_textures
.section .data.nadare_textures, "aw", @progbits
.globl nadare_textures
nadare_textures:
    .incbin "orig/psx-jp/MAGIC/NADARE.BIN", 0x2118, 0x22B84
.globl nadare_ice_model
nadare_ice_model:
    .incbin "orig/psx-jp/MAGIC/NADARE.BIN", 0x24C9C, 0x4
.globl nadare_ice_corners
nadare_ice_corners:
    .incbin "orig/psx-jp/MAGIC/NADARE.BIN", 0x24CA0, 0x4
.globl nadare_ice_faces_start
nadare_ice_faces_start:
    .incbin "orig/psx-jp/MAGIC/NADARE.BIN", 0x24CA4, 0x2F0
.globl nadare_cloud_frames
nadare_cloud_frames:
    .incbin "orig/psx-jp/MAGIC/NADARE.BIN", 0x24F94, 0x188
.globl nadare_spark_frames
nadare_spark_frames:
    .incbin "orig/psx-jp/MAGIC/NADARE.BIN", 0x2511C, 0x128
.globl nadare_mist_frames
nadare_mist_frames:
    .incbin "orig/psx-jp/MAGIC/NADARE.BIN", 0x25244, 0xC4
.globl nadare_direction
nadare_direction:
    .incbin "orig/psx-jp/MAGIC/NADARE.BIN", 0x25308, 0x2
.globl nadare_next_ice_face
nadare_next_ice_face:
    .incbin "orig/psx-jp/MAGIC/NADARE.BIN", 0x2530A, 0xA
.globl D_801D5314
D_801D5314:
    .incbin "orig/psx-jp/MAGIC/NADARE.BIN", 0x25314, 0x4
.globl nadare_ice_turn
nadare_ice_turn:
    .incbin "orig/psx-jp/MAGIC/NADARE.BIN", 0x25318, 0x8
.globl nadare_ice_scale
nadare_ice_scale:
    .incbin "orig/psx-jp/MAGIC/NADARE.BIN", 0x25320, 0x10
.globl nadare_ice_request
nadare_ice_request:
    .word nadare_ice_model
    .incbin "orig/psx-jp/MAGIC/NADARE.BIN", 0x25334, 0x14
.globl D_801D5348
D_801D5348:
    .incbin "orig/psx-jp/MAGIC/NADARE.BIN", 0x25348, 0xC
.globl D_801D5354
D_801D5354:
    .incbin "orig/psx-jp/MAGIC/NADARE.BIN", 0x25354, 0x4
.globl nadare_wave_scale
nadare_wave_scale:
    .incbin "orig/psx-jp/MAGIC/NADARE.BIN", 0x25358, 0x4
.globl D_801D535C
D_801D535C:
    .incbin "orig/psx-jp/MAGIC/NADARE.BIN", 0x2535C, 0x10
.globl D_801D536C
D_801D536C:
    .incbin "orig/psx-jp/MAGIC/NADARE.BIN", 0x2536C, 0x6
.globl D_801D5372
D_801D5372:
    .incbin "orig/psx-jp/MAGIC/NADARE.BIN", 0x25372, 0x6
.globl nadare_packet_buffers
nadare_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/NADARE.BIN", 0x25378, 0x18000
.globl nadare_packet_pointer
nadare_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/NADARE.BIN", 0x3D378, 0x4
.globl nadare_ice_face_order
nadare_ice_face_order:
    .incbin "orig/psx-jp/MAGIC/NADARE.BIN", 0x3D37C, 0x100
.globl nadare_ice_face_falls
nadare_ice_face_falls:
    .incbin "orig/psx-jp/MAGIC/NADARE.BIN", 0x3D47C, 0x100
.globl nadare_ice_face_shifts
nadare_ice_face_shifts:
    .incbin "orig/psx-jp/MAGIC/NADARE.BIN", 0x3D57C, 0x2
.globl D_801ED57E
D_801ED57E:
    .incbin "orig/psx-jp/MAGIC/NADARE.BIN", 0x3D57E, 0x3FE
.globl nadare_targets
nadare_targets:
    .incbin "orig/psx-jp/MAGIC/NADARE.BIN", 0x3D97C, 0x4
