# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hades 801B5310 RunHadesGroundDust
# WHAT IT DOES: A task that throws up dust along the edge of the growing ground.
# HOW: Draws all clouds of its set and moves them outwards; they slow down, grow and are gone after 15 frames. For 54 frames
#      it starts new ones on a circle as wide as the ground, one more in each frame up to 25.
# Entry: nothing; the running task holds the middle (place), the speed (stepY) and what is added to it (valueB), how many
#        clouds come in a frame (valueD) and which set of dust is its own (valueE). Exit: the task ends after 72 frames.
.section .text.RunHadesGroundDust, "ax", @progbits
.globl RunHadesGroundDust
RunHadesGroundDust:
    addiu $sp, $sp, -0x58
    sw $s4, 0x48($sp)
    addu $s4, $zero, $zero
    sw $s2, 0x40($sp)
    lui $s2, %hi(D_801F103C)
    addiu $s2, $s2, %lo(D_801F103C)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x54($sp)
    sw $s6, 0x50($sp)
    sw $s5, 0x4C($sp)
    sw $s3, 0x44($sp)
    sw $s1, 0x3C($sp)
    sw $s0, 0x38($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lh $v1, 0x1C($s3)
    lui $s1, %hi(ground_dust_matrix)
    addiu $s1, $s1, %lo(ground_dust_matrix)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(particles)
    lw $v1, %lo(particles)($v1)
    sll $v0, $v0, 5
    addu $s5, $v0, $v1
    addu $s0, $s5, $zero
.L801B5388:
    lh $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L801B54A8
     ori $v0, $zero, 0x40
    lhu $v1, 0x2($s0)
    sh $v0, 0x2($s2)
    ori $v1, $v1, 0x8000
    sh $v1, 0x0($s2)
    lhu $v0, 0x16($s0)
    nop
    sh $v0, 0x10($s1)
    sh $v0, 0x8($s1)
    sh $v0, 0x0($s1)
    lh $v0, 0x4($s0)
    lui $a0, %hi(summon_view)
    addiu $a0, $a0, %lo(summon_view)
    sw $v0, 0x14($s1)
    lh $v0, 0x6($s0)
    addu $a1, $s1, $zero
    sw $v0, 0x18($s1)
    lh $v0, 0x8($s0)
    addiu $a2, $sp, 0x10
    jal CompMatrix
     sw $v0, 0x1C($s1)
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addiu $a0, $s2, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B54A8
     nop
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x8($s0)
    lhu $v1, 0x10($s0)
    lhu $a0, 0xC($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    sll $v0, $a0, 16
    sra $v0, $v0, 19
    lhu $v1, 0x10($s0)
    subu $a0, $a0, $v0
    sll $v0, $v1, 16
    sra $v0, $v0, 19
    subu $v1, $v1, $v0
    lhu $v0, 0x16($s0)
    sh $a0, 0xC($s0)
    sh $v1, 0x10($s0)
    lh $v1, 0x2($s0)
    addiu $v0, $v0, 0x10
    slti $v1, $v1, 0xF
    bne $v1, $zero, .L801B5498
     sh $v0, 0x16($s0)
    sh $zero, 0x0($s0)
.L801B5498:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B54A8:
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0x12C
    bne $v0, $zero, .L801B5388
     addiu $s0, $s0, 0x18
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B5764
     nop
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x48
    bne $v0, $zero, .L801B54E4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B54E4:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x36
    beq $v0, $zero, .L801B5754
     nop
    lh $v0, 0x18($s3)
    nop
    slti $v0, $v0, 0x19
    bne $v0, $zero, .L801B5514
     ori $s6, $zero, 0x1900
    ori $v0, $zero, 0x18
    sh $v0, 0x18($s3)
.L801B5514:
    lhu $v0, 0x18($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x18($s3)
    sll $v0, $v0, 16
    blez $v0, .L801B5730
     addu $s4, $zero, $zero
    addu $v1, $zero, $zero
.L801B5534:
    addu $a0, $s5, $zero
.L801B5538:
    lh $v0, 0x0($a0)
    nop
    beq $v0, $zero, .L801B555C
     slti $v0, $v1, 0x12C
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x12C
    bne $v0, $zero, .L801B5538
     addiu $a0, $a0, 0x18
    slti $v0, $v1, 0x12C
.L801B555C:
    beq $v0, $zero, .L801B5730
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $s2, $v0, $s5
    ori $v0, $zero, 0x1
    sh $v0, 0x0($s2)
    jal func_80042DA8
     sh $zero, 0x2($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B5590
     addiu $s4, $s4, 0x1
    addiu $v0, $v1, 0xFFF
.L801B5590:
    sra $s1, $v0, 12
    sll $v0, $s1, 12
    jal func_80042DA8
     subu $s1, $v1, $v0
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    addu $a0, $s1, $zero
    sra $a1, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 7
    subu $v1, $v1, $a1
    sll $a1, $v1, 4
    subu $a1, $a1, $v1
    sll $a1, $a1, 4
    lui $v1, %hi(ground_radius)
    lw $v1, %lo(ground_radius)($v1)
    subu $v0, $v0, $a1
    jal rcos
     addu $s0, $v0, $v1
    mult $v0, $s0
    lhu $v1, 0x4($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal func_80042DA8
     sh $v1, 0x4($s2)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    addu $a0, $s1, $zero
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 4
    subu $a1, $a1, $v1
    sll $v1, $a1, 2
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    lhu $a1, 0x6($s3)
    subu $v0, $v0, $v1
    subu $a1, $a1, $v0
    jal rsin
     sh $a1, 0x6($s2)
    mult $v0, $s0
    lhu $v1, 0x8($s3)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    jal func_80042DA8
     sh $v1, 0x8($s2)
    lui $v1, 0xAC76
    ori $v1, $v1, 0x9185
    mult $v0, $v1
    addu $a0, $s1, $zero
    sra $v1, $v0, 31
    mfhi $a1
    addu $a1, $a1, $v0
    sra $a1, $a1, 6
    subu $a1, $a1, $v1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 5
    subu $v1, $v1, $a1
    subu $v0, $v0, $v1
    lh $v1, 0xE($s3)
    addiu $v0, $v0, 0xBE
    jal rcos
     addu $s0, $v1, $v0
    mult $v0, $s0
    addu $a0, $s1, $zero
    mflo $v0
    sra $v0, $v0, 12
    jal rsin
     sh $v0, 0xC($s2)
    mult $v0, $s0
    mflo $v0
    sra $v0, $v0, 12
    subu $v0, $zero, $v0
    jal func_80042DA8
     sh $v0, 0x10($s2)
    lui $v1, 0x4EC4
    ori $v1, $v1, 0xEC4F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 10
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 8
    subu $v0, $v0, $v1
    addiu $s1, $v0, 0x600
    mult $s6, $s1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x16($s2)
    lh $v0, 0x18($s3)
    nop
    slt $v0, $s4, $v0
    bne $v0, $zero, .L801B5534
     addu $v1, $zero, $zero
.L801B5730:
    lhu $v0, 0xE($s3)
    lhu $v1, 0x12($s3)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0xE($s3)
    sll $v0, $v0, 16
    bgez $v0, .L801B5754
     nop
    sh $zero, 0xE($s3)
.L801B5754:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B5764:
    lw $ra, 0x54($sp)
    lw $s6, 0x50($sp)
    lw $s5, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_hades 801B5790 RunHadesGround
# WHAT IT DOES: A task that draws the ground, which spreads out, shakes, turns and rises.
# HOW: The ground has a matrix of its own, on which the flames, pillars and lights stand too; only the copy it is drawn with is made
#      larger. The width of the dust's circle follows a width that is counted apart from the limit the mesh is cut at. The
#      phases last 2, 12, 8, 32, 34 and 99 frames; from the third to the fifth the camera shakes in every other frame.
# Entry: nothing; the running task holds the width (stepX) with its step (valueB), the angle (stepY) with its step (stepZ),
#        the limit (valueC) with its step (stepC) and the height (valueD) with its step (stepD). Exit: the task ends
#        with the summon.
.section .text.RunHadesGround, "ax", @progbits
.globl RunHadesGround
RunHadesGround:
    addiu $sp, $sp, -0x68
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s2, 0x58($sp)
    lui $s2, %hi(ground_matrix)
    addiu $s2, $s2, %lo(ground_matrix)
    sw $ra, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s3, $v1, $v0
    lhu $v0, 0xE($s3)
    addu $a1, $s2, $zero
    sh $zero, 0x14($sp)
    addiu $v0, $v0, 0x64
    jal RotMatrix
     sh $v0, 0x12($sp)
    lw $v0, 0x0($s2)
    lw $v1, 0x4($s2)
    lw $a0, 0x8($s2)
    lw $a1, 0xC($s2)
    sw $v0, 0x18($sp)
    sw $v1, 0x1C($sp)
    sw $a0, 0x20($sp)
    sw $a1, 0x24($sp)
    lw $v0, 0x10($s2)
    lw $v1, 0x14($s2)
    lw $a0, 0x18($s2)
    lw $a1, 0x1C($s2)
    sw $v0, 0x28($sp)
    sw $v1, 0x2C($sp)
    sw $a0, 0x30($sp)
    sw $a1, 0x34($sp)
    addiu $s1, $sp, 0x18
    addu $a0, $s1, $zero
    ori $v0, $zero, 0x2000
    sw $zero, 0x34($sp)
    sw $zero, 0x30($sp)
    sw $zero, 0x2C($sp)
    sw $v0, 0x40($sp)
    sw $v0, 0x38($sp)
    lh $v0, 0x18($s3)
    addiu $a1, $sp, 0x38
    jal ScaleMatrix
     sw $v0, 0x3C($sp)
    lui $s0, %hi(summon_view)
    addiu $s0, $s0, %lo(summon_view)
    addu $a0, $s0, $zero
    lui $a2, %hi(ground_view)
    addiu $a2, $a2, %lo(ground_view)
    jal CompMatrix
     addu $a1, $s2, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    jal CompMatrix
     addu $a2, $s1, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $v0, %hi(ground_mesh)
    addiu $v0, $v0, %lo(ground_mesh)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0xC
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lui $v1, %hi(battle_packet_pointer)
    lw $v1, %lo(battle_packet_pointer)($v1)
    addiu $v0, $v0, 0x70
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F80000C)
    sw $v1, %lo(D_1F80000C)($at)
    lh $a1, 0x14($s3)
    jal DrawHadesGround
     lui $a0, 0x1F80
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B5AE0
     nop
    lh $a1, 0x2($s3)
    nop
    slti $v0, $a1, 0x2
    beq $v0, $zero, .L801B5938
     addu $v1, $a1, $zero
    lui $a1, 0x5555
    lhu $a0, 0xC($s3)
    lhu $v0, 0x12($s3)
    ori $a1, $a1, 0x5556
    addu $a0, $a0, $v0
    sll $v1, $a0, 16
    sra $v0, $v1, 16
    mult $v0, $a1
    sra $v1, $v1, 31
    j .L801B59D8
     sh $a0, 0xC($s3)
.L801B5938:
    addiu $a1, $a1, -0x2
    slti $v0, $a1, 0xC
    beq $v0, $zero, .L801B598C
     addiu $a1, $a1, -0xC
    lui $v1, 0x5555
    lhu $a1, 0xC($s3)
    lhu $v0, 0x12($s3)
    ori $v1, $v1, 0x5556
    addu $a1, $a1, $v0
    sll $a0, $a1, 16
    sra $v0, $a0, 16
    mult $v0, $v1
    lhu $v0, 0x14($s3)
    lhu $v1, 0x16($s3)
    sra $a0, $a0, 31
    sh $a1, 0xC($s3)
    addu $v0, $v0, $v1
    sh $v0, 0x14($s3)
    mfhi $v0
    j .L801B59E0
     subu $v0, $v0, $a0
.L801B598C:
    slti $v0, $a1, 0x8
    beq $v0, $zero, .L801B59FC
     lui $a0, 0x5555
    lhu $v1, 0x2($s3)
    ori $v0, $zero, 0x60E
    sh $v0, 0x14($s3)
    andi $v1, $v1, 0x1
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    lui $at, %hi(cameraShakeY)
    sh $v0, %lo(cameraShakeY)($at)
    lhu $v1, 0xC($s3)
    ori $a0, $a0, 0x5556
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    mult $v0, $a0
    sra $v1, $v1, 31
.L801B59D8:
    mfhi $v0
    subu $v0, $v0, $v1
.L801B59E0:
    sll $v0, $v0, 16
    sra $v0, $v0, 15
    addiu $v0, $v0, -0x64
    lui $at, %hi(ground_radius)
    sw $v0, %lo(ground_radius)($at)
    j .L801B5AD0
     nop
.L801B59FC:
    addiu $a1, $a1, -0x8
    slti $v0, $a1, 0x20
    beq $v0, $zero, .L801B5A64
     nop
    lhu $v0, 0xE($s3)
    lhu $a0, 0x10($s3)
    lhu $v1, 0x10($s3)
    addu $v0, $v0, $a0
    sh $v0, 0xE($s3)
    sll $v0, $v1, 16
    sra $v0, $v0, 19
    subu $v1, $v1, $v0
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $zero, $v0
    sh $v1, 0x10($s3)
    lui $at, %hi(D_801F0C98)
    sw $v0, %lo(D_801F0C98)($at)
    lhu $v0, 0x18($s3)
    lhu $a0, 0x1A($s3)
    lhu $v1, 0x2($s3)
    addu $v0, $v0, $a0
    andi $v1, $v1, 0x1
    j .L801B5A74
     sh $v0, 0x18($s3)
.L801B5A64:
    addiu $a1, $a1, -0x20
    slti $v0, $a1, 0x22
    beq $v0, $zero, .L801B5A98
     andi $v1, $v1, 0x1
.L801B5A74:
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(cameraShakeY)
    sh $v0, %lo(cameraShakeY)($at)
    j .L801B5AD0
     nop
.L801B5A98:
    addiu $a1, $a1, -0x22
    slti $v0, $a1, 0x63
    beq $v0, $zero, .L801B5AB8
     nop
    lui $at, %hi(cameraShakeY)
    sh $zero, %lo(cameraShakeY)($at)
    j .L801B5AD0
     nop
.L801B5AB8:
    lui $v0, %hi(summon_over)
    lw $v0, %lo(summon_over)($v0)
    nop
    bgez $v0, .L801B5AD0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B5AD0:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B5AE0:
    lw $ra, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_hades 801B5B00 StartHadesGround
# WHAT IT DOES: A task that starts the ground and its dust after six frames.
# HOW: Gives both their widths and speeds and empties the first set of dust.
# Entry: nothing; the running task. Exit: the task ends with that start.
.section .text.StartHadesGround, "ax", @progbits
.globl StartHadesGround
StartHadesGround:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B5C04
     sw $s0, 0x10($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s0, $v0, $s1
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x6
    bne $v1, $v0, .L801B5BF4
     nop
    lui $a0, %hi(RunHadesGround)
    addiu $a0, $a0, %lo(RunHadesGround)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a1, $v0, $s1
    lui $a0, %hi(RunHadesGroundDust)
    addiu $a0, $a0, %lo(RunHadesGroundDust)
    ori $v0, $zero, 0xFA
    sh $v0, 0x12($a1)
    ori $v0, $zero, 0x4C
    sh $v0, 0x10($a1)
    ori $v0, $zero, 0x78
    sh $v0, 0x16($a1)
    ori $v0, $zero, 0x9D
    sh $zero, 0xC($a1)
    sh $zero, 0xE($a1)
    sh $zero, 0x18($a1)
    sh $zero, 0x14($a1)
    jal StartEffectTask
     sh $v0, 0x1A($a1)
    sll $v0, $v0, 5
    addu $a1, $v0, $s1
    ori $a0, $zero, 0x12B
    lui $v1, %hi(particles)
    lw $v1, %lo(particles)($v1)
    addiu $v0, $zero, -0x6E
    sh $v0, 0x6($a1)
    ori $v0, $zero, 0xBE
    sh $v0, 0xE($a1)
    addiu $v0, $zero, -0x8
    sh $v0, 0x12($a1)
    ori $v0, $zero, 0x4
    sh $zero, 0x8($a1)
    sh $zero, 0x4($a1)
    sh $v0, 0x18($a1)
    sh $zero, 0x1C($a1)
    addiu $v1, $v1, 0x1C08
.L801B5BDC:
    sh $zero, 0x0($v1)
    addiu $a0, $a0, -0x1
    bgez $a0, .L801B5BDC
     addiu $v1, $v1, -0x18
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B5BF4:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B5C04:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
