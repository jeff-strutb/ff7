# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_boost 801B04CC boost_jump_textures
.section .data.boost_jump_textures, "aw", @progbits
.globl boost_jump_textures
boost_jump_textures:
    .incbin "orig/psx-jp/MAGIC/BOOST.BIN", 0x4CC, 0x8064
.globl D_801B8530
D_801B8530:
    .incbin "orig/psx-jp/MAGIC/BOOST.BIN", 0x8530, 0xC8
.globl boost_jump_explosion_pictures
boost_jump_explosion_pictures:
    .incbin "orig/psx-jp/MAGIC/BOOST.BIN", 0x85F8, 0x94
.globl boost_jump_battle_data
boost_jump_battle_data:
    .incbin "orig/psx-jp/MAGIC/BOOST.BIN", 0x868C, 0x1BE0
.globl D_801BA26C
D_801BA26C:
    .incbin "orig/psx-jp/MAGIC/BOOST.BIN", 0xA26C, 0xC
.globl D_801BA278
D_801BA278:
    .incbin "orig/psx-jp/MAGIC/BOOST.BIN", 0xA278, 0x4
