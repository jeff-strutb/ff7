# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_kyogiri 801B0714 cross_slash_data
.section .data.cross_slash_data, "aw", @progbits
.globl cross_slash_data
cross_slash_data:
    .incbin "orig/psx-jp/MAGIC/KYOGIRI.BIN", 0x714, 0xDB8
.globl cross_slash_textures
cross_slash_textures:
    .incbin "orig/psx-jp/MAGIC/KYOGIRI.BIN", 0x14CC, 0x2040
.globl cross_slash_stroke_a
cross_slash_stroke_a:
    .incbin "orig/psx-jp/MAGIC/KYOGIRI.BIN", 0x350C, 0x20
.globl cross_slash_stroke_b
cross_slash_stroke_b:
    .incbin "orig/psx-jp/MAGIC/KYOGIRI.BIN", 0x352C, 0x5C
.globl cross_slash_stroke_c
cross_slash_stroke_c:
    .incbin "orig/psx-jp/MAGIC/KYOGIRI.BIN", 0x3588, 0x98
