# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_fullcare 801B10DC full_cure_textures
.section .data.full_cure_textures, "aw", @progbits
.globl full_cure_textures
full_cure_textures:
    .incbin "orig/psx-jp/MAGIC/FULLCARE.BIN", 0x10DC, 0x14
.globl full_cure_pillar_colours
full_cure_pillar_colours:
    .incbin "orig/psx-jp/MAGIC/FULLCARE.BIN", 0x10F0, 0x1380C
.globl full_cure_wave_request
full_cure_wave_request:
    .incbin "orig/psx-jp/MAGIC/FULLCARE.BIN", 0x148FC, 0xA
.globl D_801C4906
D_801C4906:
    .incbin "orig/psx-jp/MAGIC/FULLCARE.BIN", 0x14906, 0x6
.globl full_cure_wave_matrix
full_cure_wave_matrix:
    .incbin "orig/psx-jp/MAGIC/FULLCARE.BIN", 0x1490C, 0xA
.globl D_801C4916
D_801C4916:
    .incbin "orig/psx-jp/MAGIC/FULLCARE.BIN", 0x14916, 0x4
.globl D_801C491A
D_801C491A:
    .incbin "orig/psx-jp/MAGIC/FULLCARE.BIN", 0x1491A, 0x6
.globl D_801C4920
D_801C4920:
    .incbin "orig/psx-jp/MAGIC/FULLCARE.BIN", 0x14920, 0x4
.globl D_801C4924
D_801C4924:
    .incbin "orig/psx-jp/MAGIC/FULLCARE.BIN", 0x14924, 0x4
.globl D_801C4928
D_801C4928:
    .incbin "orig/psx-jp/MAGIC/FULLCARE.BIN", 0x14928, 0x4
.globl full_cure_wave_view
full_cure_wave_view:
    .incbin "orig/psx-jp/MAGIC/FULLCARE.BIN", 0x1492C, 0x4
.globl full_cure_rising_light_request
full_cure_rising_light_request:
    .incbin "orig/psx-jp/MAGIC/FULLCARE.BIN", 0x14930, 0x8
.globl D_801C4938
D_801C4938:
    .incbin "orig/psx-jp/MAGIC/FULLCARE.BIN", 0x14938, 0x1
.globl D_801C4939
D_801C4939:
    .incbin "orig/psx-jp/MAGIC/FULLCARE.BIN", 0x14939, 0x1
.globl D_801C493A
D_801C493A:
    .incbin "orig/psx-jp/MAGIC/FULLCARE.BIN", 0x1493A, 0x6
.globl full_cure_falling_light_request
full_cure_falling_light_request:
    .incbin "orig/psx-jp/MAGIC/FULLCARE.BIN", 0x14940, 0x8
.globl D_801C4948
D_801C4948:
    .incbin "orig/psx-jp/MAGIC/FULLCARE.BIN", 0x14948, 0x1
.globl D_801C4949
D_801C4949:
    .incbin "orig/psx-jp/MAGIC/FULLCARE.BIN", 0x14949, 0x1
.globl D_801C494A
D_801C494A:
    .incbin "orig/psx-jp/MAGIC/FULLCARE.BIN", 0x1494A, 0x6
.globl full_cure_light_work
full_cure_light_work:
    .incbin "orig/psx-jp/MAGIC/FULLCARE.BIN", 0x14950, 0x4
.globl full_cure_pillar_request
full_cure_pillar_request:
    .incbin "orig/psx-jp/MAGIC/FULLCARE.BIN", 0x14954, 0xA
.globl D_801C495E
D_801C495E:
    .incbin "orig/psx-jp/MAGIC/FULLCARE.BIN", 0x1495E, 0x6
.globl full_cure_pillar_matrix
full_cure_pillar_matrix:
    .incbin "orig/psx-jp/MAGIC/FULLCARE.BIN", 0x14964, 0x10
.globl D_801C4974
D_801C4974:
    .incbin "orig/psx-jp/MAGIC/FULLCARE.BIN", 0x14974, 0x4
.globl D_801C4978
D_801C4978:
    .incbin "orig/psx-jp/MAGIC/FULLCARE.BIN", 0x14978, 0x4
.globl D_801C497C
D_801C497C:
    .incbin "orig/psx-jp/MAGIC/FULLCARE.BIN", 0x1497C, 0x4
.globl D_801C4980
D_801C4980:
    .incbin "orig/psx-jp/MAGIC/FULLCARE.BIN", 0x14980, 0x4
.globl full_cure_pillar_palette_area
full_cure_pillar_palette_area:
    .incbin "orig/psx-jp/MAGIC/FULLCARE.BIN", 0x14984, 0x8
.globl full_cure_paused_frames
full_cure_paused_frames:
    .incbin "orig/psx-jp/MAGIC/FULLCARE.BIN", 0x1498C, 0x4
.globl full_cure_pillar_view
full_cure_pillar_view:
    .incbin "orig/psx-jp/MAGIC/FULLCARE.BIN", 0x14990, 0x4
