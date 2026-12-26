# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_brizag2 801B2FCC DrawIce3AllLine
# WHAT IT DOES: Draws a straight half clear line between two places in one colour. Nothing here is known to call it.
# HOW: Projects both ends with the camera's matrix. The depth of the first gives the place in the order.
# Entry: the two places, the colour as a word. Exit: the packet pointer moves on.
.section .text.DrawIce3AllLine, "ax", @progbits
.globl DrawIce3AllLine
DrawIce3AllLine:
    addiu $sp, $sp, -0x30
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x20($sp)
    addu $s2, $a1, $zero
    sw $s3, 0x24($sp)
    addu $s3, $a2, $zero
    sw $s0, 0x18($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    sw $ra, 0x28($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s1, $zero
    addiu $a2, $sp, 0x10
    addiu $s1, $sp, 0x14
    lui $s0, %hi(ice3_all_next_packet)
    lw $s0, %lo(ice3_all_next_packet)($s0)
    addu $a3, $s1, $zero
    jal RotTransPers
     addiu $a1, $s0, 0x8
    addu $a0, $s2, $zero
    addiu $a1, $s0, 0x10
    addiu $a2, $sp, 0x10
    addu $a3, $s1, $zero
    jal RotTransPers
     addu $s1, $v0, $zero
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    ori $v0, $zero, 0x4
    sb $v0, 0x3($s0)
    ori $v0, $zero, 0x52
    sra $s1, $s1, 2
    sll $s1, $s1, 2
    lui $a1, 0xFF00
    sw $s3, 0x4($s0)
    sw $s3, 0xC($s0)
    sb $v0, 0x7($s0)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lw $v1, 0x0($s0)
    addu $s1, $s1, $v0
    lw $v0, 0x70($s1)
    and $v1, $v1, $a1
    and $v0, $v0, $a0
    or $v1, $v1, $v0
    and $a0, $s0, $a0
    sw $v1, 0x0($s0)
    lw $v0, 0x70($s1)
    addiu $s0, $s0, 0x14
    lui $at, %hi(ice3_all_next_packet)
    sw $s0, %lo(ice3_all_next_packet)($at)
    and $v0, $v0, $a1
    or $v0, $v0, $a0
    sw $v0, 0x70($s1)
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_brizag2 801B30D0 DrawIce3AllLightLine
# WHAT IT DOES: Draws the ten lights along a line.
# HOW: A table gives for each light its picture, how far along the line it is, and its size. All have the same brightness.
# Entry: where the line starts and ends, the brightness. Exit: the packet pointer moves on.
.section .text.DrawIce3AllLightLine, "ax", @progbits
.globl DrawIce3AllLightLine
DrawIce3AllLightLine:
    addiu $sp, $sp, -0x58
    sw $s1, 0x34($sp)
    addu $s1, $a0, $zero
    addu $a3, $a1, $zero
    addiu $a0, $sp, 0x18
    addu $a1, $a0, $zero
    sw $ra, 0x50($sp)
    sw $s7, 0x4C($sp)
    sw $s6, 0x48($sp)
    sw $s5, 0x44($sp)
    sw $s4, 0x40($sp)
    sw $s3, 0x3C($sp)
    sw $s2, 0x38($sp)
    sw $s0, 0x30($sp)
    lh $v0, 0x0($a3)
    lh $v1, 0x0($s1)
    addu $s5, $zero, $zero
    subu $v0, $v0, $v1
    sw $v0, 0x18($sp)
    lh $v0, 0x2($a3)
    lh $v1, 0x2($s1)
    lui $s7, %hi(ice3_all_light_pictures)
    addiu $s7, $s7, %lo(ice3_all_light_pictures)
    subu $v0, $v0, $v1
    sw $v0, 0x1C($sp)
    lh $v0, 0x4($a3)
    lh $v1, 0x4($s1)
    addu $s4, $a2, $zero
    subu $v0, $v0, $v1
    jal func_8003A08C
     sw $v0, 0x20($sp)
    jal SquareRoot0
     addu $a0, $v0, $zero
    addu $s6, $v0, $zero
    lui $v0, %hi(D_801D9174)
    addiu $v0, $v0, %lo(D_801D9174)
    addiu $s0, $v0, -0x4
    addiu $s3, $v0, 0x4
    addu $s2, $v0, $zero
.L801B316C:
    lw $v0, 0x0($s2)
    nop
    mult $s6, $v0
    mflo $v0
    lw $v1, 0x18($sp)
    sra $a2, $v0, 12
    mult $a2, $v1
    mflo $v1
    lw $v0, 0x1C($sp)
    nop
    mult $a2, $v0
    mflo $a1
    lw $v0, 0x20($sp)
    nop
    mult $a2, $v0
    addiu $a0, $sp, 0x10
    addiu $s2, $s2, 0xC
    lhu $v0, 0x0($s1)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    sh $v0, 0x10($sp)
    lhu $v0, 0x2($s1)
    sra $a1, $a1, 12
    addu $v0, $v0, $a1
    sh $v0, 0x12($sp)
    lhu $v1, 0x4($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x14($sp)
    lw $v1, 0x0($s0)
    addiu $s5, $s5, 0x3
    sll $v1, $v1, 4
    addu $v0, $v1, $s7
    sb $s4, 0xA($v0)
    sb $s4, 0x9($v0)
    lui $at, %hi(D_801D90F8)
    addiu $at, $at, %lo(D_801D90F8)
    addu $at, $at, $v1
    sb $s4, 0x0($at)
    lw $a2, 0x0($s3)
    lh $a1, 0x0($s3)
    addiu $s3, $s3, 0xC
    sra $a2, $a2, 4
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    ori $a2, $zero, 0xC
    lw $a0, 0x0($s0)
    addiu $s0, $s0, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(ice3_all_next_packet)
    lw $a3, %lo(ice3_all_next_packet)($a3)
    sll $a0, $a0, 4
    addu $a0, $a0, $s7
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lui $at, %hi(ice3_all_next_packet)
    sw $v0, %lo(ice3_all_next_packet)($at)
    slti $v0, $s5, 0x1E
    bne $v0, $zero, .L801B316C
     nop
    lw $ra, 0x50($sp)
    lw $s7, 0x4C($sp)
    lw $s6, 0x48($sp)
    lw $s5, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_brizag2 801B3294 RunIce3AllLightLine
# WHAT IT DOES: Runs the line of lights.
# HOW: The line starts in the middle of the targets and goes two thirds of the way to the camera. Its end turns round the middle and rises a little
#      with each frame. The lights come in within six frames and go out from frame 10 on. Ends at 18.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.RunIce3AllLightLine, "ax", @progbits
.globl RunIce3AllLightLine
RunIce3AllLightLine:
    addiu $sp, $sp, -0x68
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s2, 0x58($sp)
    addiu $s2, $sp, 0x40
    sw $ra, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lui $v0, %hi(camera_eye)
    lh $v0, %lo(camera_eye)($v0)
    lh $v1, 0x4($s3)
    addu $a0, $s2, $zero
    sw $zero, 0x44($sp)
    subu $v0, $v0, $v1
    sw $v0, 0x40($sp)
    lui $v0, %hi(D_80158D04)
    lh $v0, %lo(D_80158D04)($v0)
    lh $v1, 0x8($s3)
    addu $a1, $s2, $zero
    subu $v0, $v0, $v1
    jal func_8003A08C
     sw $v0, 0x48($sp)
    jal SquareRoot0
     addu $a0, $v0, $zero
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    addiu $a0, $sp, 0x10
    addiu $s1, $sp, 0x20
    addu $a1, $s1, $zero
    sh $zero, 0x10($sp)
    lhu $v1, 0x2($s3)
    sra $v0, $v0, 31
    sh $zero, 0x14($sp)
    sll $v1, $v1, 2
    subu $v1, $zero, $v1
    addiu $v1, $v1, -0x14
    sh $v1, 0x12($sp)
    mfhi $s0
    subu $s0, $s0, $v0
    jal RotMatrix
     sll $s0, $s0, 1
    addu $a0, $s1, $zero
    addu $a1, $s2, $zero
    jal ApplyMatrixLV
     addu $a2, $a1, $zero
    lw $v0, 0x40($sp)
    nop
    mult $s0, $v0
    mflo $v1
    lw $v0, 0x48($sp)
    nop
    mult $s0, $v0
    lhu $v0, 0x4($s3)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    sh $v0, 0x18($sp)
    lh $v1, 0x2($s3)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    lhu $v1, 0x6($s3)
    addiu $v0, $v0, -0xE0
    subu $v1, $v1, $v0
    sh $v1, 0x1A($sp)
    lhu $v1, 0x8($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x1C($sp)
    lh $v1, 0x2($s3)
    nop
    slti $v0, $v1, 0x6
    beq $v0, $zero, .L801B33E8
     sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    j .L801B3408
     addu $v0, $v0, $v1
.L801B33E8:
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B3404
     addiu $v0, $v1, -0xA
    sll $v0, $v0, 4
    addiu $v1, $zero, -0x80
    j .L801B3408
     subu $v0, $v1, $v0
.L801B3404:
    ori $v0, $zero, 0x80
.L801B3408:
    addiu $a0, $s3, 0x4
    addiu $a1, $sp, 0x18
    jal DrawIce3AllLightLine
     andi $a2, $v0, 0xFF
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x12
    bne $v0, $zero, .L801B3430
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B3430:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B3454
     nop
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B3454:
    lw $ra, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop
