# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_q_shu 801B0000 D_801B0000
.section .data.D_801B0000, "aw", @progbits
.globl D_801B0000
D_801B0000:
    .incbin "orig/psx-jp/MAGIC/Q_SHU.BIN", 0x0, 0x10

# @data m_q_shu 801B10A4 absorbing_textures
.section .data.absorbing_textures, "aw", @progbits
.globl absorbing_textures
absorbing_textures:
    .incbin "orig/psx-jp/MAGIC/Q_SHU.BIN", 0x10A4, 0xC7A8
.globl absorbing_ball_spark_pictures
absorbing_ball_spark_pictures:
    .incbin "orig/psx-jp/MAGIC/Q_SHU.BIN", 0xD84C, 0x98
.globl absorbing_whirl_pictures
absorbing_whirl_pictures:
    .incbin "orig/psx-jp/MAGIC/Q_SHU.BIN", 0xD8E4, 0xC8
.globl absorbing_ball_pictures
absorbing_ball_pictures:
    .incbin "orig/psx-jp/MAGIC/Q_SHU.BIN", 0xD9AC, 0x20
.globl absorbing_attacker_spark_pictures
absorbing_attacker_spark_pictures:
    .incbin "orig/psx-jp/MAGIC/Q_SHU.BIN", 0xD9CC, 0xCC
.globl D_801BDA98
D_801BDA98:
    .incbin "orig/psx-jp/MAGIC/Q_SHU.BIN", 0xDA98, 0xC
.globl D_801BDAA4
D_801BDAA4:
    .incbin "orig/psx-jp/MAGIC/Q_SHU.BIN", 0xDAA4, 0x4
.globl absorbing_drop_animations
absorbing_drop_animations:
    .incbin "orig/psx-jp/MAGIC/Q_SHU.BIN", 0xDAA8, 0x10
.globl D_801BDAB8
D_801BDAB8:
    .incbin "orig/psx-jp/MAGIC/Q_SHU.BIN", 0xDAB8, 0xC
.globl D_801BDAC4
D_801BDAC4:
    .incbin "orig/psx-jp/MAGIC/Q_SHU.BIN", 0xDAC4, 0xC
.globl D_801BDAD0
D_801BDAD0:
    .incbin "orig/psx-jp/MAGIC/Q_SHU.BIN", 0xDAD0, 0x4
.globl absorbing_brightness
absorbing_brightness:
    .incbin "orig/psx-jp/MAGIC/Q_SHU.BIN", 0xDAD4, 0x4
.globl absorbing_model_scale
absorbing_model_scale:
    .incbin "orig/psx-jp/MAGIC/Q_SHU.BIN", 0xDAD8, 0x10
.globl absorbing_packet_buffers
absorbing_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/Q_SHU.BIN", 0xDAE8, 0x18000
.globl absorbing_packet_pointer
absorbing_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/Q_SHU.BIN", 0x25AE8, 0x4
