# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_wpba 801B158C gatling_gun_model
.section .data.gatling_gun_model, "aw", @progbits
.globl gatling_gun_model
gatling_gun_model:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0x158C, 0xC30
.globl assault_gun_model
assault_gun_model:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0x21BC, 0xA1C
.globl atomic_scissors_model
atomic_scissors_model:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0x2BD8, 0xB14
.globl heavy_vulcan_model
heavy_vulcan_model:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0x36EC, 0x904
.globl chainsaw_model
chainsaw_model:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0x3FF0, 0xB64
.globl microlaser_model
microlaser_model:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0x4B54, 0xBBC
.globl am_cannon_model
am_cannon_model:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0x5710, 0xD34
.globl w_machine_gun_model
w_machine_gun_model:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0x6444, 0xA44
.globl drill_arm_model
drill_arm_model:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0x6E88, 0xA24
.globl solid_bazooka_model
solid_bazooka_model:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0x78AC, 0x9D4
.globl rocket_punch_model
rocket_punch_model:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0x8280, 0x884
.globl enemy_launcher_model
enemy_launcher_model:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0x8B04, 0xA3C
.globl pile_banger_model
pile_banger_model:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0x9540, 0x954
.globl max_ray_model
max_ray_model:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0x9E94, 0xB0C
.globl missing_score_model
missing_score_model:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0xA9A0, 0xC84
.globl barret_model_axis
barret_model_axis:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0xB624, 0x10
.globl barret_first_packet_buffer
barret_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0xB634, 0xC000
.globl barret_second_packet_buffer
barret_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0x17634, 0xC000
.globl barret_packet_pointer
barret_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0x23634, 0x4
.globl barret_packet_task
barret_packet_task:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0x23638, 0x4
.globl barret_throw_target_mask
barret_throw_target_mask:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0x2363C, 0x4
.globl barret_throw_target
barret_throw_target:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0x23640, 0x4
.globl barret_throw_thrower
barret_throw_thrower:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0x23644, 0x4
.globl barret_throw_target_place
barret_throw_target_place:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0x23648, 0x2
.globl D_801D364A
D_801D364A:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0x2364A, 0x2
.globl D_801D364C
D_801D364C:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0x2364C, 0x4
.globl barret_throw_start_place
barret_throw_start_place:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0x23650, 0x2
.globl D_801D3652
D_801D3652:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0x23652, 0x2
.globl D_801D3654
D_801D3654:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0x23654, 0x2
.globl D_801D3656
D_801D3656:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0x23656, 0x2
.globl barret_throw_facing
barret_throw_facing:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0x23658, 0x10
.globl barret_throw_direction
barret_throw_direction:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0x23668, 0x4
.globl D_801D366C
D_801D366C:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0x2366C, 0x4
.globl D_801D3670
D_801D3670:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0x23670, 0x8
.globl barret_throw_model
barret_throw_model:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0x23678, 0x4
.globl barret_throw_motion
barret_throw_motion:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0x2367C, 0x4
.globl barret_throw_last_place
barret_throw_last_place:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0x23680, 0x2
.globl D_801D3682
D_801D3682:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0x23682, 0x2
.globl D_801D3684
D_801D3684:
    .incbin "orig/psx-jp/MAGIC/WPBA.BIN", 0x23684, 0x4
