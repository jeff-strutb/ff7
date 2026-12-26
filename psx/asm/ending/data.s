# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data ending 800A0000 D_800A0000
.section .data.D_800A0000, "aw", @progbits
.globl D_800A0000
D_800A0000:
    .incbin "orig/psx/FIELD/ENDING.X", 0x0, 0x18
.globl D_800A0018
D_800A0018:
    .incbin "orig/psx/FIELD/ENDING.X", 0x18, 0x18

# @data ending 800A3934 opening_script
.section .data.opening_script, "aw", @progbits
.globl opening_script
opening_script:
    .incbin "orig/psx/FIELD/ENDING.X", 0x3934, 0x1714
.globl ending_script
ending_script:
    .incbin "orig/psx/FIELD/ENDING.X", 0x5048, 0x1348
.globl order_is_new
order_is_new:
    .incbin "orig/psx/FIELD/ENDING.X", 0x6390, 0x4
.globl order_goes_on
order_goes_on:
    .incbin "orig/psx/FIELD/ENDING.X", 0x6394, 0x4
.globl script_files
script_files:
    .incbin "orig/psx/FIELD/ENDING.X", 0x6398, 0x18
.globl script_wait
script_wait:
    .incbin "orig/psx/FIELD/ENDING.X", 0x63B0, 0x4
.globl star_line
star_line:
    .incbin "orig/psx/FIELD/ENDING.X", 0x63B4, 0x18
.globl star_picture
star_picture:
    .incbin "orig/psx/FIELD/ENDING.X", 0x63CC, 0x4
.globl star_shift_depth
star_shift_depth:
    .incbin "orig/psx/FIELD/ENDING.X", 0x63D0, 0x4
.globl star_shift_across
star_shift_across:
    .incbin "orig/psx/FIELD/ENDING.X", 0x63D4, 0x4
.globl star_shift_down
star_shift_down:
    .incbin "orig/psx/FIELD/ENDING.X", 0x63D8, 0x4
.globl script_orders
script_orders:
    .word ScriptEnd
    .word ScriptReadFile
    .word ScriptReadPackedFile
    .word ScriptWaitForFile
    .word ScriptLoadPicture
    .word ScriptUnpackPicture
    .word ScriptStartMovie
    .word ScriptWaitForMovie
    .word ScriptSetScreen
    .word ScriptSwitchScreen
    .word ScriptWait
    .word ScriptStartStillFigures
    .word ScriptStopFigures
    .word ScriptShowFigure
    .word ScriptGoBack
    .word ScriptFadeFigure
    .word ScriptSetPictureTime
    .word ScriptStartRollingNames
    .word ScriptAddRollingName
    .word ScriptStop
    .word ScriptStartMovingFigures
    .word ScriptPlaceFigure
    .word ScriptRemoveFigure
    .word ScriptMoveFigure
    .word ScriptPlayMusic
    .word ScriptWaitForMovieStart
    .word ScriptSoundCommand
    .word ScriptWaitForMoviePicture
    .word ScriptStartStars
    .word ScriptRunStars
.globl dark_lists
dark_lists:
    .incbin "orig/psx/FIELD/ENDING.X", 0x6454, 0x8
.globl dark_tiles
dark_tiles:
    .incbin "orig/psx/FIELD/ENDING.X", 0x645C, 0x20
.globl dark_modes
dark_modes:
    .incbin "orig/psx/FIELD/ENDING.X", 0x647C, 0x68
.globl first_picture_lists
first_picture_lists:
    .incbin "orig/psx/FIELD/ENDING.X", 0x64E4, 0x8
.globl first_picture_modes
first_picture_modes:
    .incbin "orig/psx/FIELD/ENDING.X", 0x64EC, 0x18
.globl first_picture_tiles
first_picture_tiles:
    .incbin "orig/psx/FIELD/ENDING.X", 0x6504, 0x20
.globl movie_buffer
movie_buffer:
    .incbin "orig/psx/FIELD/ENDING.X", 0x6524, 0x4
.globl ending_script_next
ending_script_next:
    .incbin "orig/psx/FIELD/ENDING.X", 0x6528, 0x4
.globl figures
figures:
    .incbin "orig/psx/FIELD/ENDING.X", 0x652C, 0x2
.globl D_800A652E
D_800A652E:
    .incbin "orig/psx/FIELD/ENDING.X", 0x652E, 0x2
.globl D_800A6530
D_800A6530:
    .incbin "orig/psx/FIELD/ENDING.X", 0x6530, 0x2
.globl D_800A6532
D_800A6532:
    .incbin "orig/psx/FIELD/ENDING.X", 0x6532, 0x2
.globl D_800A6534
D_800A6534:
    .incbin "orig/psx/FIELD/ENDING.X", 0x6534, 0x4
.globl D_800A6538
D_800A6538:
    .incbin "orig/psx/FIELD/ENDING.X", 0x6538, 0x4
.globl D_800A653C
D_800A653C:
    .incbin "orig/psx/FIELD/ENDING.X", 0x653C, 0x1
.globl D_800A653D
D_800A653D:
    .incbin "orig/psx/FIELD/ENDING.X", 0x653D, 0x1
.globl D_800A653E
D_800A653E:
    .incbin "orig/psx/FIELD/ENDING.X", 0x653E, 0x2
.globl D_800A6540
D_800A6540:
    .incbin "orig/psx/FIELD/ENDING.X", 0x6540, 0x1
.globl D_800A6541
D_800A6541:
    .incbin "orig/psx/FIELD/ENDING.X", 0x6541, 0x1
.globl D_800A6542
D_800A6542:
    .incbin "orig/psx/FIELD/ENDING.X", 0x6542, 0x2
.globl D_800A6544
D_800A6544:
    .incbin "orig/psx/FIELD/ENDING.X", 0x6544, 0x1
.globl D_800A6545
D_800A6545:
    .incbin "orig/psx/FIELD/ENDING.X", 0x6545, 0x1
.globl D_800A6546
D_800A6546:
    .incbin "orig/psx/FIELD/ENDING.X", 0x6546, 0x42
.globl D_800A6588
D_800A6588:
    .incbin "orig/psx/FIELD/ENDING.X", 0x6588, 0x2
.globl D_800A658A
D_800A658A:
    .incbin "orig/psx/FIELD/ENDING.X", 0x658A, 0x2
.globl D_800A658C
D_800A658C:
    .incbin "orig/psx/FIELD/ENDING.X", 0x658C, 0x8
.globl D_800A6594
D_800A6594:
    .incbin "orig/psx/FIELD/ENDING.X", 0x6594, 0x4
.globl D_800A6598
D_800A6598:
    .incbin "orig/psx/FIELD/ENDING.X", 0x6598, 0x4
.globl D_800A659C
D_800A659C:
    .incbin "orig/psx/FIELD/ENDING.X", 0x659C, 0x8
.globl D_800A65A4
D_800A65A4:
    .incbin "orig/psx/FIELD/ENDING.X", 0x65A4, 0x4
.globl D_800A65A8
D_800A65A8:
    .incbin "orig/psx/FIELD/ENDING.X", 0x65A8, 0x4
.globl D_800A65AC
D_800A65AC:
    .incbin "orig/psx/FIELD/ENDING.X", 0x65AC, 0x1080
.globl figures_task
figures_task:
    .incbin "orig/psx/FIELD/ENDING.X", 0x762C, 0x10
.globl top_bars
top_bars:
    .incbin "orig/psx/FIELD/ENDING.X", 0x763C, 0x4
.globl D_800A7640
D_800A7640:
    .incbin "orig/psx/FIELD/ENDING.X", 0x7640, 0x1
.globl D_800A7641
D_800A7641:
    .incbin "orig/psx/FIELD/ENDING.X", 0x7641, 0x1
.globl D_800A7642
D_800A7642:
    .incbin "orig/psx/FIELD/ENDING.X", 0x7642, 0x2
.globl D_800A7644
D_800A7644:
    .incbin "orig/psx/FIELD/ENDING.X", 0x7644, 0x2
.globl D_800A7646
D_800A7646:
    .incbin "orig/psx/FIELD/ENDING.X", 0x7646, 0x2
.globl D_800A7648
D_800A7648:
    .incbin "orig/psx/FIELD/ENDING.X", 0x7648, 0x2
.globl D_800A764A
D_800A764A:
    .incbin "orig/psx/FIELD/ENDING.X", 0x764A, 0x12
.globl bottom_bars
bottom_bars:
    .incbin "orig/psx/FIELD/ENDING.X", 0x765C, 0x4
.globl D_800A7660
D_800A7660:
    .incbin "orig/psx/FIELD/ENDING.X", 0x7660, 0x1
.globl D_800A7661
D_800A7661:
    .incbin "orig/psx/FIELD/ENDING.X", 0x7661, 0x1
.globl D_800A7662
D_800A7662:
    .incbin "orig/psx/FIELD/ENDING.X", 0x7662, 0x2
.globl D_800A7664
D_800A7664:
    .incbin "orig/psx/FIELD/ENDING.X", 0x7664, 0x2
.globl D_800A7666
D_800A7666:
    .incbin "orig/psx/FIELD/ENDING.X", 0x7666, 0x2
.globl D_800A7668
D_800A7668:
    .incbin "orig/psx/FIELD/ENDING.X", 0x7668, 0x2
.globl D_800A766A
D_800A766A:
    .incbin "orig/psx/FIELD/ENDING.X", 0x766A, 0x12
.globl star_view
star_view:
    .incbin "orig/psx/FIELD/ENDING.X", 0x767C, 0x8
.globl D_800A7684
D_800A7684:
    .incbin "orig/psx/FIELD/ENDING.X", 0x7684, 0x38
.globl D_800A76BC
D_800A76BC:
    .incbin "orig/psx/FIELD/ENDING.X", 0x76BC, 0x2
.globl D_800A76BE
D_800A76BE:
    .incbin "orig/psx/FIELD/ENDING.X", 0x76BE, 0x2
.globl D_800A76C0
D_800A76C0:
    .incbin "orig/psx/FIELD/ENDING.X", 0x76C0, 0x8
.globl stars
stars:
    .incbin "orig/psx/FIELD/ENDING.X", 0x76C8, 0x44
.globl D_800A770C
D_800A770C:
    .incbin "orig/psx/FIELD/ENDING.X", 0x770C, 0x4BBC
.globl star_lines
star_lines:
    .incbin "orig/psx/FIELD/ENDING.X", 0xC2C8, 0x4
.globl D_800AC2CC
D_800AC2CC:
    .incbin "orig/psx/FIELD/ENDING.X", 0xC2CC, 0x1
.globl D_800AC2CD
D_800AC2CD:
    .incbin "orig/psx/FIELD/ENDING.X", 0xC2CD, 0x1
.globl D_800AC2CE
D_800AC2CE:
    .incbin "orig/psx/FIELD/ENDING.X", 0xC2CE, 0x6
.globl D_800AC2D4
D_800AC2D4:
    .incbin "orig/psx/FIELD/ENDING.X", 0xC2D4, 0x1
.globl D_800AC2D5
D_800AC2D5:
    .incbin "orig/psx/FIELD/ENDING.X", 0xC2D5, 0x1
.globl D_800AC2D6
D_800AC2D6:
    .incbin "orig/psx/FIELD/ENDING.X", 0xC2D6, 0x27F2
.globl star_view_upright
star_view_upright:
    .incbin "orig/psx/FIELD/ENDING.X", 0xEAC8, 0x4
.globl D_800AEACC
D_800AEACC:
    .incbin "orig/psx/FIELD/ENDING.X", 0xEACC, 0x4
.globl D_800AEAD0
D_800AEAD0:
    .incbin "orig/psx/FIELD/ENDING.X", 0xEAD0, 0x8
.globl star_view_target
star_view_target:
    .incbin "orig/psx/FIELD/ENDING.X", 0xEAD8, 0x2
.globl D_800AEADA
D_800AEADA:
    .incbin "orig/psx/FIELD/ENDING.X", 0xEADA, 0x2
.globl D_800AEADC
D_800AEADC:
    .incbin "orig/psx/FIELD/ENDING.X", 0xEADC, 0x4
.globl star_lists
star_lists:
    .incbin "orig/psx/FIELD/ENDING.X", 0xEAE0, 0x800
.globl draw_areas
draw_areas:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF2E0, 0x14
.globl D_800AF2F4
D_800AF2F4:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF2F4, 0x2
.globl D_800AF2F6
D_800AF2F6:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF2F6, 0x1
.globl D_800AF2F7
D_800AF2F7:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF2F7, 0x1
.globl D_800AF2F8
D_800AF2F8:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF2F8, 0x1
.globl D_800AF2F9
D_800AF2F9:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF2F9, 0x1
.globl D_800AF2FA
D_800AF2FA:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF2FA, 0x1
.globl D_800AF2FB
D_800AF2FB:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF2FB, 0x55
.globl D_800AF350
D_800AF350:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF350, 0x2
.globl D_800AF352
D_800AF352:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF352, 0x1
.globl D_800AF353
D_800AF353:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF353, 0x1
.globl D_800AF354
D_800AF354:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF354, 0x1
.globl D_800AF355
D_800AF355:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF355, 0x1
.globl D_800AF356
D_800AF356:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF356, 0x1
.globl D_800AF357
D_800AF357:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF357, 0x41
.globl display_areas
display_areas:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF398, 0x11
.globl D_800AF3A9
D_800AF3A9:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF3A9, 0x14
.globl D_800AF3BD
D_800AF3BD:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF3BD, 0x3
.globl first_pad_up
first_pad_up:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF3C0, 0x4
.globl second_pad_up
second_pad_up:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF3C4, 0x4
.globl first_task
first_task:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF3C8, 0x4
.globl D_800AF3CC
D_800AF3CC:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF3CC, 0x8
.globl D_800AF3D4
D_800AF3D4:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF3D4, 0x2
.globl D_800AF3D6
D_800AF3D6:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF3D6, 0x1
.globl D_800AF3D7
D_800AF3D7:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF3D7, 0x1
.globl last_task
last_task:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF3D8, 0x4
.globl D_800AF3DC
D_800AF3DC:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF3DC, 0x8
.globl D_800AF3E4
D_800AF3E4:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF3E4, 0x2
.globl D_800AF3E6
D_800AF3E6:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF3E6, 0x1
.globl D_800AF3E7
D_800AF3E7:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF3E7, 0x1
.globl drawing_list
drawing_list:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF3E8, 0x4
.globl first_pad_pressed
first_pad_pressed:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF3EC, 0x4
.globl second_pad_pressed
second_pad_pressed:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF3F0, 0x4
.globl first_pad_held
first_pad_held:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF3F4, 0x4
.globl second_pad_held
second_pad_held:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF3F8, 0x4
.globl next_figure_packet
next_figure_packet:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF3FC, 0x4
.globl drawing_lists
drawing_lists:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF400, 0x8
.globl drawn_picture
drawn_picture:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF408, 0x4
.globl picture_time
picture_time:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF40C, 0x4
.globl script_runs
script_runs:
    .incbin "orig/psx/FIELD/ENDING.X", 0xF410, 0x4
