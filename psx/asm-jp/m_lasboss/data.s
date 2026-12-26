# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_lasboss 801B2B88 lasboss1_textures
.section .data.lasboss1_textures, "aw", @progbits
.globl lasboss1_textures
lasboss1_textures:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x2B88, 0x23128
.globl lasboss1_bolt_frames
lasboss1_bolt_frames:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x25CB0, 0x1F8
.globl lasboss1_hit_picture_count
lasboss1_hit_picture_count:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x25EA8, 0x258
.globl D_801D6100
D_801D6100:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x26100, 0x254
.globl D_801D6354
D_801D6354:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x26354, 0x6E8
.globl lasboss1_ring_width
lasboss1_ring_width:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x26A3C, 0x4
.globl lasboss1_camera_script
lasboss1_camera_script:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x26A40, 0x70
.globl lasboss1_packet_buffers
lasboss1_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x26AB0, 0x4
    .word lasboss1_textures
.globl lasboss1_orb_spark_request
lasboss1_orb_spark_request:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x26AB8, 0x14
.globl D_801D6ACC
D_801D6ACC:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x26ACC, 0xC
.globl D_801D6AD8
D_801D6AD8:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x26AD8, 0x4
.globl lasboss1_orb_request
lasboss1_orb_request:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x26ADC, 0x10
.globl lasboss1_orb_spark_step
lasboss1_orb_spark_step:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x26AEC, 0x10
.globl D_801D6AFC
D_801D6AFC:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x26AFC, 0xC
.globl D_801D6B08
D_801D6B08:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x26B08, 0x4
.globl lasboss1_shell_scale
lasboss1_shell_scale:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x26B0C, 0x10
.globl lasboss1_shell_request
lasboss1_shell_request:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x26B1C, 0x14
.globl D_801D6B30
D_801D6B30:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x26B30, 0xC
.globl lasboss1_beam_turn
lasboss1_beam_turn:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x26B3C, 0x8
.globl lasboss1_beam_request
lasboss1_beam_request:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x26B44, 0x10
.globl lasboss1_ring_turn
lasboss1_ring_turn:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x26B54, 0x8
.globl lasboss1_ring_request
lasboss1_ring_request:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x26B5C, 0x10
.globl lasboss1_camera_shake
lasboss1_camera_shake:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x26B6C, 0x4
.globl lasboss1_space_turn
lasboss1_space_turn:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x26B70, 0x8
.globl lasboss1_camera_eye
lasboss1_camera_eye:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x26B78, 0x2
.globl D_801D6B7A
D_801D6B7A:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x26B7A, 0xA
.globl D_801D6B84
D_801D6B84:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x26B84, 0x2
.globl D_801D6B86
D_801D6B86:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x26B86, 0x2
.globl D_801D6B88
D_801D6B88:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x26B88, 0x1C
.globl lasboss1_camera_look_at
lasboss1_camera_look_at:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x26BA4, 0x2
.globl D_801D6BA6
D_801D6BA6:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x26BA6, 0xA
.globl D_801D6BB0
D_801D6BB0:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x26BB0, 0x2
.globl D_801D6BB2
D_801D6BB2:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x26BB2, 0x2
.globl D_801D6BB4
D_801D6BB4:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x26BB4, 0x1C
.globl lasboss1_camera_point
lasboss1_camera_point:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x26BD0, 0x4
.globl lasboss1_camera_other_point
lasboss1_camera_other_point:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x26BD4, 0x10004
.globl lasboss1_next_packet
lasboss1_next_packet:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x36BD8, 0x4
.globl lasboss1_targets
lasboss1_targets:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x36BDC, 0x4
.globl lasboss1_target_middle
lasboss1_target_middle:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x36BE0, 0x1C
.globl D_801E6BFC
D_801E6BFC:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x36BFC, 0x4
.globl D_801E6C00
D_801E6C00:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x36C00, 0x4
.globl D_801E6C04
D_801E6C04:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x36C04, 0x2
.globl camera_script_variables
camera_script_variables:
    .incbin "orig/psx-jp/MAGIC/LASBOSS.BIN", 0x36C06, 0x16
