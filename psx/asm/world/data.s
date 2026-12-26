# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data world 800A0000 D_800A0000
.section .data.D_800A0000, "aw", @progbits
.globl D_800A0000
D_800A0000:
    .incbin "orig/psx/img/WORLD.BIN", 0x0, 0x28

# @data world 800A01BC D_800A01BC
.section .data.D_800A01BC, "aw", @progbits
.globl D_800A01BC
D_800A01BC:
    .incbin "orig/psx/img/WORLD.BIN", 0x1BC, 0x4

# @data world 800A01D8 D_800A01D8
.section .data.D_800A01D8, "aw", @progbits
.globl D_800A01D8
D_800A01D8:
    .incbin "orig/psx/img/WORLD.BIN", 0x1D8, 0x8
.globl D_800A01E0
D_800A01E0:
    .incbin "orig/psx/img/WORLD.BIN", 0x1E0, 0x8
.globl D_800A01E8
D_800A01E8:
    .incbin "orig/psx/img/WORLD.BIN", 0x1E8, 0x10

# @data world 800A0260 D_800A0260
.section .data.D_800A0260, "aw", @progbits
.globl D_800A0260
D_800A0260:
    .incbin "orig/psx/img/WORLD.BIN", 0x260, 0x8

# @data world 800A02BC D_800A02BC
.section .data.D_800A02BC, "aw", @progbits
.globl D_800A02BC
D_800A02BC:
    .incbin "orig/psx/img/WORLD.BIN", 0x2BC, 0x4

# @data world 800A0768 D_800A0768
.section .data.D_800A0768, "aw", @progbits
.globl D_800A0768
D_800A0768:
    .incbin "orig/psx/img/WORLD.BIN", 0x768, 0x8

# @data world 800A07C4 D_800A07C4
.section .data.D_800A07C4, "aw", @progbits
.globl D_800A07C4
D_800A07C4:
    .incbin "orig/psx/img/WORLD.BIN", 0x7C4, 0x4

# @data world 800A0824 D_800A0824
.section .data.D_800A0824, "aw", @progbits
.globl D_800A0824
D_800A0824:
    .incbin "orig/psx/img/WORLD.BIN", 0x824, 0x4

# @data world 800A08C8 D_800A08C8
.section .data.D_800A08C8, "aw", @progbits
.globl D_800A08C8
D_800A08C8:
    .incbin "orig/psx/img/WORLD.BIN", 0x8C8, 0x10

# @data world 800A090C D_800A090C
.section .data.D_800A090C, "aw", @progbits
.globl D_800A090C
D_800A090C:
    .incbin "orig/psx/img/WORLD.BIN", 0x90C, 0x10
.globl D_800A091C
D_800A091C:
    .incbin "orig/psx/img/WORLD.BIN", 0x91C, 0x14

# @data world 800A096C D_800A096C
.section .data.D_800A096C, "aw", @progbits
.globl D_800A096C
D_800A096C:
    .incbin "orig/psx/img/WORLD.BIN", 0x96C, 0x4

# @data world 800A09AC D_800A09AC
.section .data.D_800A09AC, "aw", @progbits
.globl D_800A09AC
D_800A09AC:
    .incbin "orig/psx/img/WORLD.BIN", 0x9AC, 0x10
.globl D_800A09BC
D_800A09BC:
    .incbin "orig/psx/img/WORLD.BIN", 0x9BC, 0xC
.globl D_800A09C8
D_800A09C8:
    .incbin "orig/psx/img/WORLD.BIN", 0x9C8, 0x8
.globl D_800A09D0
D_800A09D0:
    .incbin "orig/psx/img/WORLD.BIN", 0x9D0, 0x8
.globl D_800A09D8
D_800A09D8:
    .incbin "orig/psx/img/WORLD.BIN", 0x9D8, 0x8

# @data world 800A0A44 D_800A0A44
.section .data.D_800A0A44, "aw", @progbits
.globl D_800A0A44
D_800A0A44:
    .incbin "orig/psx/img/WORLD.BIN", 0xA44, 0x4

# @data world 800BD130 world_ordering_table
.section .data.world_ordering_table, "aw", @progbits
.globl world_ordering_table
world_ordering_table:
    .incbin "orig/psx/img/WORLD.BIN", 0x1D130, 0x4
.globl world_near_depth
world_near_depth:
    .incbin "orig/psx/img/WORLD.BIN", 0x1D134, 0x4
.globl world_fog_start
world_fog_start:
    .incbin "orig/psx/img/WORLD.BIN", 0x1D138, 0x4
.globl worldViewBlocked
worldViewBlocked:
    .incbin "orig/psx/img/WORLD.BIN", 0x1D13C, 0x4
.globl world_player_triangle
world_player_triangle:
    .incbin "orig/psx/img/WORLD.BIN", 0x1D140, 0x4
.globl world_path_triangle
world_path_triangle:
    .incbin "orig/psx/img/WORLD.BIN", 0x1D144, 0x4
.globl world_ground_textures
world_ground_textures:
    .incbin "orig/psx/img/WORLD.BIN", 0x1D148, 0x800
.globl yuffieEncounters
yuffieEncounters:
    .incbin "orig/psx/img/WORLD.BIN", 0x1D948, 0x2
.globl D_800BD94A
D_800BD94A:
    .incbin "orig/psx/img/WORLD.BIN", 0x1D94A, 0x1E
.globl chocobo_ratings
chocobo_ratings:
    .incbin "orig/psx/img/WORLD.BIN", 0x1D968, 0x2
.globl D_800BD96A
D_800BD96A:
    .incbin "orig/psx/img/WORLD.BIN", 0x1D96A, 0x7E
.globl world_encounters
world_encounters:
    .incbin "orig/psx/img/WORLD.BIN", 0x1D9E8, 0x800
.globl world_angle_table
world_angle_table:
    .incbin "orig/psx/img/WORLD.BIN", 0x1E1E8, 0x400
.globl world_message_file
world_message_file:
    .incbin "orig/psx/img/WORLD.BIN", 0x1E5E8, 0x8
.globl world_message_table
world_message_table:
    .incbin "orig/psx/img/WORLD.BIN", 0x1E5F0, 0x1000
.globl worldFieldEntries
worldFieldEntries:
    .incbin "orig/psx/img/WORLD.BIN", 0x1F5F0, 0x600

# @data world 800C65EC world_screen_distance
.section .data.world_screen_distance, "aw", @progbits
.globl world_screen_distance
world_screen_distance:
    .incbin "orig/psx/img/WORLD.BIN", 0x265EC, 0x28
.globl chocobo_ground_bits
chocobo_ground_bits:
    .incbin "orig/psx/img/WORLD.BIN", 0x26614, 0x14
.globl view_mode_slopes
view_mode_slopes:
    .incbin "orig/psx/img/WORLD.BIN", 0x26628, 0x10
.globl view_mode_distances
view_mode_distances:
    .incbin "orig/psx/img/WORLD.BIN", 0x26638, 0x10
.globl world_wait_sprites
world_wait_sprites:
    .incbin "orig/psx/img/WORLD.BIN", 0x26648, 0xD
.globl D_800C6655
D_800C6655:
    .incbin "orig/psx/img/WORLD.BIN", 0x26655, 0x1B
.globl world_sections_across
world_sections_across:
    .incbin "orig/psx/img/WORLD.BIN", 0x26670, 0x4
.globl world_sections_down
world_sections_down:
    .incbin "orig/psx/img/WORLD.BIN", 0x26674, 0x4
.globl unit_shapes
unit_shapes:
    .incbin "orig/psx/img/WORLD.BIN", 0x26678, 0xD0
.globl unit_kept_entry
unit_kept_entry:
    .incbin "orig/psx/img/WORLD.BIN", 0x26748, 0x20
.globl sky_colour_top
sky_colour_top:
    .incbin "orig/psx/img/WORLD.BIN", 0x26768, 0x1
.globl D_800C6769
D_800C6769:
    .incbin "orig/psx/img/WORLD.BIN", 0x26769, 0x1
.globl D_800C676A
D_800C676A:
    .incbin "orig/psx/img/WORLD.BIN", 0x2676A, 0x2
.globl sky_colour_bottom
sky_colour_bottom:
    .incbin "orig/psx/img/WORLD.BIN", 0x2676C, 0x1
.globl D_800C676D
D_800C676D:
    .incbin "orig/psx/img/WORLD.BIN", 0x2676D, 0x1
.globl D_800C676E
D_800C676E:
    .incbin "orig/psx/img/WORLD.BIN", 0x2676E, 0x2
.globl sky_colour_polys
sky_colour_polys:
    .incbin "orig/psx/img/WORLD.BIN", 0x26770, 0x48
.globl sky_picture_polys
sky_picture_polys:
    .incbin "orig/psx/img/WORLD.BIN", 0x267B8, 0x16
.globl D_800C67CE
D_800C67CE:
    .incbin "orig/psx/img/WORLD.BIN", 0x267CE, 0x3A
.globl world_light_directions
world_light_directions:
    .incbin "orig/psx/img/WORLD.BIN", 0x26808, 0x20
.globl water_light_directions
water_light_directions:
    .incbin "orig/psx/img/WORLD.BIN", 0x26828, 0x20
.globl world_light_colours
world_light_colours:
    .incbin "orig/psx/img/WORLD.BIN", 0x26848, 0x6
.globl D_800C684E
D_800C684E:
    .incbin "orig/psx/img/WORLD.BIN", 0x2684E, 0x6
.globl D_800C6854
D_800C6854:
    .incbin "orig/psx/img/WORLD.BIN", 0x26854, 0x14
.globl water_fog_added
water_fog_added:
    .incbin "orig/psx/img/WORLD.BIN", 0x26868, 0x40
.globl water_fog_scale
water_fog_scale:
    .incbin "orig/psx/img/WORLD.BIN", 0x268A8, 0x40
.globl rope_bridges
rope_bridges:
    .incbin "orig/psx/img/WORLD.BIN", 0x268E8, 0x6
.globl D_800C68EE
D_800C68EE:
    .incbin "orig/psx/img/WORLD.BIN", 0x268EE, 0xE
.globl D_800C68FC
D_800C68FC:
    .incbin "orig/psx/img/WORLD.BIN", 0x268FC, 0x6
.globl D_800C6902
D_800C6902:
    .incbin "orig/psx/img/WORLD.BIN", 0x26902, 0xE
.globl D_800C6910
D_800C6910:
    .incbin "orig/psx/img/WORLD.BIN", 0x26910, 0x6
.globl D_800C6916
D_800C6916:
    .incbin "orig/psx/img/WORLD.BIN", 0x26916, 0xE
.globl world_effect_kinds
world_effect_kinds:
    .incbin "orig/psx/img/WORLD.BIN", 0x26924, 0x1
.globl D_800C6925
D_800C6925:
    .incbin "orig/psx/img/WORLD.BIN", 0x26925, 0x1B
.globl D_800C6940
D_800C6940:
    .incbin "orig/psx/img/WORLD.BIN", 0x26940, 0xC8
.globl D_800C6A08
D_800C6A08:
    .incbin "orig/psx/img/WORLD.BIN", 0x26A08, 0x8
.globl world_effect_frames
world_effect_frames:
    .incbin "orig/psx/img/WORLD.BIN", 0x26A10, 0x1
.globl D_800C6A11
D_800C6A11:
    .incbin "orig/psx/img/WORLD.BIN", 0x26A11, 0x6CB
.globl model_tints
model_tints:
    .incbin "orig/psx/img/WORLD.BIN", 0x270DC, 0x38
.globl world_model_sets
world_model_sets:
    .incbin "orig/psx/img/WORLD.BIN", 0x27114, 0x1A0
.globl encounter_grounds
encounter_grounds:
    .incbin "orig/psx/img/WORLD.BIN", 0x272B4, 0x1
.globl D_800C72B5
D_800C72B5:
    .incbin "orig/psx/img/WORLD.BIN", 0x272B5, 0x1
.globl D_800C72B6
D_800C72B6:
    .incbin "orig/psx/img/WORLD.BIN", 0x272B6, 0x1
.globl D_800C72B7
D_800C72B7:
    .incbin "orig/psx/img/WORLD.BIN", 0x272B7, 0x3D
.globl yuffie_chances
yuffie_chances:
    .incbin "orig/psx/img/WORLD.BIN", 0x272F4, 0x10
.globl digit_letters
digit_letters:
    .incbin "orig/psx/img/WORLD.BIN", 0x27304, 0x10
.globl radar_large_polygons
radar_large_polygons:
    .incbin "orig/psx/img/WORLD.BIN", 0x27314, 0x16
.globl D_800C732A
D_800C732A:
    .incbin "orig/psx/img/WORLD.BIN", 0x2732A, 0x3A
.globl radar_small_sprites
radar_small_sprites:
    .incbin "orig/psx/img/WORLD.BIN", 0x27364, 0x28
.globl radar_arrows
radar_arrows:
    .incbin "orig/psx/img/WORLD.BIN", 0x2738C, 0x38
.globl radar_marker_colors
radar_marker_colors:
    .incbin "orig/psx/img/WORLD.BIN", 0x273C4, 0x18
.globl radar_marker_models
radar_marker_models:
    .incbin "orig/psx/img/WORLD.BIN", 0x273DC, 0x8
.globl world_map_files
world_map_files:
    .incbin "orig/psx/img/WORLD.BIN", 0x273E4, 0x68
.globl world_map_fast_files
world_map_fast_files:
    .incbin "orig/psx/img/WORLD.BIN", 0x2744C, 0x58
.globl world_first_section_files
world_first_section_files:
    .incbin "orig/psx/img/WORLD.BIN", 0x274A4, 0x20
.globl world_model_files
world_model_files:
    .incbin "orig/psx/img/WORLD.BIN", 0x274C4, 0x18
.globl D_800C74DC
D_800C74DC:
    .incbin "orig/psx/img/WORLD.BIN", 0x274DC, 0x4
.globl D_800C74E0
D_800C74E0:
    .incbin "orig/psx/img/WORLD.BIN", 0x274E0, 0x4
.globl world_section_files
world_section_files:
    .incbin "orig/psx/img/WORLD.BIN", 0x274E4, 0x48
.globl world_model_ordering
world_model_ordering:
    .incbin "orig/psx/img/WORLD.BIN", 0x2752C, 0x1
.globl D_800C752D
D_800C752D:
    .incbin "orig/psx/img/WORLD.BIN", 0x2752D, 0x3
.globl model_ot
model_ot:
    .incbin "orig/psx/img/WORLD.BIN", 0x27530, 0x8
.globl sine_table
sine_table:
    .incbin "orig/psx/img/WORLD.BIN", 0x27538, 0x400
.globl model_normals
model_normals:
    .incbin "orig/psx/img/WORLD.BIN", 0x27938, 0x784
.globl cut_points
cut_points:
    .incbin "orig/psx/img/WORLD.BIN", 0x280BC, 0x4
