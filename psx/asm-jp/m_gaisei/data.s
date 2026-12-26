# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_gaisei 801B334C landscaper_textures
.section .data.landscaper_textures, "aw", @progbits
.globl landscaper_textures
landscaper_textures:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0x334C, 0x811C
.globl landscaper_ground_start
landscaper_ground_start:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xB468, 0x93C
.globl landscaper_ground_end
landscaper_ground_end:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xBDA4, 0xAF8
.globl landscaper_ground_mesh
landscaper_ground_mesh:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xC89C, 0x4
.globl D_801BC8A0
D_801BC8A0:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xC8A0, 0xAD0
.globl landscaper_movements
landscaper_movements:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xD370, 0x19A8
.globl landscaper_stage_request
landscaper_stage_request:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xED18, 0x10
.globl landscaper_stage_turn
landscaper_stage_turn:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xED28, 0x8
.globl landscaper_stage_scale
landscaper_stage_scale:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xED30, 0x10
.globl landscaper_stage_overlay
landscaper_stage_overlay:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xED40, 0x28
.globl landscaper_stage_clear
landscaper_stage_clear:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xED68, 0x1C
.globl D_801BED84
D_801BED84:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xED84, 0x1
.globl D_801BED85
D_801BED85:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xED85, 0x1
.globl D_801BED86
D_801BED86:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xED86, 0x1
.globl D_801BED87
D_801BED87:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xED87, 0x1
.globl D_801BED88
D_801BED88:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xED88, 0x4
.globl landscaper_burst_request
landscaper_burst_request:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xED8C, 0x8
.globl D_801BED94
D_801BED94:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xED94, 0x4
.globl landscaper_burst_animations
landscaper_burst_animations:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xED98, 0x8
.globl landscaper_growing_blast_turn
landscaper_growing_blast_turn:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xEDA0, 0x12
.globl D_801BEDB2
D_801BEDB2:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xEDB2, 0x6
.globl landscaper_shrinking_blast_turn
landscaper_shrinking_blast_turn:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xEDB8, 0x12
.globl D_801BEDCA
D_801BEDCA:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xEDCA, 0x6
.globl landscaper_eruption_scale
landscaper_eruption_scale:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xEDD0, 0x10
.globl landscaper_eruption_turn
landscaper_eruption_turn:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xEDE0, 0x8
.globl landscaper_eruption_request
landscaper_eruption_request:
    .word landscaper_ground_mesh
.globl D_801BEDEC
D_801BEDEC:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xEDEC, 0x6
.globl D_801BEDF2
D_801BEDF2:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xEDF2, 0x6
.globl landscaper_ground_scale
landscaper_ground_scale:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xEDF8, 0x10
.globl landscaper_ground_turn
landscaper_ground_turn:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xEE08, 0xC
.globl landscaper_ground_request
landscaper_ground_request:
    .word landscaper_ground_mesh
.globl D_801BEE18
D_801BEE18:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xEE18, 0x6
.globl D_801BEE1E
D_801BEE1E:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xEE1E, 0x6
.globl landscaper_flash_level
landscaper_flash_level:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xEE24, 0x14
.globl landscaper_stage_area
landscaper_stage_area:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xEE38, 0x8
.globl landscaper_stage_eye
landscaper_stage_eye:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xEE40, 0x8
.globl landscaper_texture_patch
landscaper_texture_patch:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xEE48, 0x4
.globl landscaper_texture_patch_area
landscaper_texture_patch_area:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xEE4C, 0x8
.globl landscaper_draw_environment
landscaper_draw_environment:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xEE54, 0x40
.globl landscaper_area_packet
landscaper_area_packet:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xEE94, 0xC
.globl landscaper_offset_packet
landscaper_offset_packet:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xEEA0, 0xC
.globl landscaper_offset
landscaper_offset:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xEEAC, 0x2
.globl D_801BEEAE
D_801BEEAE:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xEEAE, 0x2
.globl landscaper_burst_turn
landscaper_burst_turn:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xEEB0, 0x8
.globl landscaper_burst_offset
landscaper_burst_offset:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xEEB8, 0x8
.globl landscaper_packet_buffers
landscaper_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0xEEC0, 0x18000
.globl landscaper_packets
landscaper_packets:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0x26EC0, 0x4
.globl landscaper_targets
landscaper_targets:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0x26EC4, 0x4
.globl landscaper_actor_points
landscaper_actor_points:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0x26EC8, 0x28
.globl landscaper_stage_center
landscaper_stage_center:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0x26EF0, 0x4
.globl D_801D6EF4
D_801D6EF4:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0x26EF4, 0x4
.globl D_801D6EF8
D_801D6EF8:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0x26EF8, 0x4
.globl landscaper_center
landscaper_center:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0x26EFC, 0x2
.globl D_801D6EFE
D_801D6EFE:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0x26EFE, 0x2
.globl D_801D6F00
D_801D6F00:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0x26F00, 0x4
.globl landscaper_actor_places
landscaper_actor_places:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0x26F04, 0x2
.globl D_801D6F06
D_801D6F06:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0x26F06, 0x4E
.globl landscaper_piece_offsets
landscaper_piece_offsets:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0x26F54, 0x2
.globl D_801D6F56
D_801D6F56:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0x26F56, 0x2
.globl D_801D6F58
D_801D6F58:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0x26F58, 0x37C
.globl landscaper_piece_speeds
landscaper_piece_speeds:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0x272D4, 0x2
.globl D_801D72D6
D_801D72D6:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0x272D6, 0x2
.globl D_801D72D8
D_801D72D8:
    .incbin "orig/psx-jp/MAGIC/GAISEI.BIN", 0x272D8, 0x37C
