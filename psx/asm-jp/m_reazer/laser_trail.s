# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_reazer 801B102C DrawLaserSkillTrailPiece
# WHAT IT DOES: Draws the four sides of the tube between the last section and this one.
# HOW: The colour of the section lies between the trail's own and a dull red, by how far along the trail it is. The tip takes the colours the other
#      way round. Every side is a half clear shaded quad at the depth between the two sections.
# Entry: the working memory, the section's number, how many there are, 1 for the tip. Exit: the section's colour; the packet pointer moves on.
.section .text.DrawLaserSkillTrailPiece, "ax", @progbits
.globl DrawLaserSkillTrailPiece
DrawLaserSkillTrailPiece:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a2, $zero
    beq $a3, $zero, .L801B1060
     sw $ra, 0x1C($sp)
    lw $t2, 0x6C($s0)
    lw $t1, 0x68($s0)
    j .L801B10C4
     addu $a1, $zero, $zero
.L801B1060:
    ori $a0, $zero, 0x68
    ori $a1, $zero, 0x28
    jal SetFarColor
     ori $a2, $zero, 0x28
    ori $v0, $zero, 0x1000
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B1084
     nop
    break 7
.L801B1084:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B109C
     lui $at, 0x8000
    bne $v0, $at, .L801B109C
     nop
    break 6
.L801B109C:
    mflo $v0
    nop
    mult $v0, $s2
    addiu $a0, $s0, 0x64
    mflo $a1
    jal DpqColor
     addiu $a2, $s0, 0x68
    lw $t2, 0x68($s0)
    lw $t1, 0x6C($s0)
    addu $a1, $zero, $zero
.L801B10C4:
    ori $t6, $zero, 0x8
    ori $t5, $zero, 0x3A
    lui $t0, 0xFF
    ori $t0, $t0, 0xFFFF
    lui $t3, 0xFF00
    lw $v0, 0x60($s0)
    lw $v1, 0x8($s0)
    lui $a3, %hi(laser_skill_packets)
    lw $a3, %lo(laser_skill_packets)($a3)
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sll $t4, $v0, 2
    addiu $a2, $a3, 0x7
.L801B10F8:
    sll $a0, $a1, 2
    addu $a0, $a0, $s0
    addiu $a1, $a1, 0x1
    andi $v1, $a1, 0x3
    sll $v1, $v1, 2
    lw $v0, 0x40($a0)
    addu $v1, $v1, $s0
    sw $v0, 0x1($a2)
    lw $v0, 0x40($v1)
    nop
    sw $v0, 0x9($a2)
    lw $v0, 0x50($a0)
    nop
    sw $v0, 0x11($a2)
    lw $v0, 0x50($v1)
    sw $t2, -0x3($a2)
    sw $t2, 0x5($a2)
    sw $t1, 0xD($a2)
    sw $t1, 0x15($a2)
    sb $t6, -0x4($a2)
    sb $t5, 0x0($a2)
    sw $v0, 0x19($a2)
    addiu $a2, $a2, 0x24
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lw $v1, 0x0($a3)
    addu $a0, $t4, $a0
    lw $v0, 0x70($a0)
    and $v1, $v1, $t3
    and $v0, $v0, $t0
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    and $v1, $a3, $t0
    lw $v0, 0x70($a0)
    nop
    and $v0, $v0, $t3
    or $v0, $v0, $v1
    sw $v0, 0x70($a0)
    slti $v0, $a1, 0x4
    bne $v0, $zero, .L801B10F8
     addiu $a3, $a3, 0x24
    lui $at, %hi(laser_skill_packets)
    sw $a3, %lo(laser_skill_packets)($at)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_reazer 801B11C0 PlaceLaserSkillTrailSection
# WHAT IT DOES: Finds where the corners of a section lie on the screen.
# HOW: The section stands across the way from start to end. For the tip the last section's turn stays and the place goes on by a quarter of the
#      piece's length. The four corners go through the geometry processor.
# Entry: the working memory with start and end, half the section's size, 1 for the tip. Exit: the corners on the screen, the depth, turn and way.
.section .text.PlaceLaserSkillTrailSection, "ax", @progbits
.globl PlaceLaserSkillTrailSection
PlaceLaserSkillTrailSection:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    sw $ra, 0x1C($sp)
    beq $a2, $zero, .L801B1250
     sw $s0, 0x10($sp)
    lw $a0, 0xCC($s1)
    jal SquareRoot0
     nop
    lw $v1, 0xB0($s1)
    sra $a1, $v0, 2
    mult $a1, $v1
    mflo $v1
    lw $v0, 0xB4($s1)
    nop
    mult $a1, $v0
    mflo $a0
    lw $v0, 0xB8($s1)
    nop
    mult $a1, $v0
    lw $v0, 0x84($s1)
    sra $v1, $v1, 12
    addu $v1, $v1, $v0
    lw $v0, 0x88($s1)
    sra $a0, $a0, 12
    sw $v1, 0x84($s1)
    lw $v1, 0x8C($s1)
    addu $a0, $a0, $v0
    sw $a0, 0x88($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $v1
    j .L801B12D4
     sw $v0, 0x8C($s1)
.L801B1250:
    addiu $s0, $s1, 0xB0
    addu $a0, $s0, $zero
    addu $a1, $s0, $zero
    lh $v0, 0x38($s1)
    lh $v1, 0x30($s1)
    lh $a2, 0x32($s1)
    lh $a3, 0x34($s1)
    subu $v0, $v0, $v1
    sw $v0, 0xB0($s1)
    lh $v0, 0x3A($s1)
    lh $v1, 0x3C($s1)
    subu $v0, $v0, $a2
    subu $v1, $v1, $a3
    sw $v0, 0xB4($s1)
    jal func_80039EC4
     sw $v1, 0xB8($s1)
    lui $a0, %hi(laser_skill_forward)
    addiu $a0, $a0, %lo(laser_skill_forward)
    addu $a1, $s0, $zero
    addiu $s0, $s1, 0xD0
    addu $a2, $s0, $zero
    jal AngleBetweenVectors
     sw $v0, 0xCC($s1)
    addu $a0, $v0, $zero
    addiu $a1, $s1, 0x70
    jal BuildAxisAngleMatrix
     addu $a2, $s0, $zero
    lh $v0, 0x38($s1)
    lh $v1, 0x3A($s1)
    lh $a0, 0x3C($s1)
    sw $v0, 0x84($s1)
    sw $v1, 0x88($s1)
    sw $a0, 0x8C($s1)
.L801B12D4:
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addiu $a1, $s1, 0x70
    addiu $s0, $s1, 0x90
    addu $a2, $s0, $zero
    subu $v1, $zero, $s2
    addu $v0, $s2, $zero
    sh $zero, 0x10($s1)
    sh $v1, 0x12($s1)
    sh $zero, 0x14($s1)
    sh $v0, 0x18($s1)
    sh $zero, 0x1A($s1)
    sh $zero, 0x1C($s1)
    sh $zero, 0x20($s1)
    sh $v0, 0x22($s1)
    sh $zero, 0x24($s1)
    sh $v1, 0x28($s1)
    sh $zero, 0x2A($s1)
    jal CompMatrix
     sh $zero, 0x2C($s1)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x10
    addiu $v1, $s1, 0x18
    addiu $v0, $s1, 0x20
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x0($v1)
    lwc2 $3, 0x4($v1)
    lwc2 $4, 0x0($v0)
    lwc2 $5, 0x4($v0)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    addiu $a0, $s1, 0x40
    addiu $v1, $s1, 0x44
    addiu $v0, $s1, 0x48
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    addiu $v0, $s1, 0x28
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addiu $v0, $s1, 0x4C
    swc2 $14, 0x0($v0)
    nop
    nop
    .word 0x4B68002E         # cop2 0x168002E
    addiu $v0, $s1, 0x8
    swc2 $7, 0x0($v0)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_reazer 801B13CC DrawLaserSkillTrailSquare
# WHAT IT DOES: Draws a grey half clear square at the start of a piece of the trail, across its way. Nothing is known to reach it.
# HOW: The corners are turned, moved to the start and put on the screen; one quad with the same grey at every corner is drawn.
# Entry: the working memory with start and end, half the square's size. Exit: the packet pointer moves on.
.section .text.DrawLaserSkillTrailSquare, "ax", @progbits
.globl DrawLaserSkillTrailSquare
DrawLaserSkillTrailSquare:
    addiu $sp, $sp, -0x48
    sw $s0, 0x28($sp)
    addu $s0, $a0, $zero
    sw $s3, 0x34($sp)
    addu $s3, $a1, $zero
    sw $s1, 0x2C($sp)
    addiu $s1, $s0, 0xB0
    addu $a0, $s1, $zero
    addu $a1, $s1, $zero
    sw $ra, 0x40($sp)
    sw $s5, 0x3C($sp)
    sw $s4, 0x38($sp)
    sw $s2, 0x30($sp)
    lh $v0, 0x38($s0)
    lh $v1, 0x30($s0)
    lh $a2, 0x32($s0)
    lh $a3, 0x34($s0)
    subu $v0, $v0, $v1
    sw $v0, 0xB0($s0)
    lh $v0, 0x3A($s0)
    lh $v1, 0x3C($s0)
    subu $v0, $v0, $a2
    subu $v1, $v1, $a3
    sw $v0, 0xB4($s0)
    jal func_80039EC4
     sw $v1, 0xB8($s0)
    lui $a0, %hi(laser_skill_forward)
    addiu $a0, $a0, %lo(laser_skill_forward)
    addu $a1, $s1, $zero
    addiu $s1, $s0, 0xD0
    jal AngleBetweenVectors
     addu $a2, $s1, $zero
    addu $a0, $v0, $zero
    addiu $s2, $s0, 0x70
    addu $a1, $s2, $zero
    jal BuildAxisAngleMatrix
     addu $a2, $s1, $zero
    addu $a0, $s2, $zero
    addiu $s4, $s0, 0x10
    addu $a1, $s4, $zero
    addu $a2, $s4, $zero
    subu $v0, $zero, $s3
    sh $zero, 0x10($s0)
    sh $v0, 0x12($s0)
    sh $zero, 0x14($s0)
    sh $s3, 0x18($s0)
    sh $zero, 0x1A($s0)
    sh $zero, 0x1C($s0)
    sh $v0, 0x20($s0)
    sh $zero, 0x22($s0)
    sh $zero, 0x24($s0)
    sh $zero, 0x28($s0)
    sh $s3, 0x2A($s0)
    jal ApplyMatrixSV
     sh $zero, 0x2C($s0)
    addu $a0, $s2, $zero
    addiu $s3, $s0, 0x18
    addu $a1, $s3, $zero
    jal ApplyMatrixSV
     addu $a2, $s3, $zero
    addu $a0, $s2, $zero
    addiu $s1, $s0, 0x20
    addu $a1, $s1, $zero
    jal ApplyMatrixSV
     addu $a2, $s1, $zero
    addu $a0, $s2, $zero
    addiu $s2, $s0, 0x28
    addu $a1, $s2, $zero
    jal ApplyMatrixSV
     addu $a2, $s2, $zero
    lui $s5, %hi(battle_camera_matrix)
    addiu $s5, $s5, %lo(battle_camera_matrix)
    addu $a0, $s5, $zero
    lhu $v0, 0x10($s0)
    lhu $a1, 0x30($s0)
    lhu $v1, 0x12($s0)
    lhu $a2, 0x32($s0)
    addu $v0, $v0, $a1
    sh $v0, 0x10($s0)
    lhu $v0, 0x14($s0)
    lhu $a1, 0x34($s0)
    addu $v1, $v1, $a2
    sh $v1, 0x12($s0)
    lhu $v1, 0x18($s0)
    lhu $a2, 0x30($s0)
    addu $v0, $v0, $a1
    sh $v0, 0x14($s0)
    lhu $v0, 0x1A($s0)
    lhu $a1, 0x32($s0)
    addu $v1, $v1, $a2
    sh $v1, 0x18($s0)
    lhu $v1, 0x1C($s0)
    lhu $a2, 0x34($s0)
    addu $v0, $v0, $a1
    sh $v0, 0x1A($s0)
    lhu $v0, 0x20($s0)
    lhu $a1, 0x30($s0)
    addu $v1, $v1, $a2
    sh $v1, 0x1C($s0)
    lhu $v1, 0x22($s0)
    lhu $a2, 0x32($s0)
    addu $v0, $v0, $a1
    sh $v0, 0x20($s0)
    lhu $v0, 0x24($s0)
    lhu $a1, 0x34($s0)
    addu $v1, $v1, $a2
    sh $v1, 0x22($s0)
    lhu $v1, 0x28($s0)
    lhu $a2, 0x30($s0)
    addu $v0, $v0, $a1
    sh $v0, 0x24($s0)
    lhu $v0, 0x2A($s0)
    lhu $a1, 0x32($s0)
    addu $v1, $v1, $a2
    sh $v1, 0x28($s0)
    lhu $v1, 0x2C($s0)
    lhu $a2, 0x34($s0)
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sh $v0, 0x2A($s0)
    jal SetRotMatrix
     sh $v1, 0x2C($s0)
    jal SetTransMatrix
     addu $a0, $s5, $zero
    addu $a0, $s4, $zero
    addu $a1, $s3, $zero
    addu $a2, $s1, $zero
    addiu $v0, $s0, 0x4
    sw $v0, 0x20($sp)
    addiu $v0, $s0, 0xC
    lui $s1, %hi(laser_skill_packets)
    lw $s1, %lo(laser_skill_packets)($s1)
    addu $a3, $s2, $zero
    sw $v0, 0x24($sp)
    addiu $v0, $s1, 0x8
    sw $v0, 0x10($sp)
    addiu $v0, $s1, 0x10
    sw $v0, 0x14($sp)
    addiu $v0, $s1, 0x18
    sw $v0, 0x18($sp)
    addiu $v0, $s1, 0x20
    jal RotAverage4
     sw $v0, 0x1C($sp)
    lui $v1, 0x68
    ori $v1, $v1, 0x6868
    lui $a0, 0xFF
    sw $v0, 0x8($s0)
    ori $v0, $zero, 0x8
    sb $v0, 0x3($s1)
    ori $v0, $zero, 0x3A
    ori $a0, $a0, 0xFFFF
    lui $a2, 0xFF00
    sw $v1, 0x4($s1)
    sw $v1, 0xC($s1)
    sw $v1, 0x14($s1)
    sw $v1, 0x1C($s1)
    sb $v0, 0x7($s1)
    lw $v0, 0x8($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lw $v1, 0x0($s1)
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lw $v0, 0x70($v0)
    and $v1, $v1, $a2
    and $v0, $v0, $a0
    or $v1, $v1, $v0
    sw $v1, 0x0($s1)
    lw $v0, 0x8($s0)
    and $a0, $s1, $a0
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lw $v1, 0x70($v0)
    addiu $s1, $s1, 0x24
    lui $at, %hi(laser_skill_packets)
    sw $s1, %lo(laser_skill_packets)($at)
    and $v1, $v1, $a2
    or $v1, $v1, $a0
    sw $v1, 0x70($v0)
    lw $ra, 0x40($sp)
    lw $s5, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop
