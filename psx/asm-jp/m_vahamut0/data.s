# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_vahamut0 801B0040 D_801B0040
.section .data.D_801B0040, "aw", @progbits
.globl D_801B0040
D_801B0040:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x40, 0x20

# @data m_vahamut0 801B7A3C bahamut_zero_archive
.section .data.bahamut_zero_archive, "aw", @progbits
.globl bahamut_zero_archive
bahamut_zero_archive:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x7A3C, 0x4
.globl D_801B7A40
D_801B7A40:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x7A40, 0x4
.globl D_801B7A44
D_801B7A44:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x7A44, 0x4
.globl D_801B7A48
D_801B7A48:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x7A48, 0x4
.globl D_801B7A4C
D_801B7A4C:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x7A4C, 0x4
.globl D_801B7A50
D_801B7A50:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x7A50, 0x9C2C
.globl bahamut_zero_sky_archive
bahamut_zero_sky_archive:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x1167C, 0x4
.globl D_801C1680
D_801C1680:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x11680, 0x4
.globl D_801C1684
D_801C1684:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x11684, 0x4
.globl D_801C1688
D_801C1688:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x11688, 0x4
.globl D_801C168C
D_801C168C:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x1168C, 0x4
.globl D_801C1690
D_801C1690:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x11690, 0x4
.globl D_801C1694
D_801C1694:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x11694, 0x16BA8
.globl bahamut_zero_data
bahamut_zero_data:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x2823C, 0x18414
.globl D_801F0650
D_801F0650:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x40650, 0xC268
.globl bahamut_zero_turn
bahamut_zero_turn:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4C8B8, 0x2
.globl D_801FC8BA
D_801FC8BA:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4C8BA, 0x6
.globl bahamut_zero_space
bahamut_zero_space:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4C8C0, 0x14
.globl D_801FC8D4
D_801FC8D4:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4C8D4, 0x4
.globl D_801FC8D8
D_801FC8D8:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4C8D8, 0x4
.globl D_801FC8DC
D_801FC8DC:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4C8DC, 0x4
.globl bahamut_zero_sprite_matrix
bahamut_zero_sprite_matrix:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4C8E0, 0x8
.globl D_801FC8E8
D_801FC8E8:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4C8E8, 0x8
.globl D_801FC8F0
D_801FC8F0:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4C8F0, 0x8
.globl D_801FC8F8
D_801FC8F8:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4C8F8, 0x4
.globl D_801FC8FC
D_801FC8FC:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4C8FC, 0x4
.globl bahamut_zero_mesh_work
bahamut_zero_mesh_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4C900, 0x4
.globl bahamut_zero_camera_script
bahamut_zero_camera_script:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4C904, 0x2F0
.globl piece_sprite_work
piece_sprite_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CBF4, 0x4
.globl earth_request
earth_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CBF8, 0xA
.globl D_801FCC02
D_801FCC02:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CC02, 0x6
.globl earth_layer_request
earth_layer_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CC08, 0xA
.globl D_801FCC12
D_801FCC12:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CC12, 0x6
.globl earth_scale
earth_scale:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CC18, 0x10
.globl earth_layer_scale
earth_layer_scale:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CC28, 0x10
.globl earth_work
earth_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CC38, 0x4
.globl stars_request
stars_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CC3C, 0x10
.globl stars_matrix
stars_matrix:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CC4C, 0x20
.globl stars_scale
stars_scale:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CC6C, 0x10
.globl stars_work
stars_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CC7C, 0x4
.globl sky_pattern_picture
sky_pattern_picture:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CC80, 0x2
.globl D_801FCC82
D_801FCC82:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CC82, 0x12
.globl nebula_pictures
nebula_pictures:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CC94, 0x2
.globl D_801FCC96
D_801FCC96:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CC96, 0x3A
.globl nebula_places
nebula_places:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CCD0, 0x2
.globl D_801FCCD2
D_801FCCD2:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CCD2, 0xA
.globl nebula_work
nebula_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CCDC, 0x4
.globl first_sun_request
first_sun_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CCE0, 0x10
.globl first_sun_place
first_sun_place:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CCF0, 0x8
.globl second_sun_request
second_sun_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CCF8, 0x10
.globl second_sun_place
second_sun_place:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CD08, 0x8
.globl lens_flares
lens_flares:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CD10, 0x2
.globl D_801FCD12
D_801FCD12:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CD12, 0x14
.globl D_801FCD26
D_801FCD26:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CD26, 0x2
.globl D_801FCD28
D_801FCD28:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CD28, 0x8
.globl lens_flare_colour
lens_flare_colour:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CD30, 0x14
.globl lens_flare_place
lens_flare_place:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CD44, 0x8
.globl lens_flare_matrix
lens_flare_matrix:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CD4C, 0x4
.globl sun_start_frame
sun_start_frame:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CD50, 0x4
.globl gather_ray_request
gather_ray_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CD54, 0x10
.globl gather_ray_work
gather_ray_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CD64, 0x8
.globl gather_glow_request
gather_glow_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CD6C, 0xA
.globl D_801FCD76
D_801FCD76:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CD76, 0x6
.globl gather_glow_place
gather_glow_place:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CD7C, 0x8
.globl bahamut_zero_breath_ring_request
bahamut_zero_breath_ring_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CD84, 0xA
.globl D_801FCD8E
D_801FCD8E:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CD8E, 0x6
.globl breath_ring_matrix
breath_ring_matrix:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CD94, 0x8
.globl D_801FCD9C
D_801FCD9C:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CD9C, 0x8
.globl D_801FCDA4
D_801FCDA4:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CDA4, 0x10
.globl bahamut_zero_breath_ring_work
bahamut_zero_breath_ring_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CDB4, 0x4
.globl breath_rings_due
breath_rings_due:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CDB8, 0x4
.globl breath_ball_request
breath_ball_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CDBC, 0x10
.globl breath_ball_matrix
breath_ball_matrix:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CDCC, 0x8
.globl D_801FCDD4
D_801FCDD4:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CDD4, 0x8
.globl D_801FCDDC
D_801FCDDC:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CDDC, 0x8
.globl D_801FCDE4
D_801FCDE4:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CDE4, 0x4
.globl D_801FCDE8
D_801FCDE8:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CDE8, 0x4
.globl breath_ball_place
breath_ball_place:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CDEC, 0x8
.globl breath_streak_corners
breath_streak_corners:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CDF4, 0x18
.globl breath_streak_work
breath_streak_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CE0C, 0xE
.globl D_801FCE1A
D_801FCE1A:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CE1A, 0x10
.globl D_801FCE2A
D_801FCE2A:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CE2A, 0x6
.globl breath_end_request
breath_end_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CE30, 0x2C
.globl D_801FCE5C
D_801FCE5C:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CE5C, 0x4
.globl breath_beam_turn
breath_beam_turn:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CE60, 0x2
.globl D_801FCE62
D_801FCE62:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CE62, 0x6
.globl breath_no_turn
breath_no_turn:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CE68, 0x8
.globl bahamut_zero_breath_beam_work
bahamut_zero_breath_beam_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CE70, 0x4
.globl first_impact_request
first_impact_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CE74, 0xA
.globl D_801FCE7E
D_801FCE7E:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CE7E, 0x6
.globl first_impact_turn
first_impact_turn:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CE84, 0x8
.globl first_impact_work
first_impact_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CE8C, 0x4
.globl second_impact_request
second_impact_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CE90, 0x10
.globl second_impact_turn
second_impact_turn:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CEA0, 0x8
.globl second_impact_work
second_impact_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CEA8, 0x4
.globl black_view_packets
black_view_packets:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CEAC, 0x20
.globl black_view_side
black_view_side:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CECC, 0x4
.globl sky_layer_a_request
sky_layer_a_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CED0, 0x10
.globl sky_layer_b_request
sky_layer_b_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CEE0, 0x10
.globl sky_layer_a_turn
sky_layer_a_turn:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CEF0, 0x8
.globl sky_layer_b_turn
sky_layer_b_turn:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CEF8, 0x8
.globl sky_layer_a_matrix
sky_layer_a_matrix:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CF00, 0x14
.globl D_801FCF14
D_801FCF14:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CF14, 0x4
.globl D_801FCF18
D_801FCF18:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CF18, 0x4
.globl D_801FCF1C
D_801FCF1C:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CF1C, 0x4
.globl sky_layer_b_matrix
sky_layer_b_matrix:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CF20, 0x14
.globl D_801FCF34
D_801FCF34:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CF34, 0x4
.globl D_801FCF38
D_801FCF38:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CF38, 0x4
.globl D_801FCF3C
D_801FCF3C:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CF3C, 0x4
.globl sky_layer_scale
sky_layer_scale:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CF40, 0x4
.globl sky_glint_request
sky_glint_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CF44, 0x10
.globl sky_glint_work
sky_glint_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CF54, 0x4
.globl sky_glow_request
sky_glow_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CF58, 0x10
.globl sky_glow_matrix
sky_glow_matrix:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CF68, 0x8
.globl D_801FCF70
D_801FCF70:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CF70, 0x8
.globl D_801FCF78
D_801FCF78:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CF78, 0x14
.globl blast_sheet_colour
blast_sheet_colour:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CF8C, 0x4
.globl blast_sheet_side
blast_sheet_side:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CF90, 0x8
.globl blast_sheet_work
blast_sheet_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CF98, 0x4
.globl blast_glow_request
blast_glow_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CF9C, 0xA
.globl D_801FCFA6
D_801FCFA6:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CFA6, 0x6
.globl blast_glow_place
blast_glow_place:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CFAC, 0x8
.globl blast_shell_request
blast_shell_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CFB4, 0x10
.globl blast_shell_work
blast_shell_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CFC4, 0x4
.globl blast_ring_request
blast_ring_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CFC8, 0xA
.globl D_801FCFD2
D_801FCFD2:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CFD2, 0x6
.globl blast_ring_work
blast_ring_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CFD8, 0x4
.globl blast_line_request
blast_line_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CFDC, 0xA
.globl D_801FCFE6
D_801FCFE6:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CFE6, 0x6
.globl blast_line_matrix
blast_line_matrix:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CFEC, 0x8
.globl D_801FCFF4
D_801FCFF4:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CFF4, 0x8
.globl D_801FCFFC
D_801FCFFC:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4CFFC, 0xC
.globl D_801FD008
D_801FD008:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4D008, 0x4
.globl blast_line_work
blast_line_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4D00C, 0xC
.globl D_801FD018
D_801FD018:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4D018, 0x4
.globl first_strike_request
first_strike_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4D01C, 0x10
.globl second_strike_request
second_strike_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4D02C, 0x10
.globl first_strike_matrix
first_strike_matrix:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4D03C, 0x14
.globl D_801FD050
D_801FD050:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4D050, 0xC
.globl second_strike_matrix
second_strike_matrix:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4D05C, 0x20
.globl strike_work
strike_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4D07C, 0x4
.globl view_turn_work
view_turn_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4D080, 0x8
.globl bahamut_zero_flight_place
bahamut_zero_flight_place:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4D088, 0x2
.globl D_801FD08A
D_801FD08A:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4D08A, 0x2
.globl D_801FD08C
D_801FD08C:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4D08C, 0x4
.globl bahamut_zero_flight_work
bahamut_zero_flight_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT0.BIN", 0x4D090, 0x4
