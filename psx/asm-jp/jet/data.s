# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data jet 800A0000 D_800A0000
.section .data.D_800A0000, "aw", @progbits
.globl D_800A0000
D_800A0000:
    .incbin "orig/psx-jp/img/JET.BIN", 0x0, 0x8
.globl coaster_turn_order
coaster_turn_order:
    .incbin "orig/psx-jp/img/JET.BIN", 0x8, 0x8

# @data jet 800A0410 D_800A0410
.section .data.D_800A0410, "aw", @progbits
.globl D_800A0410
D_800A0410:
    .incbin "orig/psx-jp/img/JET.BIN", 0x410, 0x10
.globl D_800A0420
D_800A0420:
    .incbin "orig/psx-jp/img/JET.BIN", 0x420, 0x10
.globl D_800A0430
D_800A0430:
    .incbin "orig/psx-jp/img/JET.BIN", 0x430, 0x10
.globl D_800A0440
D_800A0440:
    .incbin "orig/psx-jp/img/JET.BIN", 0x440, 0x10

# @data jet 800A8310 coaster_files
.section .data.coaster_files, "aw", @progbits
.globl coaster_files
coaster_files:
    .incbin "orig/psx-jp/img/JET.BIN", 0x8310, 0x4
.globl D_800A8314
D_800A8314:
    .incbin "orig/psx-jp/img/JET.BIN", 0x8314, 0x4
.globl D_800A8318
D_800A8318:
    .incbin "orig/psx-jp/img/JET.BIN", 0x8318, 0x4
.globl D_800A831C
D_800A831C:
    .incbin "orig/psx-jp/img/JET.BIN", 0x831C, 0x4
.globl D_800A8320
D_800A8320:
    .incbin "orig/psx-jp/img/JET.BIN", 0x8320, 0x4
.globl D_800A8324
D_800A8324:
    .incbin "orig/psx-jp/img/JET.BIN", 0x8324, 0x4
.globl D_800A8328
D_800A8328:
    .incbin "orig/psx-jp/img/JET.BIN", 0x8328, 0x4
.globl D_800A832C
D_800A832C:
    .incbin "orig/psx-jp/img/JET.BIN", 0x832C, 0x4
.globl coaster_unread_volume
coaster_unread_volume:
    .incbin "orig/psx-jp/img/JET.BIN", 0x8330, 0x4
.globl coaster_second_unread_volume
coaster_second_unread_volume:
    .incbin "orig/psx-jp/img/JET.BIN", 0x8334, 0x4
.globl coaster_car_volume
coaster_car_volume:
    .incbin "orig/psx-jp/img/JET.BIN", 0x8338, 0x4
.globl coaster_beam_volume
coaster_beam_volume:
    .incbin "orig/psx-jp/img/JET.BIN", 0x833C, 0x44
.globl coaster_lean_matrix
coaster_lean_matrix:
    .incbin "orig/psx-jp/img/JET.BIN", 0x8380, 0x20
.globl coaster_lean
coaster_lean:
    .incbin "orig/psx-jp/img/JET.BIN", 0x83A0, 0x4
.globl D_800A83A4
D_800A83A4:
    .incbin "orig/psx-jp/img/JET.BIN", 0x83A4, 0x4
.globl coaster_camera
coaster_camera:
    .incbin "orig/psx-jp/img/JET.BIN", 0x83A8, 0x4
.globl D_800A83AC
D_800A83AC:
    .incbin "orig/psx-jp/img/JET.BIN", 0x83AC, 0x4
.globl D_800A83B0
D_800A83B0:
    .incbin "orig/psx-jp/img/JET.BIN", 0x83B0, 0x8
.globl coaster_car_place
coaster_car_place:
    .incbin "orig/psx-jp/img/JET.BIN", 0x83B8, 0x4
.globl D_800A83BC
D_800A83BC:
    .incbin "orig/psx-jp/img/JET.BIN", 0x83BC, 0x4
.globl D_800A83C0
D_800A83C0:
    .incbin "orig/psx-jp/img/JET.BIN", 0x83C0, 0x8
.globl coaster_start_place
coaster_start_place:
    .incbin "orig/psx-jp/img/JET.BIN", 0x83C8, 0x4
.globl D_800A83CC
D_800A83CC:
    .incbin "orig/psx-jp/img/JET.BIN", 0x83CC, 0x4
.globl D_800A83D0
D_800A83D0:
    .incbin "orig/psx-jp/img/JET.BIN", 0x83D0, 0x8
.globl coaster_test_point
coaster_test_point:
    .incbin "orig/psx-jp/img/JET.BIN", 0x83D8, 0x4
.globl D_800A83DC
D_800A83DC:
    .incbin "orig/psx-jp/img/JET.BIN", 0x83DC, 0x4
.globl D_800A83E0
D_800A83E0:
    .incbin "orig/psx-jp/img/JET.BIN", 0x83E0, 0x10
