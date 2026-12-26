# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data submar 800AD330 sub_first_sound_file
.section .data.sub_first_sound_file, "aw", @progbits
.globl sub_first_sound_file
sub_first_sound_file:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD330, 0x4
.globl D_800AD334
D_800AD334:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD334, 0x4
.globl sub_second_sound_file
sub_second_sound_file:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD338, 0x4
.globl D_800AD33C
D_800AD33C:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD33C, 0x4
.globl sub_message_picture_file
sub_message_picture_file:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD340, 0x4
.globl D_800AD344
D_800AD344:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD344, 0x4
.globl sub_panel_picture_file
sub_panel_picture_file:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD348, 0x4
.globl D_800AD34C
D_800AD34C:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD34C, 0x4
.globl sub_stage_files
sub_stage_files:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD350, 0x30
.globl sub_stage_number
sub_stage_number:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD380, 0x2
.globl sub_stage_won
sub_stage_won:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD382, 0x2
.globl sub_outcome
sub_outcome:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD384, 0x4
.globl sub_state_flags
sub_state_flags:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD388, 0x4
.globl sub_clock
sub_clock:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD38C, 0x4
.globl D_800AD390
D_800AD390:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD390, 0xC
.globl D_800AD39C
D_800AD39C:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD39C, 0x8
.globl D_800AD3A4
D_800AD3A4:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD3A4, 0x4
.globl D_800AD3A8
D_800AD3A8:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD3A8, 0x4
.globl D_800AD3AC
D_800AD3AC:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD3AC, 0x4
.globl D_800AD3B0
D_800AD3B0:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD3B0, 0x4
.globl sub_time_bonus
sub_time_bonus:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD3B4, 0x4
.globl sub_draw_buffer
sub_draw_buffer:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD3B8, 0x2
.globl sub_order_last
sub_order_last:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD3BA, 0x2
.globl sub_order_first
sub_order_first:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD3BC, 0x4
.globl sub_screen_centre_x
sub_screen_centre_x:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD3C0, 0x4
.globl sub_screen_centre_y
sub_screen_centre_y:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD3C4, 0x4
.globl sub_shake_now
sub_shake_now:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD3C8, 0x2
.globl sub_shake_now_y
sub_shake_now_y:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD3CA, 0x22
.globl sub_identity_matrix
sub_identity_matrix:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD3EC, 0x20
.globl sub_view_length
sub_view_length:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD40C, 0x4
.globl sub_left_axis
sub_left_axis:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD410, 0x10
.globl sub_up_axis
sub_up_axis:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD420, 0x4
.globl D_800AD424
D_800AD424:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD424, 0x4
.globl D_800AD428
D_800AD428:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD428, 0x8
.globl sub_back_axis
sub_back_axis:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD430, 0x10
.globl sub_repeat_timers
sub_repeat_timers:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD440, 0xC
.globl sub_repeat_buttons
sub_repeat_buttons:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD44C, 0xC
.globl sub_buttons
sub_buttons:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD458, 0x2
.globl sub_buttons_before
sub_buttons_before:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD45A, 0x2
.globl sub_buttons_pressed
sub_buttons_pressed:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD45C, 0x2
.globl sub_buttons_repeated
sub_buttons_repeated:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD45E, 0x2
.globl sub_buttons_two
sub_buttons_two:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD460, 0x2
.globl sub_buttons_two_before
sub_buttons_two_before:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD462, 0x2
.globl sub_buttons_two_pressed
sub_buttons_two_pressed:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD464, 0x2
.globl sub_buttons_two_repeated
sub_buttons_two_repeated:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD466, 0x2
.globl sea_first_column
sea_first_column:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD468, 0x2
.globl sea_last_column
sea_last_column:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD46A, 0x2
.globl sea_first_row
sea_first_row:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD46C, 0x2
.globl sea_last_row
sea_last_row:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD46E, 0x2
.globl sub_light
sub_light:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD470, 0x2
.globl D_800AD472
D_800AD472:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD472, 0x2
.globl D_800AD474
D_800AD474:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD474, 0x4
.globl D_800AD478
D_800AD478:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD478, 0x2
.globl D_800AD47A
D_800AD47A:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD47A, 0x2
.globl D_800AD47C
D_800AD47C:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD47C, 0x4
.globl D_800AD480
D_800AD480:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD480, 0x4
.globl D_800AD484
D_800AD484:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD484, 0x4
.globl D_800AD488
D_800AD488:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD488, 0x104
.globl D_800AD58C
D_800AD58C:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD58C, 0x200
.globl sub_light_shares
sub_light_shares:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD78C, 0x104
.globl sea_ground_colours
sea_ground_colours:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD890, 0x44
.globl enemy_ahead_limit
enemy_ahead_limit:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD8D4, 0x4
.globl enemy_sight_limit
enemy_sight_limit:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD8D8, 0x4
.globl enemy_sub_total
enemy_sub_total:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD8DC, 0x4
.globl enemy_subs_sunk
enemy_subs_sunk:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD8E0, 0x4
.globl enemy_subs_sinking
enemy_subs_sinking:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD8E4, 0x4
.globl enemy_hull_total
enemy_hull_total:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD8E8, 0x8
.globl enemies_may_shoot
enemies_may_shoot:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD8F0, 0x4
.globl enemy_frame_sizes
enemy_frame_sizes:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD8F4, 0x10
.globl sub_panel_picture
sub_panel_picture:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD904, 0x4
.globl D_800AD908
D_800AD908:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD908, 0x2
.globl D_800AD90A
D_800AD90A:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD90A, 0x10
.globl D_800AD91A
D_800AD91A:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD91A, 0x2
.globl sub_message_picture
sub_message_picture:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD91C, 0x4
.globl D_800AD920
D_800AD920:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD920, 0x2
.globl D_800AD922
D_800AD922:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD922, 0x12
.globl tube_load_time
tube_load_time:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD934, 0x8
.globl sub_warning_volume
sub_warning_volume:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD93C, 0x8
.globl panel_sonar_step
panel_sonar_step:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD944, 0x4
.globl panel_strip_step
panel_strip_step:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD948, 0x4
.globl panel_strip_picture
panel_strip_picture:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD94C, 0x4
.globl panel_run_one
panel_run_one:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD950, 0x4
.globl panel_run_two
panel_run_two:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD954, 0x4
.globl panel_run_three
panel_run_three:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD958, 0x4
.globl sub_picture_shake
sub_picture_shake:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD95C, 0x4
.globl D_800AD960
D_800AD960:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD960, 0x2
.globl D_800AD962
D_800AD962:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD962, 0x2
.globl sub_shake_step
sub_shake_step:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD964, 0x4
.globl sub_shake_change
sub_shake_change:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD968, 0x4
.globl D_800AD96C
D_800AD96C:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD96C, 0x2
.globl D_800AD96E
D_800AD96E:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD96E, 0x2
.globl D_800AD970
D_800AD970:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD970, 0x2
.globl D_800AD972
D_800AD972:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD972, 0x2
.globl sub_shake
sub_shake:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD974, 0x4
.globl sub_shake_x
sub_shake_x:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD978, 0x2
.globl sub_shake_y
sub_shake_y:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD97A, 0x2
.globl panel_warning_lamps
panel_warning_lamps:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD97C, 0x1A
.globl D_800AD996
D_800AD996:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD996, 0x6
.globl D_800AD99C
D_800AD99C:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD99C, 0x1A
.globl D_800AD9B6
D_800AD9B6:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD9B6, 0x6
.globl D_800AD9BC
D_800AD9BC:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD9BC, 0x20
.globl D_800AD9DC
D_800AD9DC:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD9DC, 0x20
.globl panel_depth_scale
panel_depth_scale:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xD9FC, 0x1A
.globl D_800ADA16
D_800ADA16:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDA16, 0x6
.globl D_800ADA1C
D_800ADA1C:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDA1C, 0x98
.globl panel_speed_scale
panel_speed_scale:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDAB4, 0x1A
.globl D_800ADACE
D_800ADACE:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDACE, 0x6
.globl D_800ADAD4
D_800ADAD4:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDAD4, 0x98
.globl panel_pitch_gauge
panel_pitch_gauge:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDB6C, 0x4
.globl D_800ADB70
D_800ADB70:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDB70, 0xA
.globl D_800ADB7A
D_800ADB7A:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDB7A, 0x14
.globl D_800ADB8E
D_800ADB8E:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDB8E, 0x14
.globl D_800ADBA2
D_800ADBA2:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDBA2, 0xA
.globl D_800ADBAC
D_800ADBAC:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDBAC, 0x6
.globl D_800ADBB2
D_800ADBB2:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDBB2, 0x4
.globl D_800ADBB6
D_800ADBB6:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDBB6, 0x6
.globl panel_depth_needle
panel_depth_needle:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDBBC, 0xA
.globl D_800ADBC6
D_800ADBC6:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDBC6, 0x4
.globl D_800ADBCA
D_800ADBCA:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDBCA, 0x10
.globl D_800ADBDA
D_800ADBDA:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDBDA, 0x2
.globl D_800ADBDC
D_800ADBDC:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDBDC, 0x12
.globl D_800ADBEE
D_800ADBEE:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDBEE, 0x2
.globl D_800ADBF0
D_800ADBF0:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDBF0, 0x12
.globl D_800ADC02
D_800ADC02:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDC02, 0x2
.globl D_800ADC04
D_800ADC04:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDC04, 0x8
.globl D_800ADC0C
D_800ADC0C:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDC0C, 0xA
.globl D_800ADC16
D_800ADC16:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDC16, 0x2
.globl D_800ADC18
D_800ADC18:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDC18, 0x2
.globl D_800ADC1A
D_800ADC1A:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDC1A, 0x6
.globl panel_speed_needle
panel_speed_needle:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDC20, 0xA
.globl D_800ADC2A
D_800ADC2A:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDC2A, 0x4
.globl D_800ADC2E
D_800ADC2E:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDC2E, 0x10
.globl D_800ADC3E
D_800ADC3E:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDC3E, 0x2
.globl D_800ADC40
D_800ADC40:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDC40, 0x12
.globl D_800ADC52
D_800ADC52:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDC52, 0x2
.globl D_800ADC54
D_800ADC54:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDC54, 0x12
.globl D_800ADC66
D_800ADC66:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDC66, 0x2
.globl D_800ADC68
D_800ADC68:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDC68, 0x8
.globl D_800ADC70
D_800ADC70:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDC70, 0xA
.globl D_800ADC7A
D_800ADC7A:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDC7A, 0x2
.globl D_800ADC7C
D_800ADC7C:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDC7C, 0x2
.globl D_800ADC7E
D_800ADC7E:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDC7E, 0x6
.globl panel_compass
panel_compass:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDC84, 0xC
.globl D_800ADC90
D_800ADC90:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDC90, 0x2
.globl D_800ADC92
D_800ADC92:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDC92, 0x2
.globl D_800ADC94
D_800ADC94:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDC94, 0x4
.globl D_800ADC98
D_800ADC98:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDC98, 0x8
.globl D_800ADCA0
D_800ADCA0:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDCA0, 0x4
.globl D_800ADCA4
D_800ADCA4:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDCA4, 0x2
.globl D_800ADCA6
D_800ADCA6:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDCA6, 0x2
.globl D_800ADCA8
D_800ADCA8:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDCA8, 0x12
.globl D_800ADCBA
D_800ADCBA:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDCBA, 0x6
.globl panel_hull_bar
panel_hull_bar:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDCC0, 0x18
.globl D_800ADCD8
D_800ADCD8:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDCD8, 0x4
.globl D_800ADCDC
D_800ADCDC:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDCDC, 0xC
.globl D_800ADCE8
D_800ADCE8:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDCE8, 0x4
.globl D_800ADCEC
D_800ADCEC:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDCEC, 0x4
.globl D_800ADCF0
D_800ADCF0:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDCF0, 0x1A
.globl D_800ADD0A
D_800ADD0A:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDD0A, 0x6
.globl panel_strip_places
panel_strip_places:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDD10, 0xC
.globl panel_right_window
panel_right_window:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDD1C, 0xE
.globl D_800ADD2A
D_800ADD2A:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDD2A, 0x14
.globl D_800ADD3E
D_800ADD3E:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDD3E, 0xE
.globl D_800ADD4C
D_800ADD4C:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDD4C, 0x4
.globl D_800ADD50
D_800ADD50:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDD50, 0x1
.globl D_800ADD51
D_800ADD51:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDD51, 0x1
.globl D_800ADD52
D_800ADD52:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDD52, 0x6
.globl D_800ADD58
D_800ADD58:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDD58, 0x4
.globl D_800ADD5C
D_800ADD5C:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDD5C, 0x1
.globl D_800ADD5D
D_800ADD5D:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDD5D, 0x1
.globl D_800ADD5E
D_800ADD5E:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDD5E, 0x6
.globl D_800ADD64
D_800ADD64:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDD64, 0x4
.globl D_800ADD68
D_800ADD68:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDD68, 0x1
.globl D_800ADD69
D_800ADD69:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDD69, 0x7
.globl D_800ADD70
D_800ADD70:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDD70, 0x4
.globl D_800ADD74
D_800ADD74:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDD74, 0x1
.globl D_800ADD75
D_800ADD75:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDD75, 0x17
.globl panel_left_window
panel_left_window:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDD8C, 0xE
.globl D_800ADD9A
D_800ADD9A:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDD9A, 0x14
.globl D_800ADDAE
D_800ADDAE:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDDAE, 0xE
.globl D_800ADDBC
D_800ADDBC:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDDBC, 0x4
.globl D_800ADDC0
D_800ADDC0:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDDC0, 0x2
.globl D_800ADDC2
D_800ADDC2:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDDC2, 0x6
.globl D_800ADDC8
D_800ADDC8:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDDC8, 0x4
.globl D_800ADDCC
D_800ADDCC:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDDCC, 0x2
.globl D_800ADDCE
D_800ADDCE:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDDCE, 0x6
.globl D_800ADDD4
D_800ADDD4:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDDD4, 0x4
.globl D_800ADDD8
D_800ADDD8:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDDD8, 0x8
.globl D_800ADDE0
D_800ADDE0:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDDE0, 0x4
.globl D_800ADDE4
D_800ADDE4:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDDE4, 0x12
.globl D_800ADDF6
D_800ADDF6:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDDF6, 0x6
.globl panel_picture_one
panel_picture_one:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDDFC, 0xE
.globl D_800ADE0A
D_800ADE0A:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDE0A, 0x12
.globl D_800ADE1C
D_800ADE1C:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDE1C, 0x2
.globl D_800ADE1E
D_800ADE1E:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDE1E, 0x6
.globl panel_picture_two
panel_picture_two:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDE24, 0xE
.globl D_800ADE32
D_800ADE32:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDE32, 0x13
.globl D_800ADE45
D_800ADE45:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDE45, 0x1
.globl D_800ADE46
D_800ADE46:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDE46, 0x6
.globl panel_picture_three
panel_picture_three:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDE4C, 0xE
.globl D_800ADE5A
D_800ADE5A:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDE5A, 0x13
.globl D_800ADE6D
D_800ADE6D:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDE6D, 0x1
.globl D_800ADE6E
D_800ADE6E:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDE6E, 0x6
.globl panel_tubes
panel_tubes:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDE74, 0x3C
.globl D_800ADEB0
D_800ADEB0:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDEB0, 0x14
.globl D_800ADEC4
D_800ADEC4:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDEC4, 0x4
.globl D_800ADEC8
D_800ADEC8:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDEC8, 0x38
.globl D_800ADF00
D_800ADF00:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDF00, 0x14
.globl panel_pause_picture
panel_pause_picture:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDF14, 0xC
.globl D_800ADF20
D_800ADF20:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDF20, 0x1
.globl D_800ADF21
D_800ADF21:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDF21, 0x1
.globl D_800ADF22
D_800ADF22:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDF22, 0x6
.globl panel_message_mode
panel_message_mode:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDF28, 0xC
.globl sub_fade_tile
sub_fade_tile:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDF34, 0x10
.globl D_800ADF44
D_800ADF44:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDF44, 0x4
.globl D_800ADF48
D_800ADF48:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDF48, 0x2
.globl D_800ADF4A
D_800ADF4A:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDF4A, 0x6
.globl message_mission_complete
message_mission_complete:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xDF50, 0x118
.globl D_800AE068
D_800AE068:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE068, 0xE
.globl D_800AE076
D_800AE076:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE076, 0x6
.globl message_mission_incomplete
message_mission_incomplete:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE07C, 0x140
.globl D_800AE1BC
D_800AE1BC:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE1BC, 0xE
.globl D_800AE1CA
D_800AE1CA:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE1CA, 0x6
.globl message_time_limit
message_time_limit:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE1D0, 0xA0
.globl D_800AE270
D_800AE270:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE270, 0xE
.globl D_800AE27E
D_800AE27E:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE27E, 0x6
.globl panel_time_left
panel_time_left:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE284, 0x34
.globl D_800AE2B8
D_800AE2B8:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE2B8, 0x14
.globl D_800AE2CC
D_800AE2CC:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE2CC, 0x14
.globl D_800AE2E0
D_800AE2E0:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE2E0, 0x8
.globl D_800AE2E8
D_800AE2E8:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE2E8, 0xC
.globl D_800AE2F4
D_800AE2F4:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE2F4, 0x2
.globl D_800AE2F6
D_800AE2F6:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE2F6, 0x6
.globl message_pause
message_pause:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE2FC, 0x50
.globl D_800AE34C
D_800AE34C:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE34C, 0xE
.globl D_800AE35A
D_800AE35A:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE35A, 0x6
.globl message_quit
message_quit:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE360, 0x68
.globl D_800AE3C8
D_800AE3C8:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE3C8, 0x24
.globl D_800AE3EC
D_800AE3EC:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE3EC, 0x4
.globl D_800AE3F0
D_800AE3F0:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE3F0, 0xA
.globl D_800AE3FA
D_800AE3FA:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE3FA, 0x6
.globl message_targets
message_targets:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE400, 0x84
.globl D_800AE484
D_800AE484:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE484, 0x14
.globl D_800AE498
D_800AE498:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE498, 0x28
.globl D_800AE4C0
D_800AE4C0:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE4C0, 0x8
.globl D_800AE4C8
D_800AE4C8:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE4C8, 0xC
.globl D_800AE4D4
D_800AE4D4:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE4D4, 0x2
.globl D_800AE4D6
D_800AE4D6:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE4D6, 0x6
.globl message_score
message_score:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE4DC, 0x70
.globl D_800AE54C
D_800AE54C:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE54C, 0x14
.globl D_800AE560
D_800AE560:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE560, 0x14
.globl D_800AE574
D_800AE574:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE574, 0x14
.globl D_800AE588
D_800AE588:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE588, 0x8
.globl D_800AE590
D_800AE590:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE590, 0xC
.globl D_800AE59C
D_800AE59C:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE59C, 0x2
.globl D_800AE59E
D_800AE59E:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE59E, 0x6
.globl panel_parts
panel_parts:
    .word panel_depth_scale
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE5A8, 0x4
    .word panel_speed_scale
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE5B0, 0x4
    .word panel_pitch_gauge
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE5B8, 0x4
    .word panel_depth_needle
    .word D_800ADC0C
    .word panel_speed_needle
    .word D_800ADC70
    .word panel_compass
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE5D0, 0x4
    .word panel_hull_bar
    .word D_800ADCF0
    .word panel_right_window
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE5E0, 0x4
    .word panel_left_window
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE5E8, 0x4
    .word panel_picture_one
    .word panel_picture_one
    .word panel_picture_two
    .word panel_picture_two
    .word panel_picture_three
    .word panel_picture_three
    .word panel_tubes
    .word D_800ADF00
    .word panel_time_left
    .word D_800AE2E8
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE614, 0x8
    .word panel_pause_picture
    .word panel_pause_picture
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE624, 0x18
    .word sub_fade_tile
    .word sub_fade_tile
.globl panel_messages
panel_messages:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE644, 0x8
    .word message_mission_complete
    .word D_800AE068
    .word message_mission_incomplete
    .word D_800AE1BC
    .word message_time_limit
    .word D_800AE270
    .word message_pause
    .word D_800AE34C
    .word message_quit
    .word D_800AE3EC
    .word message_score
    .word D_800AE590
    .word message_targets
    .word D_800AE4C8
.globl player_sub_speeds
player_sub_speeds:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE684, 0x6C
.globl player_sub_pitch_rates
player_sub_pitch_rates:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE6F0, 0x44
.globl player_sub_turn_rates
player_sub_turn_rates:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE734, 0x44
.globl player_sub_roll_rates
player_sub_roll_rates:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE778, 0x44
.globl player_sub_roll_angles
player_sub_roll_angles:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE7BC, 0x24
.globl sub_views
sub_views:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE7E0, 0x14
.globl D_800AE7F4
D_800AE7F4:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE7F4, 0xDC
.globl player_sub
player_sub:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE8D0, 0x4
.globl D_800AE8D4
D_800AE8D4:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE8D4, 0x4
.globl D_800AE8D8
D_800AE8D8:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE8D8, 0x8
.globl D_800AE8E0
D_800AE8E0:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE8E0, 0x4
.globl D_800AE8E4
D_800AE8E4:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE8E4, 0x2
.globl D_800AE8E6
D_800AE8E6:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE8E6, 0x2
.globl D_800AE8E8
D_800AE8E8:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE8E8, 0x4
.globl D_800AE8EC
D_800AE8EC:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE8EC, 0x4
.globl D_800AE8F0
D_800AE8F0:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE8F0, 0x4
.globl D_800AE8F4
D_800AE8F4:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE8F4, 0x4
.globl D_800AE8F8
D_800AE8F8:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE8F8, 0x4
.globl D_800AE8FC
D_800AE8FC:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE8FC, 0x2
.globl D_800AE8FE
D_800AE8FE:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE8FE, 0x2
.globl D_800AE900
D_800AE900:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE900, 0x4
.globl D_800AE904
D_800AE904:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE904, 0x2
.globl D_800AE906
D_800AE906:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE906, 0x2
.globl D_800AE908
D_800AE908:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE908, 0x4
.globl D_800AE90C
D_800AE90C:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE90C, 0x2
.globl D_800AE90E
D_800AE90E:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE90E, 0x2
.globl D_800AE910
D_800AE910:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE910, 0x4
.globl D_800AE914
D_800AE914:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE914, 0x2
.globl D_800AE916
D_800AE916:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE916, 0x2
.globl D_800AE918
D_800AE918:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE918, 0x4
.globl D_800AE91C
D_800AE91C:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE91C, 0x2
.globl D_800AE91E
D_800AE91E:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE91E, 0x2
.globl D_800AE920
D_800AE920:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE920, 0xC
.globl D_800AE92C
D_800AE92C:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE92C, 0x2
.globl D_800AE92E
D_800AE92E:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE92E, 0x6
.globl D_800AE934
D_800AE934:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE934, 0x2
.globl D_800AE936
D_800AE936:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE936, 0x2
.globl D_800AE938
D_800AE938:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE938, 0x4
.globl D_800AE93C
D_800AE93C:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE93C, 0x4
.globl D_800AE940
D_800AE940:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE940, 0x4
.globl D_800AE944
D_800AE944:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE944, 0x14
.globl D_800AE958
D_800AE958:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE958, 0x2
.globl D_800AE95A
D_800AE95A:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE95A, 0x2
.globl D_800AE95C
D_800AE95C:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE95C, 0x4
.globl D_800AE960
D_800AE960:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE960, 0x4
.globl D_800AE964
D_800AE964:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE964, 0x4
.globl D_800AE968
D_800AE968:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE968, 0x4
.globl D_800AE96C
D_800AE96C:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE96C, 0x4
.globl D_800AE970
D_800AE970:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE970, 0x4
.globl D_800AE974
D_800AE974:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE974, 0x4
.globl D_800AE978
D_800AE978:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE978, 0x4
.globl D_800AE97C
D_800AE97C:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE97C, 0x4
.globl D_800AE980
D_800AE980:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE980, 0x4
.globl D_800AE984
D_800AE984:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE984, 0x10
.globl torpedo_trail_colours
torpedo_trail_colours:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE994, 0x50
.globl torpedo_trail_shades
torpedo_trail_shades:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE9E4, 0x18
.globl torpedoes_missed
torpedoes_missed:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xE9FC, 0x4
.globl torpedo_start_side
torpedo_start_side:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xEA00, 0x4
.globl torpedo_start_up
torpedo_start_up:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xEA04, 0x4
.globl torpedo_trail_time
torpedo_trail_time:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xEA08, 0x4
.globl sonar_ring_active
sonar_ring_active:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xEA0C, 0x4
.globl sonar_range
sonar_range:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xEA10, 0x4
.globl sonar_ring_width
sonar_ring_width:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xEA14, 0x4
.globl sonar_ring_step
sonar_ring_step:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xEA18, 0x4
.globl sonar_ring_radius
sonar_ring_radius:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xEA1C, 0x4
.globl mine_points
mine_points:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xEA20, 0x30
.globl mine_faces
mine_faces:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xEA50, 0x20
.globl mine_colours
mine_colours:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xEA70, 0x20
.globl sub_model_place
sub_model_place:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xEA90, 0x2
.globl D_800AEA92
D_800AEA92:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xEA92, 0x2
.globl D_800AEA94
D_800AEA94:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xEA94, 0x4
.globl sub_model_turn
sub_model_turn:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xEA98, 0x2
.globl D_800AEA9A
D_800AEA9A:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xEA9A, 0x2
.globl D_800AEA9C
D_800AEA9C:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xEA9C, 0x4
.globl sub_models
sub_models:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xEAA0, 0x40
.globl sea_bed_line_colour
sea_bed_line_colour:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xEAE0, 0x4
.globl sea_bed_colours
sea_bed_colours:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xEAE4, 0x44
.globl sea_bed_triangles_used
sea_bed_triangles_used:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xEB28, 0x4
.globl sea_bed_lines_used
sea_bed_lines_used:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xEB2C, 0x4
.globl sub_sea_see_through
sub_sea_see_through:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0xEB30, 0x1DBC
.globl enemy_subs
enemy_subs:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0x108EC, 0x34
.globl D_800B0920
D_800B0920:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0x10920, 0x4
.globl D_800B0924
D_800B0924:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0x10924, 0x4
.globl D_800B0928
D_800B0928:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0x10928, 0x534
.globl sea_map
sea_map:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0x10E5C, 0x1000
.globl sub_stage
sub_stage:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0x11E5C, 0x4
.globl D_800B1E60
D_800B1E60:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0x11E60, 0x4
.globl D_800B1E64
D_800B1E64:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0x11E64, 0x4
.globl D_800B1E68
D_800B1E68:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0x11E68, 0x4
.globl D_800B1E6C
D_800B1E6C:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0x11E6C, 0x4
.globl D_800B1E70
D_800B1E70:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0x11E70, 0x4
.globl D_800B1E74
D_800B1E74:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0x11E74, 0x4
.globl D_800B1E78
D_800B1E78:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0x11E78, 0x4
.globl D_800B1E7C
D_800B1E7C:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0x11E7C, 0x4
.globl D_800B1E80
D_800B1E80:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0x11E80, 0x4
.globl D_800B1E84
D_800B1E84:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0x11E84, 0x4
.globl D_800B1E88
D_800B1E88:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0x11E88, 0x1C
.globl D_800B1EA4
D_800B1EA4:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0x11EA4, 0xC
.globl D_800B1EB0
D_800B1EB0:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0x11EB0, 0x7AC
.globl enemy_route_points
enemy_route_points:
    .incbin "orig/psx-jp/img/SUBMAR.BIN", 0x1265C, 0x7DC
