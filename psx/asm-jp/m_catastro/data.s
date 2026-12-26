# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_catastro 801B0040 D_801B0040
.section .data.D_801B0040, "aw", @progbits
.globl D_801B0040
D_801B0040:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x40, 0x10
.globl D_801B0050
D_801B0050:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x50, 0x8

# @data m_catastro 801B4CD4 catastrophe_textures
.section .data.catastrophe_textures, "aw", @progbits
.globl catastrophe_textures
catastrophe_textures:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x4CD4, 0x11C20
.globl D_801C68F4
D_801C68F4:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x168F4, 0x128
.globl D_801C6A1C
D_801C6A1C:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x16A1C, 0x1EC
.globl catastrophe_battle_data
catastrophe_battle_data:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x16C08, 0x1910
.globl catastrophe_camera_script
catastrophe_camera_script:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x18518, 0xBC
.globl muzzle_flash_request
muzzle_flash_request:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x185D4, 0xA
.globl D_801C85DE
D_801C85DE:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x185DE, 0x6
.globl stage_ground_request
stage_ground_request:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x185E4, 0xA
.globl D_801C85EE
D_801C85EE:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x185EE, 0x1A
.globl D_801C8608
D_801C8608:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x18608, 0x4
.globl D_801C860C
D_801C860C:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x1860C, 0x4
.globl D_801C8610
D_801C8610:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x18610, 0x10
.globl D_801C8620
D_801C8620:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x18620, 0x2
.globl D_801C8622
D_801C8622:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x18622, 0x16
.globl D_801C8638
D_801C8638:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x18638, 0x4
.globl D_801C863C
D_801C863C:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x1863C, 0x4
.globl D_801C8640
D_801C8640:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x18640, 0x4
.globl burning_ground_work
burning_ground_work:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x18644, 0x4
.globl burning_ground_side
burning_ground_side:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x18648, 0x4
.globl burning_ground_place
burning_ground_place:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x1864C, 0x2
.globl D_801C864E
D_801C864E:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x1864E, 0x2
.globl D_801C8650
D_801C8650:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x18650, 0xC
.globl D_801C865C
D_801C865C:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x1865C, 0xC
.globl D_801C8668
D_801C8668:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x18668, 0xE
.globl D_801C8676
D_801C8676:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x18676, 0x6
.globl catastrophe_ring_matrix
catastrophe_ring_matrix:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x1867C, 0x20
.globl catastrophe_ring_work
catastrophe_ring_work:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x1869C, 0x4
.globl beam_streak_work
beam_streak_work:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x186A0, 0x4
.globl beam_sweep_begun
beam_sweep_begun:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x186A4, 0x4
.globl beam_target
beam_target:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x186A8, 0x4
.globl beam_next_target
beam_next_target:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x186AC, 0x4
.globl catastrophe_beam_request
catastrophe_beam_request:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x186B0, 0x10
.globl catastrophe_beam_matrix
catastrophe_beam_matrix:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x186C0, 0x20
.globl catastrophe_beam_scale
catastrophe_beam_scale:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x186E0, 0x4
.globl D_801C86E4
D_801C86E4:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x186E4, 0x18
.globl D_801C86FC
D_801C86FC:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x186FC, 0x4
.globl smoke_last_place
smoke_last_place:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x18700, 0x2
.globl D_801C8702
D_801C8702:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x18702, 0x2
.globl D_801C8704
D_801C8704:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x18704, 0x8
.globl smoke_work_place
smoke_work_place:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x1870C, 0x4
.globl dust_work_place
dust_work_place:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x18710, 0x4
.globl muzzle_offset
muzzle_offset:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x18714, 0x8
.globl catastrophe_next_hit
catastrophe_next_hit:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x1871C, 0x4
.globl catastrophe_work_matrix
catastrophe_work_matrix:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x18720, 0x4
.globl catastrophe_turn
catastrophe_turn:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x18724, 0x2
.globl D_801C8726
D_801C8726:
    .incbin "orig/psx-jp/MAGIC/CATASTRO.BIN", 0x18726, 0x6
