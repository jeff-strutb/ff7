# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800C494C FadeToBlackTask
# WHAT IT DOES: Drawing task: takes the light out of the picture in 15 steps and then switches the screen off.
# HOW: The colour that is taken away grows by 16 each picture, up to 255. From the picture with all of it on the screen is
#      masked, and the task goes on.
# Entry: nothing. Exit: nothing.
.section .text.FadeToBlackTask, "ax", @progbits
.globl FadeToBlackTask
FadeToBlackTask:
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    sll $a3, $v0, 5
    lui $at, %hi(D_801621F2)
    addiu $at, $at, %lo(D_801621F2)
    addu $at, $at, $a3
    lh $v1, 0x0($at)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800C4A24
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800C4994
     nop
    beq $v1, $zero, .L800C49A8
     ori $v0, $zero, 0x1
    j .L800C4B50
     nop
.L800C4994:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800C4B20
     nop
    j .L800C4B50
     nop
.L800C49A8:
    lui $at, %hi(screenFadeRed)
    sh $zero, %lo(screenFadeRed)($at)
    lui $a0, %hi(screenFadeRed)
    lbu $a0, %lo(screenFadeRed)($a0)
    lui $at, %hi(screenFadeGreen)
    sh $zero, %lo(screenFadeGreen)($at)
    lui $a1, %hi(screenFadeGreen)
    lbu $a1, %lo(screenFadeGreen)($a1)
    lui $at, %hi(screenFadeBlue)
    sh $zero, %lo(screenFadeBlue)($at)
    lui $a2, %hi(screenFadeBlue)
    lbu $a2, %lo(screenFadeBlue)($a2)
    lui $at, %hi(D_801621F2)
    addiu $at, $at, %lo(D_801621F2)
    addu $at, $at, $a3
    sh $v0, 0x0($at)
    ori $v0, $zero, 0xF
    lui $at, %hi(D_801621F4)
    addiu $at, $at, %lo(D_801621F4)
    addu $at, $at, $a3
    sh $v0, 0x0($at)
    ori $v0, $zero, 0x10
    lui $at, %hi(D_801621F8)
    addiu $at, $at, %lo(D_801621F8)
    addu $at, $at, $a3
    sh $v0, 0x0($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(screenFlashOn)
    sb $v0, %lo(screenFlashOn)($at)
    j .L800C4AA4
     nop
.L800C4A24:
    lui $at, %hi(D_801621F4)
    addiu $at, $at, %lo(D_801621F4)
    addu $at, $at, $a3
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800C4A8C
     ori $v0, $zero, 0xFF
    lui $at, %hi(screenFadeRed)
    sh $v0, %lo(screenFadeRed)($at)
    lui $a0, %hi(screenFadeRed)
    lbu $a0, %lo(screenFadeRed)($a0)
    lui $at, %hi(screenFadeGreen)
    sh $v0, %lo(screenFadeGreen)($at)
    lui $a1, %hi(screenFadeGreen)
    lbu $a1, %lo(screenFadeGreen)($a1)
    lui $at, %hi(screenFadeBlue)
    sh $v0, %lo(screenFadeBlue)($at)
    lui $a2, %hi(screenFadeBlue)
    lbu $a2, %lo(screenFadeBlue)($a2)
    ori $v0, $zero, 0x2
    lui $at, %hi(D_801621F2)
    addiu $at, $at, %lo(D_801621F2)
    addu $at, $at, $a3
    sh $v0, 0x0($at)
    j .L800C4B38
     nop
.L800C4A8C:
    lui $a0, %hi(screenFadeRed)
    lbu $a0, %lo(screenFadeRed)($a0)
    lui $a1, %hi(screenFadeGreen)
    lbu $a1, %lo(screenFadeGreen)($a1)
    lui $a2, %hi(screenFadeBlue)
    lbu $a2, %lo(screenFadeBlue)($a2)
.L800C4AA4:
    jal CoverScreenWithBlack
     nop
    lui $v1, %hi(currentDrawTask)
    lh $v1, %lo(currentDrawTask)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    lui $v0, %hi(screenFadeRed)
    lhu $v0, %lo(screenFadeRed)($v0)
    sll $v1, $v1, 5
    lui $at, %hi(D_801621F4)
    addiu $at, $at, %lo(D_801621F4)
    addu $at, $at, $v1
    lhu $a0, 0x0($at)
    lui $at, %hi(D_801621F8)
    addiu $at, $at, %lo(D_801621F8)
    addu $at, $at, $v1
    lhu $a1, 0x0($at)
    addiu $a0, $a0, -0x1
    addu $v0, $v0, $a1
    lui $at, %hi(screenFadeRed)
    sh $v0, %lo(screenFadeRed)($at)
    lui $at, %hi(screenFadeBlue)
    sh $v0, %lo(screenFadeBlue)($at)
    lui $at, %hi(screenFadeGreen)
    sh $v0, %lo(screenFadeGreen)($at)
    lui $at, %hi(D_801621F4)
    addiu $at, $at, %lo(D_801621F4)
    addu $at, $at, $v1
    sh $a0, 0x0($at)
    j .L800C4B50
     nop
.L800C4B20:
    lui $a0, %hi(screenFadeRed)
    lbu $a0, %lo(screenFadeRed)($a0)
    lui $a1, %hi(screenFadeGreen)
    lbu $a1, %lo(screenFadeGreen)($a1)
    lui $a2, %hi(screenFadeBlue)
    lbu $a2, %lo(screenFadeBlue)($a2)
.L800C4B38:
    jal CoverScreenWithBlack
     nop
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal SetDispMask
     addu $a0, $zero, $zero
.L800C4B50:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800C4B60 DrawScreenBands
# WHAT IT DOES: Draws the bands that open the picture, and moves them on by one picture.
# HOW: Two bands go up and two go down, 4 lines each time. The inner one of each pair is shaded.
# Entry: the drawing task: valueA is the lower pair's place, eventNumber the upper pair's. Exit: nothing.
.section .text.DrawScreenBands, "ax", @progbits
.globl DrawScreenBands
DrawScreenBands:
    addiu $sp, $sp, -0x28
    sll $a0, $a0, 16
    sw $s1, 0x1C($sp)
    sra $s1, $a0, 11
    sw $ra, 0x20($sp)
    sw $s0, 0x18($sp)
    lui $at, %hi(D_801621F4)
    addiu $at, $at, %lo(D_801621F4)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800C4BB0
     addu $a0, $zero, $zero
    addiu $v0, $zero, -0x1
    lui $at, %hi(drawTasks)
    addiu $at, $at, %lo(drawTasks)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    j .L800C4CF8
     nop
.L800C4BB0:
    ori $a2, $zero, 0x140
    ori $a3, $zero, 0x2F
    lui $at, %hi(D_801621FA)
    addiu $at, $at, %lo(D_801621FA)
    addu $at, $at, $s1
    lh $a1, 0x0($at)
    lui $s0, %hi(bandShadeDark)
    addiu $s0, $s0, %lo(bandShadeDark)
    jal DrawScreenBand
     sw $s0, 0x10($sp)
    addu $a0, $zero, $zero
    ori $a2, $zero, 0x140
    lui $at, %hi(D_801621FA)
    addiu $at, $at, %lo(D_801621FA)
    addu $at, $at, $s1
    lhu $a1, 0x0($at)
    ori $a3, $zero, 0x20
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    lui $v0, %hi(bandShadeDarkAbove)
    addiu $v0, $v0, %lo(bandShadeDarkAbove)
    sw $v0, 0x10($sp)
    addiu $a1, $a1, 0x2F
    sll $a1, $a1, 16
    jal DrawScreenBand
     sra $a1, $a1, 16
    addu $a0, $zero, $zero
    ori $a2, $zero, 0x140
    lui $at, %hi(D_801621F8)
    addiu $at, $at, %lo(D_801621F8)
    addu $at, $at, $s1
    lh $a1, 0x0($at)
    ori $a3, $zero, 0x20
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    lui $v0, %hi(bandShadeDarkBelow)
    addiu $v0, $v0, %lo(bandShadeDarkBelow)
    jal DrawScreenBand
     sw $v0, 0x10($sp)
    addu $a0, $zero, $zero
    ori $a2, $zero, 0x140
    lui $at, %hi(D_801621F8)
    addiu $at, $at, %lo(D_801621F8)
    addu $at, $at, $s1
    lhu $a1, 0x0($at)
    ori $a3, $zero, 0x2F
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    sw $s0, 0x10($sp)
    addiu $a1, $a1, 0x20
    sll $a1, $a1, 16
    jal DrawScreenBand
     sra $a1, $a1, 16
    lui $at, %hi(D_801621F4)
    addiu $at, $at, %lo(D_801621F4)
    addu $at, $at, $s1
    lhu $a0, 0x0($at)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    lui $at, %hi(D_801621F8)
    addiu $at, $at, %lo(D_801621F8)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801621FA)
    addiu $at, $at, %lo(D_801621FA)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    addiu $a0, $a0, -0x1
    addiu $v0, $v0, 0x4
    addiu $v1, $v1, -0x4
    lui $at, %hi(D_801621F8)
    addiu $at, $at, %lo(D_801621F8)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801621FA)
    addiu $at, $at, %lo(D_801621FA)
    addu $at, $at, $s1
    sh $v1, 0x0($at)
    lui $at, %hi(D_801621F4)
    addiu $at, $at, %lo(D_801621F4)
    addu $at, $at, $s1
    sh $a0, 0x0($at)
.L800C4CF8:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800C4D10 CloseScreenBandsTask
# WHAT IT DOES: Drawing task: opens the picture of a battle between two pairs of bands, in 21 pictures.
# HOW: The first picture puts the bands together in the middle and is already one of them.
# Entry: nothing. Exit: nothing.
.section .text.CloseScreenBandsTask, "ax", @progbits
.globl CloseScreenBandsTask
CloseScreenBandsTask:
    lui $a0, %hi(currentDrawTask)
    lh $a0, %lo(currentDrawTask)($a0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    sll $a1, $a0, 5
    lui $at, %hi(D_801621F2)
    addiu $at, $at, %lo(D_801621F2)
    addu $at, $at, $a1
    lh $v1, 0x0($at)
    nop
    beq $v1, $zero, .L800C4D50
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L800C4DB0
     nop
    j .L800C4DB8
     nop
.L800C4D50:
    ori $v0, $zero, 0x15
    lui $at, %hi(D_801621F4)
    addiu $at, $at, %lo(D_801621F4)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    ori $v0, $zero, 0x57
    lui $at, %hi(D_801621F8)
    addiu $at, $at, %lo(D_801621F8)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801621F2)
    addiu $at, $at, %lo(D_801621F2)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    ori $v1, $zero, 0x8
    lui $at, %hi(D_801621FA)
    addiu $at, $at, %lo(D_801621FA)
    addu $at, $at, $a1
    sh $v1, 0x0($at)
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_801621F2)
    addiu $at, $at, %lo(D_801621F2)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
.L800C4DB0:
    jal DrawScreenBands
     nop
.L800C4DB8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800C4DC8 DrawScreenBand
# WHAT IT DOES: Draws one band over the width of the picture that takes light away.
# HOW: The two edges have a light each. The two packets that set the way of mixing lie 12 packets apart, and the polygon 72
#      packets behind the first: sizes in bytes are added to a typed pointer.
# Entry: the place, width and height, the light of the edges. Exit: the end of the packets.
.section .text.DrawScreenBand, "ax", @progbits
.globl DrawScreenBand
DrawScreenBand:
    addiu $sp, $sp, -0x40
    sw $s3, 0x24($sp)
    addu $s3, $a0, $zero
    sw $s4, 0x28($sp)
    addu $s4, $a1, $zero
    sw $s6, 0x30($sp)
    addu $s6, $a2, $zero
    sw $s7, 0x34($sp)
    addu $s7, $a3, $zero
    ori $a1, $zero, 0x1
    sw $s1, 0x1C($sp)
    lw $s1, 0x50($sp)
    addu $a2, $zero, $zero
    sw $s0, 0x18($sp)
    lui $s0, %hi(battle_packet_pointer)
    lw $s0, %lo(battle_packet_pointer)($s0)
    ori $a3, $zero, 0x40
    sw $ra, 0x38($sp)
    sw $s5, 0x2C($sp)
    sw $s2, 0x20($sp)
    sw $zero, 0x10($sp)
    jal SetDrawMode
     addu $a0, $s0, $zero
    addiu $s5, $s0, 0x90
    addu $a0, $s5, $zero
    ori $a1, $zero, 0x1
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x20
    jal SetDrawMode
     sw $zero, 0x10($sp)
    addiu $s2, $s0, 0x360
    jal SetPolyG4
     addu $a0, $s2, $zero
    addu $a0, $s2, $zero
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    lbu $v0, 0x0($s1)
    nop
    sb $v0, 0x364($s0)
    lbu $v0, 0x0($s1)
    nop
    sb $v0, 0x365($s0)
    lbu $v0, 0x0($s1)
    nop
    sb $v0, 0x366($s0)
    lbu $v0, 0x0($s1)
    nop
    sb $v0, 0x36C($s0)
    lbu $v0, 0x0($s1)
    nop
    sb $v0, 0x36D($s0)
    lbu $v0, 0x0($s1)
    nop
    sb $v0, 0x36E($s0)
    lbu $v0, 0x1($s1)
    nop
    sb $v0, 0x374($s0)
    lbu $v0, 0x1($s1)
    lui $a1, 0xFF
    sb $v0, 0x375($s0)
    lbu $v0, 0x1($s1)
    ori $a1, $a1, 0xFFFF
    sb $v0, 0x376($s0)
    lbu $v0, 0x1($s1)
    addu $v1, $s3, $zero
    sb $v0, 0x37C($s0)
    lbu $v0, 0x1($s1)
    addu $s3, $s3, $s6
    sb $v0, 0x37D($s0)
    lbu $a0, 0x1($s1)
    lui $a2, 0xFF00
    sh $v1, 0x368($s0)
    sh $v1, 0x378($s0)
    lw $v1, 0x90($s0)
    addu $v0, $s4, $zero
    sb $a0, 0x37E($s0)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addu $s4, $s4, $s7
    sh $v0, 0x36A($s0)
    sh $s3, 0x370($s0)
    sh $v0, 0x372($s0)
    sh $s4, 0x37A($s0)
    sh $s3, 0x380($s0)
    sh $s4, 0x382($s0)
    lw $v0, 0x40EC($a0)
    and $v1, $v1, $a2
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    sw $v1, 0x90($s0)
    lw $v0, 0x40EC($a0)
    and $s5, $s5, $a1
    and $v0, $v0, $a2
    or $v0, $v0, $s5
    sw $v0, 0x40EC($a0)
    lw $v1, 0x360($s0)
    and $v0, $v0, $a1
    and $v1, $v1, $a2
    or $v1, $v1, $v0
    sw $v1, 0x360($s0)
    lw $v0, 0x40EC($a0)
    and $s2, $s2, $a1
    and $v0, $v0, $a2
    or $v0, $v0, $s2
    sw $v0, 0x40EC($a0)
    lw $v1, 0x0($s0)
    and $v0, $v0, $a1
    and $v1, $v1, $a2
    or $v1, $v1, $v0
    sw $v1, 0x0($s0)
    lw $v0, 0x40EC($a0)
    and $a1, $s0, $a1
    and $v0, $v0, $a2
    or $v0, $v0, $a1
    sw $v0, 0x40EC($a0)
    addiu $v0, $s0, 0x384
    lw $ra, 0x38($sp)
    lw $s7, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine battle 800C4FC8 AddScreenColour
# WHAT IT DOES: Adds a colour to the whole picture.
# HOW: Through DrawScreenCover, in the layer behind the marks.
# Entry: the colour. Exit: the end of the packets.
.section .text.AddScreenColour, "ax", @progbits
.globl AddScreenColour
AddScreenColour:
    addiu $sp, $sp, -0x20
    andi $a0, $a0, 0xFF
    andi $a1, $a1, 0xFF
    andi $a2, $a2, 0xFF
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    ori $a3, $zero, 0x1
    sw $ra, 0x18($sp)
    addiu $v0, $v0, 0x4084
    jal DrawScreenCover
     sw $v0, 0x10($sp)
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800C5004 CoverScreenWithBlack
# WHAT IT DOES: Takes a colour away from the whole picture.
# HOW: Through DrawScreenCover, in the last layer.
# Entry: the colour. Exit: the end of the packets.
.section .text.CoverScreenWithBlack, "ax", @progbits
.globl CoverScreenWithBlack
CoverScreenWithBlack:
    addiu $sp, $sp, -0x20
    andi $a0, $a0, 0xFF
    andi $a1, $a1, 0xFF
    andi $a2, $a2, 0xFF
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    ori $a3, $zero, 0x2
    sw $ra, 0x18($sp)
    addiu $v0, $v0, 0x40EC
    jal DrawScreenCover
     sw $v0, 0x10($sp)
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800C5040 DrawScreenCover
# WHAT IT DOES: Covers the picture above the menu with one colour.
# HOW: A half clear rectangle, and the packet that sets its way of mixing. The rectangle lies 24 packets behind that
#      packet: its size in bytes is added to a typed pointer.
# Entry: the colour, the way of mixing, the layer. Exit: the end of the packets.
.section .text.DrawScreenCover, "ax", @progbits
.globl DrawScreenCover
DrawScreenCover:
    addiu $sp, $sp, -0x38
    sw $s5, 0x2C($sp)
    addu $s5, $a1, $zero
    ori $a1, $zero, 0x1
    sw $s3, 0x24($sp)
    addu $s3, $a0, $zero
    sw $s4, 0x28($sp)
    addu $s4, $a2, $zero
    andi $a3, $a3, 0x3
    sw $s2, 0x20($sp)
    lw $s2, 0x48($sp)
    addu $a2, $zero, $zero
    sw $s0, 0x18($sp)
    lui $s0, %hi(battle_packet_pointer)
    lw $s0, %lo(battle_packet_pointer)($s0)
    sll $a3, $a3, 5
    sw $ra, 0x30($sp)
    sw $s1, 0x1C($sp)
    sw $zero, 0x10($sp)
    jal SetDrawMode
     addu $a0, $s0, $zero
    addiu $s1, $s0, 0x120
    jal SetPolyF4
     addu $a0, $s1, $zero
    addu $a0, $s1, $zero
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    ori $v0, $zero, 0x8
    ori $v1, $zero, 0x140
    sh $v0, 0x12A($s0)
    sh $v0, 0x12E($s0)
    ori $v0, $zero, 0xA6
    sh $v1, 0x12C($s0)
    sh $v1, 0x134($s0)
    lw $v1, 0x120($s0)
    lui $a1, 0xFF00
    sb $s3, 0x124($s0)
    sb $s5, 0x125($s0)
    sb $s4, 0x126($s0)
    sh $zero, 0x128($s0)
    sh $zero, 0x130($s0)
    sh $v0, 0x132($s0)
    sh $v0, 0x136($s0)
    lw $v0, 0x0($s2)
    and $v1, $v1, $a1
    and $v0, $v0, $a0
    or $v1, $v1, $v0
    sw $v1, 0x120($s0)
    lw $v0, 0x0($s2)
    and $s1, $s1, $a0
    and $v0, $v0, $a1
    or $v0, $v0, $s1
    sw $v0, 0x0($s2)
    lw $v1, 0x0($s0)
    and $v0, $v0, $a0
    and $v1, $v1, $a1
    or $v1, $v1, $v0
    sw $v1, 0x0($s0)
    lw $v0, 0x0($s2)
    and $a0, $s0, $a0
    and $v0, $v0, $a1
    or $v0, $v0, $a0
    sw $v0, 0x0($s2)
    addiu $v0, $s0, 0x138
    lw $ra, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop
