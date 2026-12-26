# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_dise 801B04E0 UpdateDie
# WHAT IT DOES: Moves one die on and draws it.
# HOW: From frame 8 on a die that comes near another one turns off by a chance angle. valueC is what it does: 0 it falls and spins, 1 it tips over
#      in the air, 2 it tips over on the ground. When it reaches the ground, the angle between the thrown face and straight up is taken: if it is
#      small the die lies down, else it springs up or slides on while it turns about the axis that brings the face up. From frame 42 on the die
#      goes to the far colour; it ends in 50.
# Entry: nothing; the running task holds the place, the size (stepX), valueC and which die it is (stepC). Exit: the packet pointer moves on.
.section .text.UpdateDie, "ax", @progbits
.globl UpdateDie
UpdateDie:
    addiu $sp, $sp, -0xA8
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0xA4($sp)
    sw $s6, 0xA0($sp)
    sw $s5, 0x9C($sp)
    sw $s4, 0x98($sp)
    sw $s3, 0x94($sp)
    sw $s2, 0x90($sp)
    sw $s1, 0x8C($sp)
    sw $s0, 0x88($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v1, 0x16($s2)
    nop
    sll $v0, $v1, 3
    lwl $a0, 0x7($s2)
    lwr $a0, 0x4($s2)
    lwl $a1, 0xB($s2)
    lwr $a1, 0x8($s2)
    lui $at, %hi(D_801CE2D7)
    addiu $at, $at, %lo(D_801CE2D7)
    addu $at, $at, $v0
    swl $a0, 0x0($at)
    lui $at, %hi(thrown_dice_places)
    addiu $at, $at, %lo(thrown_dice_places)
    addu $at, $at, $v0
    swr $a0, 0x0($at)
    lui $at, %hi(D_801CE2DB)
    addiu $at, $at, %lo(D_801CE2DB)
    addu $at, $at, $v0
    swl $a1, 0x0($at)
    lui $at, %hi(D_801CE2D8)
    addiu $at, $at, %lo(D_801CE2D8)
    addu $at, $at, $v0
    swr $a1, 0x0($at)
    sll $v1, $v1, 6
    lui $a0, %hi(thrown_dice)
    addiu $a0, $a0, %lo(thrown_dice)
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L801B0764
     addu $s1, $v1, $a0
    addu $s4, $zero, $zero
    addiu $s0, $sp, 0x68
    addiu $s6, $sp, 0x78
    addiu $s5, $sp, 0x38
    addu $s3, $zero, $zero
.L801B05AC:
    lui $at, %hi(D_801CE2DA)
    addiu $at, $at, %lo(D_801CE2DA)
    addu $at, $at, $s3
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L801B0754
     nop
    lh $v0, 0x16($s2)
    nop
    beq $s4, $v0, .L801B0754
     addu $a0, $s0, $zero
    lui $at, %hi(thrown_dice_places)
    addiu $at, $at, %lo(thrown_dice_places)
    addu $at, $at, $s3
    lh $v0, 0x0($at)
    lh $v1, 0x4($s2)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x68($sp)
    lui $at, %hi(D_801CE2D6)
    addiu $at, $at, %lo(D_801CE2D6)
    addu $at, $at, $s3
    lh $v0, 0x0($at)
    lh $v1, 0x6($s2)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x6C($sp)
    lui $at, %hi(D_801CE2D8)
    addiu $at, $at, %lo(D_801CE2D8)
    addu $at, $at, $s3
    lh $v0, 0x0($at)
    lh $v1, 0x8($s2)
    addu $a1, $s0, $zero
    subu $v0, $v0, $v1
    jal func_80039EC4
     sw $v0, 0x70($sp)
    jal SquareRoot0
     addu $a0, $v0, $zero
    slti $v0, $v0, 0x97
    beq $v0, $zero, .L801B0754
     addu $a0, $s0, $zero
    addu $a1, $s0, $zero
    jal func_80039EC4
     sw $zero, 0x6C($sp)
    addiu $a0, $s1, 0x30
    addu $a1, $s0, $zero
    jal AngleBetweenVectors
     addu $a2, $s6, $zero
    jal func_80042BE0
     nop
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    addu $a1, $s5, $zero
    addu $a2, $s6, $zero
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x190
    jal BuildAxisAngleMatrix
     subu $a0, $zero, $v0
    addu $a0, $s5, $zero
    lh $v0, 0x0($s1)
    addu $a1, $s0, $zero
    sw $zero, 0x6C($sp)
    sw $v0, 0x68($sp)
    lh $v0, 0x4($s1)
    addu $a2, $s0, $zero
    jal ApplyMatrixLV
     sw $v0, 0x70($sp)
    lhu $v0, 0x68($sp)
    addu $a0, $s0, $zero
    sh $v0, 0x0($s1)
    lhu $v0, 0x70($sp)
    addu $a1, $s0, $zero
    jal func_80039EC4
     sh $v0, 0x4($s1)
    lw $v0, 0x68($sp)
    lw $v1, 0x6C($sp)
    lw $a0, 0x70($sp)
    lw $a1, 0x74($sp)
    sw $v0, 0x30($s1)
    sw $v1, 0x34($s1)
    sw $a0, 0x38($s1)
    sw $a1, 0x3C($s1)
    lhu $a0, 0x0($s1)
    lhu $v1, 0x4($s2)
    sll $v0, $a0, 16
    sra $v0, $v0, 17
    addu $a0, $a0, $v0
    addu $v1, $v1, $a0
    sh $v1, 0x4($s2)
    lhu $a0, 0x4($s1)
    lhu $v1, 0x8($s2)
    sll $v0, $a0, 16
    sra $v0, $v0, 17
    addu $a0, $a0, $v0
    addu $v1, $v1, $a0
    sh $v1, 0x8($s2)
.L801B0754:
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0x6
    bne $v0, $zero, .L801B05AC
     addiu $s3, $s3, 0x8
.L801B0764:
    addiu $a0, $sp, 0x10
    lhu $v0, 0x8($s1)
    addiu $s0, $sp, 0x18
    sh $zero, 0x12($sp)
    sh $v0, 0x10($sp)
    lhu $v0, 0xC($s1)
    addu $a1, $s0, $zero
    jal RotMatrix
     sh $v0, 0x14($sp)
    lh $v0, 0x4($s2)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s2)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s2)
    nop
    sw $v0, 0x34($sp)
    lh $v1, 0x14($s2)
    ori $s3, $zero, 0x1
    beq $v1, $s3, .L801B0BF8
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L801B07D4
     nop
    beq $v1, $zero, .L801B07E8
     nop
    j .L801B0F18
     addiu $s0, $sp, 0x18
.L801B07D4:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801B0CB4
     addiu $s3, $sp, 0x38
    j .L801B0F18
     addiu $s0, $sp, 0x18
.L801B07E8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0F14
     nop
    lh $v0, 0x6($s2)
    nop
    slti $v0, $v0, -0x64
    beq $v0, $zero, .L801B08AC
     addu $a0, $s0, $zero
    lhu $v0, 0x4($s2)
    lhu $v1, 0x0($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s2)
    lhu $v0, 0x6($s2)
    lhu $v1, 0x2($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($s2)
    lhu $v0, 0x8($s2)
    lhu $v1, 0x4($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x8($s2)
    lhu $v0, 0x2($s1)
    lhu $a0, 0x6($s1)
    lhu $v1, 0x6($s1)
    lhu $a1, 0xE($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x2($s1)
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    subu $v1, $v1, $v0
    lhu $v0, 0x8($s1)
    lhu $a0, 0xA($s1)
    sh $v1, 0x6($s1)
    lhu $v1, 0xC($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x8($s1)
    sh $v1, 0xC($s1)
    lh $v0, 0x6($s2)
    nop
    slti $v0, $v0, -0x63
    bne $v0, $zero, .L801B0F18
     addiu $s0, $sp, 0x18
    j .L801B0F10
     addiu $v0, $zero, -0x64
.L801B08AC:
    lw $v0, 0x14($s1)
    addiu $s0, $sp, 0x68
    addu $a2, $s0, $zero
    lui $a1, %hi(die_face_directions)
    addiu $a1, $a1, %lo(die_face_directions)
    sll $v0, $v0, 4
    jal ApplyMatrixLV
     addu $a1, $v0, $a1
    addu $a0, $s0, $zero
    lui $a1, %hi(die_up_direction)
    addiu $a1, $a1, %lo(die_up_direction)
    jal AngleBetweenVectors
     addiu $a2, $s1, 0x20
    addu $s4, $v0, $zero
    slti $v0, $s4, 0x201
    bne $v0, $zero, .L801B0BE4
     ori $v0, $zero, 0x2
    ori $v0, $zero, 0x1
    sh $v0, 0x14($s2)
    andi $v0, $s4, 0x1
    beq $v0, $zero, .L801B0A6C
     nop
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B091C
     addiu $a0, $sp, 0x10
    addiu $v0, $v1, 0xFFF
.L801B091C:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $s0, $sp, 0x38
    addu $a1, $s0, $zero
    sh $zero, 0x10($sp)
    sh $v0, 0x12($sp)
    jal RotMatrix
     sh $zero, 0x14($sp)
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    jal ApplyMatrixSV
     addu $a2, $s1, $zero
    lui $a2, 0x5555
    lhu $a0, 0x0($s1)
    ori $a2, $a2, 0x5556
    sll $a0, $a0, 16
    sra $v0, $a0, 16
    mult $v0, $a2
    lhu $a1, 0x4($s1)
    mfhi $v0
    sll $a1, $a1, 16
    sra $v1, $a1, 16
    mult $v1, $a2
    sra $a0, $a0, 31
    sra $a1, $a1, 31
    subu $v0, $v0, $a0
    sll $v0, $v0, 16
    sra $v0, $v0, 15
    sh $v0, 0x0($s1)
    mfhi $v0
    subu $v0, $v0, $a1
    sll $v0, $v0, 16
    sra $v0, $v0, 15
    jal func_80042BE0
     sh $v0, 0x4($s1)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x64
    subu $v0, $zero, $v0
    jal func_80042BE0
     sh $v0, 0x2($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B09F8
     addu $a0, $zero, $zero
    addiu $v0, $v1, 0xF
.L801B09F8:
    sra $v0, $v0, 4
    sll $v0, $v0, 4
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x20
    sll $a2, $v0, 16
    sra $a2, $a2, 16
    lh $a1, 0x2($s1)
    addu $a3, $zero, $zero
    jal CountDieFlightFrames
     sh $v0, 0x6($s1)
    addu $a0, $v0, $zero
    slti $v0, $s4, 0x401
    bne $v0, $zero, .L801B0A34
     sh $zero, 0x10($s1)
    ori $s4, $zero, 0x400
.L801B0A34:
    addiu $v0, $s4, 0x1000
    div $zero, $v0, $a0
    bne $a0, $zero, .L801B0A48
     nop
    break 7
.L801B0A48:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801B0A60
     lui $at, 0x8000
    bne $v0, $at, .L801B0A60
     nop
    break 6
.L801B0A60:
    mflo $v0
    j .L801B0EB4
     nop
.L801B0A6C:
    jal func_80042BE0
     nop
    lui $v1, 0x1B4E
    ori $v1, $v1, 0x81B5
    mult $v0, $v1
    addiu $a0, $sp, 0x10
    addiu $s0, $sp, 0x38
    addu $a1, $s0, $zero
    sra $a2, $v0, 31
    sh $zero, 0x10($sp)
    sh $zero, 0x14($sp)
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a2
    sll $a2, $v1, 2
    addu $a2, $a2, $v1
    sll $v1, $a2, 4
    subu $v1, $v1, $a2
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x12C
    jal RotMatrix
     sh $v0, 0x12($sp)
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    jal ApplyMatrixSV
     addu $a2, $s1, $zero
    lui $a2, 0x5555
    lhu $a0, 0x0($s1)
    ori $a2, $a2, 0x5556
    sll $a0, $a0, 16
    sra $v0, $a0, 16
    mult $v0, $a2
    lhu $a1, 0x4($s1)
    mfhi $v0
    sll $a1, $a1, 16
    sra $v1, $a1, 16
    mult $v1, $a2
    sra $a0, $a0, 31
    sra $a1, $a1, 31
    subu $v0, $v0, $a0
    sll $v0, $v0, 16
    sra $v0, $v0, 15
    sh $v0, 0x0($s1)
    mfhi $v0
    subu $v0, $v0, $a1
    sll $v0, $v0, 16
    sra $v0, $v0, 15
    sh $v0, 0x4($s1)
    addiu $v0, $zero, -0x65
    sh $v0, 0x6($s2)
    sh $zero, 0x6($s1)
    jal func_80042BE0
     sh $zero, 0x2($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0B58
     sra $v0, $v0, 2
    addiu $v0, $v1, 0x3
    sra $v0, $v0, 2
.L801B0B58:
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    addiu $a0, $v0, 0x6
    addiu $v0, $s4, 0x2000
    div $zero, $v0, $a0
    bne $a0, $zero, .L801B0B78
     nop
    break 7
.L801B0B78:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801B0B90
     lui $at, 0x8000
    bne $v0, $at, .L801B0B90
     nop
    break 6
.L801B0B90:
    mflo $v0
    lhu $v1, 0x0($s1)
    sh $zero, 0x10($s1)
    sw $a0, 0x1C($s1)
    sh $v0, 0x12($s1)
    lhu $v0, 0x4($s2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s2)
    lhu $v0, 0x8($s2)
    lhu $v1, 0x4($s1)
    addiu $a0, $s2, 0x4
    addu $v0, $v0, $v1
    jal GetSoundPan
     sh $v0, 0x8($s2)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x226
    j .L801B0F18
     addiu $s0, $sp, 0x18
.L801B0BE4:
    sh $v0, 0x14($s2)
    sh $s4, 0x10($s1)
    sh $zero, 0x12($s1)
    j .L801B0F14
     sw $s3, 0x1C($s1)
.L801B0BF8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0CB4
     addiu $s3, $sp, 0x38
    lh $v0, 0x6($s2)
    nop
    slti $v0, $v0, -0x64
    beq $v0, $zero, .L801B0CAC
     ori $v0, $zero, 0x2
    lw $v0, 0x1C($s1)
    nop
    blez $v0, .L801B0CAC
     ori $v0, $zero, 0x2
    lhu $v0, 0x4($s2)
    lhu $v1, 0x0($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s2)
    lhu $v0, 0x6($s2)
    lhu $v1, 0x2($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($s2)
    lhu $v0, 0x8($s2)
    lhu $v1, 0x4($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x8($s2)
    lhu $v0, 0x2($s1)
    lhu $a0, 0x6($s1)
    lhu $v1, 0x6($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x2($s1)
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    subu $v1, $v1, $v0
    sh $v1, 0x6($s1)
    lh $v0, 0x6($s2)
    nop
    slti $v0, $v0, -0x63
    bne $v0, $zero, .L801B0CB4
     addiu $v0, $zero, -0x64
    j .L801B0CB4
     sh $v0, 0x6($s2)
.L801B0CAC:
    sh $v0, 0x14($s2)
    addiu $s3, $sp, 0x38
.L801B0CB4:
    addu $a1, $s3, $zero
    lh $a0, 0x10($s1)
    jal BuildAxisAngleMatrix
     addiu $a2, $s1, 0x20
    addu $a0, $s3, $zero
    addiu $s0, $sp, 0x18
    jal MulMatrix2
     addu $a1, $s0, $zero
    lw $v0, 0x1C($s1)
    nop
    blez $v0, .L801B0D04
     nop
    lhu $v0, 0x10($s1)
    lhu $a0, 0x12($s1)
    lw $v1, 0x1C($s1)
    addu $v0, $v0, $a0
    addiu $v1, $v1, -0x1
    sh $v0, 0x10($s1)
    j .L801B0F14
     sw $v1, 0x1C($s1)
.L801B0D04:
    addu $a0, $s0, $zero
    lw $v0, 0x14($s1)
    addiu $s0, $sp, 0x68
    addu $a2, $s0, $zero
    lui $a1, %hi(die_face_directions)
    addiu $a1, $a1, %lo(die_face_directions)
    sll $v0, $v0, 4
    jal ApplyMatrixLV
     addu $a1, $v0, $a1
    addu $a0, $s0, $zero
    lui $a1, %hi(die_up_direction)
    addiu $a1, $a1, %lo(die_up_direction)
    jal AngleBetweenVectors
     addiu $a2, $sp, 0x78
    addu $s4, $v0, $zero
    slti $v0, $s4, 0x201
    bne $v0, $zero, .L801B0EF8
     ori $v1, $zero, 0x1
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B0D64
     addiu $a0, $sp, 0x10
    addiu $v0, $v1, 0xFFF
.L801B0D64:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addu $a1, $s3, $zero
    sh $zero, 0x10($sp)
    sh $v0, 0x12($sp)
    jal RotMatrix
     sh $zero, 0x14($sp)
    addu $a0, $s3, $zero
    addu $a1, $s1, $zero
    jal ApplyMatrixSV
     addu $a2, $s1, $zero
    lui $a2, 0x5555
    ori $v0, $zero, 0x1
    sh $v0, 0x14($s2)
    lhu $a0, 0x0($s1)
    ori $a2, $a2, 0x5556
    sll $a0, $a0, 16
    sra $v0, $a0, 16
    mult $v0, $a2
    lhu $a1, 0x4($s1)
    mfhi $v0
    sll $a1, $a1, 16
    sra $v1, $a1, 16
    mult $v1, $a2
    sra $a0, $a0, 31
    sra $a1, $a1, 31
    subu $v0, $v0, $a0
    sll $v0, $v0, 16
    sra $v0, $v0, 15
    sh $v0, 0x0($s1)
    mfhi $v0
    subu $v0, $v0, $a1
    sll $v0, $v0, 16
    sra $v0, $v0, 15
    jal func_80042BE0
     sh $v0, 0x4($s1)
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 1
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0x50
    subu $v0, $zero, $v0
    jal func_80042BE0
     sh $v0, 0x2($s1)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    addu $a0, $zero, $zero
    addu $a3, $zero, $zero
    sra $v1, $v0, 31
    lh $a1, 0x2($s1)
    mfhi $a2
    sra $a2, $a2, 2
    subu $a2, $a2, $v1
    sll $v1, $a2, 2
    addu $v1, $v1, $a2
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1A
    sll $a2, $v0, 16
    sra $a2, $a2, 16
    jal CountDieFlightFrames
     sh $v0, 0x6($s1)
    addu $a0, $v0, $zero
    div $zero, $s4, $a0
    bne $a0, $zero, .L801B0E98
     nop
    break 7
.L801B0E98:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801B0EB0
     lui $at, 0x8000
    bne $s4, $at, .L801B0EB0
     nop
    break 6
.L801B0EB0:
    mflo $v0
.L801B0EB4:
    lhu $v1, 0x2($s1)
    sw $a0, 0x1C($s1)
    sh $v0, 0x12($s1)
    lhu $v0, 0x6($s2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($s2)
    lhu $v0, 0x2($s1)
    lhu $a0, 0x6($s1)
    lhu $v1, 0x6($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x2($s1)
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    subu $v1, $v1, $v0
    j .L801B0F14
     sh $v1, 0x6($s1)
.L801B0EF8:
    lhu $v0, 0x10($s1)
    sh $zero, 0x12($s1)
    sw $v1, 0x1C($s1)
    addu $v0, $v0, $s4
    sh $v0, 0x10($s1)
    addiu $v0, $zero, -0x64
.L801B0F10:
    sh $v0, 0x6($s2)
.L801B0F14:
    addiu $s0, $sp, 0x18
.L801B0F18:
    addu $a0, $s0, $zero
    lh $v0, 0xC($s2)
    addiu $a1, $sp, 0x58
    sw $v0, 0x60($sp)
    sw $v0, 0x5C($sp)
    jal ScaleMatrix
     sw $v0, 0x58($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v0, %hi(die_model)
    addiu $v0, $v0, %lo(die_model)
    ori $v1, $zero, 0x80
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800004)
    sw $zero, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $v1, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x2A
    bne $v0, $zero, .L801B0FD0
     ori $v0, $zero, 0x8
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lh $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x2A
    sll $v0, $v0, 4
    subu $v0, $v1, $v0
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B0FD0:
    lw $v0, 0x14($s1)
    nop
    slti $v0, $v0, 0x7
    bne $v0, $zero, .L801B0FEC
     addu $a0, $zero, $zero
    lui $at, %hi(D_1F80000A)
    sh $zero, %lo(D_1F80000A)($at)
.L801B0FEC:
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(dice_packet_pointer)
    lw $a3, %lo(dice_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s2)
    lui $at, %hi(dice_packet_pointer)
    sw $v0, %lo(dice_packet_pointer)($at)
    slti $v1, $v1, 0x32
    bne $v1, $zero, .L801B1034
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B1034:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1058
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B1058:
    lw $ra, 0xA4($sp)
    lw $s6, 0xA0($sp)
    lw $s5, 0x9C($sp)
    lw $s4, 0x98($sp)
    lw $s3, 0x94($sp)
    lw $s2, 0x90($sp)
    lw $s1, 0x8C($sp)
    lw $s0, 0x88($sp)
    addiu $sp, $sp, 0xA8
    jr $ra
     nop

# @routine m_dise 801B1084 ThrowDice
# WHAT IT DOES: Throws the dice and ends the limit break.
# HOW: In frame 9 every die that was thrown leaves the attacker's hand, each to a chance side in front of him. The throws are four bits each in one
#      word. The target is hit in frame 55; the task ends in 60. Nothing happens while the battle is paused.
# Entry: nothing; attacker, target and throws are in globals. Exit: a task for each die.
.section .text.ThrowDice, "ax", @progbits
.globl ThrowDice
ThrowDice:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x88
    sw $ra, 0x84($sp)
    sw $fp, 0x80($sp)
    sw $s7, 0x7C($sp)
    sw $s6, 0x78($sp)
    sw $s5, 0x74($sp)
    sw $s4, 0x70($sp)
    sw $s3, 0x6C($sp)
    sw $s2, 0x68($sp)
    sw $s1, 0x64($sp)
    bne $v0, $zero, .L801B1580
     sw $s0, 0x60($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $fp, $v0, $v1
    lh $v1, 0x2($fp)
    ori $v0, $zero, 0x9
    bne $v1, $v0, .L801B1540
     ori $v0, $zero, 0x37
    addiu $a2, $sp, 0x38
    addu $s7, $zero, $zero
    addu $s6, $zero, $zero
    lui $s5, 0x51EB
    ori $s5, $s5, 0x851F
    lui $a3, 0xB60B
    lui $a0, %hi(dice_attacker)
    lw $a0, %lo(dice_attacker)($a0)
    ori $a3, $a3, 0x60B7
    sw $a3, 0x58($sp)
    lui $a3, %hi(thrown_dice)
    addiu $a3, $a3, %lo(thrown_dice)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D11)
    addiu $at, $at, %lo(D_80151D11)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $s3, $a3, 0x30
    lui $a0, %hi(dice_attacker)
    lw $a0, %lo(dice_attacker)($a0)
    addu $s1, $zero, $zero
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    lui $s2, %hi(slotResults)
    lw $s2, %lo(slotResults)($s2)
    addiu $v0, $v0, -0x15E
    sw $v0, 0x50($sp)
    andi $s4, $s2, 0xF
.L801B1194:
    ori $v0, $zero, 0xF
    beq $s4, $v0, .L801B1510
     sra $s2, $s2, 4
    lui $a0, %hi(UpdateDie)
    addiu $a0, $a0, %lo(UpdateDie)
    jal StartEffectTask
     nop
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    lwl $v0, 0x3B($sp)
    lwr $v0, 0x38($sp)
    lwl $v1, 0x3F($sp)
    lwr $v1, 0x3C($sp)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042BE0
     nop
    mult $v0, $s5
    lhu $a1, 0x4($s0)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x64
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x4($s0)
    mult $v0, $s5
    lhu $a1, 0x8($s0)
    ori $v1, $zero, 0x5D1
    sh $v1, 0xC($s0)
    sra $v1, $v0, 31
    sh $zero, 0xA($s0)
    sh $zero, 0x14($s0)
    sh $s6, 0x16($s0)
    addiu $a1, $a1, -0x64
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x8($s0)
    lui $v1, 0x5D9F
    ori $v1, $v1, 0x7391
    mult $v0, $v1
    addiu $a0, $sp, 0x10
    addiu $s0, $sp, 0x18
    addu $a1, $s0, $zero
    lw $a3, 0x50($sp)
    sra $v1, $v0, 31
    sh $zero, 0x14($sp)
    sh $zero, 0x10($sp)
    mfhi $a2
    sra $a2, $a2, 8
    subu $a2, $a2, $v1
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    sll $v1, $v1, 2
    subu $v1, $v1, $a2
    sll $v1, $v1, 4
    subu $v1, $v1, $a2
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addu $v0, $a3, $v0
    jal RotMatrix
     sh $v0, 0x12($sp)
    addu $a0, $s0, $zero
    lui $a1, %hi(die_throw_direction)
    addiu $a1, $a1, %lo(die_throw_direction)
    jal ApplyMatrixLV
     addiu $a2, $sp, 0x40
    jal func_80042BE0
     addiu $s6, $s6, 0x1
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    addu $s0, $v0, $zero
    mult $s0, $v1
    sra $v1, $s0, 31
    mfhi $v0
    addu $v0, $v0, $s0
    sra $v0, $v0, 4
    subu $v0, $v0, $v1
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 1
    subu $s0, $s0, $v1
    lw $v0, 0x40($sp)
    addiu $s0, $s0, 0x50
    mult $s0, $v0
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(thrown_dice)
    addiu $at, $at, %lo(thrown_dice)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    jal func_80042BE0
     nop
    lw $a3, 0x58($sp)
    nop
    mult $v0, $a3
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x140
    subu $v0, $zero, $v0
    lui $at, %hi(D_801CE156)
    addiu $at, $at, %lo(D_801CE156)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lw $v0, 0x48($sp)
    nop
    mult $s0, $v0
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801CE158)
    addiu $at, $at, %lo(D_801CE158)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    jal func_80042BE0
     nop
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    lui $a3, %hi(thrown_dice)
    addiu $a3, $a3, %lo(thrown_dice)
    mfhi $a0
    sra $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x50
    lui $at, %hi(D_801CE15A)
    addiu $at, $at, %lo(D_801CE15A)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    addu $v0, $s1, $a3
    sh $zero, 0x12($v0)
    sh $zero, 0x10($v0)
    sh $zero, 0xC($v0)
    lui $at, %hi(D_801CE15C)
    addiu $at, $at, %lo(D_801CE15C)
    addu $at, $at, $s1
    sh $zero, 0x0($at)
    jal func_80042BE0
     nop
    mult $v0, $s5
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x190
    lui $at, %hi(D_801CE15E)
    addiu $at, $at, %lo(D_801CE15E)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    jal func_80042BE0
     nop
    lw $a3, 0x58($sp)
    nop
    mult $v0, $a3
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x154
    lui $at, %hi(D_801CE162)
    addiu $at, $at, %lo(D_801CE162)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lw $v0, 0x40($sp)
    lw $v1, 0x44($sp)
    lw $a0, 0x48($sp)
    lw $a1, 0x4C($sp)
    sw $v0, 0x0($s3)
    sw $v1, 0x4($s3)
    sw $a0, 0x8($s3)
    sw $a1, 0xC($s3)
    addiu $s3, $s3, 0x40
    lui $at, %hi(D_801CE168)
    addiu $at, $at, %lo(D_801CE168)
    addu $at, $at, $s1
    sw $s4, 0x0($at)
    addiu $s1, $s1, 0x40
.L801B1510:
    addiu $s7, $s7, 0x1
    slti $v0, $s7, 0x6
    bne $v0, $zero, .L801B1194
     andi $s4, $s2, 0xF
    jal GetSoundPan
     addiu $a0, $sp, 0x38
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x15
    lh $v1, 0x2($fp)
    ori $v0, $zero, 0x37
.L801B1540:
    bne $v1, $v0, .L801B1558
     nop
    lui $a0, %hi(dice_target)
    lw $a0, %lo(dice_target)($a0)
    jal ShowTargetHit
     nop
.L801B1558:
    lh $v0, 0x2($fp)
    nop
    slti $v0, $v0, 0x3C
    bne $v0, $zero, .L801B1570
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($fp)
.L801B1570:
    lhu $v0, 0x2($fp)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($fp)
.L801B1580:
    lw $ra, 0x84($sp)
    lw $fp, 0x80($sp)
    lw $s7, 0x7C($sp)
    lw $s6, 0x78($sp)
    lw $s5, 0x74($sp)
    lw $s4, 0x70($sp)
    lw $s3, 0x6C($sp)
    lw $s2, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x88
    jr $ra
     nop

# @routine m_dise 801B15B4 BeginDiceThrow
# WHAT IT DOES: Lets the throw begin.
# HOW: Ends itself, starts the task that throws the dice, and marks all six places as empty.
# Entry: nothing. Exit: one task more.
.section .text.BeginDiceThrow, "ax", @progbits
.globl BeginDiceThrow
BeginDiceThrow:
    addiu $sp, $sp, -0x20
    addiu $v1, $zero, -0x1
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(ThrowDice)
    addiu $a0, $a0, %lo(ThrowDice)
    sw $ra, 0x18($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartEffectTask
     nop
    ori $a0, $zero, 0x1
    ori $v1, $zero, 0x28
    sll $v0, $v0, 5
    lui $at, %hi(D_80162D88)
    addiu $at, $at, %lo(D_80162D88)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
.L801B1608:
    lui $at, %hi(D_801CE2DA)
    addiu $at, $at, %lo(D_801CE2DA)
    addu $at, $at, $v1
    sh $a0, 0x0($at)
    addiu $v1, $v1, -0x8
    bgez $v1, .L801B1608
     nop
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
