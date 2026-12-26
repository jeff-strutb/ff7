# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data namemenu 801D0000 D_801D0000
.section .data.D_801D0000, "aw", @progbits
.globl D_801D0000
D_801D0000:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x0, 0x18

# @data namemenu 801D1E40 fade_grey
.section .data.fade_grey, "aw", @progbits
.globl fade_grey
fade_grey:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x1E40, 0x6F6C
.globl name_portraits
name_portraits:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x8DAC, 0x28
.globl cheat_names
cheat_names:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x8DD4, 0x60
.globl default_names
default_names:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x8E34, 0x78
.globl name_menu_words
name_menu_words:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x8EAC, 0x40
.globl hiragana_letters
hiragana_letters:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x8EEC, 0x5C
.globl katakana_letters
katakana_letters:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x8F48, 0x5C
.globl latin_letters
latin_letters:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x8FA4, 0x34
.globl name_menu_part
name_menu_part:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x8FD8, 0x4
.globl name_menu_signs
name_menu_signs:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x8FDC, 0x4
.globl name_menu_word_lines
name_menu_word_lines:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x8FE0, 0x1C
.globl name_menu_character
name_menu_character:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x8FFC, 0x4
.globl starting_records
starting_records:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x9000, 0x634
.globl cheat_magic_materia
cheat_magic_materia:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x9634, 0x54
.globl cheat_summon_materia
cheat_summon_materia:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x9688, 0x40
.globl cheat_command_materia
cheat_command_materia:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x96C8, 0x1C
.globl cheat_bahamut_materia
cheat_bahamut_materia:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x96E4, 0x8
.globl name_menu_list
name_menu_list:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x96EC, 0x4
.globl name_menu_lists
name_menu_lists:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x96F0, 0x8
.globl name_menu_cursors
name_menu_cursors:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x96F8, 0x2
.globl D_801D96FA
D_801D96FA:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x96FA, 0x2
.globl D_801D96FC
D_801D96FC:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x96FC, 0x2
.globl D_801D96FE
D_801D96FE:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x96FE, 0x2
.globl D_801D9700
D_801D9700:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x9700, 0x2
.globl D_801D9702
D_801D9702:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x9702, 0x1
.globl D_801D9703
D_801D9703:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x9703, 0x1
.globl D_801D9704
D_801D9704:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x9704, 0x1
.globl D_801D9705
D_801D9705:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x9705, 0x1
.globl D_801D9706
D_801D9706:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x9706, 0x1
.globl D_801D9707
D_801D9707:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x9707, 0x1
.globl D_801D9708
D_801D9708:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x9708, 0x1
.globl D_801D9709
D_801D9709:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x9709, 0x1
.globl D_801D970A
D_801D970A:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x970A, 0x2
.globl D_801D970C
D_801D970C:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x970C, 0x2
.globl D_801D970E
D_801D970E:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x970E, 0x2
.globl D_801D9710
D_801D9710:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x9710, 0x2
.globl D_801D9712
D_801D9712:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x9712, 0x2
.globl D_801D9714
D_801D9714:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x9714, 0x1
.globl D_801D9715
D_801D9715:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x9715, 0x1
.globl D_801D9716
D_801D9716:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x9716, 0x1
.globl D_801D9717
D_801D9717:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x9717, 0x1
.globl D_801D9718
D_801D9718:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x9718, 0x1
.globl D_801D9719
D_801D9719:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x9719, 0x1
.globl D_801D971A
D_801D971A:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x971A, 0x1
.globl D_801D971B
D_801D971B:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x971B, 0x15
.globl typed_name
typed_name:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x9730, 0x1
.globl D_801D9731
D_801D9731:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x9731, 0x4
.globl D_801D9735
D_801D9735:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x9735, 0x1
.globl D_801D9736
D_801D9736:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x9736, 0xA
.globl typed_name_length
typed_name_length:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x9740, 0x4
.globl name_menu_draw_envs
name_menu_draw_envs:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x9744, 0xB8
.globl name_menu_display_envs
name_menu_display_envs:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x97FC, 0x28
.globl name_menu_kept_palettes
name_menu_kept_palettes:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0x9824, 0x2800
.globl name_menu_picture
name_menu_picture:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0xC024, 0x4
.globl name_menu_state
name_menu_state:
    .incbin "orig/psx-jp/MENU/NAMEMENU.MNU", 0xC028, 0x4
