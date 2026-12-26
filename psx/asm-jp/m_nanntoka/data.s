# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_nanntoka 801B2234 pandoras_box_textures
.section .data.pandoras_box_textures, "aw", @progbits
.globl pandoras_box_textures
pandoras_box_textures:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x2234, 0x10060
.globl pandoras_box_question_mark_model
pandoras_box_question_mark_model:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x12294, 0xFB0
.globl pandoras_box_light_model
pandoras_box_light_model:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x13244, 0x22C
.globl pandoras_box_stars_model
pandoras_box_stars_model:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x13470, 0xA24
.globl pandoras_box_picture_edges
pandoras_box_picture_edges:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x13E94, 0x4
.globl D_801C3E98
D_801C3E98:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x13E98, 0x4C
.globl pandoras_box_meteor_models
pandoras_box_meteor_models:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x13EE4, 0xC
.globl pandoras_box_first_packet_buffer
pandoras_box_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x13EF0, 0xC000
.globl pandoras_box_second_packet_buffer
pandoras_box_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x1FEF0, 0xC000
.globl pandoras_box_packet_pointer
pandoras_box_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x2BEF0, 0x4
.globl pandoras_box_packet_task
pandoras_box_packet_task:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x2BEF4, 0x4
.globl pandoras_box_tiles
pandoras_box_tiles:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x2BEF8, 0x2
.globl D_801DBEFA
D_801DBEFA:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x2BEFA, 0x2
.globl D_801DBEFC
D_801DBEFC:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x2BEFC, 0x2
.globl D_801DBEFE
D_801DBEFE:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x2BEFE, 0x2
.globl D_801DBF00
D_801DBF00:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x2BF00, 0x2
.globl D_801DBF02
D_801DBF02:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x2BF02, 0x2
.globl D_801DBF04
D_801DBF04:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x2BF04, 0x4
.globl D_801DBF08
D_801DBF08:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x2BF08, 0x4
.globl D_801DBF0C
D_801DBF0C:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x2BF0C, 0x4EAC
.globl pandoras_box_tile_turns
pandoras_box_tile_turns:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x30DB8, 0x4
.globl D_801E0DBC
D_801E0DBC:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x30DBC, 0x74
.globl pandoras_box_tile_turn_steps
pandoras_box_tile_turn_steps:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x30E30, 0x2
.globl D_801E0E32
D_801E0E32:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x30E32, 0x2
.globl D_801E0E34
D_801E0E34:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x30E34, 0x74
.globl pandoras_box_streaks
pandoras_box_streaks:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x30EA8, 0x2
.globl D_801E0EAA
D_801E0EAA:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x30EAA, 0x2
.globl D_801E0EAC
D_801E0EAC:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x30EAC, 0x2
.globl D_801E0EAE
D_801E0EAE:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x30EAE, 0x2
.globl D_801E0EB0
D_801E0EB0:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x30EB0, 0x2
.globl D_801E0EB2
D_801E0EB2:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x30EB2, 0x2
.globl D_801E0EB4
D_801E0EB4:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x30EB4, 0x2
.globl D_801E0EB6
D_801E0EB6:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x30EB6, 0x2
.globl D_801E0EB8
D_801E0EB8:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x30EB8, 0x1
.globl D_801E0EB9
D_801E0EB9:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x30EB9, 0x1
.globl D_801E0EBA
D_801E0EBA:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x30EBA, 0x176C
.globl D_801E2626
D_801E2626:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x32626, 0x7C2
.globl pandoras_box_started
pandoras_box_started:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x32DE8, 0x4
.globl pandoras_box_tiles_wait
pandoras_box_tiles_wait:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x32DEC, 0x4
.globl pandoras_box_targets
pandoras_box_targets:
    .incbin "orig/psx-jp/MAGIC/NANNTOKA.BIN", 0x32DF0, 0x4
