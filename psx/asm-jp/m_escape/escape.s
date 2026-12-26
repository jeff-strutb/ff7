# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_escape 801B0020 CopyEscapePicture
# WHAT IT DOES: Copies the picture that is shown into the textures.
# HOW: In two halves, as a texture page is not wide enough. Waits until the copy is done.
# Entry: nothing. Exit: the picture in the video memory at 768, 0 and 640, 256.
.section .text.CopyEscapePicture, "ax", @progbits
.globl CopyEscapePicture
CopyEscapePicture:
    addiu $sp, $sp, -0x28
    addiu $a0, $sp, 0x10
    lui $v1, %hi(battle_frame)
    lw $v1, %lo(battle_frame)($v1)
    ori $a1, $zero, 0x300
    sw $ra, 0x20($sp)
    lhu $v0, 0x5C($v1)
    addu $a2, $zero, $zero
    sh $v0, 0x10($sp)
    addiu $v0, $v0, 0xA0
    sh $v0, 0x18($sp)
    lhu $v1, 0x5E($v1)
    ori $v0, $zero, 0xA0
    sh $v0, 0x1C($sp)
    sh $v0, 0x14($sp)
    ori $v0, $zero, 0xA8
    sh $v0, 0x1E($sp)
    sh $v0, 0x16($sp)
    sh $v1, 0x1A($sp)
    jal MoveImage
     sh $v1, 0x12($sp)
    addiu $a0, $sp, 0x18
    ori $a1, $zero, 0x280
    jal MoveImage
     ori $a2, $zero, 0x100
    jal DrawSync
     addu $a0, $zero, $zero
    lw $ra, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_escape 801B009C SetupEscapeTiles
# WHAT IT DOES: Makes the tiles of the picture ready.
# HOW: Takes the actors off the screen. Each corner of the grid gets its distance from the middle, each tile its corners, its part of the copied
#      picture and a random way and spin. All tiles of a picture are joined to one chain. The two black faces that cover the battle are filled.
# Entry: nothing. Exit: the grid, the tiles and the black faces.
.section .text.SetupEscapeTiles, "ax", @progbits
.globl SetupEscapeTiles
SetupEscapeTiles:
    addiu $sp, $sp, -0x60
    sw $s6, 0x50($sp)
    addu $s6, $zero, $zero
    lui $v1, %hi(D_80151D05)
    addiu $v1, $v1, %lo(D_80151D05)
    sw $ra, 0x5C($sp)
    sw $fp, 0x58($sp)
    sw $s7, 0x54($sp)
    sw $s5, 0x4C($sp)
    sw $s4, 0x48($sp)
    sw $s3, 0x44($sp)
    sw $s2, 0x40($sp)
    sw $s1, 0x3C($sp)
    sw $s0, 0x38($sp)
.L801B00D4:
    lbu $v0, 0x0($v1)
    addiu $s6, $s6, 0x1
    andi $v0, $v0, 0x7F
    ori $v0, $v0, 0x2
    sb $v0, 0x0($v1)
    slti $v0, $s6, 0xA
    bne $v0, $zero, .L801B00D4
     addiu $v1, $v1, 0xB9C
    addu $s6, $zero, $zero
    addu $s5, $zero, $zero
    addiu $s2, $zero, -0x78
.L801B0100:
    mult $s2, $s2
    addu $s4, $zero, $zero
    addu $s1, $s5, $zero
    addiu $s0, $zero, -0xA0
    mflo $s3
.L801B0114:
    mult $s0, $s0
    addiu $s0, $s0, 0x8
    addiu $s4, $s4, 0x1
    mflo $a0
    jal SquareRoot0
     addu $a0, $a0, $s3
    lui $at, %hi(D_801B0ED8)
    addiu $at, $at, %lo(D_801B0ED8)
    addu $at, $at, $s1
    sw $v0, 0x0($at)
    slti $v0, $s4, 0x29
    bne $v0, $zero, .L801B0114
     addiu $s1, $s1, 0xC
    addiu $s5, $s5, 0x1EC
    addiu $s6, $s6, 0x1
    slti $v0, $s6, 0x16
    bne $v0, $zero, .L801B0100
     addiu $s2, $s2, 0x8
    addu $s6, $zero, $zero
    addu $s5, $zero, $zero
    addiu $t0, $zero, -0x20
    sw $t0, 0x28($sp)
    ori $t0, $zero, 0x8
    sw $zero, 0x10($sp)
    sw $t0, 0x30($sp)
.L801B0178:
    addu $s4, $zero, $zero
    sll $t0, $s6, 3
    addu $s3, $zero, $zero
    addiu $s7, $zero, -0xA0
    sw $t0, 0x18($sp)
    addiu $t0, $zero, -0x2A
    sw $t0, 0x20($sp)
    lw $t0, 0x10($sp)
    lbu $fp, 0x30($sp)
    sll $v0, $t0, 7
    lui $t0, %hi(escape_tiles)
    addiu $t0, $t0, %lo(escape_tiles)
    addu $s0, $v0, $t0
    addu $s1, $v0, $zero
    lui $t0, %hi(D_801B3944)
    addiu $t0, $t0, %lo(D_801B3944)
    addu $s2, $s1, $t0
.L801B01BC:
    sh $zero, 0x74($s0)
    sh $zero, 0x72($s0)
    lui $at, %hi(D_801B398C)
    addiu $at, $at, %lo(D_801B398C)
    addu $at, $at, $s1
    sh $zero, 0x0($at)
    jal func_80042BE0
     nop
    andi $v0, $v0, 0x3FF
    addiu $v0, $v0, -0x200
    lui $at, %hi(D_801B3994)
    addiu $at, $at, %lo(D_801B3994)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    jal func_80042BE0
     nop
    andi $v0, $v0, 0x3FF
    addiu $v0, $v0, -0x200
    lui $at, %hi(D_801B3996)
    addiu $at, $at, %lo(D_801B3996)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    jal func_80042BE0
     nop
    andi $v0, $v0, 0x3FF
    addiu $v0, $v0, -0x200
    lui $at, %hi(D_801B3998)
    addiu $at, $at, %lo(D_801B3998)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    sh $zero, 0x64($s0)
    sh $zero, 0x62($s0)
    lui $at, %hi(D_801B397C)
    addiu $at, $at, %lo(D_801B397C)
    addu $at, $at, $s1
    sh $zero, 0x0($at)
    jal func_80042BE0
     nop
    lw $t0, 0x20($sp)
    andi $v0, $v0, 0x3
    addu $v0, $t0, $v0
    lui $at, %hi(D_801B3984)
    addiu $at, $at, %lo(D_801B3984)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    jal func_80042BE0
     nop
    lw $t0, 0x28($sp)
    andi $v0, $v0, 0x3
    addu $v0, $t0, $v0
    lui $at, %hi(D_801B3986)
    addiu $at, $at, %lo(D_801B3986)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    jal func_80042BE0
     nop
    ori $v0, $v0, 0xFF80
    lui $at, %hi(D_801B3988)
    addiu $at, $at, %lo(D_801B3988)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    jal SetPolyFT4
     addu $a0, $s0, $zero
    addu $a0, $s2, $zero
    ori $t0, $zero, 0x80
    sb $t0, 0x4($s0)
    sb $t0, 0x5($s0)
    jal SetPolyFT4
     sb $t0, 0x6($s0)
    ori $t0, $zero, 0x80
    sb $t0, 0x4($s2)
    sb $t0, 0x5($s2)
    slti $v0, $s4, 0x14
    beq $v0, $zero, .L801B0350
     sb $t0, 0x6($s2)
    sll $v0, $s4, 3
    addiu $v1, $v0, 0x8
    ori $a0, $zero, 0x2
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x300
    sb $v0, 0x44($s0)
    sb $v0, 0x1C($s0)
    sb $v0, 0x34($s0)
    lui $at, %hi(D_801B3928)
    addiu $at, $at, %lo(D_801B3928)
    addu $at, $at, $s1
    sb $v0, 0x0($at)
    sb $v1, 0x4C($s0)
    sb $v1, 0x24($s0)
    sb $v1, 0x3C($s0)
    lui $at, %hi(D_801B3930)
    addiu $at, $at, %lo(D_801B3930)
    addu $at, $at, $s1
    sb $v1, 0x0($at)
    jal GetTPage
     addu $a3, $zero, $zero
    ori $a0, $zero, 0x2
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x300
    j .L801B03B4
     addu $a3, $zero, $zero
.L801B0350:
    addiu $v1, $s7, 0x8
    ori $a0, $zero, 0x2
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x280
    addu $v0, $s7, $zero
    sb $v0, 0x44($s0)
    sb $v0, 0x1C($s0)
    sb $v0, 0x34($s0)
    lui $at, %hi(D_801B3928)
    addiu $at, $at, %lo(D_801B3928)
    addu $at, $at, $s1
    sb $v0, 0x0($at)
    sb $v1, 0x4C($s0)
    sb $v1, 0x24($s0)
    sb $v1, 0x3C($s0)
    lui $at, %hi(D_801B3930)
    addiu $at, $at, %lo(D_801B3930)
    addu $at, $at, $s1
    sb $v1, 0x0($at)
    jal GetTPage
     ori $a3, $zero, 0x100
    ori $a0, $zero, 0x2
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x280
    ori $a3, $zero, 0x100
.L801B03B4:
    lui $at, %hi(D_801B3932)
    addiu $at, $at, %lo(D_801B3932)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    jal GetTPage
     nop
    lui $at, %hi(D_801B395A)
    addiu $at, $at, %lo(D_801B395A)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lbu $v0, 0x18($sp)
    lui $t0, %hi(escape_grid)
    addiu $t0, $t0, %lo(escape_grid)
    sb $v0, 0x3D($s0)
    sb $v0, 0x15($s0)
    sb $v0, 0x35($s0)
    lui $at, %hi(D_801B3929)
    addiu $at, $at, %lo(D_801B3929)
    addu $at, $at, $s1
    sb $v0, 0x0($at)
    addu $v0, $s3, $t0
    addu $v0, $s5, $v0
    sb $fp, 0x4D($s0)
    sb $fp, 0x25($s0)
    sb $fp, 0x45($s0)
    lui $at, %hi(D_801B396C)
    addiu $at, $at, %lo(D_801B396C)
    addu $at, $at, $s1
    sw $v0, 0x0($at)
    addiu $v0, $t0, 0xC
    addu $v0, $s5, $v0
    addu $v0, $v0, $s3
    lui $at, %hi(D_801B3970)
    addiu $at, $at, %lo(D_801B3970)
    addu $at, $at, $s1
    sw $v0, 0x0($at)
    addiu $v0, $t0, 0x1EC
    addu $v0, $s3, $v0
    addu $v0, $s5, $v0
    lui $t0, %hi(D_801B10CC)
    addiu $t0, $t0, %lo(D_801B10CC)
    lui $at, %hi(D_801B3974)
    addiu $at, $at, %lo(D_801B3974)
    addu $at, $at, $s1
    sw $v0, 0x0($at)
    addu $v0, $s5, $t0
    addu $v0, $v0, $s3
    lui $at, %hi(D_801B3939)
    addiu $at, $at, %lo(D_801B3939)
    addu $at, $at, $s1
    sb $fp, 0x0($at)
    lui $at, %hi(D_801B3978)
    addiu $at, $at, %lo(D_801B3978)
    addu $at, $at, $s1
    sw $v0, 0x0($at)
    lw $t0, 0x10($sp)
    nop
    beq $t0, $zero, .L801B04D8
     addiu $s2, $s2, 0x80
    lui $t0, %hi(escape_tiles)
    addiu $t0, $t0, %lo(escape_tiles)
    addiu $a0, $t0, -0x80
    addu $a0, $s1, $a0
    jal CatPrim
     addu $a1, $s0, $zero
    lui $t0, %hi(escape_tiles)
    addiu $t0, $t0, %lo(escape_tiles)
    addiu $a0, $t0, -0x58
    addu $a0, $s1, $a0
    lui $t0, %hi(D_801B3944)
    addiu $t0, $t0, %lo(D_801B3944)
    jal CatPrim
     addu $a1, $s1, $t0
.L801B04D8:
    addiu $s0, $s0, 0x80
    addiu $s1, $s1, 0x80
    addiu $s3, $s3, 0xC
    addiu $s7, $s7, 0x8
    lw $t0, 0x10($sp)
    addiu $s4, $s4, 0x1
    addiu $t0, $t0, 0x1
    sw $t0, 0x10($sp)
    lw $t0, 0x20($sp)
    slti $v0, $s4, 0x28
    addiu $t0, $t0, 0x2
    bne $v0, $zero, .L801B01BC
     sw $t0, 0x20($sp)
    addiu $s5, $s5, 0x1EC
    lw $t0, 0x28($sp)
    addiu $s6, $s6, 0x1
    addiu $t0, $t0, 0x2
    sw $t0, 0x28($sp)
    lw $t0, 0x30($sp)
    slti $v0, $s6, 0x15
    addiu $t0, $t0, 0x8
    bne $v0, $zero, .L801B0178
     sw $t0, 0x30($sp)
    lui $s0, %hi(escape_black_faces)
    addiu $s0, $s0, %lo(escape_black_faces)
    jal SetPolyF4
     addu $a0, $s0, $zero
    addiu $a0, $s0, 0x18
    ori $s1, $zero, 0x140
    ori $s0, $zero, 0xA6
    lui $at, %hi(D_801CDD20)
    sb $zero, %lo(D_801CDD20)($at)
    lui $at, %hi(D_801CDD21)
    sb $zero, %lo(D_801CDD21)($at)
    lui $at, %hi(D_801CDD22)
    sb $zero, %lo(D_801CDD22)($at)
    lui $at, %hi(D_801CDD24)
    sh $zero, %lo(D_801CDD24)($at)
    lui $at, %hi(D_801CDD26)
    sh $zero, %lo(D_801CDD26)($at)
    lui $at, %hi(D_801CDD28)
    sh $s1, %lo(D_801CDD28)($at)
    lui $at, %hi(D_801CDD2A)
    sh $zero, %lo(D_801CDD2A)($at)
    lui $at, %hi(D_801CDD2C)
    sh $zero, %lo(D_801CDD2C)($at)
    lui $at, %hi(D_801CDD2E)
    sh $s0, %lo(D_801CDD2E)($at)
    lui $at, %hi(D_801CDD30)
    sh $s1, %lo(D_801CDD30)($at)
    lui $at, %hi(D_801CDD32)
    sh $s0, %lo(D_801CDD32)($at)
    jal SetPolyF4
     nop
    lui $at, %hi(D_801CDD38)
    sb $zero, %lo(D_801CDD38)($at)
    lui $at, %hi(D_801CDD39)
    sb $zero, %lo(D_801CDD39)($at)
    lui $at, %hi(D_801CDD3A)
    sb $zero, %lo(D_801CDD3A)($at)
    lui $at, %hi(D_801CDD3C)
    sh $zero, %lo(D_801CDD3C)($at)
    lui $at, %hi(D_801CDD3E)
    sh $zero, %lo(D_801CDD3E)($at)
    lui $at, %hi(D_801CDD40)
    sh $s1, %lo(D_801CDD40)($at)
    lui $at, %hi(D_801CDD42)
    sh $zero, %lo(D_801CDD42)($at)
    lui $at, %hi(D_801CDD44)
    sh $zero, %lo(D_801CDD44)($at)
    lui $at, %hi(D_801CDD46)
    sh $s0, %lo(D_801CDD46)($at)
    lui $at, %hi(D_801CDD48)
    sh $s1, %lo(D_801CDD48)($at)
    lui $at, %hi(D_801CDD4A)
    sh $s0, %lo(D_801CDD4A)($at)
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

# @routine m_escape 801B063C EscapeTilesTask
# WHAT IT DOES: Lets the picture swim and then fall to pieces.
# HOW: For 30 frames the corners of the grid move out and in with a wave that goes from the middle to the edges and gets stronger. For 30 more
#      each tile flies its own way in space and spins, while it is pulled towards the viewer and down. 5 frames without a picture follow, then
#      the task ends.
# Entry: nothing; the running task holds the frame. Exit: the tiles are drawn before all else.
.section .text.EscapeTilesTask, "ax", @progbits
.globl EscapeTilesTask
EscapeTilesTask:
    addiu $sp, $sp, -0xA0
    sw $s3, 0x84($sp)
    lui $s3, 0x1F80
    ori $s3, $s3, 0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x9C($sp)
    sw $fp, 0x98($sp)
    sw $s7, 0x94($sp)
    sw $s6, 0x90($sp)
    sw $s5, 0x8C($sp)
    sw $s4, 0x88($sp)
    sw $s2, 0x80($sp)
    sw $s1, 0x7C($sp)
    sw $s0, 0x78($sp)
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
    sw $v0, 0x30($sp)
    lh $v1, 0x2($v0)
    nop
    slti $v0, $v1, 0x1E
    beq $v0, $zero, .L801B08E4
     lui $s0, %hi(D_1F800018)
    addu $s7, $zero, $zero
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $s6, $v0, 2
    addu $s4, $zero, $zero
    lui $v0, %hi(escape_wave_strength)
    lw $v0, %lo(escape_wave_strength)($v0)
    addiu $s3, $zero, -0x78
    addiu $v0, $v0, 0x18
    lui $at, %hi(escape_wave_strength)
    sw $v0, %lo(escape_wave_strength)($at)
.L801B06D4:
    addu $s2, $zero, $zero
    addu $s5, $s3, $zero
    addu $s0, $s4, $zero
    addiu $s1, $zero, -0xA0
.L801B06E4:
    lui $at, %hi(D_801B0ED8)
    addiu $at, $at, %lo(D_801B0ED8)
    addu $at, $at, $s0
    lw $v0, 0x0($at)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    jal rsin
     subu $a0, $a0, $s6
    lui $v1, %hi(escape_wave_strength)
    lw $v1, %lo(escape_wave_strength)($v1)
    nop
    mult $v0, $v1
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x1000
    addu $v0, $v0, $v1
    mult $s1, $v0
    mflo $v1
    mult $s5, $v0
    addiu $s2, $s2, 0x1
    addiu $s1, $s1, 0x8
    sra $v1, $v1, 12
    addiu $v1, $v1, 0xA0
    lui $at, %hi(escape_grid)
    addiu $at, $at, %lo(escape_grid)
    addu $at, $at, $s0
    sh $v1, 0x0($at)
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x78
    lui $at, %hi(D_801B0ED6)
    addiu $at, $at, %lo(D_801B0ED6)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    slti $v0, $s2, 0x29
    bne $v0, $zero, .L801B06E4
     addiu $s0, $s0, 0xC
    addiu $s4, $s4, 0x1EC
    addiu $s7, $s7, 0x1
    slti $v0, $s7, 0x16
    bne $v0, $zero, .L801B06D4
     addiu $s3, $s3, 0x8
    lui $t1, %hi(D_801B3924)
    addiu $t1, $t1, %lo(D_801B3924)
    addiu $t5, $t1, 0x8
    addiu $t4, $t1, 0x10
    addiu $t3, $t1, 0x18
    addu $t0, $zero, $zero
    lui $t2, 0x1
    ori $t2, $t2, 0xA400
.L801B07BC:
    lui $v1, %hi(escape_buffer)
    lw $v1, %lo(escape_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $t0, $v0
    lui $at, %hi(D_801B396C)
    addiu $at, $at, %lo(D_801B396C)
    addu $at, $at, $t0
    lw $v1, 0x0($at)
    addu $v0, $v0, $t1
    lwl $a0, 0x3($v1)
    lwr $a0, 0x0($v1)
    nop
    swl $a0, 0x3($v0)
    swr $a0, 0x0($v0)
    lui $v1, %hi(escape_buffer)
    lw $v1, %lo(escape_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $t0, $v0
    lui $at, %hi(D_801B3970)
    addiu $at, $at, %lo(D_801B3970)
    addu $at, $at, $t0
    lw $v1, 0x0($at)
    addu $v0, $v0, $t5
    lwl $a0, 0x3($v1)
    lwr $a0, 0x0($v1)
    nop
    swl $a0, 0x3($v0)
    swr $a0, 0x0($v0)
    lui $v1, %hi(escape_buffer)
    lw $v1, %lo(escape_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $t0, $v0
    lui $at, %hi(D_801B3974)
    addiu $at, $at, %lo(D_801B3974)
    addu $at, $at, $t0
    lw $v1, 0x0($at)
    addu $v0, $v0, $t4
    lwl $a0, 0x3($v1)
    lwr $a0, 0x0($v1)
    nop
    swl $a0, 0x3($v0)
    swr $a0, 0x0($v0)
    lui $v1, %hi(escape_buffer)
    lw $v1, %lo(escape_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $t0, $v0
    addu $v0, $v0, $t3
    lui $at, %hi(D_801B3978)
    addiu $at, $at, %lo(D_801B3978)
    addu $at, $at, $t0
    lw $v1, 0x0($at)
    addiu $t0, $t0, 0x80
    lwl $a0, 0x3($v1)
    lwr $a0, 0x0($v1)
    nop
    swl $a0, 0x3($v0)
    swr $a0, 0x0($v0)
    slt $v0, $t0, $t2
    beq $v0, $zero, .L801B0D6C
     nop
    j .L801B07BC
     nop
.L801B08E4:
    addiu $v1, $v1, -0x1E
    slti $v0, $v1, 0x1E
    beq $v0, $zero, .L801B0D54
     addiu $v1, $v1, -0x1E
    jal ReadGeomScreen
     addu $s7, $zero, $zero
    sll $v0, $v0, 2
    lui $t6, %hi(D_801B398C)
    addiu $t6, $t6, %lo(D_801B398C)
    addiu $t6, $t6, 0x4
    sw $t6, 0x40($sp)
    lui $t6, %hi(D_801B398C)
    addiu $t6, $t6, %lo(D_801B398C)
    addiu $t6, $t6, 0x2
    lui $s1, %hi(D_801B398C)
    addiu $s1, $s1, %lo(D_801B398C)
    sw $t6, 0x48($sp)
    addiu $t6, $s1, -0xC
    addiu $fp, $s1, -0xE
    addiu $s6, $s1, -0x10
    addiu $s5, $s1, -0x6
    addiu $s4, $s1, -0x4
    sw $t6, 0x50($sp)
    addiu $t6, $s1, -0x14
    sw $t6, 0x58($sp)
    addiu $t6, $s1, -0x18
    sw $t6, 0x60($sp)
    addiu $t6, $s1, -0x1C
    sw $t6, 0x68($sp)
    addiu $t6, $s1, -0x20
    addu $s2, $zero, $zero
    sw $v0, 0x38($sp)
    sw $t6, 0x70($sp)
.L801B0968:
    lw $t6, 0x70($sp)
    nop
    lw $v0, 0x0($t6)
    nop
    lhu $v0, 0x0($v0)
    nop
    addiu $v0, $v0, -0xA0
    sh $v0, %lo(D_1F800000)($s0)
    lw $v0, 0x0($t6)
    nop
    lhu $v0, 0x2($v0)
    sh $zero, %lo(D_1F800004)($s0)
    addiu $v0, $v0, -0x78
    sh $v0, %lo(D_1F800002)($s0)
    lw $t6, 0x68($sp)
    nop
    lw $v0, 0x0($t6)
    nop
    lhu $v0, 0x0($v0)
    nop
    addiu $v0, $v0, -0xA0
    sh $v0, %lo(D_1F800008)($s0)
    lw $v0, 0x0($t6)
    nop
    lhu $v0, 0x2($v0)
    sh $zero, %lo(D_1F80000C)($s0)
    addiu $v0, $v0, -0x78
    sh $v0, %lo(D_1F80000A)($s0)
    lw $t6, 0x60($sp)
    nop
    lw $v0, 0x0($t6)
    nop
    lhu $v0, 0x0($v0)
    nop
    addiu $v0, $v0, -0xA0
    sh $v0, %lo(D_1F800010)($s0)
    lw $v0, 0x0($t6)
    nop
    lhu $v0, 0x2($v0)
    addu $a1, $s3, $zero
    sh $zero, %lo(D_1F800014)($s0)
    addiu $v0, $v0, -0x78
    sh $v0, %lo(D_1F800012)($s0)
    lw $t6, 0x58($sp)
    lh $v1, %lo(D_1F800000)($s0)
    lw $v0, 0x0($t6)
    lui $t6, %hi(D_801B398C)
    addiu $t6, $t6, %lo(D_801B398C)
    lhu $v0, 0x0($v0)
    addu $a0, $s2, $t6
    addiu $v0, $v0, -0xA0
    sh $v0, %lo(D_1F800018)($s0)
    lw $t6, 0x58($sp)
    lhu $a2, %lo(D_1F800010)($s0)
    lw $v0, 0x0($t6)
    sll $a2, $a2, 16
    lhu $a3, 0x2($v0)
    lhu $v0, %lo(D_1F800008)($s0)
    sra $a2, $a2, 16
    sh $zero, %lo(D_1F80001C)($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addu $v1, $v1, $v0
    lhu $v0, %lo(D_1F800018)($s0)
    addu $v1, $v1, $a2
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addu $v1, $v1, $v0
    sra $v1, $v1, 2
    sh $v1, %lo(D_1F800020)($s0)
    lhu $a2, %lo(D_1F800002)($s0)
    lhu $v0, %lo(D_1F80000A)($s0)
    lhu $v1, %lo(D_1F800012)($s0)
    addiu $a3, $a3, -0x78
    sh $a3, %lo(D_1F80001A)($s0)
    sll $a2, $a2, 16
    sra $a2, $a2, 16
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addu $a2, $a2, $v0
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lhu $v0, %lo(D_1F80001A)($s0)
    addu $a2, $a2, $v1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addu $a2, $a2, $v0
    sra $a2, $a2, 2
    sh $a2, %lo(D_1F800022)($s0)
    lhu $v0, %lo(D_1F800000)($s0)
    lhu $a2, %lo(D_1F800020)($s0)
    lhu $v1, %lo(D_1F800002)($s0)
    lhu $a3, %lo(D_1F800022)($s0)
    subu $v0, $v0, $a2
    sh $v0, %lo(D_1F800000)($s0)
    lhu $v0, %lo(D_1F800008)($s0)
    lhu $a2, %lo(D_1F800020)($s0)
    subu $v1, $v1, $a3
    sh $v1, %lo(D_1F800002)($s0)
    lhu $v1, %lo(D_1F80000A)($s0)
    lhu $a3, %lo(D_1F800022)($s0)
    subu $v0, $v0, $a2
    sh $v0, %lo(D_1F800008)($s0)
    lhu $v0, %lo(D_1F800010)($s0)
    lhu $a2, %lo(D_1F800020)($s0)
    subu $v1, $v1, $a3
    sh $v1, %lo(D_1F80000A)($s0)
    lhu $v1, %lo(D_1F800012)($s0)
    lhu $a3, %lo(D_1F800022)($s0)
    subu $v0, $v0, $a2
    sh $v0, %lo(D_1F800010)($s0)
    lhu $v0, %lo(D_1F800018)($s0)
    lhu $a2, %lo(D_1F800020)($s0)
    subu $v1, $v1, $a3
    sh $v1, %lo(D_1F800012)($s0)
    lhu $v1, %lo(D_1F80001A)($s0)
    lhu $a3, %lo(D_1F800022)($s0)
    subu $v0, $v0, $a2
    subu $v1, $v1, $a3
    sh $v0, %lo(D_1F800018)($s0)
    sh $v1, %lo(D_1F80001A)($s0)
    lhu $v0, 0x0($s6)
    lw $t6, 0x70($sp)
    lui $at, %hi(D_801B3984)
    addiu $at, $at, %lo(D_801B3984)
    addu $at, $at, $s2
    lhu $v1, 0x0($at)
    addiu $t6, $t6, 0x80
    addu $v0, $v0, $v1
    sw $t6, 0x70($sp)
    sh $v0, 0x0($s6)
    lhu $v0, 0x0($fp)
    lw $t6, 0x68($sp)
    lhu $v1, 0x0($s5)
    addiu $t6, $t6, 0x80
    addu $v0, $v0, $v1
    sw $t6, 0x68($sp)
    sh $v0, 0x0($fp)
    lw $t6, 0x50($sp)
    addiu $s7, $s7, 0x1
    lhu $v0, 0x0($t6)
    lw $t6, 0x60($sp)
    lhu $v1, 0x0($s4)
    addiu $t6, $t6, 0x80
    sw $t6, 0x60($sp)
    lw $t6, 0x50($sp)
    addu $v0, $v0, $v1
    sh $v0, 0x0($t6)
    lw $t6, 0x58($sp)
    lhu $v1, 0x0($s4)
    addiu $t6, $t6, 0x80
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    subu $v1, $v1, $v0
    sw $t6, 0x58($sp)
    sh $v1, 0x0($s4)
    lhu $v0, 0x0($s5)
    addiu $s4, $s4, 0x80
    addiu $v0, $v0, 0x4
    jal RotMatrixYXZ
     sh $v0, 0x0($s5)
    lui $a1, %hi(escape_tile_scale)
    addiu $a1, $a1, %lo(escape_tile_scale)
    jal ScaleMatrix
     addu $a0, $s3, $zero
    addu $a0, $s3, $zero
    lh $a1, 0x0($s6)
    addiu $s6, $s6, 0x80
    lhu $v0, %lo(D_1F800020)($s0)
    lhu $v1, %lo(D_1F800022)($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 14
    addu $v0, $v0, $a1
    sll $v1, $v1, 16
    sw $v0, 0x14($s3)
    lh $v0, 0x0($fp)
    sra $v1, $v1, 14
    addu $v1, $v1, $v0
    sw $v1, 0x18($s3)
    lw $t6, 0x50($sp)
    addiu $s5, $s5, 0x80
    lh $v0, 0x0($t6)
    lw $t6, 0x38($sp)
    addiu $fp, $fp, 0x80
    addu $v0, $t6, $v0
    jal SetRotMatrix
     sw $v0, 0x1C($s3)
    jal SetTransMatrix
     addu $a0, $s3, $zero
    addu $a0, $s0, $zero
    addiu $a1, $s0, %lo(D_1F800008)
    addiu $a2, $s0, %lo(D_1F800010)
    addiu $v0, $sp, 0x28
    sw $v0, 0x20($sp)
    addiu $v0, $sp, 0x2C
    lui $t6, %hi(escape_tiles)
    addiu $t6, $t6, %lo(escape_tiles)
    lui $v1, %hi(escape_buffer)
    lw $v1, %lo(escape_buffer)($v1)
    addiu $a3, $s0, %lo(D_1F800018)
    sw $v0, 0x24($sp)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $t6
    addu $v0, $s2, $v0
    addiu $v1, $v0, 0x8
    sw $v1, 0x10($sp)
    addiu $v1, $v0, 0x10
    sw $v1, 0x14($sp)
    addiu $v1, $v0, 0x18
    addiu $v0, $v0, 0x20
    sw $v1, 0x18($sp)
    jal RotTransPers4
     sw $v0, 0x1C($sp)
    lhu $v0, 0x0($s1)
    lw $t6, 0x50($sp)
    lui $at, %hi(D_801B3994)
    addiu $at, $at, %lo(D_801B3994)
    addu $at, $at, $s2
    lhu $v1, 0x0($at)
    addiu $t6, $t6, 0x80
    addu $v0, $v0, $v1
    sw $t6, 0x50($sp)
    sh $v0, 0x0($s1)
    lw $t6, 0x48($sp)
    lui $at, %hi(D_801B3996)
    addiu $at, $at, %lo(D_801B3996)
    addu $at, $at, $s2
    lhu $v1, 0x0($at)
    lhu $v0, 0x0($t6)
    addiu $s1, $s1, 0x80
    addu $v0, $v0, $v1
    sh $v0, 0x0($t6)
    addiu $t6, $t6, 0x80
    sw $t6, 0x48($sp)
    lw $t6, 0x40($sp)
    lui $at, %hi(D_801B3998)
    addiu $at, $at, %lo(D_801B3998)
    addu $at, $at, $s2
    lhu $v1, 0x0($at)
    lhu $v0, 0x0($t6)
    addiu $s2, $s2, 0x80
    addu $v0, $v0, $v1
    sh $v0, 0x0($t6)
    addiu $t6, $t6, 0x80
    slti $v0, $s7, 0x348
    bne $v0, $zero, .L801B0968
     sw $t6, 0x40($sp)
    j .L801B0D6C
     nop
.L801B0D54:
    slti $v0, $v1, 0x5
    bne $v0, $zero, .L801B0DA8
     addiu $v0, $zero, -0x1
    lw $t6, 0x30($sp)
    j .L801B0DCC
     sh $v0, 0x0($t6)
.L801B0D6C:
    lui $a1, %hi(escape_tiles)
    addiu $a1, $a1, %lo(escape_tiles)
    lui $a2, %hi(D_801CDC9C)
    addiu $a2, $a2, %lo(D_801CDC9C)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lui $v1, %hi(escape_buffer)
    lw $v1, %lo(escape_buffer)($v1)
    addiu $a0, $a0, 0x4084
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $a1, $v0, $a1
    jal AddPrims
     addu $a2, $v0, $a2
.L801B0DA8:
    lw $t6, 0x30($sp)
    lui $v0, %hi(escape_buffer)
    lw $v0, %lo(escape_buffer)($v0)
    lhu $v1, 0x2($t6)
    xori $v0, $v0, 0x1
    lui $at, %hi(escape_buffer)
    sw $v0, %lo(escape_buffer)($at)
    addiu $v1, $v1, 0x1
    sh $v1, 0x2($t6)
.L801B0DCC:
    lw $ra, 0x9C($sp)
    lw $fp, 0x98($sp)
    lw $s7, 0x94($sp)
    lw $s6, 0x90($sp)
    lw $s5, 0x8C($sp)
    lw $s4, 0x88($sp)
    lw $s3, 0x84($sp)
    lw $s2, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0xA0
    jr $ra
     nop

# @routine m_escape 801B0E00 HideEscapeBattle
# WHAT IT DOES: Takes the battle off the screen under the tiles.
# HOW: Sets the three bits that keep the stage and the rest from being drawn, and hides all ten actors. Runs once.
# Entry: nothing. Exit: the display flags.
.section .text.HideEscapeBattle, "ax", @progbits
.globl HideEscapeBattle
HideEscapeBattle:
    addu $a2, $zero, $zero
    lui $a1, %hi(D_80151D05)
    addiu $a1, $a1, %lo(D_80151D05)
    lui $a0, %hi(effect_tasks)
    addiu $a0, $a0, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(stage_hide_flags)
    lbu $v1, %lo(stage_hide_flags)($v1)
    sll $v0, $v0, 5
    addu $a0, $v0, $a0
    ori $v1, $v1, 0x7
    lui $at, %hi(stage_hide_flags)
    sb $v1, %lo(stage_hide_flags)($at)
.L801B0E38:
    lbu $v0, 0x0($a1)
    addiu $a2, $a2, 0x1
    ori $v0, $v0, 0x2
    sb $v0, 0x0($a1)
    slti $v0, $a2, 0xA
    bne $v0, $zero, .L801B0E38
     addiu $a1, $a1, 0xB9C
    addiu $v0, $zero, -0x1
    jr $ra
     sh $v0, 0x0($a0)

# @routine m_escape 801B0E60 SetupEscapeEffect
# WHAT IT DOES: Starts the magic Escape.
# HOW: Makes the tiles ready, copies the picture that is shown, starts the two tasks and plays the sound.
# Entry: nothing. Exit: the tasks run.
.section .text.SetupEscapeEffect, "ax", @progbits
.globl SetupEscapeEffect
SetupEscapeEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal SetupEscapeTiles
     nop
    jal CopyEscapePicture
     nop
    lui $a0, %hi(EscapeTilesTask)
    addiu $a0, $a0, %lo(EscapeTilesTask)
    jal StartEffectTask
     nop
    lui $a0, %hi(HideEscapeBattle)
    addiu $a0, $a0, %lo(HideEscapeBattle)
    jal StartEffectTask
     nop
    ori $a0, $zero, 0x20
    ori $a1, $zero, 0x40
    jal PlayEffectSound
     ori $a2, $zero, 0x5D
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
