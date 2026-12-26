# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine jet 800A1A64 CoasterDrawPowerGauge
# WHAT IT DOES: Draws the gauge that shows how strong the beams still are.
# HOW: A bar 8 wide stands on the line 220 and is as high as the power, 8 to 128. Its foot is red. Its top turns from
#      red to green the higher it is.
# Entry: nothing. Exit: the next packet stands in the display.
.section .text.CoasterDrawPowerGauge, "ax", @progbits
.globl CoasterDrawPowerGauge
CoasterDrawPowerGauge:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    lui $s1, %hi(coaster_display)
    addiu $s1, $s1, %lo(coaster_display)
    ori $a1, $zero, 0x14
    ori $a0, $zero, 0x1C
    sw $ra, 0x20($sp)
    sw $s0, 0x18($sp)
    lw $v0, 0x0($s1)
    lui $v1, %hi(coaster_power)
    lh $v1, %lo(coaster_power)($v1)
    lw $s0, 0x4374($v0)
    ori $v0, $zero, 0xDC
    subu $v0, $v0, $v1
    sh $v0, 0xA($s0)
    sh $v0, 0x12($s0)
    ori $v0, $zero, 0xDC
    sh $v0, 0x1A($s0)
    sh $v0, 0x22($s0)
    addiu $v0, $zero, -0x80
    subu $v0, $v0, $v1
    sb $v0, 0x4($s0)
    sb $v0, 0xC($s0)
    ori $v0, $zero, 0x80
    sh $a0, 0x10($s0)
    sh $a0, 0x20($s0)
    addu $a0, $s0, $zero
    sh $a1, 0x8($s0)
    sh $a1, 0x18($s0)
    addu $a1, $zero, $zero
    sb $v1, 0x5($s0)
    sb $zero, 0x6($s0)
    sb $v1, 0xD($s0)
    sb $zero, 0xE($s0)
    sb $v0, 0x14($s0)
    sb $zero, 0x15($s0)
    sb $zero, 0x16($s0)
    sb $v0, 0x1C($s0)
    sb $zero, 0x1D($s0)
    jal SetSemiTrans
     sb $zero, 0x1E($s0)
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    lui $a2, 0xFF00
    lw $a1, 0x0($s1)
    lw $v1, 0x0($s0)
    lw $v0, 0x409C($a1)
    and $v1, $v1, $a2
    and $v0, $v0, $a0
    or $v1, $v1, $v0
    and $a0, $s0, $a0
    sw $v1, 0x0($s0)
    lw $v0, 0x409C($a1)
    addiu $s0, $s0, 0x24
    sw $s0, 0x4374($a1)
    and $v0, $v0, $a2
    or $v0, $v0, $a0
    sw $v0, 0x409C($a1)
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine jet 800A1B64 ShowCoasterHit
# WHAT IT DOES: Shows the target that was shot last, turning, with the points it gave.
# HOW: The node made for it at the start gets the model. It turns on in each frame. In its last 49 frames it is shown
#      and hidden by turns. When the time is over coaster_shot_model is cleared.
# Entry: the display, the number of the model, 0 or 91 for none, and how far it turns. Exit: nothing.
.section .text.ShowCoasterHit, "ax", @progbits
.globl ShowCoasterHit
ShowCoasterHit:
    addiu $sp, $sp, -0x30
    sw $s2, 0x20($sp)
    addu $s2, $a0, $zero
    sll $a1, $a1, 16
    lw $t0, 0x40($sp)
    sra $a1, $a1, 16
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s1, 0x1C($sp)
    beq $a1, $zero, .L800A1CB8
     sw $s0, 0x18($sp)
    ori $v0, $zero, 0x5B
    beq $a1, $v0, .L800A1CB8
     sll $v0, $a1, 2
    lui $s0, %hi(coaster_shot_node)
    addiu $s0, $s0, %lo(coaster_shot_node)
    lw $v1, 0x0($s0)
    lui $at, %hi(coaster_model_by_number)
    addiu $at, $at, %lo(coaster_model_by_number)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    lui $a0, %hi(coaster_shot_turn)
    addiu $a0, $a0, %lo(coaster_shot_turn)
    sw $v0, 0x0($v1)
    lhu $v0, 0x0($a0)
    lui $s1, %hi(coaster_shot_is_shown)
    addiu $s1, $s1, %lo(coaster_shot_is_shown)
    addu $v0, $v0, $a2
    sh $v0, 0x0($a0)
    lui $v0, %hi(D_800EE18E)
    lhu $v0, %lo(D_800EE18E)($v0)
    lui $v1, %hi(D_800EE190)
    lhu $v1, %lo(D_800EE190)($v1)
    addu $v0, $v0, $a3
    addu $v1, $v1, $t0
    lui $at, %hi(D_800EE18E)
    sh $v0, %lo(D_800EE18E)($at)
    lui $at, %hi(D_800EE190)
    sh $v1, %lo(D_800EE190)($at)
    lbu $v1, 0x0($s1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800A1C54
     nop
    lw $a1, 0x0($s0)
    jal RotMatrix
     addiu $a1, $a1, 0x4
    addu $a0, $s2, $zero
    addu $a2, $zero, $zero
    lw $a1, 0x0($s0)
    addu $a3, $zero, $zero
    jal CoasterDrawShotModel
     sw $s3, 0x10($sp)
    ori $a1, $zero, 0xDC
    ori $a2, $zero, 0xA0
    addu $a3, $zero, $zero
    lui $a0, %hi(coaster_shot_points)
    lh $a0, %lo(coaster_shot_points)($a0)
    ori $v0, $zero, 0x18
    jal CoasterDrawNumber
     sw $v0, 0x10($sp)
.L800A1C54:
    lui $v1, %hi(coaster_shot_frames)
    addiu $v1, $v1, %lo(coaster_shot_frames)
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x0($v1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x32
    beq $v0, $zero, .L800A1C9C
     nop
    lbu $v0, 0x0($s1)
    nop
    bne $v0, $zero, .L800A1C98
     ori $v0, $zero, 0x1
    j .L800A1C9C
     sb $v0, 0x0($s1)
.L800A1C98:
    sb $zero, 0x0($s1)
.L800A1C9C:
    lui $v0, %hi(coaster_shot_frames)
    lh $v0, %lo(coaster_shot_frames)($v0)
    nop
    bne $v0, $zero, .L800A1CB8
     nop
    lui $at, %hi(coaster_shot_model)
    sh $zero, %lo(coaster_shot_model)($at)
.L800A1CB8:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine jet 800A1CD8 CoasterDrawNumber
# WHAT IT DOES: Draws a number of four digits.
# HOW: Each digit is counted by taking the divisor away from the number plus 1 for as long as something stays. Zeros
#      in front are left out unless they are asked for; the number 0 still shows its last digit. The digits stand 14
#      apart and are 16 wide in the texture, from column 0x30 on.
# Entry: the number, its place, 1 to show zeros in front, and the row of the texture, 0 or 24 for the two kinds of
#      digits. Exit: the next packet stands in the display.
.section .text.CoasterDrawNumber, "ax", @progbits
.globl CoasterDrawNumber
CoasterDrawNumber:
    addiu $sp, $sp, -0x60
    sw $s1, 0x3C($sp)
    ori $s1, $zero, 0x3E8
    sw $fp, 0x58($sp)
    ori $fp, $zero, 0x1
    sw $s3, 0x44($sp)
    sw $a0, 0x10($sp)
    addiu $s3, $a0, 0x1
    sw $s7, 0x54($sp)
    addu $s7, $zero, $zero
    ori $t1, $zero, 0x1
    sll $a3, $a3, 16
    lui $v0, %hi(coaster_display)
    lw $v0, %lo(coaster_display)($v0)
    sra $a3, $a3, 16
    sw $s6, 0x50($sp)
    lui $s6, 0xFF
    sw $a3, 0x20($sp)
    lhu $a3, 0x70($sp)
    ori $s6, $s6, 0xFFFF
    sw $s5, 0x4C($sp)
    ori $s5, $zero, 0x10
    sw $s4, 0x48($sp)
    addu $s4, $a1, $zero
    sw $ra, 0x5C($sp)
    sw $s2, 0x40($sp)
    sw $s0, 0x38($sp)
    sh $a1, 0x18($sp)
    lw $s2, 0x437C($v0)
    addiu $t0, $a3, 0x12
    addiu $s0, $s2, 0xE
.L800A1D54:
    slt $v0, $s1, $s3
    beq $v0, $zero, .L800A1D70
     addu $a0, $zero, $zero
.L800A1D60:
    subu $s3, $s3, $s1
    slt $v0, $s1, $s3
    bne $v0, $zero, .L800A1D60
     addiu $a0, $a0, 0x1
.L800A1D70:
    beq $a0, $zero, .L800A1D7C
     nop
    addu $fp, $zero, $zero
.L800A1D7C:
    lw $t2, 0x10($sp)
    nop
    bne $t2, $zero, .L800A1D98
     nop
    bne $s1, $t1, .L800A1D98
     nop
    addu $fp, $zero, $zero
.L800A1D98:
    lw $t2, 0x20($sp)
    nop
    beq $t2, $t1, .L800A1DB8
     ori $a1, $zero, 0x1
    bne $a0, $zero, .L800A1DB8
     andi $v0, $fp, 0xFF
    bne $v0, $zero, .L800A1EA8
     lui $v0, 0x6666
.L800A1DB8:
    sh $s4, -0x6($s0)
    sh $a2, -0x4($s0)
    lhu $t2, 0x18($sp)
    addiu $v0, $a2, 0x10
    sh $v0, 0xC($s0)
    sh $v0, 0x14($s0)
    ori $v0, $zero, 0x80
    sb $v0, -0xA($s0)
    sb $v0, -0x9($s0)
    sb $v0, -0x8($s0)
    sll $v0, $a0, 4
    sh $a2, 0x4($s0)
    sh $s4, 0xA($s0)
    sb $a3, -0x1($s0)
    sb $a3, 0x7($s0)
    sb $t0, 0xF($s0)
    sb $t0, 0x17($s0)
    addu $v1, $t2, $s5
    sh $v1, 0x2($s0)
    sh $v1, 0x12($s0)
    addiu $v1, $v0, 0x30
    addiu $v0, $v0, 0x40
    sb $v1, -0x2($s0)
    sb $v0, 0x6($s0)
    sb $v1, 0xE($s0)
    sb $v0, 0x16($s0)
    lui $v0, %hi(D_800A89A0)
    lhu $v0, %lo(D_800A89A0)($v0)
    addu $a0, $s2, $zero
    sh $v0, 0x8($s0)
    lui $v0, %hi(D_800EE1A8)
    lhu $v0, %lo(D_800EE1A8)($v0)
    nop
    sh $v0, 0x0($s0)
    sw $a2, 0x28($sp)
    sw $a3, 0x2C($sp)
    sw $t0, 0x30($sp)
    jal SetSemiTrans
     sw $t1, 0x34($sp)
    addiu $s0, $s0, 0x28
    lui $a1, 0xFF00
    lui $a0, %hi(coaster_display)
    lw $a0, %lo(coaster_display)($a0)
    lw $v1, 0x0($s2)
    lw $v0, 0x409C($a0)
    and $v1, $v1, $a1
    and $v0, $v0, $s6
    or $v1, $v1, $v0
    sw $v1, 0x0($s2)
    and $v1, $s2, $s6
    lw $v0, 0x409C($a0)
    addiu $s2, $s2, 0x28
    and $v0, $v0, $a1
    or $v0, $v0, $v1
    sw $v0, 0x409C($a0)
    lw $t1, 0x34($sp)
    lw $t0, 0x30($sp)
    lw $a3, 0x2C($sp)
    lw $a2, 0x28($sp)
    lui $v0, 0x6666
.L800A1EA8:
    ori $v0, $v0, 0x6667
    mult $s1, $v0
    addiu $s5, $s5, 0xE
    addiu $s7, $s7, 0x1
    sra $v1, $s1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $s1, $v0, $v1
    slti $v0, $s7, 0x4
    bne $v0, $zero, .L800A1D54
     addiu $s4, $s4, 0xE
    lui $v0, %hi(coaster_display)
    lw $v0, %lo(coaster_display)($v0)
    nop
    sw $s2, 0x437C($v0)
    lw $ra, 0x5C($sp)
    lw $fp, 0x58($sp)
    lw $s7, 0x54($sp)
    lw $s6, 0x50($sp)
    lw $s5, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine jet 800A1F18 CoasterDrawPicture
# WHAT IT DOES: Draws one of the loaded pictures over the ride.
# HOW: A single polygon in the second ordering table, with the texture page and the colours of the picture's number.
# Entry: the picture, its place and size on the screen, its place and size in the texture, and whether it is see-through.
#      Exit: the next packet stands in the display.
.section .text.CoasterDrawPicture, "ax", @progbits
.globl CoasterDrawPicture
CoasterDrawPicture:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(coaster_display)
    addiu $s1, $s1, %lo(coaster_display)
    addu $t0, $a1, $zero
    addu $a1, $a1, $a3
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    lw $v0, 0x0($s1)
    sll $a0, $a0, 16
    lw $s0, 0x437C($v0)
    addu $v0, $a2, $zero
    sh $t0, 0x8($s0)
    sh $v0, 0xA($s0)
    lw $v1, 0x30($sp)
    sra $a0, $a0, 15
    sh $a1, 0x10($s0)
    sh $v0, 0x12($s0)
    sh $t0, 0x18($s0)
    sh $a1, 0x20($s0)
    addu $a2, $a2, $v1
    sh $a2, 0x1A($s0)
    sh $a2, 0x22($s0)
    lw $v1, 0x34($sp)
    lw $a2, 0x38($sp)
    lw $t0, 0x3C($sp)
    lw $t1, 0x40($sp)
    lbu $a1, 0x44($sp)
    ori $v0, $zero, 0x80
    sb $v0, 0x4($s0)
    sb $v0, 0x5($s0)
    sb $v0, 0x6($s0)
    addu $a3, $v1, $zero
    addu $v0, $a2, $zero
    addu $v1, $v1, $t0
    addu $a2, $a2, $t1
    sb $a3, 0xC($s0)
    sb $v0, 0xD($s0)
    sb $v1, 0x14($s0)
    sb $v0, 0x15($s0)
    sb $a3, 0x1C($s0)
    sb $a2, 0x1D($s0)
    sb $v1, 0x24($s0)
    sb $a2, 0x25($s0)
    lui $at, %hi(coaster_picture_pages)
    addiu $at, $at, %lo(coaster_picture_pages)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x16($s0)
    lui $at, %hi(coaster_picture_colours)
    addiu $at, $at, %lo(coaster_picture_colours)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    addu $a0, $s0, $zero
    jal SetSemiTrans
     sh $v0, 0xE($s0)
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    lui $a2, 0xFF00
    lw $a1, 0x0($s1)
    lw $v1, 0x0($s0)
    lw $v0, 0x409C($a1)
    and $v1, $v1, $a2
    and $v0, $v0, $a0
    or $v1, $v1, $v0
    and $a0, $s0, $a0
    sw $v1, 0x0($s0)
    lw $v0, 0x409C($a1)
    addiu $s0, $s0, 0x28
    sw $s0, 0x437C($a1)
    and $v0, $v0, $a2
    or $v0, $v0, $a0
    sw $v0, 0x409C($a1)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine jet 800A2058 CoasterSetBlendPages
# WHAT IT DOES: Sets the texture page and the way of see-through colours at the back and at the front of the world.
# HOW: Two polygons of no size at all, the first in the last entry of the ordering table, the second in its third one.
#      Their page and colours are those of picture 5.
# Entry: nothing. Exit: the next packet stands in the display.
.section .text.CoasterSetBlendPages, "ax", @progbits
.globl CoasterSetBlendPages
CoasterSetBlendPages:
    addiu $sp, $sp, -0x30
    sw $s4, 0x20($sp)
    lui $s4, %hi(coaster_display)
    addiu $s4, $s4, %lo(coaster_display)
    addu $a1, $zero, $zero
    sw $s1, 0x14($sp)
    lui $s1, 0xFF
    sw $s2, 0x18($sp)
    ori $s2, $zero, 0x80
    sw $ra, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s3, 0x1C($sp)
    sw $s0, 0x10($sp)
    lw $v0, 0x0($s4)
    lui $s6, %hi(D_800A899A)
    addiu $s6, $s6, %lo(D_800A899A)
    lw $s0, 0x437C($v0)
    ori $s1, $s1, 0xFFFF
    sh $zero, 0x8($s0)
    sh $zero, 0xA($s0)
    sh $zero, 0x10($s0)
    sh $zero, 0x12($s0)
    sh $zero, 0x18($s0)
    sh $zero, 0x1A($s0)
    sh $zero, 0x20($s0)
    sh $zero, 0x22($s0)
    sb $s2, 0x4($s0)
    sb $s2, 0x5($s0)
    sb $s2, 0x6($s0)
    sb $zero, 0xC($s0)
    sb $zero, 0xD($s0)
    sb $zero, 0x14($s0)
    sb $zero, 0x15($s0)
    sb $zero, 0x1C($s0)
    sb $zero, 0x1D($s0)
    sb $zero, 0x24($s0)
    sb $zero, 0x25($s0)
    lhu $v0, 0x0($s6)
    lui $s5, %hi(D_800EE1A2)
    addiu $s5, $s5, %lo(D_800EE1A2)
    sh $v0, 0x16($s0)
    lhu $v0, 0x0($s5)
    addu $a0, $s0, $zero
    jal SetSemiTrans
     sh $v0, 0xE($s0)
    lui $s3, 0xFF00
    lw $a0, 0x0($s4)
    lw $v1, 0x0($s0)
    lw $v0, 0x406C($a0)
    and $v1, $v1, $s3
    and $v0, $v0, $s1
    or $v1, $v1, $v0
    sw $v1, 0x0($s0)
    and $v1, $s0, $s1
    lw $v0, 0x406C($a0)
    addiu $s0, $s0, 0x28
    and $v0, $v0, $s3
    or $v0, $v0, $v1
    sw $v0, 0x406C($a0)
    sh $zero, 0x8($s0)
    sh $zero, 0xA($s0)
    sh $zero, 0x10($s0)
    sh $zero, 0x12($s0)
    sh $zero, 0x18($s0)
    sh $zero, 0x1A($s0)
    sh $zero, 0x20($s0)
    sh $zero, 0x22($s0)
    sb $s2, 0x4($s0)
    sb $s2, 0x5($s0)
    sb $s2, 0x6($s0)
    sb $zero, 0xC($s0)
    sb $zero, 0xD($s0)
    sb $zero, 0x14($s0)
    sb $zero, 0x15($s0)
    sb $zero, 0x1C($s0)
    sb $zero, 0x1D($s0)
    sb $zero, 0x24($s0)
    sb $zero, 0x25($s0)
    lhu $v0, 0x0($s6)
    addu $a1, $zero, $zero
    sh $v0, 0x16($s0)
    lhu $v0, 0x0($s5)
    addu $a0, $s0, $zero
    jal SetSemiTrans
     sh $v0, 0xE($s0)
    lw $a0, 0x0($s4)
    lw $v1, 0x0($s0)
    lw $v0, 0x78($a0)
    and $v1, $v1, $s3
    and $v0, $v0, $s1
    or $v1, $v1, $v0
    and $s1, $s0, $s1
    sw $v1, 0x0($s0)
    lw $v0, 0x78($a0)
    addiu $s0, $s0, 0x28
    sw $s0, 0x437C($a0)
    and $v0, $v0, $s3
    or $v0, $v0, $s1
    sw $v0, 0x78($a0)
    lw $ra, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
