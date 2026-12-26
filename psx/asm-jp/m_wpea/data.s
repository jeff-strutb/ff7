# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_wpea 801B1438 guard_stick_model
.section .data.guard_stick_model, "aw", @progbits
.globl guard_stick_model
guard_stick_model:
    .incbin "orig/psx-jp/MAGIC/WPEA.BIN", 0x1438, 0x5C4
.globl mythril_rod_model
mythril_rod_model:
    .incbin "orig/psx-jp/MAGIC/WPEA.BIN", 0x19FC, 0x914
.globl full_metal_staff_model
full_metal_staff_model:
    .incbin "orig/psx-jp/MAGIC/WPEA.BIN", 0x2310, 0x764
.globl striking_staff_model
striking_staff_model:
    .incbin "orig/psx-jp/MAGIC/WPEA.BIN", 0x2A74, 0x894
.globl prism_staff_model
prism_staff_model:
    .incbin "orig/psx-jp/MAGIC/WPEA.BIN", 0x3308, 0x8FC
.globl aurora_rod_model
aurora_rod_model:
    .incbin "orig/psx-jp/MAGIC/WPEA.BIN", 0x3C04, 0x854
.globl wizard_staff_model
wizard_staff_model:
    .incbin "orig/psx-jp/MAGIC/WPEA.BIN", 0x4458, 0x9C4
.globl wizer_staff_model
wizer_staff_model:
    .incbin "orig/psx-jp/MAGIC/WPEA.BIN", 0x4E1C, 0xAB0
.globl fairy_tale_model
fairy_tale_model:
    .incbin "orig/psx-jp/MAGIC/WPEA.BIN", 0x58CC, 0xA44
.globl umbrella_model
umbrella_model:
    .incbin "orig/psx-jp/MAGIC/WPEA.BIN", 0x6310, 0xA7C
.globl princess_guard_model
princess_guard_model:
    .incbin "orig/psx-jp/MAGIC/WPEA.BIN", 0x6D8C, 0xB34
.globl aerith_model_axis
aerith_model_axis:
    .incbin "orig/psx-jp/MAGIC/WPEA.BIN", 0x78C0, 0x10
.globl aerith_first_packet_buffer
aerith_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/WPEA.BIN", 0x78D0, 0xC000
.globl aerith_second_packet_buffer
aerith_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/WPEA.BIN", 0x138D0, 0xC000
.globl aerith_packet_pointer
aerith_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/WPEA.BIN", 0x1F8D0, 0x4
.globl aerith_packet_task
aerith_packet_task:
    .incbin "orig/psx-jp/MAGIC/WPEA.BIN", 0x1F8D4, 0x4
.globl aerith_throw_target_mask
aerith_throw_target_mask:
    .incbin "orig/psx-jp/MAGIC/WPEA.BIN", 0x1F8D8, 0x4
.globl aerith_throw_target
aerith_throw_target:
    .incbin "orig/psx-jp/MAGIC/WPEA.BIN", 0x1F8DC, 0x4
.globl aerith_throw_thrower
aerith_throw_thrower:
    .incbin "orig/psx-jp/MAGIC/WPEA.BIN", 0x1F8E0, 0x4
.globl aerith_throw_target_place
aerith_throw_target_place:
    .incbin "orig/psx-jp/MAGIC/WPEA.BIN", 0x1F8E4, 0x2
.globl D_801CF8E6
D_801CF8E6:
    .incbin "orig/psx-jp/MAGIC/WPEA.BIN", 0x1F8E6, 0x2
.globl D_801CF8E8
D_801CF8E8:
    .incbin "orig/psx-jp/MAGIC/WPEA.BIN", 0x1F8E8, 0x4
.globl aerith_throw_start_place
aerith_throw_start_place:
    .incbin "orig/psx-jp/MAGIC/WPEA.BIN", 0x1F8EC, 0x2
.globl D_801CF8EE
D_801CF8EE:
    .incbin "orig/psx-jp/MAGIC/WPEA.BIN", 0x1F8EE, 0x2
.globl D_801CF8F0
D_801CF8F0:
    .incbin "orig/psx-jp/MAGIC/WPEA.BIN", 0x1F8F0, 0x2
.globl D_801CF8F2
D_801CF8F2:
    .incbin "orig/psx-jp/MAGIC/WPEA.BIN", 0x1F8F2, 0x2
.globl aerith_throw_facing
aerith_throw_facing:
    .incbin "orig/psx-jp/MAGIC/WPEA.BIN", 0x1F8F4, 0x10
.globl aerith_throw_direction
aerith_throw_direction:
    .incbin "orig/psx-jp/MAGIC/WPEA.BIN", 0x1F904, 0x4
.globl D_801CF908
D_801CF908:
    .incbin "orig/psx-jp/MAGIC/WPEA.BIN", 0x1F908, 0x4
.globl D_801CF90C
D_801CF90C:
    .incbin "orig/psx-jp/MAGIC/WPEA.BIN", 0x1F90C, 0x8
.globl aerith_throw_model
aerith_throw_model:
    .incbin "orig/psx-jp/MAGIC/WPEA.BIN", 0x1F914, 0x4
.globl aerith_throw_motion
aerith_throw_motion:
    .incbin "orig/psx-jp/MAGIC/WPEA.BIN", 0x1F918, 0x4
