# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_deadsef 801B3958 D_801B3958
.section .data.D_801B3958, "aw", @progbits
.globl D_801B3958
D_801B3958:
    .incbin "orig/psx-jp/MAGIC/DEADSEF.BIN", 0x3958, 0x960
.globl dead_sephiroth_scene_matrix
dead_sephiroth_scene_matrix:
    .incbin "orig/psx-jp/MAGIC/DEADSEF.BIN", 0x42B8, 0x14
.globl D_801B42CC
D_801B42CC:
    .incbin "orig/psx-jp/MAGIC/DEADSEF.BIN", 0x42CC, 0x4
.globl D_801B42D0
D_801B42D0:
    .incbin "orig/psx-jp/MAGIC/DEADSEF.BIN", 0x42D0, 0x4
.globl D_801B42D4
D_801B42D4:
    .incbin "orig/psx-jp/MAGIC/DEADSEF.BIN", 0x42D4, 0x4
.globl dead_sephiroth_face_corners
dead_sephiroth_face_corners:
    .incbin "orig/psx-jp/MAGIC/DEADSEF.BIN", 0x42D8, 0x4
.globl dead_sephiroth_camera_script
dead_sephiroth_camera_script:
    .incbin "orig/psx-jp/MAGIC/DEADSEF.BIN", 0x42DC, 0x38
.globl dead_sephiroth_cut_work
dead_sephiroth_cut_work:
    .incbin "orig/psx-jp/MAGIC/DEADSEF.BIN", 0x4314, 0x4
.globl dead_sephiroth_move_work
dead_sephiroth_move_work:
    .incbin "orig/psx-jp/MAGIC/DEADSEF.BIN", 0x4318, 0x4
.globl dead_sephiroth_body_matrix
dead_sephiroth_body_matrix:
    .incbin "orig/psx-jp/MAGIC/DEADSEF.BIN", 0x431C, 0x1C
.globl D_801B4338
D_801B4338:
    .incbin "orig/psx-jp/MAGIC/DEADSEF.BIN", 0x4338, 0x4
.globl dead_sephiroth_part_request
dead_sephiroth_part_request:
    .incbin "orig/psx-jp/MAGIC/DEADSEF.BIN", 0x433C, 0x10
.globl dead_sephiroth_body_view
dead_sephiroth_body_view:
    .incbin "orig/psx-jp/MAGIC/DEADSEF.BIN", 0x434C, 0x4
.globl dead_sephiroth_flash_frames
dead_sephiroth_flash_frames:
    .incbin "orig/psx-jp/MAGIC/DEADSEF.BIN", 0x4350, 0x2E
.globl D_801B437E
D_801B437E:
    .incbin "orig/psx-jp/MAGIC/DEADSEF.BIN", 0x437E, 0x6
.globl dead_sephiroth_ray_view
dead_sephiroth_ray_view:
    .incbin "orig/psx-jp/MAGIC/DEADSEF.BIN", 0x4384, 0x20
.globl dead_sephiroth_ray_shape
dead_sephiroth_ray_shape:
    .incbin "orig/psx-jp/MAGIC/DEADSEF.BIN", 0x43A4, 0x18
.globl D_801B43BC
D_801B43BC:
    .incbin "orig/psx-jp/MAGIC/DEADSEF.BIN", 0x43BC, 0x8
.globl dead_sephiroth_ray_work
dead_sephiroth_ray_work:
    .incbin "orig/psx-jp/MAGIC/DEADSEF.BIN", 0x43C4, 0x4
.globl dead_sephiroth_ray_count
dead_sephiroth_ray_count:
    .incbin "orig/psx-jp/MAGIC/DEADSEF.BIN", 0x43C8, 0x4
.globl dead_sephiroth_glint_request
dead_sephiroth_glint_request:
    .incbin "orig/psx-jp/MAGIC/DEADSEF.BIN", 0x43CC, 0x10
.globl dead_sephiroth_glint_count
dead_sephiroth_glint_count:
    .incbin "orig/psx-jp/MAGIC/DEADSEF.BIN", 0x43DC, 0x4
