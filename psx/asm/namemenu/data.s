# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data namemenu 801D0000 D_801D0000
.section .data.D_801D0000, "aw", @progbits
.globl D_801D0000
D_801D0000:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x0, 0x14

# @data namemenu 801D1E78 fade_grey
.section .data.fade_grey, "aw", @progbits
.globl fade_grey
fade_grey:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x1E78, 0x6F6C
.globl name_portraits
name_portraits:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x8DE4, 0x28
.globl cheat_names
cheat_names:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x8E0C, 0x60
.globl default_names
default_names:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x8E6C, 0x90
.globl name_menu_words
name_menu_words:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x8EFC, 0x28
.globl hiragana_letters
hiragana_letters:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x8F24, 0x5C
.globl katakana_letters
katakana_letters:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x8F80, 0x5C
.globl latin_letters
latin_letters:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x8FDC, 0x48
.globl name_menu_part
name_menu_part:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x9024, 0x4
.globl name_menu_signs
name_menu_signs:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x9028, 0x20
.globl name_menu_character
name_menu_character:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x9048, 0x4
.globl starting_records
starting_records:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x904C, 0x634
.globl cheat_magic_materia
cheat_magic_materia:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x9680, 0x54
.globl cheat_summon_materia
cheat_summon_materia:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x96D4, 0x40
.globl cheat_command_materia
cheat_command_materia:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x9714, 0x1C
.globl cheat_bahamut_materia
cheat_bahamut_materia:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x9730, 0x8
.globl name_menu_list
name_menu_list:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x9738, 0x4
.globl name_menu_lists
name_menu_lists:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x973C, 0x8
.globl name_menu_cursors
name_menu_cursors:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x9744, 0x2
.globl D_801D9746
D_801D9746:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x9746, 0x2
.globl D_801D9748
D_801D9748:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x9748, 0x2
.globl D_801D974A
D_801D974A:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x974A, 0x2
.globl D_801D974C
D_801D974C:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x974C, 0x2
.globl D_801D974E
D_801D974E:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x974E, 0x1
.globl D_801D974F
D_801D974F:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x974F, 0x1
.globl D_801D9750
D_801D9750:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x9750, 0x1
.globl D_801D9751
D_801D9751:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x9751, 0x1
.globl D_801D9752
D_801D9752:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x9752, 0x1
.globl D_801D9753
D_801D9753:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x9753, 0x1
.globl D_801D9754
D_801D9754:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x9754, 0x1
.globl D_801D9755
D_801D9755:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x9755, 0x1
.globl D_801D9756
D_801D9756:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x9756, 0x2
.globl D_801D9758
D_801D9758:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x9758, 0x2
.globl D_801D975A
D_801D975A:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x975A, 0x2
.globl D_801D975C
D_801D975C:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x975C, 0x2
.globl D_801D975E
D_801D975E:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x975E, 0x2
.globl D_801D9760
D_801D9760:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x9760, 0x1
.globl D_801D9761
D_801D9761:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x9761, 0x1
.globl D_801D9762
D_801D9762:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x9762, 0x1
.globl D_801D9763
D_801D9763:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x9763, 0x1
.globl D_801D9764
D_801D9764:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x9764, 0x1
.globl D_801D9765
D_801D9765:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x9765, 0x1
.globl D_801D9766
D_801D9766:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x9766, 0x1
.globl D_801D9767
D_801D9767:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x9767, 0x15
.globl typed_name
typed_name:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x977C, 0x1
.globl D_801D977D
D_801D977D:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x977D, 0x4
.globl D_801D9781
D_801D9781:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x9781, 0x1
.globl D_801D9782
D_801D9782:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x9782, 0x2
.globl D_801D9784
D_801D9784:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x9784, 0x1
.globl D_801D9785
D_801D9785:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x9785, 0x7
.globl typed_name_length
typed_name_length:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x978C, 0x4
.globl name_menu_draw_envs
name_menu_draw_envs:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x9790, 0xB8
.globl name_menu_display_envs
name_menu_display_envs:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x9848, 0x28
.globl name_menu_kept_palettes
name_menu_kept_palettes:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0x9870, 0x2800
.globl name_menu_picture
name_menu_picture:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0xC070, 0x4
.globl name_menu_state
name_menu_state:
    .incbin "orig/psx/MENU/NAMEMENU.MNU", 0xC074, 0x4
