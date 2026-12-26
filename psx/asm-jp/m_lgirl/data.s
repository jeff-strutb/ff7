# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_lgirl 801B0D28 lucky_girl_textures
.section .data.lucky_girl_textures, "aw", @progbits
.globl lucky_girl_textures
lucky_girl_textures:
    .incbin "orig/psx-jp/MAGIC/LGIRL.BIN", 0xD28, 0x2004A
.globl lucky_girl_picture
lucky_girl_picture:
    .incbin "orig/psx-jp/MAGIC/LGIRL.BIN", 0x20D72, 0x126
.globl lucky_girl_figure_request
lucky_girl_figure_request:
    .incbin "orig/psx-jp/MAGIC/LGIRL.BIN", 0x20E98, 0x4
.globl D_801D0E9C
D_801D0E9C:
    .incbin "orig/psx-jp/MAGIC/LGIRL.BIN", 0x20E9C, 0x1
.globl D_801D0E9D
D_801D0E9D:
    .incbin "orig/psx-jp/MAGIC/LGIRL.BIN", 0x20E9D, 0x1
.globl D_801D0E9E
D_801D0E9E:
    .incbin "orig/psx-jp/MAGIC/LGIRL.BIN", 0x20E9E, 0x1
.globl D_801D0E9F
D_801D0E9F:
    .incbin "orig/psx-jp/MAGIC/LGIRL.BIN", 0x20E9F, 0x5
.globl lucky_girl_token_request
lucky_girl_token_request:
    .incbin "orig/psx-jp/MAGIC/LGIRL.BIN", 0x20EA4, 0x4
.globl D_801D0EA8
D_801D0EA8:
    .incbin "orig/psx-jp/MAGIC/LGIRL.BIN", 0x20EA8, 0x1
.globl D_801D0EA9
D_801D0EA9:
    .incbin "orig/psx-jp/MAGIC/LGIRL.BIN", 0x20EA9, 0x1
.globl D_801D0EAA
D_801D0EAA:
    .incbin "orig/psx-jp/MAGIC/LGIRL.BIN", 0x20EAA, 0x1
.globl D_801D0EAB
D_801D0EAB:
    .incbin "orig/psx-jp/MAGIC/LGIRL.BIN", 0x20EAB, 0x9
.globl D_801D0EB4
D_801D0EB4:
    .incbin "orig/psx-jp/MAGIC/LGIRL.BIN", 0x20EB4, 0x1
.globl D_801D0EB5
D_801D0EB5:
    .incbin "orig/psx-jp/MAGIC/LGIRL.BIN", 0x20EB5, 0x1
.globl D_801D0EB6
D_801D0EB6:
    .incbin "orig/psx-jp/MAGIC/LGIRL.BIN", 0x20EB6, 0x6
.globl lucky_girl_first_packet_buffer
lucky_girl_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/LGIRL.BIN", 0x20EBC, 0xC000
.globl lucky_girl_second_packet_buffer
lucky_girl_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/LGIRL.BIN", 0x2CEBC, 0xC000
.globl lucky_girl_packet_pointer
lucky_girl_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/LGIRL.BIN", 0x38EBC, 0x4
.globl lucky_girl_packet_task
lucky_girl_packet_task:
    .incbin "orig/psx-jp/MAGIC/LGIRL.BIN", 0x38EC0, 0x4
.globl lucky_girl_targets
lucky_girl_targets:
    .incbin "orig/psx-jp/MAGIC/LGIRL.BIN", 0x38EC4, 0x4
.globl lucky_girl_attacker
lucky_girl_attacker:
    .incbin "orig/psx-jp/MAGIC/LGIRL.BIN", 0x38EC8, 0x4
.globl lucky_girl_figure_place
lucky_girl_figure_place:
    .incbin "orig/psx-jp/MAGIC/LGIRL.BIN", 0x38ECC, 0x2
.globl D_801E8ECE
D_801E8ECE:
    .incbin "orig/psx-jp/MAGIC/LGIRL.BIN", 0x38ECE, 0x6
.globl lucky_girl_trails
lucky_girl_trails:
    .incbin "orig/psx-jp/MAGIC/LGIRL.BIN", 0x38ED4, 0x4
.globl D_801E8ED8
D_801E8ED8:
    .incbin "orig/psx-jp/MAGIC/LGIRL.BIN", 0x38ED8, 0x4
.globl D_801E8EDC
D_801E8EDC:
    .incbin "orig/psx-jp/MAGIC/LGIRL.BIN", 0x38EDC, 0x4
.globl D_801E8EE0
D_801E8EE0:
    .incbin "orig/psx-jp/MAGIC/LGIRL.BIN", 0x38EE0, 0x4
.globl D_801E8EE4
D_801E8EE4:
    .incbin "orig/psx-jp/MAGIC/LGIRL.BIN", 0x38EE4, 0x60
.globl lucky_girl_trail_places
lucky_girl_trail_places:
    .incbin "orig/psx-jp/MAGIC/LGIRL.BIN", 0x38F44, 0x80
