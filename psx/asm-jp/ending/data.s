# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data ending 800A346C opening_script
.section .data.opening_script, "aw", @progbits
.globl opening_script
opening_script:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x346C, 0x1714
.globl ending_script
ending_script:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x4B80, 0xB10
.globl order_is_new
order_is_new:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x5690, 0x4
.globl order_goes_on
order_goes_on:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x5694, 0x4
.globl script_files
script_files:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x5698, 0x18
.globl script_wait
script_wait:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x56B0, 0x4
.globl star_line
star_line:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x56B4, 0x18
.globl star_picture
star_picture:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x56CC, 0x4
.globl star_shift_depth
star_shift_depth:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x56D0, 0x4
.globl star_shift_across
star_shift_across:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x56D4, 0x4
.globl star_shift_down
star_shift_down:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x56D8, 0x4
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
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x5754, 0x8
.globl dark_tiles
dark_tiles:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x575C, 0x20
.globl dark_modes
dark_modes:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x577C, 0x68
.globl movie_buffer
movie_buffer:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x57E4, 0x4
.globl ending_script_next
ending_script_next:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x57E8, 0x4
.globl figures
figures:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x57EC, 0x2
.globl D_800A57EE
D_800A57EE:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x57EE, 0x2
.globl D_800A57F0
D_800A57F0:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x57F0, 0x2
.globl D_800A57F2
D_800A57F2:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x57F2, 0x2
.globl D_800A57F4
D_800A57F4:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x57F4, 0x4
.globl D_800A57F8
D_800A57F8:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x57F8, 0x4
.globl D_800A57FC
D_800A57FC:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x57FC, 0x1
.globl D_800A57FD
D_800A57FD:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x57FD, 0x1
.globl D_800A57FE
D_800A57FE:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x57FE, 0x2
.globl D_800A5800
D_800A5800:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x5800, 0x1
.globl D_800A5801
D_800A5801:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x5801, 0x1
.globl D_800A5802
D_800A5802:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x5802, 0x2
.globl D_800A5804
D_800A5804:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x5804, 0x1
.globl D_800A5805
D_800A5805:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x5805, 0x1
.globl D_800A5806
D_800A5806:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x5806, 0x42
.globl D_800A5848
D_800A5848:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x5848, 0x2
.globl D_800A584A
D_800A584A:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x584A, 0x2
.globl D_800A584C
D_800A584C:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x584C, 0x8
.globl D_800A5854
D_800A5854:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x5854, 0x4
.globl D_800A5858
D_800A5858:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x5858, 0x4
.globl D_800A585C
D_800A585C:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x585C, 0x8
.globl D_800A5864
D_800A5864:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x5864, 0x4
.globl D_800A5868
D_800A5868:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x5868, 0x4
.globl D_800A586C
D_800A586C:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x586C, 0x1080
.globl figures_task
figures_task:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x68EC, 0x10
.globl top_bars
top_bars:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x68FC, 0x4
.globl D_800A6900
D_800A6900:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x6900, 0x1
.globl D_800A6901
D_800A6901:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x6901, 0x1
.globl D_800A6902
D_800A6902:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x6902, 0x2
.globl D_800A6904
D_800A6904:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x6904, 0x2
.globl D_800A6906
D_800A6906:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x6906, 0x2
.globl D_800A6908
D_800A6908:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x6908, 0x2
.globl D_800A690A
D_800A690A:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x690A, 0x12
.globl bottom_bars
bottom_bars:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x691C, 0x4
.globl D_800A6920
D_800A6920:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x6920, 0x1
.globl D_800A6921
D_800A6921:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x6921, 0x1
.globl D_800A6922
D_800A6922:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x6922, 0x2
.globl D_800A6924
D_800A6924:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x6924, 0x2
.globl D_800A6926
D_800A6926:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x6926, 0x2
.globl D_800A6928
D_800A6928:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x6928, 0x2
.globl D_800A692A
D_800A692A:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x692A, 0x12
.globl star_view
star_view:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x693C, 0x8
.globl D_800A6944
D_800A6944:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x6944, 0x38
.globl D_800A697C
D_800A697C:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x697C, 0x2
.globl D_800A697E
D_800A697E:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x697E, 0x2
.globl D_800A6980
D_800A6980:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x6980, 0x8
.globl stars
stars:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x6988, 0x44
.globl D_800A69CC
D_800A69CC:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0x69CC, 0x4BBC
.globl star_lines
star_lines:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xB588, 0x4
.globl D_800AB58C
D_800AB58C:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xB58C, 0x1
.globl D_800AB58D
D_800AB58D:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xB58D, 0x1
.globl D_800AB58E
D_800AB58E:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xB58E, 0x6
.globl D_800AB594
D_800AB594:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xB594, 0x1
.globl D_800AB595
D_800AB595:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xB595, 0x1
.globl D_800AB596
D_800AB596:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xB596, 0x27F2
.globl star_view_upright
star_view_upright:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xDD88, 0x4
.globl D_800ADD8C
D_800ADD8C:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xDD8C, 0x4
.globl D_800ADD90
D_800ADD90:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xDD90, 0x8
.globl star_view_target
star_view_target:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xDD98, 0x2
.globl D_800ADD9A
D_800ADD9A:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xDD9A, 0x2
.globl D_800ADD9C
D_800ADD9C:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xDD9C, 0x4
.globl star_lists
star_lists:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xDDA0, 0x800
.globl draw_areas
draw_areas:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE5A0, 0x14
.globl D_800AE5B4
D_800AE5B4:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE5B4, 0x2
.globl D_800AE5B6
D_800AE5B6:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE5B6, 0x1
.globl D_800AE5B7
D_800AE5B7:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE5B7, 0x1
.globl D_800AE5B8
D_800AE5B8:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE5B8, 0x1
.globl D_800AE5B9
D_800AE5B9:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE5B9, 0x1
.globl D_800AE5BA
D_800AE5BA:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE5BA, 0x1
.globl D_800AE5BB
D_800AE5BB:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE5BB, 0x55
.globl D_800AE610
D_800AE610:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE610, 0x2
.globl D_800AE612
D_800AE612:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE612, 0x1
.globl D_800AE613
D_800AE613:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE613, 0x1
.globl D_800AE614
D_800AE614:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE614, 0x1
.globl D_800AE615
D_800AE615:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE615, 0x1
.globl D_800AE616
D_800AE616:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE616, 0x1
.globl D_800AE617
D_800AE617:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE617, 0x41
.globl display_areas
display_areas:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE658, 0x11
.globl D_800AE669
D_800AE669:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE669, 0x14
.globl D_800AE67D
D_800AE67D:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE67D, 0x3
.globl first_pad_up
first_pad_up:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE680, 0x4
.globl second_pad_up
second_pad_up:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE684, 0x4
.globl first_task
first_task:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE688, 0x4
.globl D_800AE68C
D_800AE68C:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE68C, 0x8
.globl D_800AE694
D_800AE694:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE694, 0x2
.globl D_800AE696
D_800AE696:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE696, 0x1
.globl D_800AE697
D_800AE697:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE697, 0x1
.globl last_task
last_task:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE698, 0x4
.globl D_800AE69C
D_800AE69C:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE69C, 0x8
.globl D_800AE6A4
D_800AE6A4:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE6A4, 0x2
.globl D_800AE6A6
D_800AE6A6:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE6A6, 0x1
.globl D_800AE6A7
D_800AE6A7:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE6A7, 0x1
.globl drawing_list
drawing_list:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE6A8, 0x4
.globl first_pad_pressed
first_pad_pressed:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE6AC, 0x4
.globl second_pad_pressed
second_pad_pressed:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE6B0, 0x4
.globl first_pad_held
first_pad_held:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE6B4, 0x4
.globl second_pad_held
second_pad_held:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE6B8, 0x4
.globl next_figure_packet
next_figure_packet:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE6BC, 0x4
.globl drawing_lists
drawing_lists:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE6C0, 0x8
.globl drawn_picture
drawn_picture:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE6C8, 0x4
.globl picture_time
picture_time:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE6CC, 0x4
.globl script_runs
script_runs:
    .incbin "orig/psx-jp/FIELD/ENDING.X", 0xE6D0, 0x4
