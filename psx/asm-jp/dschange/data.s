# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data dschange 800A1580 disc_picture_files
.section .data.disc_picture_files, "aw", @progbits
.globl disc_picture_files
disc_picture_files:
    .incbin "orig/psx-jp/FIELD/DSCHANGE.X", 0x1580, 0x60
.globl disc_drawn_picture
disc_drawn_picture:
    .incbin "orig/psx-jp/FIELD/DSCHANGE.X", 0x15E0, 0x4
.globl disc_draw_areas
disc_draw_areas:
    .incbin "orig/psx-jp/FIELD/DSCHANGE.X", 0x15E4, 0x14
.globl D_800A15F8
D_800A15F8:
    .incbin "orig/psx-jp/FIELD/DSCHANGE.X", 0x15F8, 0x2
.globl D_800A15FA
D_800A15FA:
    .incbin "orig/psx-jp/FIELD/DSCHANGE.X", 0x15FA, 0x1
.globl D_800A15FB
D_800A15FB:
    .incbin "orig/psx-jp/FIELD/DSCHANGE.X", 0x15FB, 0x1
.globl D_800A15FC
D_800A15FC:
    .incbin "orig/psx-jp/FIELD/DSCHANGE.X", 0x15FC, 0x1
.globl D_800A15FD
D_800A15FD:
    .incbin "orig/psx-jp/FIELD/DSCHANGE.X", 0x15FD, 0x1
.globl D_800A15FE
D_800A15FE:
    .incbin "orig/psx-jp/FIELD/DSCHANGE.X", 0x15FE, 0x1
.globl D_800A15FF
D_800A15FF:
    .incbin "orig/psx-jp/FIELD/DSCHANGE.X", 0x15FF, 0x41
.globl D_800A1640
D_800A1640:
    .incbin "orig/psx-jp/FIELD/DSCHANGE.X", 0x1640, 0x14
.globl D_800A1654
D_800A1654:
    .incbin "orig/psx-jp/FIELD/DSCHANGE.X", 0x1654, 0x2
.globl D_800A1656
D_800A1656:
    .incbin "orig/psx-jp/FIELD/DSCHANGE.X", 0x1656, 0x1
.globl D_800A1657
D_800A1657:
    .incbin "orig/psx-jp/FIELD/DSCHANGE.X", 0x1657, 0x1
.globl D_800A1658
D_800A1658:
    .incbin "orig/psx-jp/FIELD/DSCHANGE.X", 0x1658, 0x1
.globl D_800A1659
D_800A1659:
    .incbin "orig/psx-jp/FIELD/DSCHANGE.X", 0x1659, 0x1
.globl D_800A165A
D_800A165A:
    .incbin "orig/psx-jp/FIELD/DSCHANGE.X", 0x165A, 0x1
.globl D_800A165B
D_800A165B:
    .incbin "orig/psx-jp/FIELD/DSCHANGE.X", 0x165B, 0x41
.globl disc_display_areas
disc_display_areas:
    .incbin "orig/psx-jp/FIELD/DSCHANGE.X", 0x169C, 0x10
.globl D_800A16AC
D_800A16AC:
    .incbin "orig/psx-jp/FIELD/DSCHANGE.X", 0x16AC, 0x1
.globl D_800A16AD
D_800A16AD:
    .incbin "orig/psx-jp/FIELD/DSCHANGE.X", 0x16AD, 0x3
.globl D_800A16B0
D_800A16B0:
    .incbin "orig/psx-jp/FIELD/DSCHANGE.X", 0x16B0, 0x10
.globl D_800A16C0
D_800A16C0:
    .incbin "orig/psx-jp/FIELD/DSCHANGE.X", 0x16C0, 0x1
.globl D_800A16C1
D_800A16C1:
    .incbin "orig/psx-jp/FIELD/DSCHANGE.X", 0x16C1, 0x3
.globl shown_display_area
shown_display_area:
    .incbin "orig/psx-jp/FIELD/DSCHANGE.X", 0x16C4, 0x4
.globl shown_draw_area
shown_draw_area:
    .incbin "orig/psx-jp/FIELD/DSCHANGE.X", 0x16C8, 0x4
.globl disc_first_pad_up
disc_first_pad_up:
    .incbin "orig/psx-jp/FIELD/DSCHANGE.X", 0x16CC, 0x4
.globl disc_second_pad_up
disc_second_pad_up:
    .incbin "orig/psx-jp/FIELD/DSCHANGE.X", 0x16D0, 0x4
.globl disc_first_pad_held
disc_first_pad_held:
    .incbin "orig/psx-jp/FIELD/DSCHANGE.X", 0x16D4, 0x4
.globl disc_second_pad_held
disc_second_pad_held:
    .incbin "orig/psx-jp/FIELD/DSCHANGE.X", 0x16D8, 0x4
.globl disc_first_pad_pressed
disc_first_pad_pressed:
    .incbin "orig/psx-jp/FIELD/DSCHANGE.X", 0x16DC, 0x4
.globl disc_second_pad_pressed
disc_second_pad_pressed:
    .incbin "orig/psx-jp/FIELD/DSCHANGE.X", 0x16E0, 0x4
.globl disc_dark_lists
disc_dark_lists:
    .incbin "orig/psx-jp/FIELD/DSCHANGE.X", 0x16E4, 0x8
.globl disc_dark_tiles
disc_dark_tiles:
    .incbin "orig/psx-jp/FIELD/DSCHANGE.X", 0x16EC, 0x20
.globl disc_dark_modes
disc_dark_modes:
    .incbin "orig/psx-jp/FIELD/DSCHANGE.X", 0x170C, 0x68
