# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_whirl 801B1150 water_spout_textures
.section .data.water_spout_textures, "aw", @progbits
.globl water_spout_textures
water_spout_textures:
    .incbin "orig/psx-jp/MAGIC/WHIRL.BIN", 0x1150, 0x10060
.globl water_spout_whirl_model
water_spout_whirl_model:
    .incbin "orig/psx-jp/MAGIC/WHIRL.BIN", 0x111B0, 0xCD4
.globl water_spout_second_whirl_model
water_spout_second_whirl_model:
    .incbin "orig/psx-jp/MAGIC/WHIRL.BIN", 0x11E84, 0x1054
.globl water_spout_streak_frames
water_spout_streak_frames:
    .incbin "orig/psx-jp/MAGIC/WHIRL.BIN", 0x12ED8, 0xC
.globl D_801C2EE4
D_801C2EE4:
    .incbin "orig/psx-jp/MAGIC/WHIRL.BIN", 0x12EE4, 0x8
.globl water_spout_whirl_request
water_spout_whirl_request:
    .word water_spout_whirl_model
    .incbin "orig/psx-jp/MAGIC/WHIRL.BIN", 0x12EF0, 0x6
.globl D_801C2EF6
D_801C2EF6:
    .incbin "orig/psx-jp/MAGIC/WHIRL.BIN", 0x12EF6, 0x6
.globl water_spout_whirl_turn
water_spout_whirl_turn:
    .incbin "orig/psx-jp/MAGIC/WHIRL.BIN", 0x12EFC, 0x2
.globl D_801C2EFE
D_801C2EFE:
    .incbin "orig/psx-jp/MAGIC/WHIRL.BIN", 0x12EFE, 0x6
