# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_graviga2 801B1DF0 demi_3_all_textures
.section .data.demi_3_all_textures, "aw", @progbits
.globl demi_3_all_textures
demi_3_all_textures:
    .incbin "orig/psx-jp/MAGIC/GRAVIGA2.BIN", 0x1DF0, 0x20680
.globl demi_3_all_swirl_frames
demi_3_all_swirl_frames:
    .incbin "orig/psx-jp/MAGIC/GRAVIGA2.BIN", 0x22470, 0x178C
.globl demi_3_all_tunnel_request
demi_3_all_tunnel_request:
    .incbin "orig/psx-jp/MAGIC/GRAVIGA2.BIN", 0x23BFC, 0xA
.globl D_801D3C06
D_801D3C06:
    .incbin "orig/psx-jp/MAGIC/GRAVIGA2.BIN", 0x23C06, 0xA
.globl D_801D3C10
D_801D3C10:
    .incbin "orig/psx-jp/MAGIC/GRAVIGA2.BIN", 0x23C10, 0xC
.globl D_801D3C1C
D_801D3C1C:
    .incbin "orig/psx-jp/MAGIC/GRAVIGA2.BIN", 0x23C1C, 0x1
.globl D_801D3C1D
D_801D3C1D:
    .incbin "orig/psx-jp/MAGIC/GRAVIGA2.BIN", 0x23C1D, 0x1
.globl D_801D3C1E
D_801D3C1E:
    .incbin "orig/psx-jp/MAGIC/GRAVIGA2.BIN", 0x23C1E, 0x6
.globl demi_3_all_ring_colour
demi_3_all_ring_colour:
    .incbin "orig/psx-jp/MAGIC/GRAVIGA2.BIN", 0x23C24, 0x4
.globl demi_3_all_ball_request
demi_3_all_ball_request:
    .incbin "orig/psx-jp/MAGIC/GRAVIGA2.BIN", 0x23C28, 0x18
.globl D_801D3C40
D_801D3C40:
    .incbin "orig/psx-jp/MAGIC/GRAVIGA2.BIN", 0x23C40, 0x4
.globl demi_3_all_swirl_scale_1
demi_3_all_swirl_scale_1:
    .incbin "orig/psx-jp/MAGIC/GRAVIGA2.BIN", 0x23C44, 0x10
.globl demi_3_all_swirl_scale_2
demi_3_all_swirl_scale_2:
    .incbin "orig/psx-jp/MAGIC/GRAVIGA2.BIN", 0x23C54, 0x10
.globl demi_3_all_wave_request
demi_3_all_wave_request:
    .incbin "orig/psx-jp/MAGIC/GRAVIGA2.BIN", 0x23C64, 0xA
.globl D_801D3C6E
D_801D3C6E:
    .incbin "orig/psx-jp/MAGIC/GRAVIGA2.BIN", 0x23C6E, 0x6
