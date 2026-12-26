# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tifa 801B0D40 DrawBeatRushTrailStep
# WHAT IT DOES: Draws one step of a trail: two quads side by side that meet in the middle line.
# HOW: The colours of the sides and of the middle go towards their far colours the nearer the step is to the end. The colours
#      of the step before are in the work record, as are its three points on the screen. Both quads are half clear. Their place in the order
#      comes from the depths of the two steps.
# Entry: the work record, the step, 1 or more, how many there are. Exit: the packet pointer moves on.
.section .text.DrawBeatRushTrailStep, "ax", @progbits
.globl DrawBeatRushTrailStep
DrawBeatRushTrailStep:
    ori $v0, $zero, 0x1000
    div $zero, $v0, $a2
    bne $a2, $zero, .L801B0D54
     nop
    break 7
.L801B0D54:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L801B0D6C
     lui $at, 0x8000
    bne $v0, $at, .L801B0D6C
     nop
    break 6
.L801B0D6C:
    mflo $v0
    nop
    mult $v0, $a1
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    lbu $a0, 0xB4($s0)
    lbu $a2, 0xB6($s0)
    lbu $a1, 0xB5($s0)
    mflo $s1
    jal SetFarColor
     nop
    addiu $a0, $s0, 0xB8
    addu $a1, $s1, $zero
    jal DpqColor
     addiu $a2, $s0, 0xBC
    lbu $a0, 0xC4($s0)
    lbu $a1, 0xC5($s0)
    lbu $a2, 0xC6($s0)
    lw $s2, 0xBC($s0)
    lw $s3, 0xC0($s0)
    jal SetFarColor
     nop
    addiu $a0, $s0, 0xC8
    addu $a1, $s1, $zero
    jal DpqColor
     addiu $a2, $s0, 0xCC
    lui $a3, 0xFF
    ori $a3, $a3, 0xFFFF
    ori $t2, $zero, 0x8
    ori $t1, $zero, 0x3A
    lui $v1, %hi(tifa_next_packet)
    lw $v1, %lo(tifa_next_packet)($v1)
    lw $v0, 0x74($s0)
    lw $t3, 0xCC($s0)
    lw $t4, 0xD0($s0)
    lw $a2, 0x24($s0)
    lw $a0, 0x28($s0)
    lui $t0, 0xFF00
    sw $v0, 0x8($v1)
    lw $v0, 0x7C($s0)
    addu $a2, $a2, $a0
    sw $v0, 0x10($v1)
    lw $v0, 0x94($s0)
    sra $a2, $a2, 3
    sw $v0, 0x18($v1)
    lw $v0, 0x9C($s0)
    sll $a2, $a2, 2
    sw $s2, 0x4($v1)
    sw $t3, 0xC($v1)
    sw $s3, 0x14($v1)
    sw $t4, 0x1C($v1)
    sb $t2, 0x3($v1)
    sb $t1, 0x7($v1)
    sw $v0, 0x20($v1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lw $a0, 0x0($v1)
    addu $a1, $a2, $a1
    lw $v0, 0x70($a1)
    and $a0, $a0, $t0
    and $v0, $v0, $a3
    or $a0, $a0, $v0
    sw $a0, 0x0($v1)
    lw $v0, 0x70($a1)
    and $a0, $v1, $a3
    and $v0, $v0, $t0
    or $v0, $v0, $a0
    sw $v0, 0x70($a1)
    lw $v0, 0x7C($s0)
    addiu $v1, $v1, 0x24
    sw $v0, 0x8($v1)
    lw $v0, 0x78($s0)
    nop
    sw $v0, 0x10($v1)
    lw $v0, 0x9C($s0)
    nop
    sw $v0, 0x18($v1)
    lw $v0, 0x98($s0)
    nop
    sw $v0, 0x20($v1)
    sw $t3, 0x4($v1)
    sw $s2, 0xC($v1)
    sw $t4, 0x14($v1)
    sw $s3, 0x1C($v1)
    sb $t2, 0x3($v1)
    sb $t1, 0x7($v1)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lw $a0, 0x0($v1)
    addu $a2, $a2, $v0
    lw $v0, 0x70($a2)
    and $a0, $a0, $t0
    and $v0, $v0, $a3
    or $a0, $a0, $v0
    and $a3, $v1, $a3
    sw $a0, 0x0($v1)
    lw $v0, 0x70($a2)
    addiu $v1, $v1, 0x24
    lui $at, %hi(tifa_next_packet)
    sw $v1, %lo(tifa_next_packet)($at)
    and $v0, $v0, $t0
    or $v0, $v0, $a3
    sw $v0, 0x70($a2)
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_tifa 801B0F3C TrailFlatStepDraw
# WHAT IT DOES: Draws one step of a trail that has only its two sides: one quad of one colour across. Nothing known calls it.
# HOW: As the step with a middle line, with one colour for each end.
# Entry: the work record, the step, 1 or more, how many there are. Exit: the packet pointer moves on.
.section .text.TrailFlatStepDraw, "ax", @progbits
.globl TrailFlatStepDraw
TrailFlatStepDraw:
    ori $v0, $zero, 0x1000
    div $zero, $v0, $a2
    bne $a2, $zero, .L801B0F50
     nop
    break 7
.L801B0F50:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L801B0F68
     lui $at, 0x8000
    bne $v0, $at, .L801B0F68
     nop
    break 6
.L801B0F68:
    mflo $v0
    nop
    mult $v0, $a1
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    lbu $a0, 0xB4($s0)
    lbu $a2, 0xB6($s0)
    lbu $a1, 0xB5($s0)
    mflo $s1
    jal SetFarColor
     nop
    addiu $a0, $s0, 0xB8
    addu $a1, $s1, $zero
    jal DpqColor
     addiu $a2, $s0, 0xBC
    lui $a2, 0xFF
    ori $a2, $a2, 0xFFFF
    lui $a0, %hi(tifa_next_packet)
    lw $a0, %lo(tifa_next_packet)($a0)
    lw $v0, 0x74($s0)
    lw $v1, 0xBC($s0)
    lw $a1, 0x24($s0)
    lw $t1, 0x28($s0)
    lw $a3, 0xC0($s0)
    addu $a1, $a1, $t1
    sw $v0, 0x8($a0)
    lw $v0, 0x78($s0)
    sra $a1, $a1, 3
    sw $v0, 0x10($a0)
    lw $v0, 0x94($s0)
    sll $a1, $a1, 2
    sw $v0, 0x18($a0)
    lw $t0, 0x98($s0)
    ori $v0, $zero, 0x8
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x3A
    sw $a3, 0x14($a0)
    sw $a3, 0x1C($a0)
    lui $a3, 0xFF00
    sw $v1, 0x4($a0)
    sw $v1, 0xC($a0)
    sb $v0, 0x7($a0)
    sw $t0, 0x20($a0)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lw $v1, 0x0($a0)
    addu $a1, $a1, $v0
    lw $v0, 0x70($a1)
    and $v1, $v1, $a3
    and $v0, $v0, $a2
    or $v1, $v1, $v0
    and $a2, $a0, $a2
    sw $v1, 0x0($a0)
    lw $v0, 0x70($a1)
    addiu $a0, $a0, 0x24
    lui $at, %hi(tifa_next_packet)
    sw $a0, %lo(tifa_next_packet)($at)
    and $v0, $v0, $a3
    or $v0, $v0, $a2
    sw $v0, 0x70($a1)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_tifa 801B1180 TransformBeatRushPoints
# WHAT IT DOES: Puts the three points of a trail's step on the screen.
# HOW: The view must have been set. The depth is that of the last point.
# Entry: the work record, the points of the two sides and of the middle. Exit: the work record's screen points and depth.
.section .text.TransformBeatRushPoints, "ax", @progbits
.globl TransformBeatRushPoints
TransformBeatRushPoints:
    lwc2 $0, 0x0($a1)
    lwc2 $1, 0x4($a1)
    lwc2 $2, 0x0($a2)
    lwc2 $3, 0x4($a2)
    lwc2 $4, 0x0($a3)
    lwc2 $5, 0x4($a3)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    addiu $a1, $a0, 0x74
    addiu $v1, $a0, 0x78
    addiu $v0, $a0, 0x7C
    swc2 $12, 0x0($a1)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    addiu $a0, $a0, 0x24
    mfc2 $t4, $19
    nop
    sra $t4, $t4, 2
    sw $t4, 0x0($a0)
    jr $ra
     nop

# @routine m_tifa 801B1DB0 SomersaultTrailPointAdd
# WHAT IT DOES: Adds a point to one line of a trail, with points in between when the foot has gone far round its middle.
# HOW: Measures the last point and the new one from the middle: their distances and the angle between them. For every full step
#      of the given angle a point is set by turning the last way round the axis, its distance going evenly from the old one to
#      the new one. Used by the somersault.
# Entry: the line, its points, the new point, the middle, the angle of one step. Exit: nothing.
.section .text.SomersaultTrailPointAdd, "ax", @progbits
.globl SomersaultTrailPointAdd
SomersaultTrailPointAdd:
    addiu $sp, $sp, -0xB8
    sw $s2, 0x98($sp)
    addu $s2, $a0, $zero
    sw $s6, 0xA8($sp)
    addu $s6, $a1, $zero
    sw $fp, 0xB0($sp)
    addu $fp, $a2, $zero
    sw $ra, 0xB4($sp)
    sw $s7, 0xAC($sp)
    sw $s5, 0xA4($sp)
    sw $s4, 0xA0($sp)
    sw $s3, 0x9C($sp)
    sw $s1, 0x94($sp)
    sw $s0, 0x90($sp)
    lw $v0, 0x8($s2)
    nop
    beq $v0, $zero, .L801B201C
     addu $s5, $a3, $zero
    lw $v0, 0x10($s2)
    nop
    sll $v0, $v0, 2
    addu $v0, $v0, $s2
    lw $a1, 0x18($v0)
    lh $v1, 0x0($s5)
    lh $v0, 0x0($a1)
    addiu $s1, $sp, 0x28
    subu $v0, $v0, $v1
    sw $v0, 0x28($sp)
    lh $v0, 0x2($a1)
    lh $v1, 0x2($s5)
    addu $a0, $s1, $zero
    subu $v0, $v0, $v1
    sw $v0, 0x2C($sp)
    lh $v0, 0x4($a1)
    lh $v1, 0x4($s5)
    addu $a1, $s1, $zero
    subu $v0, $v0, $v1
    jal func_8003A08C
     sw $v0, 0x30($sp)
    jal SquareRoot0
     addu $a0, $v0, $zero
    addu $s3, $v0, $zero
    lh $v1, 0x0($fp)
    lh $a0, 0x0($s5)
    addiu $s0, $sp, 0x38
    subu $v1, $v1, $a0
    sw $v1, 0x38($sp)
    lh $v0, 0x2($fp)
    lh $v1, 0x2($s5)
    addu $a1, $s0, $zero
    subu $v0, $v0, $v1
    sw $v0, 0x3C($sp)
    lh $v0, 0x4($fp)
    lh $v1, 0x4($s5)
    addu $a0, $s0, $zero
    subu $v0, $v0, $v1
    jal func_8003A08C
     sw $v0, 0x40($sp)
    jal SquareRoot0
     addu $a0, $v0, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    addiu $a2, $sp, 0x48
    jal AngleBetweenVectors
     addu $s0, $v0, $zero
    lw $t0, 0xC8($sp)
    nop
    div $zero, $v0, $t0
    bne $t0, $zero, .L801B1ECC
     nop
    break 7
.L801B1ECC:
    addiu $at, $zero, -0x1
    bne $t0, $at, .L801B1EE4
     lui $at, 0x8000
    bne $v0, $at, .L801B1EE4
     nop
    break 6
.L801B1EE4:
    mflo $s1
    nop
    slti $v0, $s1, 0x2
    bne $v0, $zero, .L801B201C
     slti $v0, $s1, 0x4
    bne $v0, $zero, .L801B1F04
     ori $s4, $zero, 0x1
    addiu $s1, $s1, -0x1
.L801B1F04:
    subu $v0, $s0, $s3
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B1F18
     nop
    break 7
.L801B1F18:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B1F30
     lui $at, 0x8000
    bne $v0, $at, .L801B1F30
     nop
    break 6
.L801B1F30:
    mflo $t0
    slt $v1, $s4, $s1
    beq $v1, $zero, .L801B201C
     sw $t0, 0x88($sp)
    addiu $s7, $sp, 0x68
    lw $s0, 0xC8($sp)
.L801B1F48:
    nop
    addu $a0, $s0, $zero
    addu $a1, $s7, $zero
    jal BuildAxisAngleMatrix
     addiu $a2, $sp, 0x48
    addu $a0, $s7, $zero
    addiu $a1, $sp, 0x28
    jal ApplyMatrixLV
     addiu $a2, $sp, 0x58
    lw $t0, 0x88($sp)
    lw $v0, 0x58($sp)
    addu $s3, $s3, $t0
    mult $s3, $v0
    lw $v1, 0x0($s2)
    lhu $a0, 0x0($s5)
    sll $v1, $v1, 3
    addu $v1, $v1, $s6
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $a0
    sh $v0, 0x0($v1)
    lw $v0, 0x5C($sp)
    nop
    mult $s3, $v0
    lw $v1, 0x0($s2)
    lhu $a0, 0x2($s5)
    sll $v1, $v1, 3
    addu $v1, $v1, $s6
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $a0
    sh $v0, 0x2($v1)
    lw $v0, 0x60($sp)
    nop
    mult $s3, $v0
    addiu $s4, $s4, 0x1
    lw $v1, 0x0($s2)
    lhu $a1, 0x4($s5)
    sll $v1, $v1, 3
    addu $v1, $v1, $s6
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $a1
    sh $v0, 0x4($v1)
    lw $a1, 0x0($s2)
    addu $a0, $s2, $zero
    sll $a1, $a1, 3
    jal AddTifaTrailRecordPoint
     addu $a1, $s6, $a1
    lw $t0, 0xC8($sp)
    slt $v0, $s4, $s1
    bne $v0, $zero, .L801B1F48
     addu $s0, $s0, $t0
.L801B201C:
    lw $v0, 0x0($s2)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $s6
    lwl $v1, 0x3($fp)
    lwr $v1, 0x0($fp)
    lwl $a0, 0x7($fp)
    lwr $a0, 0x4($fp)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    lw $a1, 0x0($s2)
    addu $a0, $s2, $zero
    sll $a1, $a1, 3
    jal AddTifaTrailRecordPoint
     addu $a1, $s6, $a1
    lw $ra, 0xB4($sp)
    lw $fp, 0xB0($sp)
    lw $s7, 0xAC($sp)
    lw $s6, 0xA8($sp)
    lw $s5, 0xA4($sp)
    lw $s4, 0xA0($sp)
    lw $s3, 0x9C($sp)
    lw $s2, 0x98($sp)
    lw $s1, 0x94($sp)
    lw $s0, 0x90($sp)
    addiu $sp, $sp, 0xB8
    jr $ra
     nop

# @routine m_tifa 801B2094 WaterkickTrailPointAdd
# WHAT IT DOES: Adds a point to one line of a trail, with points in between when the foot has gone far round its middle.
# HOW: Measures the last point and the new one from the middle: their distances and the angle between them. For every full step
#      of the given angle a point is set by turning the last way round the axis, its distance going evenly from the old one to
#      the new one. Used by the water kick.
# Entry: the line, its points, the new point, the middle, the angle of one step. Exit: nothing.
.section .text.WaterkickTrailPointAdd, "ax", @progbits
.globl WaterkickTrailPointAdd
WaterkickTrailPointAdd:
    addiu $sp, $sp, -0xB8
    sw $s2, 0x98($sp)
    addu $s2, $a0, $zero
    sw $s6, 0xA8($sp)
    addu $s6, $a1, $zero
    sw $fp, 0xB0($sp)
    addu $fp, $a2, $zero
    sw $ra, 0xB4($sp)
    sw $s7, 0xAC($sp)
    sw $s5, 0xA4($sp)
    sw $s4, 0xA0($sp)
    sw $s3, 0x9C($sp)
    sw $s1, 0x94($sp)
    sw $s0, 0x90($sp)
    lw $v0, 0x8($s2)
    nop
    beq $v0, $zero, .L801B2300
     addu $s5, $a3, $zero
    lw $v0, 0x10($s2)
    nop
    sll $v0, $v0, 2
    addu $v0, $v0, $s2
    lw $a1, 0x18($v0)
    lh $v1, 0x0($s5)
    lh $v0, 0x0($a1)
    addiu $s1, $sp, 0x28
    subu $v0, $v0, $v1
    sw $v0, 0x28($sp)
    lh $v0, 0x2($a1)
    lh $v1, 0x2($s5)
    addu $a0, $s1, $zero
    subu $v0, $v0, $v1
    sw $v0, 0x2C($sp)
    lh $v0, 0x4($a1)
    lh $v1, 0x4($s5)
    addu $a1, $s1, $zero
    subu $v0, $v0, $v1
    jal func_8003A08C
     sw $v0, 0x30($sp)
    jal SquareRoot0
     addu $a0, $v0, $zero
    addu $s3, $v0, $zero
    lh $v1, 0x0($fp)
    lh $a0, 0x0($s5)
    addiu $s0, $sp, 0x38
    subu $v1, $v1, $a0
    sw $v1, 0x38($sp)
    lh $v0, 0x2($fp)
    lh $v1, 0x2($s5)
    addu $a1, $s0, $zero
    subu $v0, $v0, $v1
    sw $v0, 0x3C($sp)
    lh $v0, 0x4($fp)
    lh $v1, 0x4($s5)
    addu $a0, $s0, $zero
    subu $v0, $v0, $v1
    jal func_8003A08C
     sw $v0, 0x40($sp)
    jal SquareRoot0
     addu $a0, $v0, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    addiu $a2, $sp, 0x48
    jal AngleBetweenVectors
     addu $s0, $v0, $zero
    lw $t0, 0xC8($sp)
    nop
    div $zero, $v0, $t0
    bne $t0, $zero, .L801B21B0
     nop
    break 7
.L801B21B0:
    addiu $at, $zero, -0x1
    bne $t0, $at, .L801B21C8
     lui $at, 0x8000
    bne $v0, $at, .L801B21C8
     nop
    break 6
.L801B21C8:
    mflo $s1
    nop
    slti $v0, $s1, 0x2
    bne $v0, $zero, .L801B2300
     slti $v0, $s1, 0x4
    bne $v0, $zero, .L801B21E8
     ori $s4, $zero, 0x1
    addiu $s1, $s1, -0x1
.L801B21E8:
    subu $v0, $s0, $s3
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B21FC
     nop
    break 7
.L801B21FC:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B2214
     lui $at, 0x8000
    bne $v0, $at, .L801B2214
     nop
    break 6
.L801B2214:
    mflo $t0
    slt $v1, $s4, $s1
    beq $v1, $zero, .L801B2300
     sw $t0, 0x88($sp)
    addiu $s7, $sp, 0x68
    lw $s0, 0xC8($sp)
.L801B222C:
    nop
    addu $a0, $s0, $zero
    addu $a1, $s7, $zero
    jal BuildAxisAngleMatrix
     addiu $a2, $sp, 0x48
    addu $a0, $s7, $zero
    addiu $a1, $sp, 0x28
    jal ApplyMatrixLV
     addiu $a2, $sp, 0x58
    lw $t0, 0x88($sp)
    lw $v0, 0x58($sp)
    addu $s3, $s3, $t0
    mult $s3, $v0
    lw $v1, 0x0($s2)
    lhu $a0, 0x0($s5)
    sll $v1, $v1, 3
    addu $v1, $v1, $s6
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $a0
    sh $v0, 0x0($v1)
    lw $v0, 0x5C($sp)
    nop
    mult $s3, $v0
    lw $v1, 0x0($s2)
    lhu $a0, 0x2($s5)
    sll $v1, $v1, 3
    addu $v1, $v1, $s6
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $a0
    sh $v0, 0x2($v1)
    lw $v0, 0x60($sp)
    nop
    mult $s3, $v0
    addiu $s4, $s4, 0x1
    lw $v1, 0x0($s2)
    lhu $a1, 0x4($s5)
    sll $v1, $v1, 3
    addu $v1, $v1, $s6
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $a1
    sh $v0, 0x4($v1)
    lw $a1, 0x0($s2)
    addu $a0, $s2, $zero
    sll $a1, $a1, 3
    jal AddTifaTrailRecordPoint
     addu $a1, $s6, $a1
    lw $t0, 0xC8($sp)
    slt $v0, $s4, $s1
    bne $v0, $zero, .L801B222C
     addu $s0, $s0, $t0
.L801B2300:
    lw $v0, 0x0($s2)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $s6
    lwl $v1, 0x3($fp)
    lwr $v1, 0x0($fp)
    lwl $a0, 0x7($fp)
    lwr $a0, 0x4($fp)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    lw $a1, 0x0($s2)
    addu $a0, $s2, $zero
    sll $a1, $a1, 3
    jal AddTifaTrailRecordPoint
     addu $a1, $s6, $a1
    lw $ra, 0xB4($sp)
    lw $fp, 0xB0($sp)
    lw $s7, 0xAC($sp)
    lw $s6, 0xA8($sp)
    lw $s5, 0xA4($sp)
    lw $s4, 0xA0($sp)
    lw $s3, 0x9C($sp)
    lw $s2, 0x98($sp)
    lw $s1, 0x94($sp)
    lw $s0, 0x90($sp)
    addiu $sp, $sp, 0xB8
    jr $ra
     nop
