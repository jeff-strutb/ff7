# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data world 800A0000 D_800A0000
.section .data.D_800A0000, "aw", @progbits
.globl D_800A0000
D_800A0000:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x0, 0x28

# @data world 800A01BC D_800A01BC
.section .data.D_800A01BC, "aw", @progbits
.globl D_800A01BC
D_800A01BC:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x1BC, 0x4

# @data world 800A01D8 D_800A01D8
.section .data.D_800A01D8, "aw", @progbits
.globl D_800A01D8
D_800A01D8:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x1D8, 0x8
.globl D_800A01E0
D_800A01E0:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x1E0, 0x8
.globl D_800A01E8
D_800A01E8:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x1E8, 0x10

# @data world 800A0260 D_800A0260
.section .data.D_800A0260, "aw", @progbits
.globl D_800A0260
D_800A0260:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x260, 0x8

# @data world 800A02BC D_800A02BC
.section .data.D_800A02BC, "aw", @progbits
.globl D_800A02BC
D_800A02BC:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x2BC, 0x4

# @data world 800A0768 D_800A0768
.section .data.D_800A0768, "aw", @progbits
.globl D_800A0768
D_800A0768:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x768, 0x8

# @data world 800A07C4 D_800A07C4
.section .data.D_800A07C4, "aw", @progbits
.globl D_800A07C4
D_800A07C4:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x7C4, 0x4

# @data world 800A0824 D_800A0824
.section .data.D_800A0824, "aw", @progbits
.globl D_800A0824
D_800A0824:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x824, 0x4

# @data world 800A08C8 D_800A08C8
.section .data.D_800A08C8, "aw", @progbits
.globl D_800A08C8
D_800A08C8:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x8C8, 0x10

# @data world 800A090C D_800A090C
.section .data.D_800A090C, "aw", @progbits
.globl D_800A090C
D_800A090C:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x90C, 0x10
.globl D_800A091C
D_800A091C:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x91C, 0x14

# @data world 800A096C D_800A096C
.section .data.D_800A096C, "aw", @progbits
.globl D_800A096C
D_800A096C:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x96C, 0x4

# @data world 800A09AC D_800A09AC
.section .data.D_800A09AC, "aw", @progbits
.globl D_800A09AC
D_800A09AC:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x9AC, 0x10
.globl D_800A09BC
D_800A09BC:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x9BC, 0xC
.globl D_800A09C8
D_800A09C8:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x9C8, 0x8
.globl D_800A09D0
D_800A09D0:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x9D0, 0x8
.globl D_800A09D8
D_800A09D8:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x9D8, 0x8

# @data world 800A0A44 D_800A0A44
.section .data.D_800A0A44, "aw", @progbits
.globl D_800A0A44
D_800A0A44:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0xA44, 0x4

# @data world 800BD100 world_ordering_table
.section .data.world_ordering_table, "aw", @progbits
.globl world_ordering_table
world_ordering_table:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x1D100, 0x4
.globl world_near_depth
world_near_depth:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x1D104, 0x4
.globl world_fog_start
world_fog_start:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x1D108, 0x4
.globl worldViewBlocked
worldViewBlocked:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x1D10C, 0x4
.globl world_player_triangle
world_player_triangle:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x1D110, 0x4
.globl world_path_triangle
world_path_triangle:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x1D114, 0x4
.globl world_ground_textures
world_ground_textures:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x1D118, 0x800
.globl yuffieEncounters
yuffieEncounters:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x1D918, 0x2
.globl D_800BD91A
D_800BD91A:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x1D91A, 0x1E
.globl chocobo_ratings
chocobo_ratings:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x1D938, 0x2
.globl D_800BD93A
D_800BD93A:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x1D93A, 0x7E
.globl world_encounters
world_encounters:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x1D9B8, 0x800
.globl world_angle_table
world_angle_table:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x1E1B8, 0x400
.globl world_message_file
world_message_file:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x1E5B8, 0x8
.globl world_message_table
world_message_table:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x1E5C0, 0x1000
.globl worldFieldEntries
worldFieldEntries:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x1F5C0, 0x600

# @data world 800C65BC world_screen_distance
.section .data.world_screen_distance, "aw", @progbits
.globl world_screen_distance
world_screen_distance:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x265BC, 0x28
.globl chocobo_ground_bits
chocobo_ground_bits:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x265E4, 0x14
.globl view_mode_slopes
view_mode_slopes:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x265F8, 0x10
.globl view_mode_distances
view_mode_distances:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x26608, 0x10
.globl world_wait_sprites
world_wait_sprites:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x26618, 0xD
.globl D_800C6625
D_800C6625:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x26625, 0x1B
.globl world_sections_across
world_sections_across:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x26640, 0x4
.globl world_sections_down
world_sections_down:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x26644, 0x4
.globl unit_shapes
unit_shapes:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x26648, 0xD0
.globl unit_kept_entry
unit_kept_entry:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x26718, 0x20
.globl sky_colour_top
sky_colour_top:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x26738, 0x1
.globl D_800C6739
D_800C6739:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x26739, 0x1
.globl D_800C673A
D_800C673A:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x2673A, 0x2
.globl sky_colour_bottom
sky_colour_bottom:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x2673C, 0x1
.globl D_800C673D
D_800C673D:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x2673D, 0x1
.globl D_800C673E
D_800C673E:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x2673E, 0x2
.globl sky_colour_polys
sky_colour_polys:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x26740, 0x48
.globl sky_picture_polys
sky_picture_polys:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x26788, 0x16
.globl D_800C679E
D_800C679E:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x2679E, 0x3A
.globl world_light_directions
world_light_directions:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x267D8, 0x20
.globl water_light_directions
water_light_directions:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x267F8, 0x20
.globl world_light_colours
world_light_colours:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x26818, 0x6
.globl D_800C681E
D_800C681E:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x2681E, 0x6
.globl D_800C6824
D_800C6824:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x26824, 0x14
.globl water_fog_added
water_fog_added:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x26838, 0x40
.globl water_fog_scale
water_fog_scale:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x26878, 0x40
.globl rope_bridges
rope_bridges:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x268B8, 0x6
.globl D_800C68BE
D_800C68BE:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x268BE, 0xE
.globl D_800C68CC
D_800C68CC:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x268CC, 0x6
.globl D_800C68D2
D_800C68D2:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x268D2, 0xE
.globl D_800C68E0
D_800C68E0:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x268E0, 0x6
.globl D_800C68E6
D_800C68E6:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x268E6, 0xE
.globl world_effect_kinds
world_effect_kinds:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x268F4, 0x1
.globl D_800C68F5
D_800C68F5:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x268F5, 0x1B
.globl D_800C6910
D_800C6910:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x26910, 0xC8
.globl D_800C69D8
D_800C69D8:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x269D8, 0x8
.globl world_effect_frames
world_effect_frames:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x269E0, 0x1
.globl D_800C69E1
D_800C69E1:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x269E1, 0x6CB
.globl model_tints
model_tints:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x270AC, 0x38
.globl world_model_sets
world_model_sets:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x270E4, 0x1A0
.globl encounter_grounds
encounter_grounds:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x27284, 0x1
.globl D_800C7285
D_800C7285:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x27285, 0x1
.globl D_800C7286
D_800C7286:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x27286, 0x1
.globl D_800C7287
D_800C7287:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x27287, 0x3D
.globl yuffie_chances
yuffie_chances:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x272C4, 0x10
.globl digit_letters
digit_letters:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x272D4, 0x10
.globl radar_large_polygons
radar_large_polygons:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x272E4, 0x16
.globl D_800C72FA
D_800C72FA:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x272FA, 0x3A
.globl radar_small_sprites
radar_small_sprites:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x27334, 0x28
.globl radar_arrows
radar_arrows:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x2735C, 0x38
.globl radar_marker_colors
radar_marker_colors:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x27394, 0x18
.globl radar_marker_models
radar_marker_models:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x273AC, 0x8
.globl world_map_files
world_map_files:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x273B4, 0x68
.globl world_map_fast_files
world_map_fast_files:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x2741C, 0x58
.globl world_first_section_files
world_first_section_files:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x27474, 0x20
.globl world_model_files
world_model_files:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x27494, 0x18
.globl D_800C74AC
D_800C74AC:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x274AC, 0x4
.globl D_800C74B0
D_800C74B0:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x274B0, 0x4
.globl world_section_files
world_section_files:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x274B4, 0x48
.globl world_model_ordering
world_model_ordering:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x274FC, 0x1
.globl D_800C74FD
D_800C74FD:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x274FD, 0x3
.globl model_ot
model_ot:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x27500, 0x8
.globl sine_table
sine_table:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x27508, 0x400
.globl model_normals
model_normals:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x27908, 0x784
.globl cut_points
cut_points:
    .incbin "orig/psx-jp/img/WORLD.BIN", 0x2808C, 0x4
