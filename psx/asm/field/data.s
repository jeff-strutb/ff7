# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data field 800A0000 D_800A0000
.section .data.D_800A0000, "aw", @progbits
.globl D_800A0000
D_800A0000:
    .incbin "orig/psx/img/FIELD.BIN", 0x0, 0x8

# @data field 800A0024 D_800A0024
.section .data.D_800A0024, "aw", @progbits
.globl D_800A0024
D_800A0024:
    .incbin "orig/psx/img/FIELD.BIN", 0x24, 0x8
.globl D_800A002C
D_800A002C:
    .incbin "orig/psx/img/FIELD.BIN", 0x2C, 0x8
.globl D_800A0034
D_800A0034:
    .incbin "orig/psx/img/FIELD.BIN", 0x34, 0x8
.globl D_800A003C
D_800A003C:
    .incbin "orig/psx/img/FIELD.BIN", 0x3C, 0x8
.globl D_800A0044
D_800A0044:
    .incbin "orig/psx/img/FIELD.BIN", 0x44, 0x8
.globl D_800A004C
D_800A004C:
    .incbin "orig/psx/img/FIELD.BIN", 0x4C, 0x8

# @data field 800A00BC D_800A00BC
.section .data.D_800A00BC, "aw", @progbits
.globl D_800A00BC
D_800A00BC:
    .incbin "orig/psx/img/FIELD.BIN", 0xBC, 0x8

# @data field 800A00DC D_800A00DC
.section .data.D_800A00DC, "aw", @progbits
.globl D_800A00DC
D_800A00DC:
    .incbin "orig/psx/img/FIELD.BIN", 0xDC, 0x4

# @data field 800A013C D_800A013C
.section .data.D_800A013C, "aw", @progbits
.globl D_800A013C
D_800A013C:
    .incbin "orig/psx/img/FIELD.BIN", 0x13C, 0x8

# @data field 800A0160 D_800A0160
.section .data.D_800A0160, "aw", @progbits
.globl D_800A0160
D_800A0160:
    .incbin "orig/psx/img/FIELD.BIN", 0x160, 0x8
.globl D_800A0168
D_800A0168:
    .incbin "orig/psx/img/FIELD.BIN", 0x168, 0x8
.globl D_800A0170
D_800A0170:
    .incbin "orig/psx/img/FIELD.BIN", 0x170, 0x8
.globl D_800A0178
D_800A0178:
    .incbin "orig/psx/img/FIELD.BIN", 0x178, 0x8
.globl D_800A0180
D_800A0180:
    .incbin "orig/psx/img/FIELD.BIN", 0x180, 0xC
.globl D_800A018C
D_800A018C:
    .incbin "orig/psx/img/FIELD.BIN", 0x18C, 0xC
.globl D_800A0198
D_800A0198:
    .incbin "orig/psx/img/FIELD.BIN", 0x198, 0xC
.globl D_800A01A4
D_800A01A4:
    .incbin "orig/psx/img/FIELD.BIN", 0x1A4, 0x8
.globl D_800A01AC
D_800A01AC:
    .incbin "orig/psx/img/FIELD.BIN", 0x1AC, 0x10

# @data field 800A01D4 D_800A01D4
.section .data.D_800A01D4, "aw", @progbits
.globl D_800A01D4
D_800A01D4:
    .incbin "orig/psx/img/FIELD.BIN", 0x1D4, 0x8
.globl D_800A01DC
D_800A01DC:
    .incbin "orig/psx/img/FIELD.BIN", 0x1DC, 0x8
.globl D_800A01E4
D_800A01E4:
    .incbin "orig/psx/img/FIELD.BIN", 0x1E4, 0x8
.globl D_800A01EC
D_800A01EC:
    .incbin "orig/psx/img/FIELD.BIN", 0x1EC, 0x4
.globl D_800A01F0
D_800A01F0:
    .incbin "orig/psx/img/FIELD.BIN", 0x1F0, 0x4
.globl D_800A01F4
D_800A01F4:
    .incbin "orig/psx/img/FIELD.BIN", 0x1F4, 0x4
.globl D_800A01F8
D_800A01F8:
    .incbin "orig/psx/img/FIELD.BIN", 0x1F8, 0x8
.globl D_800A0200
D_800A0200:
    .incbin "orig/psx/img/FIELD.BIN", 0x200, 0x8
.globl D_800A0208
D_800A0208:
    .incbin "orig/psx/img/FIELD.BIN", 0x208, 0x4
.globl D_800A020C
D_800A020C:
    .incbin "orig/psx/img/FIELD.BIN", 0x20C, 0x8
.globl D_800A0214
D_800A0214:
    .incbin "orig/psx/img/FIELD.BIN", 0x214, 0x8
.globl D_800A021C
D_800A021C:
    .incbin "orig/psx/img/FIELD.BIN", 0x21C, 0x8
.globl D_800A0224
D_800A0224:
    .incbin "orig/psx/img/FIELD.BIN", 0x224, 0x4
.globl D_800A0228
D_800A0228:
    .incbin "orig/psx/img/FIELD.BIN", 0x228, 0x4
.globl D_800A022C
D_800A022C:
    .incbin "orig/psx/img/FIELD.BIN", 0x22C, 0x4
.globl D_800A0230
D_800A0230:
    .incbin "orig/psx/img/FIELD.BIN", 0x230, 0x4
.globl D_800A0234
D_800A0234:
    .incbin "orig/psx/img/FIELD.BIN", 0x234, 0x4
.globl D_800A0238
D_800A0238:
    .incbin "orig/psx/img/FIELD.BIN", 0x238, 0x4
.globl D_800A023C
D_800A023C:
    .incbin "orig/psx/img/FIELD.BIN", 0x23C, 0x4
.globl D_800A0240
D_800A0240:
    .incbin "orig/psx/img/FIELD.BIN", 0x240, 0x4
.globl D_800A0244
D_800A0244:
    .incbin "orig/psx/img/FIELD.BIN", 0x244, 0x4
.globl D_800A0248
D_800A0248:
    .incbin "orig/psx/img/FIELD.BIN", 0x248, 0x4
.globl D_800A024C
D_800A024C:
    .incbin "orig/psx/img/FIELD.BIN", 0x24C, 0x4
.globl D_800A0250
D_800A0250:
    .incbin "orig/psx/img/FIELD.BIN", 0x250, 0x4
.globl D_800A0254
D_800A0254:
    .incbin "orig/psx/img/FIELD.BIN", 0x254, 0x4
.globl D_800A0258
D_800A0258:
    .incbin "orig/psx/img/FIELD.BIN", 0x258, 0x4
.globl D_800A025C
D_800A025C:
    .incbin "orig/psx/img/FIELD.BIN", 0x25C, 0x4
.globl D_800A0260
D_800A0260:
    .incbin "orig/psx/img/FIELD.BIN", 0x260, 0x4
.globl D_800A0264
D_800A0264:
    .incbin "orig/psx/img/FIELD.BIN", 0x264, 0x4
.globl D_800A0268
D_800A0268:
    .incbin "orig/psx/img/FIELD.BIN", 0x268, 0x4
.globl D_800A026C
D_800A026C:
    .incbin "orig/psx/img/FIELD.BIN", 0x26C, 0x4
.globl D_800A0270
D_800A0270:
    .incbin "orig/psx/img/FIELD.BIN", 0x270, 0x4
.globl D_800A0274
D_800A0274:
    .incbin "orig/psx/img/FIELD.BIN", 0x274, 0x4
.globl D_800A0278
D_800A0278:
    .incbin "orig/psx/img/FIELD.BIN", 0x278, 0x4
.globl D_800A027C
D_800A027C:
    .incbin "orig/psx/img/FIELD.BIN", 0x27C, 0xC
.globl D_800A0288
D_800A0288:
    .incbin "orig/psx/img/FIELD.BIN", 0x288, 0x4
.globl D_800A028C
D_800A028C:
    .incbin "orig/psx/img/FIELD.BIN", 0x28C, 0x4
.globl D_800A0290
D_800A0290:
    .incbin "orig/psx/img/FIELD.BIN", 0x290, 0xC
.globl D_800A029C
D_800A029C:
    .incbin "orig/psx/img/FIELD.BIN", 0x29C, 0xC
.globl D_800A02A8
D_800A02A8:
    .incbin "orig/psx/img/FIELD.BIN", 0x2A8, 0xC
.globl D_800A02B4
D_800A02B4:
    .incbin "orig/psx/img/FIELD.BIN", 0x2B4, 0x4
.globl D_800A02B8
D_800A02B8:
    .incbin "orig/psx/img/FIELD.BIN", 0x2B8, 0x4
.globl D_800A02BC
D_800A02BC:
    .incbin "orig/psx/img/FIELD.BIN", 0x2BC, 0x4
.globl D_800A02C0
D_800A02C0:
    .incbin "orig/psx/img/FIELD.BIN", 0x2C0, 0x4
.globl D_800A02C4
D_800A02C4:
    .incbin "orig/psx/img/FIELD.BIN", 0x2C4, 0x4
.globl D_800A02C8
D_800A02C8:
    .incbin "orig/psx/img/FIELD.BIN", 0x2C8, 0x4
.globl D_800A02CC
D_800A02CC:
    .incbin "orig/psx/img/FIELD.BIN", 0x2CC, 0x4
.globl D_800A02D0
D_800A02D0:
    .incbin "orig/psx/img/FIELD.BIN", 0x2D0, 0x4
.globl D_800A02D4
D_800A02D4:
    .incbin "orig/psx/img/FIELD.BIN", 0x2D4, 0x4
.globl D_800A02D8
D_800A02D8:
    .incbin "orig/psx/img/FIELD.BIN", 0x2D8, 0x4
.globl D_800A02DC
D_800A02DC:
    .incbin "orig/psx/img/FIELD.BIN", 0x2DC, 0x4
.globl D_800A02E0
D_800A02E0:
    .incbin "orig/psx/img/FIELD.BIN", 0x2E0, 0x4
.globl D_800A02E4
D_800A02E4:
    .incbin "orig/psx/img/FIELD.BIN", 0x2E4, 0x4
.globl D_800A02E8
D_800A02E8:
    .incbin "orig/psx/img/FIELD.BIN", 0x2E8, 0x4
.globl D_800A02EC
D_800A02EC:
    .incbin "orig/psx/img/FIELD.BIN", 0x2EC, 0x4
.globl D_800A02F0
D_800A02F0:
    .incbin "orig/psx/img/FIELD.BIN", 0x2F0, 0x4
.globl D_800A02F4
D_800A02F4:
    .incbin "orig/psx/img/FIELD.BIN", 0x2F4, 0x4
.globl D_800A02F8
D_800A02F8:
    .incbin "orig/psx/img/FIELD.BIN", 0x2F8, 0x4
.globl D_800A02FC
D_800A02FC:
    .incbin "orig/psx/img/FIELD.BIN", 0x2FC, 0x4
.globl D_800A0300
D_800A0300:
    .incbin "orig/psx/img/FIELD.BIN", 0x300, 0x8
.globl D_800A0308
D_800A0308:
    .incbin "orig/psx/img/FIELD.BIN", 0x308, 0x8
.globl D_800A0310
D_800A0310:
    .incbin "orig/psx/img/FIELD.BIN", 0x310, 0x8
.globl D_800A0318
D_800A0318:
    .incbin "orig/psx/img/FIELD.BIN", 0x318, 0x8
.globl D_800A0320
D_800A0320:
    .incbin "orig/psx/img/FIELD.BIN", 0x320, 0xC
.globl D_800A032C
D_800A032C:
    .incbin "orig/psx/img/FIELD.BIN", 0x32C, 0x10

# @data field 800A0394 D_800A0394
.section .data.D_800A0394, "aw", @progbits
.globl D_800A0394
D_800A0394:
    .incbin "orig/psx/img/FIELD.BIN", 0x394, 0x8
.globl D_800A039C
D_800A039C:
    .incbin "orig/psx/img/FIELD.BIN", 0x39C, 0x8
.globl D_800A03A4
D_800A03A4:
    .incbin "orig/psx/img/FIELD.BIN", 0x3A4, 0x8
.globl D_800A03AC
D_800A03AC:
    .incbin "orig/psx/img/FIELD.BIN", 0x3AC, 0x10

# @data field 800A0410 D_800A0410
.section .data.D_800A0410, "aw", @progbits
.globl D_800A0410
D_800A0410:
    .incbin "orig/psx/img/FIELD.BIN", 0x410, 0x4

# @data field 800A04C0 D_800A04C0
.section .data.D_800A04C0, "aw", @progbits
.globl D_800A04C0
D_800A04C0:
    .incbin "orig/psx/img/FIELD.BIN", 0x4C0, 0x4
.globl D_800A04C4
D_800A04C4:
    .incbin "orig/psx/img/FIELD.BIN", 0x4C4, 0x10
.globl D_800A04D4
D_800A04D4:
    .incbin "orig/psx/img/FIELD.BIN", 0x4D4, 0x8
.globl D_800A04DC
D_800A04DC:
    .incbin "orig/psx/img/FIELD.BIN", 0x4DC, 0xC
.globl D_800A04E8
D_800A04E8:
    .incbin "orig/psx/img/FIELD.BIN", 0x4E8, 0xC
.globl D_800A04F4
D_800A04F4:
    .incbin "orig/psx/img/FIELD.BIN", 0x4F4, 0x8
.globl D_800A04FC
D_800A04FC:
    .incbin "orig/psx/img/FIELD.BIN", 0x4FC, 0x4
.globl D_800A0500
D_800A0500:
    .incbin "orig/psx/img/FIELD.BIN", 0x500, 0x8
.globl D_800A0508
D_800A0508:
    .incbin "orig/psx/img/FIELD.BIN", 0x508, 0x8
.globl D_800A0510
D_800A0510:
    .incbin "orig/psx/img/FIELD.BIN", 0x510, 0x8
.globl D_800A0518
D_800A0518:
    .incbin "orig/psx/img/FIELD.BIN", 0x518, 0x8
.globl D_800A0520
D_800A0520:
    .incbin "orig/psx/img/FIELD.BIN", 0x520, 0xC

# @data field 800A0568 D_800A0568
.section .data.D_800A0568, "aw", @progbits
.globl D_800A0568
D_800A0568:
    .incbin "orig/psx/img/FIELD.BIN", 0x568, 0xC

# @data field 800A05B0 D_800A05B0
.section .data.D_800A05B0, "aw", @progbits
.globl D_800A05B0
D_800A05B0:
    .incbin "orig/psx/img/FIELD.BIN", 0x5B0, 0xC

# @data field 800A05F8 D_800A05F8
.section .data.D_800A05F8, "aw", @progbits
.globl D_800A05F8
D_800A05F8:
    .incbin "orig/psx/img/FIELD.BIN", 0x5F8, 0x8
.globl D_800A0600
D_800A0600:
    .incbin "orig/psx/img/FIELD.BIN", 0x600, 0x8
.globl D_800A0608
D_800A0608:
    .incbin "orig/psx/img/FIELD.BIN", 0x608, 0x8
.globl D_800A0610
D_800A0610:
    .incbin "orig/psx/img/FIELD.BIN", 0x610, 0x8
.globl D_800A0618
D_800A0618:
    .incbin "orig/psx/img/FIELD.BIN", 0x618, 0x10
.globl D_800A0628
D_800A0628:
    .incbin "orig/psx/img/FIELD.BIN", 0x628, 0x8
.globl D_800A0630
D_800A0630:
    .incbin "orig/psx/img/FIELD.BIN", 0x630, 0x8
.globl D_800A0638
D_800A0638:
    .incbin "orig/psx/img/FIELD.BIN", 0x638, 0x8
.globl D_800A0640
D_800A0640:
    .incbin "orig/psx/img/FIELD.BIN", 0x640, 0x4
.globl D_800A0644
D_800A0644:
    .incbin "orig/psx/img/FIELD.BIN", 0x644, 0x8
.globl D_800A064C
D_800A064C:
    .incbin "orig/psx/img/FIELD.BIN", 0x64C, 0xC
.globl D_800A0658
D_800A0658:
    .incbin "orig/psx/img/FIELD.BIN", 0x658, 0x4
.globl D_800A065C
D_800A065C:
    .incbin "orig/psx/img/FIELD.BIN", 0x65C, 0xC
.globl D_800A0668
D_800A0668:
    .incbin "orig/psx/img/FIELD.BIN", 0x668, 0xC
.globl D_800A0674
D_800A0674:
    .incbin "orig/psx/img/FIELD.BIN", 0x674, 0x10

# @data field 800A06B0 D_800A06B0
.section .data.D_800A06B0, "aw", @progbits
.globl D_800A06B0
D_800A06B0:
    .incbin "orig/psx/img/FIELD.BIN", 0x6B0, 0x4
.globl D_800A06B4
D_800A06B4:
    .incbin "orig/psx/img/FIELD.BIN", 0x6B4, 0xC
.globl D_800A06C0
D_800A06C0:
    .incbin "orig/psx/img/FIELD.BIN", 0x6C0, 0xC
.globl D_800A06CC
D_800A06CC:
    .incbin "orig/psx/img/FIELD.BIN", 0x6CC, 0x8
.globl D_800A06D4
D_800A06D4:
    .incbin "orig/psx/img/FIELD.BIN", 0x6D4, 0xC
.globl D_800A06E0
D_800A06E0:
    .incbin "orig/psx/img/FIELD.BIN", 0x6E0, 0xC

# @data field 800A0718 D_800A0718
.section .data.D_800A0718, "aw", @progbits
.globl D_800A0718
D_800A0718:
    .incbin "orig/psx/img/FIELD.BIN", 0x718, 0x4

# @data field 800A0748 D_800A0748
.section .data.D_800A0748, "aw", @progbits
.globl D_800A0748
D_800A0748:
    .incbin "orig/psx/img/FIELD.BIN", 0x748, 0x8
.globl D_800A0750
D_800A0750:
    .incbin "orig/psx/img/FIELD.BIN", 0x750, 0x8
.globl D_800A0758
D_800A0758:
    .incbin "orig/psx/img/FIELD.BIN", 0x758, 0x8
.globl D_800A0760
D_800A0760:
    .incbin "orig/psx/img/FIELD.BIN", 0x760, 0xC
.globl D_800A076C
D_800A076C:
    .incbin "orig/psx/img/FIELD.BIN", 0x76C, 0xC
.globl D_800A0778
D_800A0778:
    .incbin "orig/psx/img/FIELD.BIN", 0x778, 0xC
.globl D_800A0784
D_800A0784:
    .incbin "orig/psx/img/FIELD.BIN", 0x784, 0xC
.globl D_800A0790
D_800A0790:
    .incbin "orig/psx/img/FIELD.BIN", 0x790, 0x4
.globl D_800A0794
D_800A0794:
    .incbin "orig/psx/img/FIELD.BIN", 0x794, 0x8
.globl D_800A079C
D_800A079C:
    .incbin "orig/psx/img/FIELD.BIN", 0x79C, 0x8
.globl D_800A07A4
D_800A07A4:
    .incbin "orig/psx/img/FIELD.BIN", 0x7A4, 0x8
.globl D_800A07AC
D_800A07AC:
    .incbin "orig/psx/img/FIELD.BIN", 0x7AC, 0x8
.globl D_800A07B4
D_800A07B4:
    .incbin "orig/psx/img/FIELD.BIN", 0x7B4, 0x8
.globl D_800A07BC
D_800A07BC:
    .incbin "orig/psx/img/FIELD.BIN", 0x7BC, 0xC
.globl D_800A07C8
D_800A07C8:
    .incbin "orig/psx/img/FIELD.BIN", 0x7C8, 0x4
.globl D_800A07CC
D_800A07CC:
    .incbin "orig/psx/img/FIELD.BIN", 0x7CC, 0xC
.globl D_800A07D8
D_800A07D8:
    .incbin "orig/psx/img/FIELD.BIN", 0x7D8, 0xC
.globl D_800A07E4
D_800A07E4:
    .incbin "orig/psx/img/FIELD.BIN", 0x7E4, 0x8
.globl D_800A07EC
D_800A07EC:
    .incbin "orig/psx/img/FIELD.BIN", 0x7EC, 0xC
.globl D_800A07F8
D_800A07F8:
    .incbin "orig/psx/img/FIELD.BIN", 0x7F8, 0x8
.globl D_800A0800
D_800A0800:
    .incbin "orig/psx/img/FIELD.BIN", 0x800, 0xC
.globl D_800A080C
D_800A080C:
    .incbin "orig/psx/img/FIELD.BIN", 0x80C, 0x4
.globl D_800A0810
D_800A0810:
    .incbin "orig/psx/img/FIELD.BIN", 0x810, 0x8
.globl D_800A0818
D_800A0818:
    .incbin "orig/psx/img/FIELD.BIN", 0x818, 0x8
.globl D_800A0820
D_800A0820:
    .incbin "orig/psx/img/FIELD.BIN", 0x820, 0x8
.globl D_800A0828
D_800A0828:
    .incbin "orig/psx/img/FIELD.BIN", 0x828, 0x8
.globl D_800A0830
D_800A0830:
    .incbin "orig/psx/img/FIELD.BIN", 0x830, 0x8
.globl D_800A0838
D_800A0838:
    .incbin "orig/psx/img/FIELD.BIN", 0x838, 0x8
.globl D_800A0840
D_800A0840:
    .incbin "orig/psx/img/FIELD.BIN", 0x840, 0x8
.globl D_800A0848
D_800A0848:
    .incbin "orig/psx/img/FIELD.BIN", 0x848, 0xC
.globl D_800A0854
D_800A0854:
    .incbin "orig/psx/img/FIELD.BIN", 0x854, 0x8
.globl D_800A085C
D_800A085C:
    .incbin "orig/psx/img/FIELD.BIN", 0x85C, 0x8
.globl D_800A0864
D_800A0864:
    .incbin "orig/psx/img/FIELD.BIN", 0x864, 0x8
.globl D_800A086C
D_800A086C:
    .incbin "orig/psx/img/FIELD.BIN", 0x86C, 0x8
.globl D_800A0874
D_800A0874:
    .incbin "orig/psx/img/FIELD.BIN", 0x874, 0x8
.globl D_800A087C
D_800A087C:
    .incbin "orig/psx/img/FIELD.BIN", 0x87C, 0x4
.globl D_800A0880
D_800A0880:
    .incbin "orig/psx/img/FIELD.BIN", 0x880, 0x8
.globl D_800A0888
D_800A0888:
    .incbin "orig/psx/img/FIELD.BIN", 0x888, 0x8
.globl D_800A0890
D_800A0890:
    .incbin "orig/psx/img/FIELD.BIN", 0x890, 0x8
.globl D_800A0898
D_800A0898:
    .incbin "orig/psx/img/FIELD.BIN", 0x898, 0x8
.globl D_800A08A0
D_800A08A0:
    .incbin "orig/psx/img/FIELD.BIN", 0x8A0, 0x8
.globl D_800A08A8
D_800A08A8:
    .incbin "orig/psx/img/FIELD.BIN", 0x8A8, 0x8
.globl D_800A08B0
D_800A08B0:
    .incbin "orig/psx/img/FIELD.BIN", 0x8B0, 0x8
.globl D_800A08B8
D_800A08B8:
    .incbin "orig/psx/img/FIELD.BIN", 0x8B8, 0x8
.globl D_800A08C0
D_800A08C0:
    .incbin "orig/psx/img/FIELD.BIN", 0x8C0, 0x8
.globl D_800A08C8
D_800A08C8:
    .incbin "orig/psx/img/FIELD.BIN", 0x8C8, 0x8
.globl D_800A08D0
D_800A08D0:
    .incbin "orig/psx/img/FIELD.BIN", 0x8D0, 0xC
.globl D_800A08DC
D_800A08DC:
    .incbin "orig/psx/img/FIELD.BIN", 0x8DC, 0x8
.globl D_800A08E4
D_800A08E4:
    .incbin "orig/psx/img/FIELD.BIN", 0x8E4, 0x8
.globl D_800A08EC
D_800A08EC:
    .incbin "orig/psx/img/FIELD.BIN", 0x8EC, 0x8
.globl D_800A08F4
D_800A08F4:
    .incbin "orig/psx/img/FIELD.BIN", 0x8F4, 0x8
.globl D_800A08FC
D_800A08FC:
    .incbin "orig/psx/img/FIELD.BIN", 0x8FC, 0x4
.globl D_800A0900
D_800A0900:
    .incbin "orig/psx/img/FIELD.BIN", 0x900, 0x8
.globl D_800A0908
D_800A0908:
    .incbin "orig/psx/img/FIELD.BIN", 0x908, 0x8
.globl D_800A0910
D_800A0910:
    .incbin "orig/psx/img/FIELD.BIN", 0x910, 0x8
.globl D_800A0918
D_800A0918:
    .incbin "orig/psx/img/FIELD.BIN", 0x918, 0x8
.globl D_800A0920
D_800A0920:
    .incbin "orig/psx/img/FIELD.BIN", 0x920, 0x4
.globl D_800A0924
D_800A0924:
    .incbin "orig/psx/img/FIELD.BIN", 0x924, 0x8
.globl D_800A092C
D_800A092C:
    .incbin "orig/psx/img/FIELD.BIN", 0x92C, 0x8
.globl D_800A0934
D_800A0934:
    .incbin "orig/psx/img/FIELD.BIN", 0x934, 0x8
.globl D_800A093C
D_800A093C:
    .incbin "orig/psx/img/FIELD.BIN", 0x93C, 0x8
.globl D_800A0944
D_800A0944:
    .incbin "orig/psx/img/FIELD.BIN", 0x944, 0x8
.globl D_800A094C
D_800A094C:
    .incbin "orig/psx/img/FIELD.BIN", 0x94C, 0x8
.globl D_800A0954
D_800A0954:
    .incbin "orig/psx/img/FIELD.BIN", 0x954, 0x8
.globl D_800A095C
D_800A095C:
    .incbin "orig/psx/img/FIELD.BIN", 0x95C, 0x8
.globl D_800A0964
D_800A0964:
    .incbin "orig/psx/img/FIELD.BIN", 0x964, 0x8
.globl D_800A096C
D_800A096C:
    .incbin "orig/psx/img/FIELD.BIN", 0x96C, 0x8
.globl D_800A0974
D_800A0974:
    .incbin "orig/psx/img/FIELD.BIN", 0x974, 0x8
.globl D_800A097C
D_800A097C:
    .incbin "orig/psx/img/FIELD.BIN", 0x97C, 0x8
.globl D_800A0984
D_800A0984:
    .incbin "orig/psx/img/FIELD.BIN", 0x984, 0x8
.globl D_800A098C
D_800A098C:
    .incbin "orig/psx/img/FIELD.BIN", 0x98C, 0x8
.globl D_800A0994
D_800A0994:
    .incbin "orig/psx/img/FIELD.BIN", 0x994, 0x8
.globl D_800A099C
D_800A099C:
    .incbin "orig/psx/img/FIELD.BIN", 0x99C, 0x8
.globl D_800A09A4
D_800A09A4:
    .incbin "orig/psx/img/FIELD.BIN", 0x9A4, 0x8
.globl D_800A09AC
D_800A09AC:
    .incbin "orig/psx/img/FIELD.BIN", 0x9AC, 0x8
.globl D_800A09B4
D_800A09B4:
    .incbin "orig/psx/img/FIELD.BIN", 0x9B4, 0x8
.globl D_800A09BC
D_800A09BC:
    .incbin "orig/psx/img/FIELD.BIN", 0x9BC, 0x8
.globl D_800A09C4
D_800A09C4:
    .incbin "orig/psx/img/FIELD.BIN", 0x9C4, 0x8
.globl D_800A09CC
D_800A09CC:
    .incbin "orig/psx/img/FIELD.BIN", 0x9CC, 0x8
.globl D_800A09D4
D_800A09D4:
    .incbin "orig/psx/img/FIELD.BIN", 0x9D4, 0x8
.globl D_800A09DC
D_800A09DC:
    .incbin "orig/psx/img/FIELD.BIN", 0x9DC, 0x8
.globl D_800A09E4
D_800A09E4:
    .incbin "orig/psx/img/FIELD.BIN", 0x9E4, 0x8
.globl D_800A09EC
D_800A09EC:
    .incbin "orig/psx/img/FIELD.BIN", 0x9EC, 0x8
.globl D_800A09F4
D_800A09F4:
    .incbin "orig/psx/img/FIELD.BIN", 0x9F4, 0x8
.globl D_800A09FC
D_800A09FC:
    .incbin "orig/psx/img/FIELD.BIN", 0x9FC, 0x8
.globl D_800A0A04
D_800A0A04:
    .incbin "orig/psx/img/FIELD.BIN", 0xA04, 0x8
.globl D_800A0A0C
D_800A0A0C:
    .incbin "orig/psx/img/FIELD.BIN", 0xA0C, 0x8
.globl D_800A0A14
D_800A0A14:
    .incbin "orig/psx/img/FIELD.BIN", 0xA14, 0x8
.globl D_800A0A1C
D_800A0A1C:
    .incbin "orig/psx/img/FIELD.BIN", 0xA1C, 0x8
.globl D_800A0A24
D_800A0A24:
    .incbin "orig/psx/img/FIELD.BIN", 0xA24, 0x4
.globl D_800A0A28
D_800A0A28:
    .incbin "orig/psx/img/FIELD.BIN", 0xA28, 0x8
.globl D_800A0A30
D_800A0A30:
    .incbin "orig/psx/img/FIELD.BIN", 0xA30, 0x8
.globl D_800A0A38
D_800A0A38:
    .incbin "orig/psx/img/FIELD.BIN", 0xA38, 0x8
.globl D_800A0A40
D_800A0A40:
    .incbin "orig/psx/img/FIELD.BIN", 0xA40, 0x8
.globl D_800A0A48
D_800A0A48:
    .incbin "orig/psx/img/FIELD.BIN", 0xA48, 0x8
.globl D_800A0A50
D_800A0A50:
    .incbin "orig/psx/img/FIELD.BIN", 0xA50, 0x8
.globl D_800A0A58
D_800A0A58:
    .incbin "orig/psx/img/FIELD.BIN", 0xA58, 0x8
.globl D_800A0A60
D_800A0A60:
    .incbin "orig/psx/img/FIELD.BIN", 0xA60, 0x8
.globl D_800A0A68
D_800A0A68:
    .incbin "orig/psx/img/FIELD.BIN", 0xA68, 0x8
.globl D_800A0A70
D_800A0A70:
    .incbin "orig/psx/img/FIELD.BIN", 0xA70, 0x8
.globl D_800A0A78
D_800A0A78:
    .incbin "orig/psx/img/FIELD.BIN", 0xA78, 0x8
.globl D_800A0A80
D_800A0A80:
    .incbin "orig/psx/img/FIELD.BIN", 0xA80, 0x8
.globl D_800A0A88
D_800A0A88:
    .incbin "orig/psx/img/FIELD.BIN", 0xA88, 0x8
.globl D_800A0A90
D_800A0A90:
    .incbin "orig/psx/img/FIELD.BIN", 0xA90, 0x8
.globl D_800A0A98
D_800A0A98:
    .incbin "orig/psx/img/FIELD.BIN", 0xA98, 0x8
.globl D_800A0AA0
D_800A0AA0:
    .incbin "orig/psx/img/FIELD.BIN", 0xAA0, 0x4
.globl D_800A0AA4
D_800A0AA4:
    .incbin "orig/psx/img/FIELD.BIN", 0xAA4, 0x4
.globl D_800A0AA8
D_800A0AA8:
    .incbin "orig/psx/img/FIELD.BIN", 0xAA8, 0x4
.globl D_800A0AAC
D_800A0AAC:
    .incbin "orig/psx/img/FIELD.BIN", 0xAAC, 0x8
.globl D_800A0AB4
D_800A0AB4:
    .incbin "orig/psx/img/FIELD.BIN", 0xAB4, 0x4
.globl D_800A0AB8
D_800A0AB8:
    .incbin "orig/psx/img/FIELD.BIN", 0xAB8, 0x8
.globl D_800A0AC0
D_800A0AC0:
    .incbin "orig/psx/img/FIELD.BIN", 0xAC0, 0x8
.globl D_800A0AC8
D_800A0AC8:
    .incbin "orig/psx/img/FIELD.BIN", 0xAC8, 0x8
.globl D_800A0AD0
D_800A0AD0:
    .incbin "orig/psx/img/FIELD.BIN", 0xAD0, 0x8
.globl D_800A0AD8
D_800A0AD8:
    .incbin "orig/psx/img/FIELD.BIN", 0xAD8, 0x8
.globl D_800A0AE0
D_800A0AE0:
    .incbin "orig/psx/img/FIELD.BIN", 0xAE0, 0x8
.globl D_800A0AE8
D_800A0AE8:
    .incbin "orig/psx/img/FIELD.BIN", 0xAE8, 0x8
.globl D_800A0AF0
D_800A0AF0:
    .incbin "orig/psx/img/FIELD.BIN", 0xAF0, 0x8
.globl D_800A0AF8
D_800A0AF8:
    .incbin "orig/psx/img/FIELD.BIN", 0xAF8, 0x4
.globl D_800A0AFC
D_800A0AFC:
    .incbin "orig/psx/img/FIELD.BIN", 0xAFC, 0x8
.globl D_800A0B04
D_800A0B04:
    .incbin "orig/psx/img/FIELD.BIN", 0xB04, 0x4
.globl D_800A0B08
D_800A0B08:
    .incbin "orig/psx/img/FIELD.BIN", 0xB08, 0x4
.globl D_800A0B0C
D_800A0B0C:
    .incbin "orig/psx/img/FIELD.BIN", 0xB0C, 0x4
.globl D_800A0B10
D_800A0B10:
    .incbin "orig/psx/img/FIELD.BIN", 0xB10, 0x8
.globl D_800A0B18
D_800A0B18:
    .incbin "orig/psx/img/FIELD.BIN", 0xB18, 0x8
.globl D_800A0B20
D_800A0B20:
    .incbin "orig/psx/img/FIELD.BIN", 0xB20, 0x8
.globl D_800A0B28
D_800A0B28:
    .incbin "orig/psx/img/FIELD.BIN", 0xB28, 0x8
.globl D_800A0B30
D_800A0B30:
    .incbin "orig/psx/img/FIELD.BIN", 0xB30, 0x8
.globl D_800A0B38
D_800A0B38:
    .incbin "orig/psx/img/FIELD.BIN", 0xB38, 0x8
.globl D_800A0B40
D_800A0B40:
    .incbin "orig/psx/img/FIELD.BIN", 0xB40, 0x8
.globl D_800A0B48
D_800A0B48:
    .incbin "orig/psx/img/FIELD.BIN", 0xB48, 0x8
.globl D_800A0B50
D_800A0B50:
    .incbin "orig/psx/img/FIELD.BIN", 0xB50, 0x8
.globl D_800A0B58
D_800A0B58:
    .incbin "orig/psx/img/FIELD.BIN", 0xB58, 0x4
.globl D_800A0B5C
D_800A0B5C:
    .incbin "orig/psx/img/FIELD.BIN", 0xB5C, 0x8
.globl D_800A0B64
D_800A0B64:
    .incbin "orig/psx/img/FIELD.BIN", 0xB64, 0x4
.globl D_800A0B68
D_800A0B68:
    .incbin "orig/psx/img/FIELD.BIN", 0xB68, 0x8
.globl D_800A0B70
D_800A0B70:
    .incbin "orig/psx/img/FIELD.BIN", 0xB70, 0x8
.globl D_800A0B78
D_800A0B78:
    .incbin "orig/psx/img/FIELD.BIN", 0xB78, 0x8
.globl D_800A0B80
D_800A0B80:
    .incbin "orig/psx/img/FIELD.BIN", 0xB80, 0x4
.globl D_800A0B84
D_800A0B84:
    .incbin "orig/psx/img/FIELD.BIN", 0xB84, 0x8
.globl D_800A0B8C
D_800A0B8C:
    .incbin "orig/psx/img/FIELD.BIN", 0xB8C, 0x8
.globl D_800A0B94
D_800A0B94:
    .incbin "orig/psx/img/FIELD.BIN", 0xB94, 0x8
.globl D_800A0B9C
D_800A0B9C:
    .incbin "orig/psx/img/FIELD.BIN", 0xB9C, 0x4
.globl D_800A0BA0
D_800A0BA0:
    .incbin "orig/psx/img/FIELD.BIN", 0xBA0, 0x8
.globl D_800A0BA8
D_800A0BA8:
    .incbin "orig/psx/img/FIELD.BIN", 0xBA8, 0x8
.globl D_800A0BB0
D_800A0BB0:
    .incbin "orig/psx/img/FIELD.BIN", 0xBB0, 0x8
.globl D_800A0BB8
D_800A0BB8:
    .incbin "orig/psx/img/FIELD.BIN", 0xBB8, 0x8
.globl D_800A0BC0
D_800A0BC0:
    .incbin "orig/psx/img/FIELD.BIN", 0xBC0, 0x8
.globl D_800A0BC8
D_800A0BC8:
    .incbin "orig/psx/img/FIELD.BIN", 0xBC8, 0x8
.globl D_800A0BD0
D_800A0BD0:
    .incbin "orig/psx/img/FIELD.BIN", 0xBD0, 0x8
.globl D_800A0BD8
D_800A0BD8:
    .incbin "orig/psx/img/FIELD.BIN", 0xBD8, 0x8
.globl D_800A0BE0
D_800A0BE0:
    .incbin "orig/psx/img/FIELD.BIN", 0xBE0, 0x8
.globl D_800A0BE8
D_800A0BE8:
    .incbin "orig/psx/img/FIELD.BIN", 0xBE8, 0x8
.globl D_800A0BF0
D_800A0BF0:
    .incbin "orig/psx/img/FIELD.BIN", 0xBF0, 0x8
.globl D_800A0BF8
D_800A0BF8:
    .incbin "orig/psx/img/FIELD.BIN", 0xBF8, 0x8
.globl D_800A0C00
D_800A0C00:
    .incbin "orig/psx/img/FIELD.BIN", 0xC00, 0x8
.globl D_800A0C08
D_800A0C08:
    .incbin "orig/psx/img/FIELD.BIN", 0xC08, 0x8
.globl D_800A0C10
D_800A0C10:
    .incbin "orig/psx/img/FIELD.BIN", 0xC10, 0x8
.globl D_800A0C18
D_800A0C18:
    .incbin "orig/psx/img/FIELD.BIN", 0xC18, 0x8
.globl D_800A0C20
D_800A0C20:
    .incbin "orig/psx/img/FIELD.BIN", 0xC20, 0x8
.globl D_800A0C28
D_800A0C28:
    .incbin "orig/psx/img/FIELD.BIN", 0xC28, 0x8
.globl D_800A0C30
D_800A0C30:
    .incbin "orig/psx/img/FIELD.BIN", 0xC30, 0x8
.globl D_800A0C38
D_800A0C38:
    .incbin "orig/psx/img/FIELD.BIN", 0xC38, 0x8
.globl D_800A0C40
D_800A0C40:
    .incbin "orig/psx/img/FIELD.BIN", 0xC40, 0x8
.globl D_800A0C48
D_800A0C48:
    .incbin "orig/psx/img/FIELD.BIN", 0xC48, 0x8
.globl D_800A0C50
D_800A0C50:
    .incbin "orig/psx/img/FIELD.BIN", 0xC50, 0x8
.globl D_800A0C58
D_800A0C58:
    .incbin "orig/psx/img/FIELD.BIN", 0xC58, 0x8
.globl D_800A0C60
D_800A0C60:
    .incbin "orig/psx/img/FIELD.BIN", 0xC60, 0x8
.globl D_800A0C68
D_800A0C68:
    .incbin "orig/psx/img/FIELD.BIN", 0xC68, 0x8
.globl D_800A0C70
D_800A0C70:
    .incbin "orig/psx/img/FIELD.BIN", 0xC70, 0x8
.globl D_800A0C78
D_800A0C78:
    .incbin "orig/psx/img/FIELD.BIN", 0xC78, 0x8
.globl D_800A0C80
D_800A0C80:
    .incbin "orig/psx/img/FIELD.BIN", 0xC80, 0x8
.globl D_800A0C88
D_800A0C88:
    .incbin "orig/psx/img/FIELD.BIN", 0xC88, 0x4
.globl D_800A0C8C
D_800A0C8C:
    .incbin "orig/psx/img/FIELD.BIN", 0xC8C, 0x8
.globl D_800A0C94
D_800A0C94:
    .incbin "orig/psx/img/FIELD.BIN", 0xC94, 0x8
.globl D_800A0C9C
D_800A0C9C:
    .incbin "orig/psx/img/FIELD.BIN", 0xC9C, 0x8
.globl D_800A0CA4
D_800A0CA4:
    .incbin "orig/psx/img/FIELD.BIN", 0xCA4, 0x8
.globl D_800A0CAC
D_800A0CAC:
    .incbin "orig/psx/img/FIELD.BIN", 0xCAC, 0x8
.globl D_800A0CB4
D_800A0CB4:
    .incbin "orig/psx/img/FIELD.BIN", 0xCB4, 0x8
.globl D_800A0CBC
D_800A0CBC:
    .incbin "orig/psx/img/FIELD.BIN", 0xCBC, 0x8
.globl D_800A0CC4
D_800A0CC4:
    .incbin "orig/psx/img/FIELD.BIN", 0xCC4, 0x8
.globl D_800A0CCC
D_800A0CCC:
    .incbin "orig/psx/img/FIELD.BIN", 0xCCC, 0xC
.globl D_800A0CD8
D_800A0CD8:
    .incbin "orig/psx/img/FIELD.BIN", 0xCD8, 0xC
.globl D_800A0CE4
D_800A0CE4:
    .incbin "orig/psx/img/FIELD.BIN", 0xCE4, 0x8
.globl D_800A0CEC
D_800A0CEC:
    .incbin "orig/psx/img/FIELD.BIN", 0xCEC, 0xC
.globl D_800A0CF8
D_800A0CF8:
    .incbin "orig/psx/img/FIELD.BIN", 0xCF8, 0xC
.globl D_800A0D04
D_800A0D04:
    .incbin "orig/psx/img/FIELD.BIN", 0xD04, 0x8
.globl D_800A0D0C
D_800A0D0C:
    .incbin "orig/psx/img/FIELD.BIN", 0xD0C, 0x8
.globl D_800A0D14
D_800A0D14:
    .incbin "orig/psx/img/FIELD.BIN", 0xD14, 0x8
.globl D_800A0D1C
D_800A0D1C:
    .incbin "orig/psx/img/FIELD.BIN", 0xD1C, 0x8
.globl D_800A0D24
D_800A0D24:
    .incbin "orig/psx/img/FIELD.BIN", 0xD24, 0x8
.globl D_800A0D2C
D_800A0D2C:
    .incbin "orig/psx/img/FIELD.BIN", 0xD2C, 0x8
.globl D_800A0D34
D_800A0D34:
    .incbin "orig/psx/img/FIELD.BIN", 0xD34, 0x8
.globl D_800A0D3C
D_800A0D3C:
    .incbin "orig/psx/img/FIELD.BIN", 0xD3C, 0xC
.globl D_800A0D48
D_800A0D48:
    .incbin "orig/psx/img/FIELD.BIN", 0xD48, 0xC
.globl D_800A0D54
D_800A0D54:
    .incbin "orig/psx/img/FIELD.BIN", 0xD54, 0xC
.globl D_800A0D60
D_800A0D60:
    .incbin "orig/psx/img/FIELD.BIN", 0xD60, 0xC
.globl D_800A0D6C
D_800A0D6C:
    .incbin "orig/psx/img/FIELD.BIN", 0xD6C, 0xC
.globl D_800A0D78
D_800A0D78:
    .incbin "orig/psx/img/FIELD.BIN", 0xD78, 0xC
.globl D_800A0D84
D_800A0D84:
    .incbin "orig/psx/img/FIELD.BIN", 0xD84, 0xC
.globl D_800A0D90
D_800A0D90:
    .incbin "orig/psx/img/FIELD.BIN", 0xD90, 0xC
.globl D_800A0D9C
D_800A0D9C:
    .incbin "orig/psx/img/FIELD.BIN", 0xD9C, 0xC
.globl D_800A0DA8
D_800A0DA8:
    .incbin "orig/psx/img/FIELD.BIN", 0xDA8, 0xC

# @data field 800A0DE0 D_800A0DE0
.section .data.D_800A0DE0, "aw", @progbits
.globl D_800A0DE0
D_800A0DE0:
    .incbin "orig/psx/img/FIELD.BIN", 0xDE0, 0x8
.globl D_800A0DE8
D_800A0DE8:
    .incbin "orig/psx/img/FIELD.BIN", 0xDE8, 0xC

# @data field 800A0E20 D_800A0E20
.section .data.D_800A0E20, "aw", @progbits
.globl D_800A0E20
D_800A0E20:
    .incbin "orig/psx/img/FIELD.BIN", 0xE20, 0x8
.globl D_800A0E28
D_800A0E28:
    .incbin "orig/psx/img/FIELD.BIN", 0xE28, 0x8
.globl D_800A0E30
D_800A0E30:
    .incbin "orig/psx/img/FIELD.BIN", 0xE30, 0x8
.globl D_800A0E38
D_800A0E38:
    .incbin "orig/psx/img/FIELD.BIN", 0xE38, 0x8
.globl D_800A0E40
D_800A0E40:
    .incbin "orig/psx/img/FIELD.BIN", 0xE40, 0x8
.globl D_800A0E48
D_800A0E48:
    .incbin "orig/psx/img/FIELD.BIN", 0xE48, 0x8
.globl D_800A0E50
D_800A0E50:
    .incbin "orig/psx/img/FIELD.BIN", 0xE50, 0x8
.globl D_800A0E58
D_800A0E58:
    .incbin "orig/psx/img/FIELD.BIN", 0xE58, 0x8
.globl D_800A0E60
D_800A0E60:
    .incbin "orig/psx/img/FIELD.BIN", 0xE60, 0x8
.globl D_800A0E68
D_800A0E68:
    .incbin "orig/psx/img/FIELD.BIN", 0xE68, 0x8
.globl D_800A0E70
D_800A0E70:
    .incbin "orig/psx/img/FIELD.BIN", 0xE70, 0x8
.globl D_800A0E78
D_800A0E78:
    .incbin "orig/psx/img/FIELD.BIN", 0xE78, 0x8
.globl D_800A0E80
D_800A0E80:
    .incbin "orig/psx/img/FIELD.BIN", 0xE80, 0x8
.globl D_800A0E88
D_800A0E88:
    .incbin "orig/psx/img/FIELD.BIN", 0xE88, 0x8
.globl D_800A0E90
D_800A0E90:
    .incbin "orig/psx/img/FIELD.BIN", 0xE90, 0x8
.globl D_800A0E98
D_800A0E98:
    .incbin "orig/psx/img/FIELD.BIN", 0xE98, 0x8
.globl D_800A0EA0
D_800A0EA0:
    .incbin "orig/psx/img/FIELD.BIN", 0xEA0, 0x8
.globl D_800A0EA8
D_800A0EA8:
    .incbin "orig/psx/img/FIELD.BIN", 0xEA8, 0x8
.globl D_800A0EB0
D_800A0EB0:
    .incbin "orig/psx/img/FIELD.BIN", 0xEB0, 0x8
.globl D_800A0EB8
D_800A0EB8:
    .incbin "orig/psx/img/FIELD.BIN", 0xEB8, 0x8
.globl D_800A0EC0
D_800A0EC0:
    .incbin "orig/psx/img/FIELD.BIN", 0xEC0, 0x8
.globl D_800A0EC8
D_800A0EC8:
    .incbin "orig/psx/img/FIELD.BIN", 0xEC8, 0x8
.globl D_800A0ED0
D_800A0ED0:
    .incbin "orig/psx/img/FIELD.BIN", 0xED0, 0x8
.globl D_800A0ED8
D_800A0ED8:
    .incbin "orig/psx/img/FIELD.BIN", 0xED8, 0xC

# @data field 800A0F10 D_800A0F10
.section .data.D_800A0F10, "aw", @progbits
.globl D_800A0F10
D_800A0F10:
    .incbin "orig/psx/img/FIELD.BIN", 0xF10, 0x8
.globl D_800A0F18
D_800A0F18:
    .incbin "orig/psx/img/FIELD.BIN", 0xF18, 0x8
.globl D_800A0F20
D_800A0F20:
    .incbin "orig/psx/img/FIELD.BIN", 0xF20, 0x8
.globl D_800A0F28
D_800A0F28:
    .incbin "orig/psx/img/FIELD.BIN", 0xF28, 0x8
.globl D_800A0F30
D_800A0F30:
    .incbin "orig/psx/img/FIELD.BIN", 0xF30, 0x8
.globl D_800A0F38
D_800A0F38:
    .incbin "orig/psx/img/FIELD.BIN", 0xF38, 0x8
.globl D_800A0F40
D_800A0F40:
    .incbin "orig/psx/img/FIELD.BIN", 0xF40, 0x8
.globl D_800A0F48
D_800A0F48:
    .incbin "orig/psx/img/FIELD.BIN", 0xF48, 0x8
.globl D_800A0F50
D_800A0F50:
    .incbin "orig/psx/img/FIELD.BIN", 0xF50, 0x8
.globl D_800A0F58
D_800A0F58:
    .incbin "orig/psx/img/FIELD.BIN", 0xF58, 0x4
.globl D_800A0F5C
D_800A0F5C:
    .incbin "orig/psx/img/FIELD.BIN", 0xF5C, 0x4
.globl D_800A0F60
D_800A0F60:
    .incbin "orig/psx/img/FIELD.BIN", 0xF60, 0x8
.globl D_800A0F68
D_800A0F68:
    .incbin "orig/psx/img/FIELD.BIN", 0xF68, 0x8
.globl D_800A0F70
D_800A0F70:
    .incbin "orig/psx/img/FIELD.BIN", 0xF70, 0x4
.globl D_800A0F74
D_800A0F74:
    .incbin "orig/psx/img/FIELD.BIN", 0xF74, 0x4
.globl D_800A0F78
D_800A0F78:
    .incbin "orig/psx/img/FIELD.BIN", 0xF78, 0x4
.globl D_800A0F7C
D_800A0F7C:
    .incbin "orig/psx/img/FIELD.BIN", 0xF7C, 0x4
.globl D_800A0F80
D_800A0F80:
    .incbin "orig/psx/img/FIELD.BIN", 0xF80, 0x8
.globl D_800A0F88
D_800A0F88:
    .incbin "orig/psx/img/FIELD.BIN", 0xF88, 0x8
.globl D_800A0F90
D_800A0F90:
    .incbin "orig/psx/img/FIELD.BIN", 0xF90, 0x8
.globl D_800A0F98
D_800A0F98:
    .incbin "orig/psx/img/FIELD.BIN", 0xF98, 0x8
.globl D_800A0FA0
D_800A0FA0:
    .incbin "orig/psx/img/FIELD.BIN", 0xFA0, 0x8
.globl D_800A0FA8
D_800A0FA8:
    .incbin "orig/psx/img/FIELD.BIN", 0xFA8, 0x8
.globl D_800A0FB0
D_800A0FB0:
    .incbin "orig/psx/img/FIELD.BIN", 0xFB0, 0x8
.globl D_800A0FB8
D_800A0FB8:
    .incbin "orig/psx/img/FIELD.BIN", 0xFB8, 0x8
.globl D_800A0FC0
D_800A0FC0:
    .incbin "orig/psx/img/FIELD.BIN", 0xFC0, 0x8
.globl D_800A0FC8
D_800A0FC8:
    .incbin "orig/psx/img/FIELD.BIN", 0xFC8, 0x8
.globl D_800A0FD0
D_800A0FD0:
    .incbin "orig/psx/img/FIELD.BIN", 0xFD0, 0x8
.globl D_800A0FD8
D_800A0FD8:
    .incbin "orig/psx/img/FIELD.BIN", 0xFD8, 0x8
.globl D_800A0FE0
D_800A0FE0:
    .incbin "orig/psx/img/FIELD.BIN", 0xFE0, 0x8
.globl D_800A0FE8
D_800A0FE8:
    .incbin "orig/psx/img/FIELD.BIN", 0xFE8, 0x8
.globl D_800A0FF0
D_800A0FF0:
    .incbin "orig/psx/img/FIELD.BIN", 0xFF0, 0x8
.globl D_800A0FF8
D_800A0FF8:
    .incbin "orig/psx/img/FIELD.BIN", 0xFF8, 0x10

# @data field 800A103C D_800A103C
.section .data.D_800A103C, "aw", @progbits
.globl D_800A103C
D_800A103C:
    .incbin "orig/psx/img/FIELD.BIN", 0x103C, 0x10
.globl D_800A104C
D_800A104C:
    .incbin "orig/psx/img/FIELD.BIN", 0x104C, 0x14

# @data field 800A109C D_800A109C
.section .data.D_800A109C, "aw", @progbits
.globl D_800A109C
D_800A109C:
    .incbin "orig/psx/img/FIELD.BIN", 0x109C, 0x4

# @data field 800A10DC D_800A10DC
.section .data.D_800A10DC, "aw", @progbits
.globl D_800A10DC
D_800A10DC:
    .incbin "orig/psx/img/FIELD.BIN", 0x10DC, 0x10
.globl D_800A10EC
D_800A10EC:
    .incbin "orig/psx/img/FIELD.BIN", 0x10EC, 0xC
.globl D_800A10F8
D_800A10F8:
    .incbin "orig/psx/img/FIELD.BIN", 0x10F8, 0x8
.globl D_800A1100
D_800A1100:
    .incbin "orig/psx/img/FIELD.BIN", 0x1100, 0x8
.globl D_800A1108
D_800A1108:
    .incbin "orig/psx/img/FIELD.BIN", 0x1108, 0x8

# @data field 800A12A8 D_800A12A8
.section .data.D_800A12A8, "aw", @progbits
.globl D_800A12A8
D_800A12A8:
    .incbin "orig/psx/img/FIELD.BIN", 0x12A8, 0x8
.globl D_800A12B0
D_800A12B0:
    .incbin "orig/psx/img/FIELD.BIN", 0x12B0, 0x8
.globl D_800A12B8
D_800A12B8:
    .incbin "orig/psx/img/FIELD.BIN", 0x12B8, 0x8
.globl D_800A12C0
D_800A12C0:
    .incbin "orig/psx/img/FIELD.BIN", 0x12C0, 0x8
.globl D_800A12C8
D_800A12C8:
    .incbin "orig/psx/img/FIELD.BIN", 0x12C8, 0x8
.globl D_800A12D0
D_800A12D0:
    .incbin "orig/psx/img/FIELD.BIN", 0x12D0, 0xC
.globl D_800A12DC
D_800A12DC:
    .incbin "orig/psx/img/FIELD.BIN", 0x12DC, 0xC

# @data field 800DA5B8 field_file_places
.section .data.field_file_places, "aw", @progbits
.globl field_file_places
field_file_places:
    .incbin "orig/psx/img/FIELD.BIN", 0x3A5B8, 0x8
.globl field_picture_places
field_picture_places:
    .incbin "orig/psx/img/FIELD.BIN", 0x3A5C0, 0x4
.globl D_800DA5C4
D_800DA5C4:
    .incbin "orig/psx/img/FIELD.BIN", 0x3A5C4, 0x4
.globl field_files
field_files:
    .incbin "orig/psx/img/FIELD.BIN", 0x3A5C8, 0x49B8
.globl other_picture_sector
other_picture_sector:
    .incbin "orig/psx/img/FIELD.BIN", 0x3EF80, 0x4
.globl other_picture_size
other_picture_size:
    .incbin "orig/psx/img/FIELD.BIN", 0x3EF84, 0x4
.globl arctangent_table
arctangent_table:
    .incbin "orig/psx/img/FIELD.BIN", 0x3EF88, 0x104
.globl character_files
character_files:
    .incbin "orig/psx/img/FIELD.BIN", 0x3F08C, 0x48
.globl model_pictures_file
model_pictures_file:
    .incbin "orig/psx/img/FIELD.BIN", 0x3F0D4, 0x8
    .word ModelFaceSet
    .word ModelSeeThroughSet
    .word ModelTint
    .word ModelLight
    .word ModelLimitTint
    .word ModelLampLight
    .word ModelTintFade
    .word ModelLightKeep
    .word ModelLimitTintFade
    .word ModelWaterStep
    .word ModelShowParts
    .word ModelMixByDepth
    .word ModelCutAtPlane
    .word ModelCirclingLight
.globl model_buffer
model_buffer:
    .incbin "orig/psx/img/FIELD.BIN", 0x3F114, 0x4
.globl model_ot
model_ot:
    .incbin "orig/psx/img/FIELD.BIN", 0x3F118, 0x4
.globl model_effect_routines
model_effect_routines:
    .incbin "orig/psx/img/FIELD.BIN", 0x3F11C, 0x4
.globl sine_table
sine_table:
    .incbin "orig/psx/img/FIELD.BIN", 0x3F120, 0x2
.globl D_800DF122
D_800DF122:
    .incbin "orig/psx/img/FIELD.BIN", 0x3F122, 0x3FE
.globl model_normals
model_normals:
    .incbin "orig/psx/img/FIELD.BIN", 0x3F520, 0x780
.globl model_pictures
model_pictures:
    .incbin "orig/psx/img/FIELD.BIN", 0x3FCA0, 0x4
.globl model_eye_pictures
model_eye_pictures:
    .incbin "orig/psx/img/FIELD.BIN", 0x3FCA4, 0xF0
.globl model_mouth_pictures
model_mouth_pictures:
    .incbin "orig/psx/img/FIELD.BIN", 0x3FD94, 0x68
.globl model_effect_state
model_effect_state:
    .incbin "orig/psx/img/FIELD.BIN", 0x3FDFC, 0x20
.globl D_800DFE1C
D_800DFE1C:
    .incbin "orig/psx/img/FIELD.BIN", 0x3FE1C, 0x1
.globl D_800DFE1D
D_800DFE1D:
    .incbin "orig/psx/img/FIELD.BIN", 0x3FE1D, 0x1
.globl D_800DFE1E
D_800DFE1E:
    .incbin "orig/psx/img/FIELD.BIN", 0x3FE1E, 0x1
.globl D_800DFE1F
D_800DFE1F:
    .incbin "orig/psx/img/FIELD.BIN", 0x3FE1F, 0x1
.globl D_800DFE20
D_800DFE20:
    .incbin "orig/psx/img/FIELD.BIN", 0x3FE20, 0x1
.globl D_800DFE21
D_800DFE21:
    .incbin "orig/psx/img/FIELD.BIN", 0x3FE21, 0x1
.globl D_800DFE22
D_800DFE22:
    .incbin "orig/psx/img/FIELD.BIN", 0x3FE22, 0x1
.globl D_800DFE23
D_800DFE23:
    .incbin "orig/psx/img/FIELD.BIN", 0x3FE23, 0x1
.globl D_800DFE24
D_800DFE24:
    .incbin "orig/psx/img/FIELD.BIN", 0x3FE24, 0x1
.globl D_800DFE25
D_800DFE25:
    .incbin "orig/psx/img/FIELD.BIN", 0x3FE25, 0x1
.globl D_800DFE26
D_800DFE26:
    .incbin "orig/psx/img/FIELD.BIN", 0x3FE26, 0x1
.globl D_800DFE27
D_800DFE27:
    .incbin "orig/psx/img/FIELD.BIN", 0x3FE27, 0x1
.globl D_800DFE28
D_800DFE28:
    .incbin "orig/psx/img/FIELD.BIN", 0x3FE28, 0x1
.globl D_800DFE29
D_800DFE29:
    .incbin "orig/psx/img/FIELD.BIN", 0x3FE29, 0x1
.globl D_800DFE2A
D_800DFE2A:
    .incbin "orig/psx/img/FIELD.BIN", 0x3FE2A, 0x1
.globl D_800DFE2B
D_800DFE2B:
    .incbin "orig/psx/img/FIELD.BIN", 0x3FE2B, 0x1
.globl D_800DFE2C
D_800DFE2C:
    .incbin "orig/psx/img/FIELD.BIN", 0x3FE2C, 0x1
.globl D_800DFE2D
D_800DFE2D:
    .incbin "orig/psx/img/FIELD.BIN", 0x3FE2D, 0x1
.globl D_800DFE2E
D_800DFE2E:
    .incbin "orig/psx/img/FIELD.BIN", 0x3FE2E, 0x1
.globl D_800DFE2F
D_800DFE2F:
    .incbin "orig/psx/img/FIELD.BIN", 0x3FE2F, 0x1
.globl D_800DFE30
D_800DFE30:
    .incbin "orig/psx/img/FIELD.BIN", 0x3FE30, 0x1
.globl D_800DFE31
D_800DFE31:
    .incbin "orig/psx/img/FIELD.BIN", 0x3FE31, 0x1
.globl D_800DFE32
D_800DFE32:
    .incbin "orig/psx/img/FIELD.BIN", 0x3FE32, 0x1
.globl D_800DFE33
D_800DFE33:
    .incbin "orig/psx/img/FIELD.BIN", 0x3FE33, 0x1
.globl D_800DFE34
D_800DFE34:
    .incbin "orig/psx/img/FIELD.BIN", 0x3FE34, 0x1
.globl D_800DFE35
D_800DFE35:
    .incbin "orig/psx/img/FIELD.BIN", 0x3FE35, 0x1
.globl D_800DFE36
D_800DFE36:
    .incbin "orig/psx/img/FIELD.BIN", 0x3FE36, 0x1
.globl D_800DFE37
D_800DFE37:
    .incbin "orig/psx/img/FIELD.BIN", 0x3FE37, 0x1
.globl D_800DFE38
D_800DFE38:
    .incbin "orig/psx/img/FIELD.BIN", 0x3FE38, 0x1
.globl D_800DFE39
D_800DFE39:
    .incbin "orig/psx/img/FIELD.BIN", 0x3FE39, 0x3
.globl D_800DFE3C
D_800DFE3C:
    .incbin "orig/psx/img/FIELD.BIN", 0x3FE3C, 0x3C0
.globl cut_points
cut_points:
    .incbin "orig/psx/img/FIELD.BIN", 0x401FC, 0x4
.globl water_rings
water_rings:
    .incbin "orig/psx/img/FIELD.BIN", 0x40200, 0x4
.globl model_file_place
model_file_place:
    .incbin "orig/psx/img/FIELD.BIN", 0x40204, 0x4
.globl hex_digits
hex_digits:
    .incbin "orig/psx/img/FIELD.BIN", 0x40208, 0x20
.globl opcode_handlers
opcode_handlers:
    .word EndScriptOpcode
    .word RequestScriptOpcode
    .word RequestScriptWaitStartOpcode
    .word RequestScriptWaitEndOpcode
    .word RequestPartyScriptOpcode
    .word RequestPartyScriptWaitStartOpcode
    .word RequestPartyScriptWaitEndOpcode
    .word ReturnToScriptOpcode
    .word GatherPartyOpcode
    .word SpreadPartyOpcode
    .word SetPartyFromVariablesOpcode
    .word GetPartyOpcode
    .word OpcodeBad
    .word OpcodeBad
    .word AskForDiscOpcode
    .word SpecialOpcode
    .word JumpAheadOpcode
    .word JumpAheadLongOpcode
    .word JumpBackOpcode
    .word JumpBackLongOpcode
    .word IfScriptByteOpcode
    .word IfScriptByteLongOpcode
    .word IfScriptWordOpcode
    .word IfScriptWordLongOpcode
    .word IfUnsignedScriptWordOpcode
    .word IfUnsignedScriptWordLongOpcode
    .word OpcodeBad
    .word OpcodeBad
    .word OpcodeBad
    .word OpcodeBad
    .word OpcodeBad
    .word OpcodeBad
    .word StartMinigameOpcode
    .word RunTutorialOpcode
    .word SetBattleModeWideOpcode
    .word GetBattleResultOpcode
    .word WaitFramesOpcode
    .word FadeToColourOpcode
    .word SwitchBlinkingOpcode
    .word SetBackgroundMovieOpcode
    .word StartModelEffectOpcode
    .word WaitForModelEffectOpcode
    .word WalkToPartyMemberOpcode
    .word SetLineSlideOpcode
    .word SetLayerDepthOpcode
    .word SetLayerSpeedOpcode
    .word CloseWindowOpcode
    .word ResizeWindowOpcode
    .word IfKeyHeldOpcode
    .word IfKeyPressedOpcode
    .word IfKeyReleasedOpcode
    .word LockPlayerOpcode
    .word FacePartyMemberOpcode
    .word TurnToPartyMemberOpcode
    .word AddWindowExtraOpcode
    .word SetWindowNumberOpcode
    .word SetCountdownOpcode
    .word AddGilOpcode
    .word TakeGilOpcode
    .word GetGilOpcode
    .word HealPartyOpcode
    .word HealPartyOpcode
    .word HealEverybodyOpcode
    .word HealPartyOpcode
    .word ShowMessageOpcode
    .word SetMessageVariableOpcode
    .word SetMessageVariableWideOpcode
    .word SetMapNameOpcode
    .word OpcodeBad
    .word AddMpOpcode
    .word OpcodeBad
    .word TakeMpOpcode
    .word AskQuestionOpcode
    .word OpenMenuOpcode
    .word SwitchMenuOpcode
    .word SetEncounterTableOpcode
    .word OpcodeBad
    .word AddHpOpcode
    .word OpcodeBad
    .word TakeHpOpcode
    .word SetWindowOpcode
    .word MoveWindowOpcode
    .word SetWindowModeOpcode
    .word ResetWindowOpcode
    .word RequestWindowCloseOpcode
    .word SetWindowRowsOpcode
    .word GetWindowColourOpcode
    .word SetWindowColourOpcode
    .word AddItemOpcode
    .word TakeItemOpcode
    .word CountItemOpcode
    .word AddMateriaOpcode
    .word TakeMateriaOpcode
    .word CountMateriaOpcode
    .word ShakeScreenOpcode
    .word NoOperationOpcode
    .word ChangeFieldOpcode
    .word SetScriptFlagOpcode
    .word ScrollToPlayerOpcode
    .word ScrollToEntityOpcode
    .word ScrollToPointOpcode
    .word EndScrollOpcode
    .word ScrollToPointSmoothOpcode
    .word WaitForScrollOpcode
    .word ScrollToPointEvenOpcode
    .word HideMapOpcode
    .word SetFocusHeightOpcode
    .word FadeScreenOpcode
    .word WaitForFadeOpcode
    .word LockTriangleOpcode
    .word GetPreviousFieldOpcode
    .word ScrollToPartyMemberOpcode
    .word StartBattleOpcode
    .word SwitchEncountersOpcode
    .word SetBattleModeOpcode
    .word GetPartyDirectionOpcode
    .word GetPartyCharacterOpcode
    .word GetPartyPositionOpcode
    .word AddByteCappedOpcode
    .word AddWordCappedOpcode
    .word SubtractByteCappedOpcode
    .word SubtractWordCappedOpcode
    .word IncreaseByteCappedOpcode
    .word IncreaseWordCappedOpcode
    .word DecreaseByteCappedOpcode
    .word DecreaseWordCappedOpcode
    .word SwitchTalkOpcode
    .word SeedRandomOpcode
    .word SetByteOpcode
    .word SetWordOpcode
    .word SetBitOpcode
    .word ClearBitOpcode
    .word ToggleBitOpcode
    .word AddByteOpcode
    .word AddWordOpcode
    .word SubtractByteOpcode
    .word SubtractWordOpcode
    .word MultiplyByteOpcode
    .word MultiplyWordOpcode
    .word DivideByteOpcode
    .word DivideWordOpcode
    .word RemainderByteOpcode
    .word RemainderWordOpcode
    .word AndByteOpcode
    .word AndWordOpcode
    .word OrByteOpcode
    .word OrWordOpcode
    .word ExclusiveOrByteOpcode
    .word ExclusiveOrWordOpcode
    .word IncreaseByteOpcode
    .word IncreaseWordOpcode
    .word DecreaseByteOpcode
    .word DecreaseWordOpcode
    .word RandomNumberOpcode
    .word GetLowByteOpcode
    .word GetHighByteOpcode
    .word JoinBytesOpcode
    .word SetArrayByteOpcode
    .word GetArrayByteOpcode
    .word FindArrayByteOpcode
    .word SetEntityCharacterOpcode
    .word TakeModelOpcode
    .word SetIdleAnimationOpcode
    .word PlayAnimationOpcode
    .word ShowModelOpcode
    .word PlaceModelOpcode
    .word PlaceModelKeepHeightOpcode
    .word PlaceModelKeepTriangleOpcode
    .word WalkToOpcode
    .word WalkToKeepFacingOpcode
    .word WalkToEntityOpcode
    .word TurnToEntityOpcode
    .word WaitForAnimationOpcode
    .word WalkToKeepAnimationOpcode
    .word PlayAnimationOpcode
    .word PlayAnimationHoldOpcode
    .word PlayAnimationPartOpcode
    .word PlayAnimationPartHoldOpcode
    .word SetWalkSpeedOpcode
    .word SetDirectionOpcode
    .word TurnToDirectionOpcode
    .word TurnToAngleOpcode
    .word FaceEntityOpcode
    .word GetEntityDirectionOpcode
    .word GetEntityPlaceOpcode
    .word GetEntityTriangleOpcode
    .word PlayAnimationHoldOpcode
    .word PlayAnimationPartOpcode
    .word PlayAnimationPartHoldOpcode
    .word SetAnimationSpeedOpcode
    .word OpcodeBad
    .word SetPlayerEntityOpcode
    .word JumpToOpcode
    .word GetEntityPositionOpcode
    .word ClimbLadderOpcode
    .word ShiftModelOpcode
    .word WaitForShiftOpcode
    .word SetTalkRadiusOpcode
    .word SetSolidRadiusOpcode
    .word SwitchSolidOpcode
    .word AddPartyMemberOpcode
    .word RemovePartyMemberOpcode
    .word SetPartyOpcode
    .word IfInPartyOpcode
    .word IfAvailableOpcode
    .word SetAvailableOpcode
    .word LockCharacterOpcode
    .word UnlockCharacterOpcode
    .word AddLineOpcode
    .word SwitchLineOpcode
    .word SwitchGatewaysOpcode
    .word MoveLineOpcode
    .word SineOpcode
    .word CosineOpcode
    .word SetTalkRadiusWideOpcode
    .word SetSolidRadiusWideOpcode
    .word PreloadFieldOpcode
    .word WaitForPreloadOpcode
    .word SoundCommandWideOpcode
    .word KeepFacingOpcode
    .word SetPlayerAnimationOpcode
    .word StopAnimationOpcode
    .word WaitForTurnOpcode
    .word MultiplyPalettePartColourOpcode
    .word ShowTileStateOpcode
    .word HideTileStateOpcode
    .word NextTileStateOpcode
    .word PreviousTileStateOpcode
    .word HideTileGroupOpcode
    .word StorePaletteOpcode
    .word LoadPaletteOpcode
    .word CopyPaletteOpcode
    .word RotatePaletteOpcode
    .word AddPaletteColourOpcode
    .word MultiplyPaletteColourOpcode
    .word StorePalettePartOpcode
    .word LoadPalettePartOpcode
    .word CopyPalettePartOpcode
    .word RotatePalettePartOpcode
    .word AddPalettePartColourOpcode
    .word PlayMusicOpcode
    .word PlaySoundOpcode
    .word SoundCommandOpcode
    .word PlayMusicSecondOpcode
    .word PlayMusicThirdOpcode
    .word LockMusicOpcode
    .word SetBattleMusicOpcode
    .word GetSoundStateOpcode
    .word PrepareMovieOpcode
    .word PlayMovieOpcode
    .word GetMovieFrameOpcode
    .word SwitchMovieCameraOpcode
    .word SetFieldMusicOpcode
    .word MusicCommandOpcode
    .word IsMusicPlayingOpcode
    .word GameOverOpcode
.globl actor_title
actor_title:
    .incbin "orig/psx/img/FIELD.BIN", 0x40628, 0x8
.globl word_title
word_title:
    .incbin "orig/psx/img/FIELD.BIN", 0x40630, 0x8
.globl random_numbers
random_numbers:
    .incbin "orig/psx/img/FIELD.BIN", 0x40638, 0x100
.globl number_letters
number_letters:
    .incbin "orig/psx/img/FIELD.BIN", 0x40738, 0x10
