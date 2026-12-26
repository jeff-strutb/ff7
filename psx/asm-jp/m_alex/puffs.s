# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_alex 801B3430 DrawAlexanderSmoke
# WHAT IT DOES: Draws one puff.
# HOW: Turns it to the camera at its place and size and draws the given frame of the animation.
# Entry: the place, the frame, the size. Exit: the packet pointer moves on.
.section .text.DrawAlexanderSmoke, "ax", @progbits
.globl DrawAlexanderSmoke
DrawAlexanderSmoke:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    sll $a1, $a2, 16
    sra $a1, $a1, 16
    sw $ra, 0x14($sp)
    jal SetAlexanderSpriteMatrix
     addu $a2, $zero, $zero
    lui $v0, %hi(D_801EDF9C)
    addiu $v0, $v0, %lo(D_801EDF9C)
    addiu $a0, $v0, -0x8
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    ori $a2, $zero, 0xC
    sh $s0, 0x0($v0)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_alex 801B3498 RunAlexanderSmoke
# WHAT IT DOES: Runs a puff that rises and circles round the middle of the ground.
# HOW: Adds its rise and turns its place by its angle. The new z is worked out from the new x, so the circle is not quite
#      round. It ends one frame after the animation.
# Entry: the particle; step.vx is the angle. Exit: the packet pointer moves on.
.section .text.RunAlexanderSmoke, "ax", @progbits
.globl RunAlexanderSmoke
RunAlexanderSmoke:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    lh $a1, 0x2($s1)
    lh $a2, 0x14($s1)
    jal DrawAlexanderSmoke
     addiu $a0, $s1, 0x4
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B3584
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    lui $v1, %hi(D_801DEA40)
    lbu $v1, %lo(D_801DEA40)($v1)
    sra $v0, $v0, 16
    slt $v1, $v1, $v0
    beq $v1, $zero, .L801B3504
     addiu $v0, $zero, -0x1
    j .L801B3584
     sh $v0, 0x0($s1)
.L801B3504:
    lhu $v0, 0x6($s1)
    lhu $v1, 0xE($s1)
    lh $a0, 0xC($s1)
    addu $v0, $v0, $v1
    jal rsin
     sh $v0, 0x6($s1)
    lh $a0, 0xC($s1)
    jal rcos
     addu $s0, $v0, $zero
    lh $v1, 0x4($s1)
    nop
    mult $v0, $v1
    mflo $a1
    lh $v1, 0x8($s1)
    nop
    mult $s0, $v1
    subu $s0, $zero, $s0
    mflo $v1
    addu $a1, $a1, $v1
    sra $a1, $a1, 12
    sll $v1, $a1, 16
    sra $v1, $v1, 16
    mult $s0, $v1
    mflo $a0
    lh $v1, 0x8($s1)
    nop
    mult $v0, $v1
    sh $a1, 0x4($s1)
    mflo $v0
    addu $a0, $a0, $v0
    sra $a0, $a0, 12
    sh $a0, 0x8($s1)
.L801B3584:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_alex 801B359C StartAlexanderSmoke
# WHAT IT DOES: Sends out circling puffs for 140 frames.
# HOW: One in each frame at first, later two, four and six. Each starts on the ground on one of three sides, so that the
#      middle stays free. Rise, angle and size are random.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.StartAlexanderSmoke, "ax", @progbits
.globl StartAlexanderSmoke
StartAlexanderSmoke:
    addiu $sp, $sp, -0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B38FC
     addu $s5, $v0, $v1
    lh $v1, 0x2($s5)
    nop
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B361C
     ori $s4, $zero, 0x1
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0x1E
    beq $v0, $zero, .L801B360C
     addiu $v1, $v1, -0x1E
    j .L801B361C
     ori $s4, $zero, 0x2
.L801B360C:
    slti $v0, $v1, 0x1E
    beq $v0, $zero, .L801B361C
     ori $s4, $zero, 0x6
    ori $s4, $zero, 0x4
.L801B361C:
    beq $s4, $zero, .L801B38D4
     addu $s1, $zero, $zero
    lui $s3, 0x1062
    ori $s3, $s3, 0x4DD3
    lui $s2, 0x576
    ori $s2, $s2, 0x19F1
.L801B3634:
    lui $a0, %hi(RunAlexanderSmoke)
    addiu $a0, $a0, %lo(RunAlexanderSmoke)
    jal StartAlexanderParticle
     nop
    addu $s0, $v0, $zero
    jal func_80042BE0
     sh $zero, 0x6($s0)
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    subu $v1, $v0, $v1
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L801B372C
     nop
    slti $v0, $v1, 0x2
    beq $v0, $zero, .L801B369C
     nop
    beq $v1, $zero, .L801B36B0
     nop
    j .L801B3828
     nop
.L801B369C:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801B37AC
     nop
    j .L801B3828
     nop
.L801B36B0:
    jal func_80042BE0
     nop
    mult $v0, $s3
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x7D0
    jal func_80042BE0
     sh $v0, 0x4($s0)
    mult $v0, $s2
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    j .L801B3824
     addiu $v0, $v0, -0x1770
.L801B372C:
    jal func_80042BE0
     nop
    mult $v0, $s3
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x7D0
    subu $v0, $zero, $v0
    jal func_80042BE0
     sh $v0, 0x4($s0)
    mult $v0, $s2
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    j .L801B3824
     addiu $v0, $v0, -0x1770
.L801B37AC:
    jal func_80042BE0
     nop
    mult $v0, $s2
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x1770
    jal func_80042BE0
     sh $v0, 0x4($s0)
    mult $v0, $s3
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x7D0
.L801B3824:
    sh $v0, 0x8($s0)
.L801B3828:
    jal func_80042BE0
     nop
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x14
    subu $v0, $zero, $v0
    jal func_80042BE0
     sh $v0, 0xE($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B387C
     addiu $s1, $s1, 0x1
    addiu $v0, $v1, 0x3F
.L801B387C:
    sra $v0, $v0, 6
    sll $v0, $v0, 6
    subu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0xC($s0)
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 13
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 11
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0x1800
    sh $v0, 0x14($s0)
    slt $v0, $s1, $s4
    bne $v0, $zero, .L801B3634
     nop
.L801B38D4:
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8C
    bne $v0, $zero, .L801B38FC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B38FC:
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

# @routine m_alex 801B3E14 RunAlexanderBodySmoke
# WHAT IT DOES: Runs a puff that sinks.
# HOW: Goes down by 130 in each frame and ends with its animation.
# Entry: the particle. Exit: the packet pointer moves on.
.section .text.RunAlexanderBodySmoke, "ax", @progbits
.globl RunAlexanderBodySmoke
RunAlexanderBodySmoke:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lh $a1, 0x2($s0)
    lh $a2, 0x14($s0)
    jal DrawAlexanderSmoke
     addiu $a0, $s0, 0x4
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B3E8C
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    lui $v1, %hi(D_801DEA40)
    lbu $v1, %lo(D_801DEA40)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B3E7C
     addiu $v0, $zero, -0x1
    j .L801B3E8C
     sh $v0, 0x0($s0)
.L801B3E7C:
    lhu $v0, 0x6($s0)
    nop
    addiu $v0, $v0, 0x82
    sh $v0, 0x6($s0)
.L801B3E8C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_alex 801B3EA0 StartAlexanderBodySmoke
# WHAT IT DOES: Sends out sinking puffs for 45 frames.
# HOW: Four in each frame, on half an oval round the summon, 1000 to 6000 above the ground, of random size.
# Entry: nothing; the running task counts the frames. Exit: nothing, though it is
#        declared with a result.
.section .text.StartAlexanderBodySmoke, "ax", @progbits
.globl StartAlexanderBodySmoke
StartAlexanderBodySmoke:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B400C
     addu $s3, $v0, $v1
    addu $s2, $zero, $zero
.L801B3EE0:
    lui $a0, %hi(RunAlexanderBodySmoke)
    addiu $a0, $a0, %lo(RunAlexanderBodySmoke)
    jal StartAlexanderParticle
     addiu $s2, $s2, 0x1
    jal func_80042BE0
     addu $s1, $v0, $zero
    andi $s0, $v0, 0x7FF
    jal rcos
     addu $a0, $s0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    srl $v1, $v1, 9
    jal func_80042BE0
     sh $v1, 0x4($s1)
    lui $v1, 0x68DB
    ori $v1, $v1, 0x8BAD
    mult $v0, $v1
    addu $a0, $s0, $zero
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 11
    subu $a1, $a1, $v1
    sll $v1, $a1, 2
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 4
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x1770
    jal rsin
     sh $v0, 0x6($s1)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    sra $v1, $v1, 12
    addiu $v1, $v1, -0x1F4
    jal func_80042BE0
     sh $v1, 0x8($s1)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 11
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 12
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1000
    sh $v0, 0x14($s1)
    slti $v0, $s2, 0x4
    bne $v0, $zero, .L801B3EE0
     nop
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x2D
    bne $v0, $zero, .L801B400C
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B400C:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_alex 801B4118 RunAlexanderBlownSmoke
# WHAT IT DOES: Runs a puff that flies apart from the others. It is one of the battle's tasks, not a particle.
# HOW: Moves by its step; the steps along x and z lose a sixteenth in each frame. It ends with its animation.
# Entry: nothing; the running task is the puff. Exit: the packet pointer moves on.
.section .text.RunAlexanderBlownSmoke, "ax", @progbits
.globl RunAlexanderBlownSmoke
RunAlexanderBlownSmoke:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a1, 0x2($s0)
    lh $a2, 0x18($s0)
    jal DrawAlexanderSmoke
     addiu $a0, $s0, 0x4
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B41EC
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    lui $v1, %hi(D_801DEA40)
    lbu $v1, %lo(D_801DEA40)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B4194
     addiu $v0, $zero, -0x1
    j .L801B41EC
     sh $v0, 0x0($s0)
.L801B4194:
    lhu $v0, 0x4($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x6($s0)
    lhu $a1, 0xE($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s0)
    lhu $v0, 0x8($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s0)
    lhu $v1, 0x10($s0)
    lh $a0, 0xC($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    sll $v0, $a0, 4
    subu $v0, $v0, $a0
    lh $v1, 0x10($s0)
    sra $v0, $v0, 4
    sh $v0, 0xC($s0)
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sra $v0, $v0, 4
    sh $v0, 0x10($s0)
.L801B41EC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
