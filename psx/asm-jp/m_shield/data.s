# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_shield 801B0000 D_801B0000
.section .data.D_801B0000, "aw", @progbits
.globl D_801B0000
D_801B0000:
    .incbin "orig/psx-jp/MAGIC/SHIELD.BIN", 0x0, 0x10

# @data m_shield 801B08E4 D_801B08E4
.section .data.D_801B08E4, "aw", @progbits
.globl D_801B08E4
D_801B08E4:
    .incbin "orig/psx-jp/MAGIC/SHIELD.BIN", 0x8E4, 0x648
.globl arm_shot_double
arm_shot_double:
    .incbin "orig/psx-jp/MAGIC/SHIELD.BIN", 0xF2C, 0x2
.globl arm_shot_flash_level
arm_shot_flash_level:
    .incbin "orig/psx-jp/MAGIC/SHIELD.BIN", 0xF2E, 0x2
.globl arm_shot_angles
arm_shot_angles:
    .incbin "orig/psx-jp/MAGIC/SHIELD.BIN", 0xF30, 0xC
.globl D_801B0F3C
D_801B0F3C:
    .incbin "orig/psx-jp/MAGIC/SHIELD.BIN", 0xF3C, 0x6
.globl D_801B0F42
D_801B0F42:
    .incbin "orig/psx-jp/MAGIC/SHIELD.BIN", 0xF42, 0x6
.globl arm_shot_models
arm_shot_models:
    .incbin "orig/psx-jp/MAGIC/SHIELD.BIN", 0xF48, 0x8
.globl arm_shot_packet_buffers
arm_shot_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/SHIELD.BIN", 0xF50, 0x18000
.globl arm_shot_packet_pointer
arm_shot_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/SHIELD.BIN", 0x18F50, 0x4
.globl arm_shot_flight_frames
arm_shot_flight_frames:
    .incbin "orig/psx-jp/MAGIC/SHIELD.BIN", 0x18F54, 0x4
