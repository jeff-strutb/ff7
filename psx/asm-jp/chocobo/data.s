# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data chocobo 800A0000 D_800A0000
.section .data.D_800A0000, "aw", @progbits
.globl D_800A0000
D_800A0000:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x0, 0x8
.globl D_800A0008
D_800A0008:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x8, 0x10
.globl D_800A0018
D_800A0018:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x18, 0x8
.globl D_800A0020
D_800A0020:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x20, 0x8
.globl D_800A0028
D_800A0028:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x28, 0xC

# @data chocobo 800A0068 D_800A0068
.section .data.D_800A0068, "aw", @progbits
.globl D_800A0068
D_800A0068:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x68, 0x10

# @data chocobo 800A00A8 D_800A00A8
.section .data.D_800A00A8, "aw", @progbits
.globl D_800A00A8
D_800A00A8:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0xA8, 0x10
.globl D_800A00B8
D_800A00B8:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0xB8, 0x8
.globl D_800A00C0
D_800A00C0:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0xC0, 0x8

# @data chocobo 800A00DC betting_signs
.section .data.betting_signs, "aw", @progbits
.globl betting_signs
betting_signs:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0xDC, 0x4
.globl D_800A00E0
D_800A00E0:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0xE0, 0x4
.globl D_800A00E4
D_800A00E4:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0xE4, 0x4
.globl D_800A00E8
D_800A00E8:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0xE8, 0x4
.globl D_800A00EC
D_800A00EC:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0xEC, 0xCC
.globl result_signs
result_signs:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x1B8, 0xDC

# @data chocobo 800A02B0 D_800A02B0
.section .data.D_800A02B0, "aw", @progbits
.globl D_800A02B0
D_800A02B0:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x2B0, 0x4

# @data chocobo 800B1C08 model_tint
.section .data.model_tint, "aw", @progbits
.globl model_tint
model_tint:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11C08, 0x4
.globl race_models
race_models:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11C0C, 0x4
.globl racer_colours
racer_colours:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11C10, 0x1
.globl D_800B1C11
D_800B1C11:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11C11, 0x1
.globl D_800B1C12
D_800B1C12:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11C12, 0x16
.globl player_colours
player_colours:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11C28, 0x1
.globl D_800B1C29
D_800B1C29:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11C29, 0x1
.globl D_800B1C2A
D_800B1C2A:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11C2A, 0x12
.globl player_colours_second
player_colours_second:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11C3C, 0x1
.globl D_800B1C3D
D_800B1C3D:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11C3D, 0x1
.globl D_800B1C3E
D_800B1C3E:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11C3E, 0x12
.globl race_panel_packet
race_panel_packet:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11C50, 0x28
.globl race_sign_packet
race_sign_packet:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11C78, 0x28
.globl race_classes
race_classes:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11CA0, 0x60
.globl camera_eye_goal
camera_eye_goal:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11D00, 0x2
.globl D_800B1D02
D_800B1D02:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11D02, 0x2
.globl D_800B1D04
D_800B1D04:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11D04, 0x4
.globl camera_target_goal
camera_target_goal:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11D08, 0x2
.globl D_800B1D0A
D_800B1D0A:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11D0A, 0x2
.globl D_800B1D0C
D_800B1D0C:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11D0C, 0x4
.globl camera_racer_is_unset
camera_racer_is_unset:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11D10, 0x4
.globl camera_seats
camera_seats:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11D14, 0x4
.globl D_800B1D18
D_800B1D18:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11D18, 0x10
.globl map_mark_colours
map_mark_colours:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11D28, 0x4
.globl D_800B1D2C
D_800B1D2C:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11D2C, 0x1
.globl D_800B1D2D
D_800B1D2D:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11D2D, 0x1
.globl D_800B1D2E
D_800B1D2E:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11D2E, 0x12
.globl player_map_mark_colours
player_map_mark_colours:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11D40, 0x3
.globl D_800B1D43
D_800B1D43:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11D43, 0x15
.globl standings_animation_pictures
standings_animation_pictures:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11D58, 0x14
.globl standings_place_pictures
standings_place_pictures:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11D6C, 0x1C
.globl leave_sign_left
leave_sign_left:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11D88, 0x14
.globl leave_sign_right
leave_sign_right:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11D9C, 0x14
.globl automatic_sign
automatic_sign:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11DB0, 0x28
.globl manual_sign
manual_sign:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11DD8, 0x28
.globl standings_line_heights
standings_line_heights:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11E00, 0x18
.globl ticket_prices
ticket_prices:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11E18, 0x40
.globl both_pictures_area
both_pictures_area:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11E58, 0x8
.globl paddock_turn_x
paddock_turn_x:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11E60, 0x4
.globl paddock_turn_y
paddock_turn_y:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11E64, 0x4
.globl paddock_turn_z
paddock_turn_z:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11E68, 0x4
.globl screen_shade_packet
screen_shade_packet:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11E6C, 0x4
.globl D_800B1E70
D_800B1E70:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11E70, 0x1
.globl D_800B1E71
D_800B1E71:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11E71, 0x1
.globl D_800B1E72
D_800B1E72:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11E72, 0x12
.globl result_line_heights
result_line_heights:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11E84, 0x18
.globl betting_pairs
betting_pairs:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11E9C, 0x78
.globl betting_background_left
betting_background_left:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11F14, 0x14
.globl betting_background_right
betting_background_right:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11F28, 0x14
.globl texture_page_packet
texture_page_packet:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11F3C, 0x7
.globl D_800B1F43
D_800B1F43:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11F43, 0xF
.globl D_800B1F52
D_800B1F52:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11F52, 0xA
.globl paddock_animation_frame
paddock_animation_frame:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11F5C, 0x4
.globl betting_panels
betting_panels:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x11F60, 0x640
.globl result_panels
result_panels:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x125A0, 0x5A0
.globl racer_palettes
racer_palettes:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x12B40, 0xA0
.globl D_800B2BE0
D_800B2BE0:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x12BE0, 0x20
.globl player_palette_colour_3
player_palette_colour_3:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x12C00, 0x20
.globl player_palette_colour_2
player_palette_colour_2:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x12C20, 0x20
.globl player_palette_colour_1
player_palette_colour_1:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x12C40, 0x20
.globl player_palette_plain
player_palette_plain:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x12C60, 0x20
.globl rival_name
rival_name:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x12C80, 0x8
.globl prize_offers_class_3
prize_offers_class_3:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x12C88, 0x5C
.globl prize_offers_class_2
prize_offers_class_2:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x12CE4, 0x54
.globl prize_offers_class_1
prize_offers_class_1:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x12D38, 0x40
.globl prize_offers_class_0
prize_offers_class_0:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x12D78, 0x28
.globl race_prize_names
race_prize_names:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x12DA0, 0x180
.globl racer_names_three_three
racer_names_three_three:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x12F20, 0x58
.globl racer_names_two_four
racer_names_two_four:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x12F78, 0x58
.globl racer_names_four_two
racer_names_four_two:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x12FD0, 0x58
.globl arc_sine_table
arc_sine_table:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x13028, 0x4000
.globl picture_number
picture_number:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x17028, 0x4
.globl model_frame
model_frame:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x1702C, 0xE8
.globl sine_table
sine_table:
    .incbin "orig/psx-jp/img/CHOCOBO.BIN", 0x17114, 0xB84
