# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_korosi 801B0CBC korosi_textures
.section .data.korosi_textures, "aw", @progbits
.globl korosi_textures
korosi_textures:
    .incbin "orig/psx-jp/MAGIC/KOROSI.BIN", 0xCBC, 0x204BC
.globl korosi_front
korosi_front:
    .incbin "orig/psx-jp/MAGIC/KOROSI.BIN", 0x21178, 0x10
.globl korosi_flash_ways
korosi_flash_ways:
    .incbin "orig/psx-jp/MAGIC/KOROSI.BIN", 0x21188, 0x4
.globl D_801D118C
D_801D118C:
    .incbin "orig/psx-jp/MAGIC/KOROSI.BIN", 0x2118C, 0x30
.globl D_801D11BC
D_801D11BC:
    .incbin "orig/psx-jp/MAGIC/KOROSI.BIN", 0x211BC, 0x1
.globl D_801D11BD
D_801D11BD:
    .incbin "orig/psx-jp/MAGIC/KOROSI.BIN", 0x211BD, 0x1
.globl D_801D11BE
D_801D11BE:
    .incbin "orig/psx-jp/MAGIC/KOROSI.BIN", 0x211BE, 0xE
.globl D_801D11CC
D_801D11CC:
    .incbin "orig/psx-jp/MAGIC/KOROSI.BIN", 0x211CC, 0x4
.globl korosi_first_packet_buffer
korosi_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/KOROSI.BIN", 0x211D0, 0xC000
.globl korosi_second_packet_buffer
korosi_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/KOROSI.BIN", 0x2D1D0, 0xC000
.globl korosi_packet_pointer
korosi_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/KOROSI.BIN", 0x391D0, 0x4
.globl korosi_packet_task
korosi_packet_task:
    .incbin "orig/psx-jp/MAGIC/KOROSI.BIN", 0x391D4, 0x4
.globl korosi_target
korosi_target:
    .incbin "orig/psx-jp/MAGIC/KOROSI.BIN", 0x391D8, 0x4
.globl korosi_camera_turn
korosi_camera_turn:
    .incbin "orig/psx-jp/MAGIC/KOROSI.BIN", 0x391DC, 0x20
.globl korosi_turn_wanted
korosi_turn_wanted:
    .incbin "orig/psx-jp/MAGIC/KOROSI.BIN", 0x391FC, 0x4
