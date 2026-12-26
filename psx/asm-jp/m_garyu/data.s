# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_garyu 801B381C finishing_touch_textures
.section .data.finishing_touch_textures, "aw", @progbits
.globl finishing_touch_textures
finishing_touch_textures:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x381C, 0x201E8
.globl finishing_touch_flash_model
finishing_touch_flash_model:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x23A04, 0x3DC
.globl finishing_touch_glint_model
finishing_touch_glint_model:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x23DE0, 0xAF8
.globl finishing_touch_movements
finishing_touch_movements:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x248D8, 0x1990
.globl finishing_touch_rock_models
finishing_touch_rock_models:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x26268, 0xC
.globl finishing_touch_wind_side
finishing_touch_wind_side:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x26274, 0x4
.globl finishing_touch_draw_work
finishing_touch_draw_work:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x26278, 0x4
.globl finishing_touch_sway
finishing_touch_sway:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x2627C, 0x8
.globl finishing_touch_sway_angles
finishing_touch_sway_angles:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x26284, 0x2
.globl D_801D6286
D_801D6286:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x26286, 0x2
.globl D_801D6288
D_801D6288:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x26288, 0x4
.globl finishing_touch_shape_work
finishing_touch_shape_work:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x2628C, 0x1C
.globl D_801D62A8
D_801D62A8:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x262A8, 0x8
.globl D_801D62B0
D_801D62B0:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x262B0, 0xC
.globl D_801D62BC
D_801D62BC:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x262BC, 0xC
.globl D_801D62C8
D_801D62C8:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x262C8, 0x8
.globl D_801D62D0
D_801D62D0:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x262D0, 0x1
.globl D_801D62D1
D_801D62D1:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x262D1, 0x1
.globl D_801D62D2
D_801D62D2:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x262D2, 0x2
.globl D_801D62D4
D_801D62D4:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x262D4, 0x4
.globl finishing_touch_flash_sizes
finishing_touch_flash_sizes:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x262D8, 0x10
.globl finishing_touch_packet_buffers
finishing_touch_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x262E8, 0x4
.globl finishing_touch_packets
finishing_touch_packets:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x262EC, 0x4
.globl finishing_touch_packet_task
finishing_touch_packet_task:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x262F0, 0x4
.globl finishing_touch_targets
finishing_touch_targets:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x262F4, 0x4
.globl finishing_touch_attacker
finishing_touch_attacker:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x262F8, 0x4
.globl finishing_touch_sword_place
finishing_touch_sword_place:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x262FC, 0x4
.globl D_801D6300
D_801D6300:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x26300, 0x2
.globl D_801D6302
D_801D6302:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x26302, 0x2
.globl finishing_touch_home_places
finishing_touch_home_places:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x26304, 0x2
.globl D_801D6306
D_801D6306:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x26306, 0x1
.globl D_801D6307
D_801D6307:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x26307, 0x1
.globl D_801D6308
D_801D6308:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x26308, 0x3
.globl D_801D630B
D_801D630B:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x2630B, 0x49
.globl finishing_touch_home_turns
finishing_touch_home_turns:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x26354, 0x3
.globl D_801D6357
D_801D6357:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x26357, 0x1
.globl D_801D6358
D_801D6358:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x26358, 0x3
.globl D_801D635B
D_801D635B:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x2635B, 0x49
.globl finishing_touch_home_flags
finishing_touch_home_flags:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x263A4, 0xC
.globl finishing_touch_landing_puffs
finishing_touch_landing_puffs:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x263B0, 0x2D00
.globl finishing_touch_dust_puffs
finishing_touch_dust_puffs:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x290B0, 0x2
.globl D_801D90B2
D_801D90B2:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x290B2, 0x2
.globl D_801D90B4
D_801D90B4:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x290B4, 0x2
.globl D_801D90B6
D_801D90B6:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x290B6, 0x2
.globl D_801D90B8
D_801D90B8:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x290B8, 0x4
.globl D_801D90BC
D_801D90BC:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x290BC, 0x4
.globl D_801D90C0
D_801D90C0:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x290C0, 0x6
.globl D_801D90C6
D_801D90C6:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x290C6, 0xB0E
.globl D_801D9BD4
D_801D9BD4:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x29BD4, 0x1FC
.globl finishing_touch_wind_place
finishing_touch_wind_place:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x29DD0, 0x6
.globl D_801D9DD6
D_801D9DD6:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x29DD6, 0x2
.globl finishing_touch_lifted
finishing_touch_lifted:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x29DD8, 0x2
.globl D_801D9DDA
D_801D9DDA:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x29DDA, 0x2
.globl D_801D9DDC
D_801D9DDC:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x29DDC, 0x1AC
.globl D_801D9F88
D_801D9F88:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x29F88, 0x8
.globl finishing_touch_state
finishing_touch_state:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x29F90, 0x4
.globl finishing_touch_wind_rings
finishing_touch_wind_rings:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x29F94, 0x2
.globl D_801D9F96
D_801D9F96:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x29F96, 0x1
.globl D_801D9F97
D_801D9F97:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x29F97, 0x1
.globl D_801D9F98
D_801D9F98:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x29F98, 0x3
.globl D_801D9F9B
D_801D9F9B:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x29F9B, 0x1
.globl D_801D9F9C
D_801D9F9C:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x29F9C, 0x2
.globl D_801D9F9E
D_801D9F9E:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x29F9E, 0x2
.globl D_801D9FA0
D_801D9FA0:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x29FA0, 0x4
.globl D_801D9FA4
D_801D9FA4:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x29FA4, 0x130
.globl finishing_touch_wind_quads
finishing_touch_wind_quads:
    .incbin "orig/psx-jp/MAGIC/GARYU.BIN", 0x2A0D4, 0x4B00
