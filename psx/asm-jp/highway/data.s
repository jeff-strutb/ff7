# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data highway 800A0000 D_800A0000
.section .data.D_800A0000, "aw", @progbits
.globl D_800A0000
D_800A0000:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x0, 0x8
.globl D_800A0008
D_800A0008:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x8, 0x8
.globl D_800A0010
D_800A0010:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x10, 0x10
.globl D_800A0020
D_800A0020:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x20, 0x10
.globl D_800A0030
D_800A0030:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x30, 0x10
.globl D_800A0040
D_800A0040:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x40, 0x10
.globl D_800A0050
D_800A0050:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x50, 0x20

# @data highway 800B3BF8 chase_frame_lines
.section .data.chase_frame_lines, "aw", @progbits
.globl chase_frame_lines
chase_frame_lines:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x13BF8, 0x4

# @data highway 800B41C8 chase_camera_pos
.section .data.chase_camera_pos, "aw", @progbits
.globl chase_camera_pos
chase_camera_pos:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x141C8, 0x4
.globl D_800B41CC
D_800B41CC:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x141CC, 0x4
.globl D_800B41D0
D_800B41D0:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x141D0, 0x8
.globl chase_eye
chase_eye:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x141D8, 0x4
.globl D_800B41DC
D_800B41DC:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x141DC, 0x4
.globl D_800B41E0
D_800B41E0:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x141E0, 0x8
.globl chase_look_at
chase_look_at:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x141E8, 0x4
.globl D_800B41EC
D_800B41EC:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x141EC, 0x4
.globl D_800B41F0
D_800B41F0:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x141F0, 0x8
.globl fixed_camera_target
fixed_camera_target:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x141F8, 0x4
.globl D_800B41FC
D_800B41FC:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x141FC, 0x4
.globl D_800B4200
D_800B4200:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x14200, 0x8
.globl fixed_camera_eye
fixed_camera_eye:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x14208, 0x4
.globl D_800B420C
D_800B420C:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x1420C, 0x4
.globl D_800B4210
D_800B4210:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x14210, 0x8
.globl left_wall_order
left_wall_order:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x14218, 0x4
.globl right_wall_order
right_wall_order:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x1421C, 0x4
.globl chase_no_turn
chase_no_turn:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x14220, 0x8
.globl chase_no_move
chase_no_move:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x14228, 0x10
.globl chase_pictures_sector
chase_pictures_sector:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x14238, 0x4
.globl chase_pictures_size
chase_pictures_size:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x1423C, 0x4
.globl rider_models_sector
rider_models_sector:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x14240, 0x4
.globl rider_models_size
rider_models_size:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x14244, 0x4
.globl chase_last_file_sector
chase_last_file_sector:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x14248, 0x4
.globl chase_last_file_size
chase_last_file_size:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x1424C, 0x4
.globl chase_song
chase_song:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x14250, 0x4
.globl model_file_entries
model_file_entries:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x14254, 0x4
.globl model_file_plain
model_file_plain:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x14258, 0x4
.globl model_file_textured
model_file_textured:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x1425C, 0x4
.globl thing_files
thing_files:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x14260, 0x4
.globl D_800B4264
D_800B4264:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x14264, 0x4
.globl D_800B4268
D_800B4268:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x14268, 0x4
.globl D_800B426C
D_800B426C:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x1426C, 0x4
.globl D_800B4270
D_800B4270:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x14270, 0x4
.globl D_800B4274
D_800B4274:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x14274, 0x4
.globl D_800B4278
D_800B4278:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x14278, 0x4
.globl D_800B427C
D_800B427C:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x1427C, 0x4
.globl D_800B4280
D_800B4280:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x14280, 0x4
.globl D_800B4284
D_800B4284:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x14284, 0x4
.globl D_800B4288
D_800B4288:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x14288, 0x4
.globl story_course
story_course:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x1428C, 0x4
.globl story_road_patterns
story_road_patterns:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x14290, 0x4
.globl story_chase_events
story_chase_events:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x14294, 0x4
.globl D_800B4298
D_800B4298:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x14298, 0x4
.globl D_800B429C
D_800B429C:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x1429C, 0x4
.globl D_800B42A0
D_800B42A0:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x142A0, 0x4
.globl D_800B42A4
D_800B42A4:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x142A4, 0x4
.globl D_800B42A8
D_800B42A8:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x142A8, 0x4
.globl D_800B42AC
D_800B42AC:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x142AC, 0x4
.globl D_800B42B0
D_800B42B0:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x142B0, 0x4
.globl D_800B42B4
D_800B42B4:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x142B4, 0x4
.globl D_800B42B8
D_800B42B8:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x142B8, 0x4
.globl D_800B42BC
D_800B42BC:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x142BC, 0x4
.globl D_800B42C0
D_800B42C0:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x142C0, 0x4
.globl arcade_course
arcade_course:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x142C4, 0x4
.globl arcade_road_patterns
arcade_road_patterns:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x142C8, 0x4
.globl arcade_chase_events
arcade_chase_events:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x142CC, 0x4
.globl path_file_counts
path_file_counts:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x142D0, 0x4
.globl path_file_starts
path_file_starts:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x142D4, 0x4
.globl path_file_points
path_file_points:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x142D8, 0x14
.globl chase_picture_files
chase_picture_files:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x142EC, 0xD0
.globl chase_frame_parity
chase_frame_parity:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x143BC, 0x4
.globl model_ot
model_ot:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x143C0, 0x8
.globl sine_table
sine_table:
    .incbin "orig/psx-jp/img/HIGHWAY.BIN", 0x143C8, 0xB84
