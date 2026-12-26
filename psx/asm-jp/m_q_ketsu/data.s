# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_q_ketsu 801B0000 D_801B0000
.section .data.D_801B0000, "aw", @progbits
.globl D_801B0000
D_801B0000:
    .incbin "orig/psx-jp/MAGIC/Q_KETSU.BIN", 0x0, 0x10

# @data m_q_ketsu 801B10A4 blood_suck_textures
.section .data.blood_suck_textures, "aw", @progbits
.globl blood_suck_textures
blood_suck_textures:
    .incbin "orig/psx-jp/MAGIC/Q_KETSU.BIN", 0x10A4, 0xC7A8
.globl blood_suck_ball_spark_pictures
blood_suck_ball_spark_pictures:
    .incbin "orig/psx-jp/MAGIC/Q_KETSU.BIN", 0xD84C, 0x98
.globl blood_suck_whirl_pictures
blood_suck_whirl_pictures:
    .incbin "orig/psx-jp/MAGIC/Q_KETSU.BIN", 0xD8E4, 0xC8
.globl blood_suck_ball_pictures
blood_suck_ball_pictures:
    .incbin "orig/psx-jp/MAGIC/Q_KETSU.BIN", 0xD9AC, 0x20
.globl blood_suck_attacker_spark_pictures
blood_suck_attacker_spark_pictures:
    .incbin "orig/psx-jp/MAGIC/Q_KETSU.BIN", 0xD9CC, 0xCC
.globl D_801BDA98
D_801BDA98:
    .incbin "orig/psx-jp/MAGIC/Q_KETSU.BIN", 0xDA98, 0xC
.globl D_801BDAA4
D_801BDAA4:
    .incbin "orig/psx-jp/MAGIC/Q_KETSU.BIN", 0xDAA4, 0x4
.globl blood_suck_drop_animations
blood_suck_drop_animations:
    .incbin "orig/psx-jp/MAGIC/Q_KETSU.BIN", 0xDAA8, 0x10
.globl D_801BDAB8
D_801BDAB8:
    .incbin "orig/psx-jp/MAGIC/Q_KETSU.BIN", 0xDAB8, 0xC
.globl D_801BDAC4
D_801BDAC4:
    .incbin "orig/psx-jp/MAGIC/Q_KETSU.BIN", 0xDAC4, 0xC
.globl D_801BDAD0
D_801BDAD0:
    .incbin "orig/psx-jp/MAGIC/Q_KETSU.BIN", 0xDAD0, 0x4
.globl blood_suck_brightness
blood_suck_brightness:
    .incbin "orig/psx-jp/MAGIC/Q_KETSU.BIN", 0xDAD4, 0x4
.globl blood_suck_model_scale
blood_suck_model_scale:
    .incbin "orig/psx-jp/MAGIC/Q_KETSU.BIN", 0xDAD8, 0x10
.globl blood_suck_packet_buffers
blood_suck_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/Q_KETSU.BIN", 0xDAE8, 0x18000
.globl blood_suck_packet
blood_suck_packet:
    .incbin "orig/psx-jp/MAGIC/Q_KETSU.BIN", 0x25AE8, 0x4
