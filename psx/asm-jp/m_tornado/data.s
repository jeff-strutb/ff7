# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_tornado 801B1164 tornado_textures
.section .data.tornado_textures, "aw", @progbits
.globl tornado_textures
tornado_textures:
    .incbin "orig/psx-jp/MAGIC/TORNADO.BIN", 0x1164, 0x10060
.globl tornado_funnel_model
tornado_funnel_model:
    .incbin "orig/psx-jp/MAGIC/TORNADO.BIN", 0x111C4, 0xCD4
.globl tornado_second_funnel_model
tornado_second_funnel_model:
    .incbin "orig/psx-jp/MAGIC/TORNADO.BIN", 0x11E98, 0x1054
.globl tornado_streak_frames
tornado_streak_frames:
    .incbin "orig/psx-jp/MAGIC/TORNADO.BIN", 0x12EEC, 0xC
.globl D_801C2EF8
D_801C2EF8:
    .incbin "orig/psx-jp/MAGIC/TORNADO.BIN", 0x12EF8, 0x8
.globl tornado_funnel_request
tornado_funnel_request:
    .word tornado_funnel_model
    .incbin "orig/psx-jp/MAGIC/TORNADO.BIN", 0x12F04, 0x6
.globl D_801C2F0A
D_801C2F0A:
    .incbin "orig/psx-jp/MAGIC/TORNADO.BIN", 0x12F0A, 0x6
.globl tornado_funnel_turn
tornado_funnel_turn:
    .incbin "orig/psx-jp/MAGIC/TORNADO.BIN", 0x12F10, 0x2
.globl D_801C2F12
D_801C2F12:
    .incbin "orig/psx-jp/MAGIC/TORNADO.BIN", 0x12F12, 0x6
