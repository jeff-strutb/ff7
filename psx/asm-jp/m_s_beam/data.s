# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_s_beam 801B2308 satellite_beam_textures
.section .data.satellite_beam_textures, "aw", @progbits
.globl satellite_beam_textures
satellite_beam_textures:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x2308, 0x10544
.globl satellite_blast_turning_mesh
satellite_blast_turning_mesh:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x1284C, 0x6D0
.globl satellite_blast_second_mesh
satellite_blast_second_mesh:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x12F1C, 0x36C
.globl satellite_blast_first_mesh
satellite_blast_first_mesh:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x13288, 0x4B8
.globl satellite_battle_data
satellite_battle_data:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x13740, 0x1DC8
.globl D_801C5508
D_801C5508:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x15508, 0x20
.globl D_801C5528
D_801C5528:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x15528, 0x4
.globl D_801C552C
D_801C552C:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x1552C, 0x4
.globl D_801C5530
D_801C5530:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x15530, 0xC
.globl D_801C553C
D_801C553C:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x1553C, 0x4
.globl satellite_mark_matrix
satellite_mark_matrix:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x15540, 0x8
.globl D_801C5548
D_801C5548:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x15548, 0x8
.globl D_801C5550
D_801C5550:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x15550, 0x4
.globl D_801C5554
D_801C5554:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x15554, 0x4
.globl D_801C5558
D_801C5558:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x15558, 0x4
.globl D_801C555C
D_801C555C:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x1555C, 0x4
.globl satellite_place
satellite_place:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x15560, 0x2
.globl D_801C5562
D_801C5562:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x15562, 0x2
.globl D_801C5564
D_801C5564:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x15564, 0x4
.globl satellite_dark_tiles
satellite_dark_tiles:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x15568, 0x20
.globl satellite_column_request
satellite_column_request:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x15588, 0x10
.globl satellite_blast_request
satellite_blast_request:
    .word satellite_blast_first_mesh
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x1559C, 0x6
.globl D_801C55A2
D_801C55A2:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x155A2, 0x6
.globl satellite_blast_turn
satellite_blast_turn:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x155A8, 0x12
.globl D_801C55BA
D_801C55BA:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x155BA, 0x6
.globl satellite_ring_matrix
satellite_ring_matrix:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x155C0, 0x8
.globl D_801C55C8
D_801C55C8:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x155C8, 0x8
.globl D_801C55D0
D_801C55D0:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x155D0, 0x4
.globl D_801C55D4
D_801C55D4:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x155D4, 0x4
.globl D_801C55D8
D_801C55D8:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x155D8, 0x4
.globl D_801C55DC
D_801C55DC:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x155DC, 0x4
.globl satellite_splinter_request
satellite_splinter_request:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x155E0, 0x4
.globl D_801C55E4
D_801C55E4:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x155E4, 0x1
.globl D_801C55E5
D_801C55E5:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x155E5, 0x1
.globl D_801C55E6
D_801C55E6:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x155E6, 0x1
.globl D_801C55E7
D_801C55E7:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x155E7, 0xF
.globl D_801C55F6
D_801C55F6:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x155F6, 0x6
.globl satellite_glow_matrix
satellite_glow_matrix:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x155FC, 0x8
.globl D_801C5604
D_801C5604:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x15604, 0x8
.globl D_801C560C
D_801C560C:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x1560C, 0x4
.globl D_801C5610
D_801C5610:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x15610, 0x4
.globl D_801C5614
D_801C5614:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x15614, 0x4
.globl D_801C5618
D_801C5618:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x15618, 0x4
.globl satellite_glow_work
satellite_glow_work:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x1561C, 0x4
.globl satellite_thin_column_request
satellite_thin_column_request:
    .incbin "orig/psx-jp/MAGIC/S_BEAM.BIN", 0x15620, 0x10
