# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_h_blow 801B0028 DrawHammerblowSwirl
# WHAT IT DOES: Draws the swirl in front of the attacker.
# HOW: The swirl grows to an eighth of its size, turns and gets darker for 15 frames.
# Entry: nothing; the running task has the place and, as its step, the turn. Exit: nothing.
.section .text.DrawHammerblowSwirl, "ax", @progbits
.globl DrawHammerblowSwirl
DrawHammerblowSwirl:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    bltz $v1, .L801B00A0
     slti $v0, $v1, 0xF
    bne $v0, $zero, .L801B0074
     lui $v0, 0x8888
    addiu $v0, $zero, -0x1
    j .L801B01C8
     sh $v0, 0x0($s0)
.L801B0074:
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    lui $at, %hi(D_801C3452)
    sh $v0, %lo(D_801C3452)($at)
    lh $v1, 0x2($s0)
.L801B00A0:
    nop
    slti $v0, $v1, 0xF
    beq $v0, $zero, .L801B00DC
     addiu $a0, $s0, 0xC
    lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sll $v0, $v0, 9
    sra $s1, $v0, 12
.L801B00DC:
    lui $a1, %hi(hammerblow_swirl_work)
    lw $a1, %lo(hammerblow_swirl_work)($a1)
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x10
    lui $a1, %hi(hammerblow_swirl_work)
    lw $a1, %lo(hammerblow_swirl_work)($a1)
    lh $v0, 0x4($s0)
    nop
    sw $v0, 0x24($a1)
    lh $v0, 0x6($s0)
    nop
    sw $v0, 0x28($a1)
    lh $v0, 0x8($s0)
    addiu $a0, $a1, 0x10
    sw $s1, 0x8($a1)
    sw $s1, 0x4($a1)
    sw $s1, 0x0($a1)
    jal ScaleMatrix
     sw $v0, 0x2C($a1)
    lui $a1, %hi(hammerblow_swirl_work)
    lw $a1, %lo(hammerblow_swirl_work)($a1)
    lui $a0, %hi(hammerblow_seen_matrix)
    addiu $a0, $a0, %lo(hammerblow_seen_matrix)
    addiu $a1, $a1, 0x10
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(hammerblow_swirl_work)
    lw $a0, %lo(hammerblow_swirl_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x10
    lui $a0, %hi(hammerblow_swirl_work)
    lw $a0, %lo(hammerblow_swirl_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(hammerblow_swirl_request)
    addiu $a0, $a0, %lo(hammerblow_swirl_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(hammerblow_packet_pointer)
    lw $a3, %lo(hammerblow_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(hammerblow_packet_pointer)
    sw $v0, %lo(hammerblow_packet_pointer)($at)
    bne $v1, $zero, .L801B01C8
     nop
    lhu $v0, 0x2($s0)
    lhu $v1, 0x10($s0)
    addiu $v0, $v0, 0x1
    addiu $v1, $v1, 0x20
    sh $v0, 0x2($s0)
    sh $v1, 0x10($s0)
.L801B01C8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_h_blow 801B01E0 DrawHammerblowRing
# WHAT IT DOES: Draws one ring of the blow.
# HOW: The ring grows fast at first, then slower, and gets darker for ten frames.
# Entry: nothing; the running task has the place, the turn as its step and the full size in target. Exit: nothing.
.section .text.DrawHammerblowRing, "ax", @progbits
.globl DrawHammerblowRing
DrawHammerblowRing:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    bltz $v1, .L801B0254
     slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B022C
     lui $v0, 0x6666
    addiu $v0, $zero, -0x1
    j .L801B03A8
     sh $v0, 0x0($s1)
.L801B022C:
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v1, $v0, $v1
    lui $at, %hi(D_801C3466)
    sh $v1, %lo(D_801C3466)($at)
    lh $v1, 0x2($s1)
.L801B0254:
    nop
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B02C0
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    addu $s0, $zero, $zero
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v1, $v0, $v1
.L801B0284:
    bgez $v1, .L801B0290
     addu $a0, $v1, $zero
    addiu $a0, $v1, 0x3
.L801B0290:
    jal rsin
     sra $a0, $a0, 2
    addu $v1, $v0, $zero
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x2
    bne $v0, $zero, .L801B0284
     nop
    lh $v0, 0x1C($s1)
    nop
    mult $v0, $v1
    mflo $v0
    sra $s0, $v0, 12
.L801B02C0:
    lui $a1, %hi(hammerblow_ring_work)
    lw $a1, %lo(hammerblow_ring_work)($a1)
    addiu $a0, $s1, 0xC
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x10
    lui $a1, %hi(hammerblow_ring_work)
    lw $a1, %lo(hammerblow_ring_work)($a1)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x24($a1)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x28($a1)
    lh $v0, 0x8($s1)
    addiu $a0, $a1, 0x10
    sw $s0, 0x8($a1)
    sw $s0, 0x4($a1)
    sw $s0, 0x0($a1)
    jal ScaleMatrix
     sw $v0, 0x2C($a1)
    lui $a1, %hi(hammerblow_ring_work)
    lw $a1, %lo(hammerblow_ring_work)($a1)
    lui $a0, %hi(hammerblow_seen_matrix)
    addiu $a0, $a0, %lo(hammerblow_seen_matrix)
    addiu $a1, $a1, 0x10
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(hammerblow_ring_work)
    lw $a0, %lo(hammerblow_ring_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x10
    lui $a0, %hi(hammerblow_ring_work)
    lw $a0, %lo(hammerblow_ring_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(hammerblow_ring_request)
    addiu $a0, $a0, %lo(hammerblow_ring_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(hammerblow_packet_pointer)
    lw $a3, %lo(hammerblow_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(hammerblow_packet_pointer)
    sw $v0, %lo(hammerblow_packet_pointer)($at)
    bne $v1, $zero, .L801B03A8
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B03A8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_h_blow 801B03C0 StartHammerblowRings
# WHAT IT DOES: Starts the three rings.
# HOW: One every third frame, each 300 farther out than the last.
# Entry: nothing; the running task has the number of rings so far in state. Exit: nothing.
.section .text.StartHammerblowRings, "ax", @progbits
.globl StartHammerblowRings
StartHammerblowRings:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B04C4
     addu $s0, $v0, $s1
    lui $v1, 0x5555
    lhu $v0, 0x2($s0)
    ori $v1, $v1, 0x5556
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    mult $a0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    sll $a0, $a0, 16
    bne $a0, $zero, .L801B04B4
     nop
    lui $a0, %hi(DrawHammerblowRing)
    addiu $a0, $a0, %lo(DrawHammerblowRing)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $v0, $v0, $s1
    addiu $v1, $zero, -0x1F4
    sh $zero, 0x4($v0)
    sh $v1, 0x6($v0)
    lh $a1, 0x0($s0)
    ori $v1, $zero, 0x200
    sh $zero, 0x10($v0)
    sh $zero, 0xE($v0)
    sh $zero, 0xC($v0)
    sh $v1, 0x1C($v0)
    sll $a0, $a1, 2
    addu $a0, $a0, $a1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $zero, $v1
    addiu $v1, $v1, -0x1F4
    sh $v1, 0x8($v0)
    lhu $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L801B04B4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B04B4:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B04C4:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_h_blow 801B04DC DrawHammerblowSpark
# WHAT IT DOES: Draws one spark of the blow.
# HOW: The sprite leans by one angle and is turned by another. It shows one picture each frame and ends after the last.
# Entry: nothing; the running task has the place, the two angles in step.vx and step.vz, and the size in target. Exit: nothing.
.section .text.DrawHammerblowSpark, "ax", @progbits
.globl DrawHammerblowSpark
DrawHammerblowSpark:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(hammerblow_spark_work)
    lw $a0, %lo(hammerblow_spark_work)($a0)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lhu $v0, 0xC($s0)
    addiu $a1, $a0, 0x18
    sh $zero, 0x2($a0)
    sh $zero, 0x4($a0)
    jal RotMatrixYXZ
     sh $v0, 0x0($a0)
    lui $a1, %hi(hammerblow_spark_work)
    lw $a1, %lo(hammerblow_spark_work)($a1)
    lh $a0, 0x10($s0)
    jal RotMatrixZ
     addiu $a1, $a1, 0x18
    lui $v0, %hi(hammerblow_spark_work)
    lw $v0, %lo(hammerblow_spark_work)($v0)
    lh $v1, 0x4($s0)
    nop
    sw $v1, 0x2C($v0)
    lh $v1, 0x6($s0)
    nop
    sw $v1, 0x30($v0)
    lh $v1, 0x8($s0)
    addiu $a0, $v0, 0x18
    sw $v1, 0x34($v0)
    lh $v1, 0x1C($s0)
    addiu $a1, $v0, 0x8
    sw $v1, 0x10($v0)
    sw $v1, 0xC($v0)
    jal ScaleMatrix
     sw $v1, 0x8($v0)
    lui $a1, %hi(hammerblow_spark_work)
    lw $a1, %lo(hammerblow_spark_work)($a1)
    lui $a0, %hi(hammerblow_seen_matrix)
    addiu $a0, $a0, %lo(hammerblow_seen_matrix)
    addiu $a1, $a1, 0x18
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(hammerblow_spark_work)
    lw $a0, %lo(hammerblow_spark_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(hammerblow_spark_work)
    lw $a0, %lo(hammerblow_spark_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x18
    lui $v1, %hi(D_801C3478)
    addiu $v1, $v1, %lo(D_801C3478)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(hammerblow_packet_pointer)
    lw $a3, %lo(hammerblow_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(hammerblow_packet_pointer)
    sw $v0, %lo(hammerblow_packet_pointer)($at)
    bne $v1, $zero, .L801B062C
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    lui $v1, %hi(D_801C2890)
    lbu $v1, %lo(D_801C2890)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B062C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B062C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_h_blow 801B0640 StartHammerblowSparks
# WHAT IT DOES: Starts the sparks of the blow.
# HOW: Two a frame for five frames, at random places on a circle of 100 in front of the attacker.
# Entry: nothing. Exit: nothing.
.section .text.StartHammerblowSparks, "ax", @progbits
.globl StartHammerblowSparks
StartHammerblowSparks:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B076C
     addu $s3, $v0, $v1
    ori $s2, $zero, 0x200
    slti $v0, $s2, 0x100
    bne $v0, $zero, .L801B0744
     nop
.L801B068C:
    lui $a0, %hi(DrawHammerblowSpark)
    addiu $a0, $a0, %lo(DrawHammerblowSpark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s0, $v0, $v1
    andi $s1, $v0, 0xFFF
    jal rsin
     addu $a0, $s1, $zero
    addu $a0, $s1, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    jal rcos
     sh $v1, 0x4($s0)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    sra $v1, $v1, 12
    addiu $v1, $v1, -0x1F4
    addiu $v0, $zero, -0x1F4
    sh $v1, 0x6($s0)
    jal func_80042BE0
     sh $v0, 0x8($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0718
     addiu $s2, $s2, -0x100
    addiu $v0, $v1, 0x7F
.L801B0718:
    sra $v0, $v0, 7
    sll $v0, $v0, 7
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x240
    sh $v0, 0xC($s0)
    ori $v0, $zero, 0x2000
    sh $v0, 0x1C($s0)
    slti $v0, $s2, 0x100
    sh $zero, 0xE($s0)
    beq $v0, $zero, .L801B068C
     sh $s1, 0x10($s0)
.L801B0744:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x5
    bne $v0, $zero, .L801B076C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B076C:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_h_blow 801B078C ThrowHammerblowTarget
# WHAT IT DOES: Throws the target away, turns it and makes it smaller, and puts it back at the end.
# HOW: The target flies for 20 frames, falls faster by 30 a frame and turns by an eighth of a circle a frame about its middle. Its shadow is
#      drawn on the ground under it. At the end it has its size, place and flags of before, and the battle is told that it is gone.
# Entry: nothing; the running task has the place, the step, the target's middle seen from its place in valueC, stepC and valueD, and its
#        size in target. Exit: nothing.
.section .text.ThrowHammerblowTarget, "ax", @progbits
.globl ThrowHammerblowTarget
ThrowHammerblowTarget:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0968
     addu $s0, $v0, $v1
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x14
    bne $v0, $zero, .L801B08E0
     nop
    lui $a0, %hi(hammerblow_target)
    lw $a0, %lo(hammerblow_target)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    lhu $v1, 0x1C($s0)
    sll $v0, $v0, 2
    lui $at, %hi(D_80151CE6)
    addiu $at, $at, %lo(D_80151CE6)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $a2, %hi(hammerblow_target_place)
    addiu $a2, $a2, %lo(hammerblow_target_place)
    lwl $v1, 0x3($a2)
    lwr $v1, 0x0($a2)
    lwl $a0, 0x7($a2)
    lwr $a0, 0x4($a2)
    lui $at, %hi(D_80151E4B)
    addiu $at, $at, %lo(D_80151E4B)
    addu $at, $at, $v0
    swl $v1, 0x0($at)
    lui $at, %hi(D_80151E48)
    addiu $at, $at, %lo(D_80151E48)
    addu $at, $at, $v0
    swr $v1, 0x0($at)
    lui $at, %hi(D_80151E4F)
    addiu $at, $at, %lo(D_80151E4F)
    addu $at, $at, $v0
    swl $a0, 0x0($at)
    lui $at, %hi(D_80151E4C)
    addiu $at, $at, %lo(D_80151E4C)
    addu $at, $at, $v0
    swr $a0, 0x0($at)
    lui $a0, %hi(hammerblow_target)
    lw $a0, %lo(hammerblow_target)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    lui $v1, %hi(hammerblow_target_flags)
    lbu $v1, %lo(hammerblow_target_flags)($v1)
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D05)
    addiu $at, $at, %lo(D_80151D05)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $a0, %hi(hammerblow_target)
    lbu $a0, %lo(hammerblow_target)($a0)
    lui $at, %hi(D_80151E44)
    addiu $at, $at, %lo(D_80151E44)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    jal EndActorSpecialLook
     nop
    addiu $v0, $zero, -0x1
    j .L801B0B98
     sh $v0, 0x0($s0)
.L801B08E0:
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    lhu $a0, 0xE($s0)
    lhu $a1, 0x10($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    lhu $v1, 0x8($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s0)
    lhu $v0, 0xE($s0)
    lui $a0, %hi(hammerblow_target)
    lw $a0, %lo(hammerblow_target)($a0)
    addu $v1, $v1, $a1
    sh $v1, 0x8($s0)
    addiu $v0, $v0, 0x1E
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sh $v0, 0xE($s0)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151E44)
    addiu $at, $at, %lo(D_80151E44)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    addiu $v1, $v1, 0x200
    lui $at, %hi(D_80151E44)
    addiu $at, $at, %lo(D_80151E44)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
.L801B0968:
    lui $a2, %hi(hammerblow_throw_work)
    lw $a2, %lo(hammerblow_throw_work)($a2)
    lhu $v0, 0x14($s0)
    lui $v1, %hi(hammerblow_target)
    lw $v1, %lo(hammerblow_target)($v1)
    sh $v0, 0x0($a2)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    lui $v0, %hi(actor_stands)
    addiu $v0, $v0, %lo(actor_stands)
    lhu $v1, 0x16($s0)
    addu $a0, $a0, $v0
    sh $v1, 0x2($a2)
    lhu $v0, 0x18($s0)
    addiu $a1, $a2, 0x8
    jal RotMatrixYXZ
     sh $v0, 0x4($a2)
    lui $a1, %hi(hammerblow_throw_work)
    lw $a1, %lo(hammerblow_throw_work)($a1)
    nop
    addiu $a0, $a1, 0x8
    jal ApplyMatrixSV
     addu $a2, $a1, $zero
    lui $v1, %hi(hammerblow_target)
    lw $v1, %lo(hammerblow_target)($v1)
    lui $a2, %hi(hammerblow_throw_work)
    lw $a2, %lo(hammerblow_throw_work)($a2)
    lhu $a1, 0x14($s0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    lhu $v0, 0x4($s0)
    lhu $v1, 0x0($a2)
    sll $a0, $a0, 2
    subu $v0, $v0, $v1
    addu $v0, $v0, $a1
    lui $at, %hi(D_80151E48)
    addiu $at, $at, %lo(D_80151E48)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lhu $v0, 0x6($s0)
    lhu $v1, 0x2($a2)
    lhu $a1, 0x16($s0)
    subu $v0, $v0, $v1
    addu $v0, $v0, $a1
    lui $at, %hi(D_80151E4A)
    addiu $at, $at, %lo(D_80151E4A)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lhu $v0, 0x8($s0)
    lhu $v1, 0x4($a2)
    lhu $a1, 0x18($s0)
    subu $v0, $v0, $v1
    addu $v0, $v0, $a1
    lui $at, %hi(D_80151E4C)
    addiu $at, $at, %lo(D_80151E4C)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lh $a1, 0x1C($s0)
    lh $v1, 0x2($s0)
    subu $v0, $zero, $a1
    mult $v0, $v1
    mflo $v1
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    sll $v0, $a1, 16
    lui $at, %hi(D_80151CE8)
    addiu $at, $at, %lo(D_80151CE8)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    sra $v0, $v0, 16
    mult $v1, $v0
    lui $at, %hi(D_80151CE6)
    addiu $at, $at, %lo(D_80151CE6)
    addu $at, $at, $a0
    sh $a1, 0x0($at)
    lui $a1, %hi(hammerblow_shadow_matrix)
    addiu $a1, $a1, %lo(hammerblow_shadow_matrix)
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x0($a1)
    lui $at, %hi(D_80151CEA)
    addiu $at, $at, %lo(D_80151CEA)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    lui $at, %hi(D_80151CE6)
    addiu $at, $at, %lo(D_80151CE6)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801C34A0)
    sh $v0, %lo(D_801C34A0)($at)
    lh $v0, 0x4($s0)
    lui $at, %hi(D_801C34A8)
    sw $zero, %lo(D_801C34A8)($at)
    lui $at, %hi(D_801C34A4)
    sw $v0, %lo(D_801C34A4)($at)
    lh $v0, 0x8($s0)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $at, %hi(D_801C34AC)
    sw $v0, %lo(D_801C34AC)($at)
    jal CompMatrix
     addiu $a2, $a2, 0x8
    lui $a0, %hi(hammerblow_throw_work)
    lw $a0, %lo(hammerblow_throw_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x8
    lui $a0, %hi(hammerblow_throw_work)
    lw $a0, %lo(hammerblow_throw_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x8
    lui $a0, %hi(hammerblow_shadow_request)
    addiu $a0, $a0, %lo(hammerblow_shadow_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(hammerblow_packet_pointer)
    lw $a3, %lo(hammerblow_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4078
    lui $at, %hi(hammerblow_packet_pointer)
    sw $v0, %lo(hammerblow_packet_pointer)($at)
.L801B0B98:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_h_blow 801B0BAC RunHammerblow
# WHAT IT DOES: Runs Hammerblow on one target frame by frame.
# HOW: Frame 15 notes where the attacker stands and starts the swirl with the sound, the sparks and the rings there. A target that dies
#      is thrown away from the attacker, for another the hit is shown. The task ends 60 frames in.
# Entry: nothing; the attacker and the target are noted in globals. Exit: nothing.
.section .text.RunHammerblow, "ax", @progbits
.globl RunHammerblow
RunHammerblow:
    addiu $sp, $sp, -0x38
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $s0, 0x18($sp)
    lui $s0, %hi(hammerblow_matrix)
    addiu $s0, $s0, %lo(hammerblow_matrix)
    addu $a1, $s0, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a2, %hi(hammerblow_seen_matrix)
    addiu $a2, $a2, %lo(hammerblow_seen_matrix)
    sw $s4, 0x28($sp)
    lui $s4, %hi(effect_tasks)
    addiu $s4, $s4, %lo(effect_tasks)
    sw $ra, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sll $v0, $v0, 5
    jal CompMatrix
     addu $s2, $v0, $s4
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B10F0
     ori $v0, $zero, 0xF
    lh $s3, 0x2($s2)
    nop
    bne $s3, $v0, .L801B10CC
     addu $a1, $s0, $zero
    lui $v1, %hi(hammerblow_attacker)
    lw $v1, %lo(hammerblow_attacker)($v1)
    lui $s6, %hi(D_80151E20)
    addiu $s6, $s6, %lo(D_80151E20)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    addu $a0, $a0, $s6
    jal RotMatrixYXZ
     addiu $a0, $a0, 0x20
    lui $a0, %hi(hammerblow_attacker)
    lw $a0, %lo(hammerblow_attacker)($a0)
    lui $a2, %hi(hammerblow_attacker_middle)
    lw $a2, %lo(hammerblow_attacker_middle)($a2)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $s5, $zero, -0x1F4
    lui $v1, %hi(hammerblow_attacker_middle)
    lw $v1, %lo(hammerblow_attacker_middle)($v1)
    nop
    lh $v0, 0x0($v1)
    lui $at, %hi(D_801E34E4)
    sw $zero, %lo(D_801E34E4)($at)
    lui $at, %hi(D_801E34E0)
    sw $v0, %lo(D_801E34E0)($at)
    lh $v0, 0x4($v1)
    lui $a0, %hi(DrawHammerblowSwirl)
    addiu $a0, $a0, %lo(DrawHammerblowSwirl)
    lui $at, %hi(D_801E34E8)
    sw $v0, %lo(D_801E34E8)($at)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s4
    lui $a0, %hi(hammerblow_attacker_middle)
    lw $a0, %lo(hammerblow_attacker_middle)($a0)
    sh $zero, 0x4($s1)
    sh $s5, 0x6($s1)
    sh $s5, 0x8($s1)
    sh $zero, 0x10($s1)
    sh $zero, 0xE($s1)
    jal GetSoundPan
     sh $zero, 0xC($s1)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x163
    lh $s1, 0x2($s2)
    nop
    bne $s1, $s3, .L801B10CC
     nop
    lui $a0, %hi(StartHammerblowSparks)
    addiu $a0, $a0, %lo(StartHammerblowSparks)
    jal StartEffectTask
     nop
    lh $s0, 0x2($s2)
    nop
    bne $s0, $s1, .L801B10CC
     nop
    lui $a0, %hi(StartHammerblowRings)
    addiu $a0, $a0, %lo(StartHammerblowRings)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s4
    sh $zero, 0x0($s1)
    lh $v0, 0x2($s2)
    nop
    bne $v0, $s0, .L801B10CC
     nop
    lui $v0, %hi(deathTargets)
    lh $v0, %lo(deathTargets)($v0)
    lui $a0, %hi(hammerblow_target)
    lw $a0, %lo(hammerblow_target)($a0)
    nop
    srav $v0, $v0, $a0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B10C4
     sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $sp, 0x10
    lui $a0, %hi(ThrowHammerblowTarget)
    addiu $a0, $a0, %lo(ThrowHammerblowTarget)
    lui $a1, %hi(hammerblow_target)
    lw $a1, %lo(hammerblow_target)($a1)
    addiu $s0, $s6, 0x28
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    lui $a3, %hi(hammerblow_target_place)
    addiu $a3, $a3, %lo(hammerblow_target_place)
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a1, 0x7($v0)
    lwr $a1, 0x4($v0)
    swl $v1, 0x3($a3)
    swr $v1, 0x0($a3)
    swl $a1, 0x7($a3)
    swr $a1, 0x4($a3)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $a0, %hi(hammerblow_target)
    lw $a0, %lo(hammerblow_target)($a0)
    addu $s1, $v0, $s4
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x7($s1)
    swr $v1, 0x4($s1)
    swl $a0, 0xB($s1)
    swr $a0, 0x8($s1)
    lui $a0, %hi(hammerblow_attacker)
    lw $a0, %lo(hammerblow_attacker)($a0)
    nop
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
    lh $a0, 0x0($at)
    jal rsin
     nop
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    subu $v1, $zero, $v1
    lui $a0, %hi(hammerblow_attacker)
    lw $a0, %lo(hammerblow_attacker)($a0)
    sra $v1, $v1, 12
    sh $v1, 0xC($s1)
    sh $s5, 0xE($s1)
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
    lh $a0, 0x0($at)
    jal rcos
     nop
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    subu $v1, $zero, $v1
    lui $a0, %hi(hammerblow_target)
    lw $a0, %lo(hammerblow_target)($a0)
    sra $v1, $v1, 12
    sh $v1, 0x10($s1)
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
    lh $a0, 0x0($at)
    jal rsin
     nop
    lui $a1, %hi(hammerblow_target)
    lw $a1, %lo(hammerblow_target)($a1)
    nop
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $a0, $v1, 5
    subu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $a0, $a0, $a1
    sll $a0, $a0, 2
    lh $v1, 0x10($sp)
    lui $at, %hi(D_80151E48)
    addiu $at, $at, %lo(D_80151E48)
    addu $at, $at, $a0
    lh $a1, 0x0($at)
    nop
    subu $v1, $v1, $a1
    mult $v0, $v1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x14($s1)
    lhu $v0, 0x12($sp)
    lui $at, %hi(D_80151E4A)
    addiu $at, $at, %lo(D_80151E4A)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x16($s1)
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $a0
    lh $a0, 0x0($at)
    jal rcos
     nop
    lui $a1, %hi(hammerblow_target)
    lw $a1, %lo(hammerblow_target)($a1)
    nop
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $a0, $v1, 5
    subu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $a0, $a0, $a1
    sll $a0, $a0, 2
    lh $v1, 0x14($sp)
    lui $at, %hi(D_80151E4C)
    addiu $at, $at, %lo(D_80151E4C)
    addu $at, $at, $a0
    lh $a1, 0x0($at)
    nop
    subu $v1, $v1, $a1
    mult $v0, $v1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x18($s1)
    lui $at, %hi(D_80151CE6)
    addiu $at, $at, %lo(D_80151CE6)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x1C($s1)
    lui $at, %hi(D_80151D05)
    addiu $at, $at, %lo(D_80151D05)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(hammerblow_target_flags)
    sb $v0, %lo(hammerblow_target_flags)($at)
    lui $at, %hi(D_80151D05)
    addiu $at, $at, %lo(D_80151D05)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    ori $v0, $v0, 0x10
    lui $at, %hi(D_80151D05)
    addiu $at, $at, %lo(D_80151D05)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    j .L801B10CC
     nop
.L801B10C4:
    jal ShowTargetHit
     nop
.L801B10CC:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x3C
    bne $v1, $v0, .L801B10E0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B10E0:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B10F0:
    lw $ra, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_h_blow 801B111C StartHammerblowOnTarget
# WHAT IT DOES: Starts Hammerblow on one target.
# HOW: Notes the target and the attacker for the task that runs it.
# Entry: the target, the attacker. Exit: nothing.
.section .text.StartHammerblowOnTarget, "ax", @progbits
.globl StartHammerblowOnTarget
StartHammerblowOnTarget:
    addiu $sp, $sp, -0x18
    lui $at, %hi(hammerblow_target)
    sw $a0, %lo(hammerblow_target)($at)
    lui $a0, %hi(RunHammerblow)
    addiu $a0, $a0, %lo(RunHammerblow)
    sw $ra, 0x10($sp)
    lui $at, %hi(hammerblow_attacker)
    sw $a1, %lo(hammerblow_attacker)($at)
    jal StartEffectTask
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
