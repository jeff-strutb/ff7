# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_laser2 801B0000 D_801B0000
.section .data.D_801B0000, "aw", @progbits
.globl D_801B0000
D_801B0000:
    .incbin "orig/psx-jp/MAGIC/LASER2.BIN", 0x0, 0x10

# @data m_laser2 801B0EE0 blue_laser_textures
.section .data.blue_laser_textures, "aw", @progbits
.globl blue_laser_textures
blue_laser_textures:
    .incbin "orig/psx-jp/MAGIC/LASER2.BIN", 0xEE0, 0x2044
.globl D_801B2F24
D_801B2F24:
    .incbin "orig/psx-jp/MAGIC/LASER2.BIN", 0x2F24, 0x68
.globl blue_laser_spark_picture_count
blue_laser_spark_picture_count:
    .incbin "orig/psx-jp/MAGIC/LASER2.BIN", 0x2F8C, 0xC4
.globl blue_laser_winding_side
blue_laser_winding_side:
    .incbin "orig/psx-jp/MAGIC/LASER2.BIN", 0x3050, 0xC
.globl D_801B305C
D_801B305C:
    .incbin "orig/psx-jp/MAGIC/LASER2.BIN", 0x305C, 0xC
.globl D_801B3068
D_801B3068:
    .incbin "orig/psx-jp/MAGIC/LASER2.BIN", 0x3068, 0x4
.globl blue_laser_pieces
blue_laser_pieces:
    .incbin "orig/psx-jp/MAGIC/LASER2.BIN", 0x306C, 0x2
.globl D_801B306E
D_801B306E:
    .incbin "orig/psx-jp/MAGIC/LASER2.BIN", 0x306E, 0x270E
.globl blue_laser_packet_buffers
blue_laser_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/LASER2.BIN", 0x577C, 0x18000
.globl blue_laser_next_packet
blue_laser_next_packet:
    .incbin "orig/psx-jp/MAGIC/LASER2.BIN", 0x1D77C, 0x4
