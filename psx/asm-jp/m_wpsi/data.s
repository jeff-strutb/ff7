# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_wpsi 801B2564 spear_model
.section .data.spear_model, "aw", @progbits
.globl spear_model
spear_model:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x2564, 0x384
.globl slash_lance_model
slash_lance_model:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x28E8, 0x7E4
.globl trident_model
trident_model:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x30CC, 0xA7C
.globl mast_ax_model
mast_ax_model:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x3B48, 0xB24
.globl partisan_model
partisan_model:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x466C, 0x9B4
.globl viper_halberd_model
viper_halberd_model:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x5020, 0xB24
.globl javelin_model
javelin_model:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x5B44, 0x884
.globl grow_lance_model
grow_lance_model:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x63C8, 0x8F4
.globl mop_model
mop_model:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x6CBC, 0xA8C
.globl dragoon_lance_model
dragoon_lance_model:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x7748, 0xA04
.globl scimitar_model
scimitar_model:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x814C, 0xAA4
.globl flayer_model
flayer_model:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x8BF0, 0x9B8
.globl spirit_lance_model
spirit_lance_model:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x95A8, 0xB84
.globl venus_gospel_model
venus_gospel_model:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0xA12C, 0xAB4
.globl cid_throw_model_axis
cid_throw_model_axis:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0xABE0, 0x10
.globl cid_first_packet_buffer
cid_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0xABF0, 0xC000
.globl cid_second_packet_buffer
cid_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x16BF0, 0xC000
.globl cid_packet_pointer
cid_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22BF0, 0x4
.globl cid_packet_task
cid_packet_task:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22BF4, 0x4
.globl cid_throw_target_mask
cid_throw_target_mask:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22BF8, 0x4
.globl cid_throw_target
cid_throw_target:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22BFC, 0x4
.globl cid_throw_thrower
cid_throw_thrower:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22C00, 0x4
.globl cid_throw_target_place
cid_throw_target_place:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22C04, 0x2
.globl D_801D2C06
D_801D2C06:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22C06, 0x2
.globl D_801D2C08
D_801D2C08:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22C08, 0x4
.globl cid_throw_start_place
cid_throw_start_place:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22C0C, 0x2
.globl D_801D2C0E
D_801D2C0E:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22C0E, 0x2
.globl D_801D2C10
D_801D2C10:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22C10, 0x2
.globl D_801D2C12
D_801D2C12:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22C12, 0x2
.globl cid_throw_facing
cid_throw_facing:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22C14, 0x10
.globl cid_throw_direction
cid_throw_direction:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22C24, 0x4
.globl D_801D2C28
D_801D2C28:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22C28, 0x4
.globl D_801D2C2C
D_801D2C2C:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22C2C, 0x8
.globl cid_throw_model
cid_throw_model:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22C34, 0x4
.globl cid_throw_motion
cid_throw_motion:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22C38, 0x4
.globl spirit_lance_place
spirit_lance_place:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22C3C, 0x8
.globl cid_throw_last_place
cid_throw_last_place:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22C44, 0x2
.globl D_801D2C46
D_801D2C46:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22C46, 0x2
.globl D_801D2C48
D_801D2C48:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22C48, 0x4
.globl spirit_lance_trail_rings
spirit_lance_trail_rings:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22C4C, 0xD8
.globl spirit_lance_trail_points
spirit_lance_trail_points:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22D24, 0x180
.globl spirit_lance_trail_looks
spirit_lance_trail_looks:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22EA4, 0x1
.globl D_801D2EA5
D_801D2EA5:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22EA5, 0x1
.globl D_801D2EA6
D_801D2EA6:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22EA6, 0x2
.globl D_801D2EA8
D_801D2EA8:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22EA8, 0x1
.globl D_801D2EA9
D_801D2EA9:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22EA9, 0x1
.globl D_801D2EAA
D_801D2EAA:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22EAA, 0x2
.globl D_801D2EAC
D_801D2EAC:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22EAC, 0x4
.globl D_801D2EB0
D_801D2EB0:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22EB0, 0x4
.globl D_801D2EB4
D_801D2EB4:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22EB4, 0x8
.globl D_801D2EBC
D_801D2EBC:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22EBC, 0x4
.globl D_801D2EC0
D_801D2EC0:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22EC0, 0x8
.globl D_801D2EC8
D_801D2EC8:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22EC8, 0x4
.globl D_801D2ECC
D_801D2ECC:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22ECC, 0x8
.globl D_801D2ED4
D_801D2ED4:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22ED4, 0x4
.globl D_801D2ED8
D_801D2ED8:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22ED8, 0x1
.globl D_801D2ED9
D_801D2ED9:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22ED9, 0x1
.globl D_801D2EDA
D_801D2EDA:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22EDA, 0x2
.globl D_801D2EDC
D_801D2EDC:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22EDC, 0x1
.globl D_801D2EDD
D_801D2EDD:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22EDD, 0x1
.globl D_801D2EDE
D_801D2EDE:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22EDE, 0x2
.globl D_801D2EE0
D_801D2EE0:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22EE0, 0x4
.globl D_801D2EE4
D_801D2EE4:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22EE4, 0x4
.globl D_801D2EE8
D_801D2EE8:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22EE8, 0x8
.globl D_801D2EF0
D_801D2EF0:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22EF0, 0x4
.globl D_801D2EF4
D_801D2EF4:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22EF4, 0x8
.globl D_801D2EFC
D_801D2EFC:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22EFC, 0x4
.globl D_801D2F00
D_801D2F00:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22F00, 0x8
.globl D_801D2F08
D_801D2F08:
    .incbin "orig/psx-jp/MAGIC/WPSI.BIN", 0x22F08, 0x4
