# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_hades 801BA9FC loaded_pictures
.section .data.loaded_pictures, "aw", @progbits
.globl loaded_pictures
loaded_pictures:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0xA9FC, 0x96
.globl cauldron_colours
cauldron_colours:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0xAA92, 0x20172
.globl smoke_sprite
smoke_sprite:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x2AC04, 0x188
.globl column_model
column_model:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x2AD8C, 0x974
.globl holder_model
holder_model:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x2B700, 0xB50
.globl glow_model
glow_model:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x2C250, 0x3DC
.globl ground_mesh
ground_mesh:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x2C62C, 0x76C
.globl pillar_mesh
pillar_mesh:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x2CD98, 0x61C
.globl holder_part_model
holder_part_model:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x2D3B4, 0xFC
.globl ring_mesh
ring_mesh:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x2D4B0, 0x984
.globl hades_data
hades_data:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x2DE34, 0x12E2C
.globl summon_space
summon_space:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x40C60, 0x1C
.globl D_801F0C7C
D_801F0C7C:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x40C7C, 0x4
.globl ground_matrix
ground_matrix:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x40C80, 0x18
.globl D_801F0C98
D_801F0C98:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x40C98, 0x8
.globl summon_turn
summon_turn:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x40CA0, 0x2
.globl D_801F0CA2
D_801F0CA2:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x40CA2, 0x6
.globl smoke_colours
smoke_colours:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x40CA8, 0x40
.globl smoke_currents
smoke_currents:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x40CE8, 0x140
.globl ring_colours
ring_colours:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x40E28, 0x10
.globl camera_script
camera_script:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x40E38, 0x16C
.globl stage_colour
stage_colour:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x40FA4, 0x4
.globl flame_glow_speeds
flame_glow_speeds:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x40FA8, 0x10
.globl flame_angles
flame_angles:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x40FB8, 0x10
.globl flame_lengths
flame_lengths:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x40FC8, 0x14
.globl D_801F0FDC
D_801F0FDC:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x40FDC, 0x1
.globl D_801F0FDD
D_801F0FDD:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x40FDD, 0x1
.globl D_801F0FDE
D_801F0FDE:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x40FDE, 0x2
.globl D_801F0FE0
D_801F0FE0:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x40FE0, 0x4
.globl flame_glow_scale
flame_glow_scale:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x40FE4, 0x8
.globl D_801F0FEC
D_801F0FEC:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x40FEC, 0x8
.globl D_801F0FF4
D_801F0FF4:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x40FF4, 0x10
.globl flame_starts
flame_starts:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x41004, 0xC
.globl D_801F1010
D_801F1010:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x41010, 0x4
.globl band_angles
band_angles:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x41014, 0x8
.globl band_outer_start
band_outer_start:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x4101C, 0x4
.globl band_outer_end
band_outer_end:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x41020, 0x4
.globl band_inner_start
band_inner_start:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x41024, 0x4
.globl band_inner_end
band_inner_end:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x41028, 0x4
.globl band_starts
band_starts:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x4102C, 0x4
.globl D_801F1030
D_801F1030:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x41030, 0x4
    .word smoke_sprite
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x41038, 0x4
.globl D_801F103C
D_801F103C:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x4103C, 0x4
.globl ground_dust_matrix
ground_dust_matrix:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x41040, 0x20
    .word smoke_sprite
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x41064, 0x4
.globl D_801F1068
D_801F1068:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x41068, 0x4
.globl pillar_dust_matrix
pillar_dust_matrix:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x4106C, 0x20
.globl pillar_widths
pillar_widths:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x4108C, 0x10
.globl pillar_heights
pillar_heights:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x4109C, 0x10
.globl pillar_angles
pillar_angles:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x410AC, 0x10
.globl pillar_rising_frames
pillar_rising_frames:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x410BC, 0x10
.globl pillar_x
pillar_x:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x410CC, 0x10
.globl pillar_z
pillar_z:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x410DC, 0x10
.globl pillar_starts
pillar_starts:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x410EC, 0xC
.globl D_801F10F8
D_801F10F8:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x410F8, 0x4
.globl pillar_y
pillar_y:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x410FC, 0x10
.globl holder_flame_x
holder_flame_x:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x4110C, 0x10
.globl holder_flame_z
holder_flame_z:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x4111C, 0x10
.globl holder_glow_speeds
holder_glow_speeds:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x4112C, 0x14
.globl D_801F1140
D_801F1140:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x41140, 0x1
.globl D_801F1141
D_801F1141:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x41141, 0x1
.globl D_801F1142
D_801F1142:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x41142, 0x2
.globl D_801F1144
D_801F1144:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x41144, 0x4
.globl holder_glow_scale
holder_glow_scale:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x41148, 0x8
.globl D_801F1150
D_801F1150:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x41150, 0x8
.globl D_801F1158
D_801F1158:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x41158, 0x10
.globl shaft_colour_start
shaft_colour_start:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x41168, 0x4
.globl shaft_colour_end
shaft_colour_end:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x4116C, 0x4
.globl wall_far_colour
wall_far_colour:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x41170, 0x1
.globl D_801F1171
D_801F1171:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x41171, 0x1
.globl D_801F1172
D_801F1172:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x41172, 0x2
.globl wall_base_colour
wall_base_colour:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x41174, 0x4
.globl wall_colour_start
wall_colour_start:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x41178, 0x4
.globl wall_colour_end
wall_colour_end:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x4117C, 0x4
    .word smoke_sprite
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x41184, 0x4
.globl D_801F1188
D_801F1188:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x41188, 0x4
.globl smoke_matrix
smoke_matrix:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x4118C, 0x20
.globl cauldron_palette_place
cauldron_palette_place:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x411AC, 0x8
    .word smoke_sprite
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x411B8, 0x4
.globl D_801F11BC
D_801F11BC:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x411BC, 0x4
.globl spray_matrix
spray_matrix:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x411C0, 0x20
.globl hades_camera_eye
hades_camera_eye:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x411E0, 0x2
.globl D_801F11E2
D_801F11E2:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x411E2, 0xA
.globl D_801F11EC
D_801F11EC:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x411EC, 0x2
.globl D_801F11EE
D_801F11EE:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x411EE, 0x2
.globl D_801F11F0
D_801F11F0:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x411F0, 0x1C
.globl camera_aim
camera_aim:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x4120C, 0x2
.globl D_801F120E
D_801F120E:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x4120E, 0xA
.globl D_801F1218
D_801F1218:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x41218, 0x2
.globl D_801F121A
D_801F121A:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x4121A, 0x2
.globl D_801F121C
D_801F121C:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x4121C, 0x1C
.globl camera_moved_point
camera_moved_point:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x41238, 0x4
.globl camera_other_point
camera_other_point:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x4123C, 0x4
.globl particles
particles:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x41240, 0x4
.globl summon_targets
summon_targets:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x41244, 0x4
.globl summon_caller
summon_caller:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x41248, 0x4
.globl shafts_started
shafts_started:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x4124C, 0x4
.globl trails
trails:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x41250, 0xC
.globl D_801F125C
D_801F125C:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x4125C, 0x4
.globl D_801F1260
D_801F1260:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x41260, 0x215C
.globl D_801F33BC
D_801F33BC:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x433BC, 0x4
.globl D_801F33C0
D_801F33C0:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x433C0, 0x4
.globl D_801F33C4
D_801F33C4:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x433C4, 0x4
.globl D_801F33C8
D_801F33C8:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x433C8, 0x108
.globl trail_points
trail_points:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x434D0, 0x4000
.globl wall_points
wall_points:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x474D0, 0x2
.globl D_801F74D2
D_801F74D2:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x474D2, 0x2
.globl D_801F74D4
D_801F74D4:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x474D4, 0x2
.globl D_801F74D6
D_801F74D6:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x474D6, 0x2
.globl D_801F74D8
D_801F74D8:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x474D8, 0x1F8
.globl wall_screen_now
wall_screen_now:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x476D0, 0x4
.globl D_801F76D4
D_801F76D4:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x476D4, 0xFC
.globl wall_screen_last
wall_screen_last:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x477D0, 0x100
.globl ground_radius
ground_radius:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x478D0, 0x4
.globl summon_over
summon_over:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x478D4, 0x4
.globl summon_view
summon_view:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x478D8, 0x20
.globl ground_view
ground_view:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x478F8, 0x20
.globl holder_view
holder_view:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x47918, 0x14
.globl D_801F792C
D_801F792C:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x4792C, 0x4
.globl D_801F7930
D_801F7930:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x47930, 0x4
.globl D_801F7934
D_801F7934:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x47934, 0x4
.globl hades_matrix
hades_matrix:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x47938, 0x14
.globl D_801F794C
D_801F794C:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x4794C, 0x4
.globl D_801F7950
D_801F7950:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x47950, 0x4
.globl D_801F7954
D_801F7954:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x47954, 0x4
.globl hades_view
hades_view:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x47958, 0x20
.globl cauldron_palettes
cauldron_palettes:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x47978, 0x1FE
.globl camera_script_variables
camera_script_variables:
    .incbin "orig/psx-jp/MAGIC/HADES.BIN", 0x47B76, 0x16
