# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_frog 801B0000 D_801B0000
.section .data.D_801B0000, "aw", @progbits
.globl D_801B0000
D_801B0000:
    .incbin "orig/psx-jp/MAGIC/FROG.BIN", 0x0, 0x4
.globl D_801B0004
D_801B0004:
    .incbin "orig/psx-jp/MAGIC/FROG.BIN", 0x4, 0x4

# @data m_frog 801B1EAC frog_ray_textures
.section .data.frog_ray_textures, "aw", @progbits
.globl frog_ray_textures
frog_ray_textures:
    .incbin "orig/psx-jp/MAGIC/FROG.BIN", 0x1EAC, 0x180E0
.globl frog_ray_model_first
frog_ray_model_first:
    .incbin "orig/psx-jp/MAGIC/FROG.BIN", 0x19F8C, 0x2F4
.globl frog_ray_model_second
frog_ray_model_second:
    .incbin "orig/psx-jp/MAGIC/FROG.BIN", 0x1A280, 0x6BC
.globl frog_cover_frames
frog_cover_frames:
    .incbin "orig/psx-jp/MAGIC/FROG.BIN", 0x1A93C, 0x124
.globl frog_spark_request
frog_spark_request:
    .incbin "orig/psx-jp/MAGIC/FROG.BIN", 0x1AA60, 0x8
.globl D_801CAA68
D_801CAA68:
    .incbin "orig/psx-jp/MAGIC/FROG.BIN", 0x1AA68, 0xC
.globl D_801CAA74
D_801CAA74:
    .incbin "orig/psx-jp/MAGIC/FROG.BIN", 0x1AA74, 0xE
.globl D_801CAA82
D_801CAA82:
    .incbin "orig/psx-jp/MAGIC/FROG.BIN", 0x1AA82, 0x6
.globl frog_flash_turn
frog_flash_turn:
    .incbin "orig/psx-jp/MAGIC/FROG.BIN", 0x1AA88, 0x8
.globl frog_ray_level
frog_ray_level:
    .incbin "orig/psx-jp/MAGIC/FROG.BIN", 0x1AA90, 0x4
.globl frog_ray_request
frog_ray_request:
    .incbin "orig/psx-jp/MAGIC/FROG.BIN", 0x1AA94, 0x2C
.globl frog_ray_way
frog_ray_way:
    .incbin "orig/psx-jp/MAGIC/FROG.BIN", 0x1AAC0, 0x2
.globl D_801CAAC2
D_801CAAC2:
    .incbin "orig/psx-jp/MAGIC/FROG.BIN", 0x1AAC2, 0x2
.globl D_801CAAC4
D_801CAAC4:
    .incbin "orig/psx-jp/MAGIC/FROG.BIN", 0x1AAC4, 0x4
.globl frog_ray_direction
frog_ray_direction:
    .incbin "orig/psx-jp/MAGIC/FROG.BIN", 0x1AAC8, 0x20
.globl frog_packet_buffers
frog_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/FROG.BIN", 0x1AAE8, 0x18000
.globl frog_packets
frog_packets:
    .incbin "orig/psx-jp/MAGIC/FROG.BIN", 0x32AE8, 0x4
