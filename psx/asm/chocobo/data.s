# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data chocobo 800A0000 D_800A0000
.section .data.D_800A0000, "aw", @progbits
.globl D_800A0000
D_800A0000:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x0, 0x8
.globl D_800A0008
D_800A0008:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x8, 0x10
.globl D_800A0018
D_800A0018:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x18, 0x8
.globl D_800A0020
D_800A0020:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x20, 0x8
.globl D_800A0028
D_800A0028:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x28, 0xC

# @data chocobo 800A0068 D_800A0068
.section .data.D_800A0068, "aw", @progbits
.globl D_800A0068
D_800A0068:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x68, 0x10

# @data chocobo 800A00A8 D_800A00A8
.section .data.D_800A00A8, "aw", @progbits
.globl D_800A00A8
D_800A00A8:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0xA8, 0x10
.globl D_800A00B8
D_800A00B8:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0xB8, 0x8
.globl D_800A00C0
D_800A00C0:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0xC0, 0x8

# @data chocobo 800A00DC betting_signs
.section .data.betting_signs, "aw", @progbits
.globl betting_signs
betting_signs:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0xDC, 0x4
.globl D_800A00E0
D_800A00E0:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0xE0, 0x4
.globl D_800A00E4
D_800A00E4:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0xE4, 0x4
.globl D_800A00E8
D_800A00E8:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0xE8, 0x4
.globl D_800A00EC
D_800A00EC:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0xEC, 0xCC
.globl result_signs
result_signs:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x1B8, 0xDC

# @data chocobo 800A02B0 D_800A02B0
.section .data.D_800A02B0, "aw", @progbits
.globl D_800A02B0
D_800A02B0:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x2B0, 0x4

# @data chocobo 800B1250 model_tint
.section .data.model_tint, "aw", @progbits
.globl model_tint
model_tint:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x11250, 0x4
.globl race_models
race_models:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x11254, 0x4
.globl racer_colours
racer_colours:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x11258, 0x2
.globl D_800B125A
D_800B125A:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x1125A, 0x1
.globl D_800B125B
D_800B125B:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x1125B, 0x15
.globl player_colours
player_colours:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x11270, 0x1
.globl D_800B1271
D_800B1271:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x11271, 0x1
.globl D_800B1272
D_800B1272:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x11272, 0x1
.globl D_800B1273
D_800B1273:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x11273, 0x11
.globl player_colours_second
player_colours_second:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x11284, 0x1
.globl D_800B1285
D_800B1285:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x11285, 0x1
.globl D_800B1286
D_800B1286:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x11286, 0x12
.globl race_panel_packet
race_panel_packet:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x11298, 0x28
.globl race_sign_packet
race_sign_packet:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x112C0, 0x28
.globl race_classes
race_classes:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x112E8, 0x60
.globl camera_eye_goal
camera_eye_goal:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x11348, 0x2
.globl D_800B134A
D_800B134A:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x1134A, 0x2
.globl D_800B134C
D_800B134C:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x1134C, 0x4
.globl camera_target_goal
camera_target_goal:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x11350, 0x2
.globl D_800B1352
D_800B1352:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x11352, 0x2
.globl D_800B1354
D_800B1354:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x11354, 0x4
.globl camera_racer_is_unset
camera_racer_is_unset:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x11358, 0x4
.globl camera_seats
camera_seats:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x1135C, 0x4
.globl D_800B1360
D_800B1360:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x11360, 0x10
.globl map_mark_colours
map_mark_colours:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x11370, 0x4
.globl D_800B1374
D_800B1374:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x11374, 0x1
.globl D_800B1375
D_800B1375:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x11375, 0x1
.globl D_800B1376
D_800B1376:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x11376, 0x12
.globl player_map_mark_colours
player_map_mark_colours:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x11388, 0x3
.globl D_800B138B
D_800B138B:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x1138B, 0x15
.globl standings_animation_pictures
standings_animation_pictures:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x113A0, 0x14
.globl standings_place_pictures
standings_place_pictures:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x113B4, 0x1C
.globl leave_sign_left
leave_sign_left:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x113D0, 0x14
.globl leave_sign_right
leave_sign_right:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x113E4, 0x14
.globl automatic_sign
automatic_sign:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x113F8, 0x28
.globl manual_sign
manual_sign:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x11420, 0x28
.globl standings_line_heights
standings_line_heights:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x11448, 0x18
.globl ticket_prices
ticket_prices:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x11460, 0x40
.globl both_pictures_area
both_pictures_area:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x114A0, 0x8
.globl paddock_turn_x
paddock_turn_x:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x114A8, 0x4
.globl paddock_turn_y
paddock_turn_y:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x114AC, 0x4
.globl paddock_turn_z
paddock_turn_z:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x114B0, 0x4
.globl screen_shade_packet
screen_shade_packet:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x114B4, 0x4
.globl D_800B14B8
D_800B14B8:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x114B8, 0x1
.globl D_800B14B9
D_800B14B9:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x114B9, 0x1
.globl D_800B14BA
D_800B14BA:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x114BA, 0x12
.globl result_line_heights
result_line_heights:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x114CC, 0x18
.globl betting_pairs
betting_pairs:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x114E4, 0x78
.globl betting_background_left
betting_background_left:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x1155C, 0x14
.globl betting_background_right
betting_background_right:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x11570, 0x14
.globl texture_page_packet
texture_page_packet:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x11584, 0x7
.globl D_800B158B
D_800B158B:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x1158B, 0xF
.globl D_800B159A
D_800B159A:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x1159A, 0xA
.globl paddock_animation_frame
paddock_animation_frame:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x115A4, 0x4
.globl betting_panels
betting_panels:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x115A8, 0x640
.globl result_panels
result_panels:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x11BE8, 0x5A0
.globl racer_palettes
racer_palettes:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x12188, 0xA0
.globl D_800B2228
D_800B2228:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x12228, 0x20
.globl player_palette_colour_3
player_palette_colour_3:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x12248, 0x20
.globl player_palette_colour_2
player_palette_colour_2:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x12268, 0x20
.globl player_palette_colour_1
player_palette_colour_1:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x12288, 0x20
.globl player_palette_plain
player_palette_plain:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x122A8, 0x20
.globl rival_name
rival_name:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x122C8, 0x8
.globl prize_offers_class_3
prize_offers_class_3:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x122D0, 0x5C
.globl prize_offers_class_2
prize_offers_class_2:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x1232C, 0x54
.globl prize_offers_class_1
prize_offers_class_1:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x12380, 0x40
.globl prize_offers_class_0
prize_offers_class_0:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x123C0, 0x2C
.globl race_prize_names
race_prize_names:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x123EC, 0x180
.globl racer_names
racer_names:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x1256C, 0x160
.globl arc_sine_table
arc_sine_table:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x126CC, 0x4000
.globl picture_number
picture_number:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x166CC, 0x4
.globl model_frame
model_frame:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x166D0, 0xE8
.globl sine_table
sine_table:
    .incbin "orig/psx/img/CHOCOBO.BIN", 0x167B8, 0xB84
