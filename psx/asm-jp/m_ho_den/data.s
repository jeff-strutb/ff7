# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_ho_den 801B111C ho_den_textures
.section .data.ho_den_textures, "aw", @progbits
.globl ho_den_textures
ho_den_textures:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x111C, 0x238F4
.globl ho_den_tip_model_1
ho_den_tip_model_1:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x24A10, 0xFA4
.globl ho_den_tip_model_2
ho_den_tip_model_2:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x259B4, 0xFA4
.globl ho_den_tip_model_3
ho_den_tip_model_3:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x26958, 0x180
.globl ho_den_spark_pictures
ho_den_spark_pictures:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x26AD8, 0x18C
.globl D_801D6C64
D_801D6C64:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x26C64, 0x8
.globl D_801D6C6C
D_801D6C6C:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x26C6C, 0x1
.globl D_801D6C6D
D_801D6C6D:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x26C6D, 0x1
.globl D_801D6C6E
D_801D6C6E:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x26C6E, 0x2
.globl D_801D6C70
D_801D6C70:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x26C70, 0xE
.globl D_801D6C7E
D_801D6C7E:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x26C7E, 0x6
.globl ho_den_beam_brightness
ho_den_beam_brightness:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x26C84, 0x8
.globl D_801D6C8C
D_801D6C8C:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x26C8C, 0x16
.globl D_801D6CA2
D_801D6CA2:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x26CA2, 0x6
.globl ho_den_beam_turn
ho_den_beam_turn:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x26CA8, 0x10
.globl ho_den_beam_models
ho_den_beam_models:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x26CB8, 0x28
.globl ho_den_tip_brightness
ho_den_tip_brightness:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x26CE0, 0x4
.globl ho_den_tip_scale
ho_den_tip_scale:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x26CE4, 0x1A
.globl D_801D6CFE
D_801D6CFE:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x26CFE, 0xA
.globl D_801D6D08
D_801D6D08:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x26D08, 0x1
.globl D_801D6D09
D_801D6D09:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x26D09, 0x1
.globl D_801D6D0A
D_801D6D0A:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x26D0A, 0x2
.globl D_801D6D0C
D_801D6D0C:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x26D0C, 0x4
.globl ho_den_tip_turn
ho_den_tip_turn:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x26D10, 0x8
.globl ho_den_bolt_scale
ho_den_bolt_scale:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x26D18, 0x1A
.globl D_801D6D32
D_801D6D32:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x26D32, 0x6
.globl ho_den_bolt_models
ho_den_bolt_models:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x26D38, 0x10
.globl ho_den_shell_scale
ho_den_shell_scale:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x26D48, 0x4
.globl D_801D6D4C
D_801D6D4C:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x26D4C, 0x4
.globl D_801D6D50
D_801D6D50:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x26D50, 0x8
.globl ho_den_tip_place
ho_den_tip_place:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x26D58, 0x2
.globl D_801D6D5A
D_801D6D5A:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x26D5A, 0x2
.globl D_801D6D5C
D_801D6D5C:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x26D5C, 0x8
.globl ho_den_aim_matrix
ho_den_aim_matrix:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x26D64, 0x14
.globl D_801D6D78
D_801D6D78:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x26D78, 0x4
.globl D_801D6D7C
D_801D6D7C:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x26D7C, 0x4
.globl D_801D6D80
D_801D6D80:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x26D80, 0x4
.globl ho_den_packet_buffers
ho_den_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x26D84, 0x18000
.globl ho_den_packet_pointer
ho_den_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/HO_DEN.BIN", 0x3ED84, 0x4
