# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_blaver 801B07A0 braver_battle_data
.section .data.braver_battle_data, "aw", @progbits
.globl braver_battle_data
braver_battle_data:
    .incbin "orig/psx-jp/MAGIC/BLAVER.BIN", 0x7A0, 0xE00
.globl braver_trail_index
braver_trail_index:
    .incbin "orig/psx-jp/MAGIC/BLAVER.BIN", 0x15A0, 0x8
.globl braver_textures
braver_textures:
    .incbin "orig/psx-jp/MAGIC/BLAVER.BIN", 0x15A8, 0xD084
.globl braver_shine_pictures
braver_shine_pictures:
    .incbin "orig/psx-jp/MAGIC/BLAVER.BIN", 0xE62C, 0x29C
.globl D_801BE8C8
D_801BE8C8:
    .incbin "orig/psx-jp/MAGIC/BLAVER.BIN", 0xE8C8, 0xB4
.globl D_801BE97C
D_801BE97C:
    .incbin "orig/psx-jp/MAGIC/BLAVER.BIN", 0xE97C, 0x4
.globl braver_shine_point
braver_shine_point:
    .incbin "orig/psx-jp/MAGIC/BLAVER.BIN", 0xE980, 0x1C
.globl D_801BE99C
D_801BE99C:
    .incbin "orig/psx-jp/MAGIC/BLAVER.BIN", 0xE99C, 0x14
.globl braver_sword_tip
braver_sword_tip:
    .incbin "orig/psx-jp/MAGIC/BLAVER.BIN", 0xE9B0, 0x18
.globl braver_impact_request
braver_impact_request:
    .incbin "orig/psx-jp/MAGIC/BLAVER.BIN", 0xE9C8, 0x8
.globl D_801BE9D0
D_801BE9D0:
    .incbin "orig/psx-jp/MAGIC/BLAVER.BIN", 0xE9D0, 0x4
