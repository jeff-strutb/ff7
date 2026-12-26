# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hades 801B9A04 RunHadesTargetRing
# WHAT IT DOES: A task that draws a ring which turns, gets wider and changes its colour.
# HOW: The colour goes from one of four to the next in stepD frames. After 22 frames the ring keeps the colour it has and
#      goes to black.
# Entry: nothing; the running task holds place, angle (stepY) with its speed (valueB), width (valueC) with its step (stepC), the colour
#        (valueD) and the frames for one colour (stepD). Exit: the task ends after 28 frames.
.section .text.RunHadesTargetRing, "ax", @progbits
.globl RunHadesTargetRing
RunHadesTargetRing:
    addiu $sp, $sp, -0x68
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x58($sp)
    addiu $s0, $sp, 0x18
    sw $ra, 0x64($sp)
    sw $s2, 0x60($sp)
    sw $s1, 0x5C($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0xE($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x14($s1)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $s2, %hi(D_1F800000)
    lui $v0, %hi(ring_mesh)
    addiu $v0, $v0, %lo(ring_mesh)
    sw $v0, %lo(D_1F800000)($s2)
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
    lh $a0, 0x2($s1)
    nop
    slti $v0, $a0, 0x16
    beq $v0, $zero, .L801B9C18
     ori $v0, $zero, 0x16
    lh $a2, 0x18($s1)
    lh $v1, 0x1A($s1)
    addiu $a1, $a2, 0x1
    div $zero, $a0, $v1
    bne $v1, $zero, .L801B9B20
     nop
    break 7
.L801B9B20:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B9B38
     lui $at, 0x8000
    bne $a0, $at, .L801B9B38
     nop
    break 6
.L801B9B38:
    mfhi $a0
    slti $v0, $a1, 0x4
    bne $v0, $zero, .L801B9B4C
     ori $v0, $zero, 0x1000
    addu $a1, $zero, $zero
.L801B9B4C:
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B9B5C
     nop
    break 7
.L801B9B5C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B9B74
     lui $at, 0x8000
    bne $v0, $at, .L801B9B74
     nop
    break 6
.L801B9B74:
    mflo $v0
    nop
    mult $v0, $a0
    sll $v0, $a2, 2
    lui $at, %hi(ring_colours)
    addiu $at, $at, %lo(ring_colours)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    lui $at, %hi(D_1F800138)
    sw $v0, %lo(D_1F800138)($at)
    sll $v0, $a1, 2
    lui $at, %hi(ring_colours)
    addiu $at, $at, %lo(ring_colours)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    lui $at, %hi(D_1F80013C)
    sw $v0, %lo(D_1F80013C)($at)
    lh $v0, 0x1A($s1)
    nop
    addiu $v0, $v0, -0x1
    mflo $s0
    bne $a0, $v0, .L801B9D50
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B9D50
     nop
    lhu $v0, 0x18($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x18($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x4
    bne $v0, $zero, .L801B9D54
     addu $a0, $s2, $zero
    j .L801B9D54
     sh $zero, 0x18($s1)
.L801B9C18:
    lh $a2, 0x18($s1)
    lh $v1, 0x1A($s1)
    addiu $a1, $a2, 0x1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B9C34
     nop
    break 7
.L801B9C34:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B9C4C
     lui $at, 0x8000
    bne $v0, $at, .L801B9C4C
     nop
    break 6
.L801B9C4C:
    mfhi $a0
    slti $v0, $a1, 0x4
    bne $v0, $zero, .L801B9C60
     ori $v0, $zero, 0x1000
    addu $a1, $zero, $zero
.L801B9C60:
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B9C70
     nop
    break 7
.L801B9C70:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B9C88
     lui $at, 0x8000
    bne $v0, $at, .L801B9C88
     nop
    break 6
.L801B9C88:
    mflo $v0
    nop
    mult $v0, $a0
    sll $v0, $a2, 2
    lui $at, %hi(ring_colours)
    addiu $at, $at, %lo(ring_colours)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    lui $at, %hi(D_1F800138)
    sw $v0, %lo(D_1F800138)($at)
    sll $v0, $a1, 2
    lui $at, %hi(ring_colours)
    addiu $at, $at, %lo(ring_colours)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    lui $at, %hi(D_1F80013C)
    sw $v0, %lo(D_1F80013C)($at)
    lui $a0, %hi(D_1F80013C)
    lbu $a0, %lo(D_1F80013C)($a0)
    lui $a1, %hi(D_1F80013D)
    lbu $a1, %lo(D_1F80013D)($a1)
    lui $a2, %hi(D_1F80013E)
    lbu $a2, %lo(D_1F80013E)($a2)
    mflo $s0
    jal SetFarColor
     nop
    lui $a0, 0x1F80
    ori $a0, $a0, 0x138
    addu $a1, $s0, $zero
    lui $a2, 0x1F80
    jal DpqColor
     ori $a2, $a2, 0x138
    lui $at, %hi(D_1F80013E)
    sb $zero, %lo(D_1F80013E)($at)
    lui $at, %hi(D_1F80013D)
    sb $zero, %lo(D_1F80013D)($at)
    lui $at, %hi(D_1F80013C)
    sb $zero, %lo(D_1F80013C)($at)
    lh $a0, 0x2($s1)
    nop
    addiu $a0, $a0, -0x16
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v1, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $s0, $v0, 1
.L801B9D50:
    addu $a0, $s2, $zero
.L801B9D54:
    jal DrawHadesRing
     addu $a1, $s0, $zero
    lh $v1, 0x2($s1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    slti $v1, $v1, 0x1C
    bne $v1, $zero, .L801B9D78
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B9D78:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B9DB8
     nop
    lhu $a0, 0x2($s1)
    lhu $v0, 0xE($s1)
    lhu $a1, 0x12($s1)
    lhu $v1, 0x14($s1)
    lhu $a2, 0x16($s1)
    addiu $a0, $a0, 0x1
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sh $v0, 0xE($s1)
    sh $v1, 0x14($s1)
    sh $a0, 0x2($s1)
.L801B9DB8:
    lw $ra, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_hades 801B9DD4 StartHadesRingOnActor
# WHAT IT DOES: Puts one ring round an actor, as wide as the actor. Nothing is known to call it.
# HOW: Height and width come partly by chance. It was written for several rings, each wider than the last.
# Entry: the actor. Exit: nothing.
.section .text.StartHadesRingOnActor, "ax", @progbits
.globl StartHadesRingOnActor
StartHadesRingOnActor:
    addiu $sp, $sp, -0x38
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sw $s0, 0x18($sp)
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $a0
    sll $s0, $s0, 2
    sw $ra, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $sp, 0x10
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    addiu $s4, $v0, 0x100
    slti $v0, $s4, 0x76D
    bne $v0, $zero, .L801B9E50
     addu $s3, $zero, $zero
    ori $s4, $zero, 0x76C
.L801B9E50:
    lui $v0, 0x68DB
    ori $v0, $v0, 0x8BAD
    sll $v1, $s4, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 9
    subu $s5, $v0, $v1
.L801B9E70:
    lui $a0, %hi(RunHadesTargetRing)
    addiu $a0, $a0, %lo(RunHadesTargetRing)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s2, $v0, $v1
    lwl $v0, 0x13($sp)
    lwr $v0, 0x10($sp)
    lwl $v1, 0x17($sp)
    lwr $v1, 0x14($sp)
    swl $v0, 0x7($s2)
    swr $v0, 0x4($s2)
    swl $v1, 0xB($s2)
    swr $v1, 0x8($s2)
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B9EC8
     addiu $s1, $s3, 0x1
    addiu $v0, $v1, 0x7
.L801B9EC8:
    mult $s4, $s1
    sra $v0, $v0, 3
    sll $v0, $v0, 3
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x1
    mflo $s0
    jal func_80042BE0
     sh $v0, 0xA($s2)
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B9EF8
     nop
    break 7
.L801B9EF8:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B9F10
     lui $at, 0x8000
    bne $v0, $at, .L801B9F10
     nop
    break 6
.L801B9F10:
    mfhi $v1
    lhu $v0, 0x6($s2)
    sra $s0, $s0, 1
    sh $zero, 0xE($s2)
    subu $v1, $v1, $s0
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x6($s2)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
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
    addiu $v0, $v0, 0x28
    jal func_80042BE0
     sh $v0, 0x12($s2)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    sll $v1, $s3, 8
    addiu $v1, $v1, 0x800
    addu $v0, $v0, $v1
    mult $s5, $v0
    lui $a1, 0x6666
    ori $a1, $a1, 0x6667
    mflo $v1
    sra $v1, $v1, 12
    sll $a0, $v1, 16
    sra $v0, $a0, 16
    mult $v0, $a1
    sh $zero, 0x18($s2)
    sh $zero, 0x1C($s2)
    addu $s3, $s1, $zero
    ori $v0, $zero, 0x5
    sra $a0, $a0, 31
    sh $v0, 0x1A($s2)
    sh $v1, 0x14($s2)
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $a0
    blez $s3, .L801B9E70
     sh $v0, 0x16($s2)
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

# @routine m_hades 801BA020 RunHadesTargetRings
# WHAT IT DOES: A task that puts five rings round a target, one in every eleven frames.
# HOW: Each gets its height on the target, its angle and its speed by chance.
# Entry: nothing; the running task holds the target's middle (place) and its size (valueC). Exit: the task ends after 44
#        frames.
.section .text.RunHadesTargetRings, "ax", @progbits
.globl RunHadesTargetRings
RunHadesTargetRings:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801BA1D4
     sw $s0, 0x10($sp)
    lui $v1, 0x2E8B
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    lhu $v0, 0x2($s1)
    ori $v1, $v1, 0xA2E9
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    mult $a0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    subu $a0, $a0, $v0
    sll $a0, $a0, 16
    bne $a0, $zero, .L801BA1AC
     nop
    lui $a0, %hi(RunHadesTargetRing)
    addiu $a0, $a0, %lo(RunHadesTargetRing)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s0, $v0, $s0
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042BE0
     nop
    lhu $a0, 0x14($s1)
    nop
    sll $a0, $a0, 16
    sra $v1, $a0, 16
    div $zero, $v0, $v1
    bne $v1, $zero, .L801BA0FC
     nop
    break 7
.L801BA0FC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801BA114
     lui $at, 0x8000
    bne $v0, $at, .L801BA114
     nop
    break 6
.L801BA114:
    mfhi $v1
    sra $a0, $a0, 17
    lhu $v0, 0x6($s0)
    subu $v1, $v1, $a0
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x6($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801BA144
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801BA144:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042BE0
     sh $v0, 0xE($s0)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    ori $v1, $zero, 0xE14
    sh $v1, 0x14($s0)
    ori $v1, $zero, 0xB4
    sh $v1, 0x16($s0)
    ori $v1, $zero, 0x5
    sh $v1, 0x1A($s0)
    sra $v1, $v0, 31
    sh $zero, 0x18($s0)
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x28
    sh $v0, 0x12($s0)
.L801BA1AC:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x2C
    bne $v0, $zero, .L801BA1C4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801BA1C4:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801BA1D4:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_hades 801BA1EC StartHadesRingsOnTarget
# WHAT IT DOES: Starts the rings round one target.
# HOW: Notes the target's middle and its size, which is not let grow beyond 1900.
# Entry: the target. Exit: nothing.
.section .text.StartHadesRingsOnTarget, "ax", @progbits
.globl StartHadesRingsOnTarget
StartHadesRingsOnTarget:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(RunHadesTargetRings)
    addiu $a0, $a0, %lo(RunHadesTargetRings)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     sw $s1, 0x14($sp)
    addu $a0, $s0, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $a0
    sll $s0, $s0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    addiu $v1, $v0, 0x100
    slti $v0, $v1, 0x76D
    bne $v0, $zero, .L801BA27C
     nop
    ori $v1, $zero, 0x76C
.L801BA27C:
    sh $v1, 0x14($s1)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_hades 801BA298 StartHadesTargetRings
# WHAT IT DOES: A task that ends the rest of the summon and starts the rings round all targets.
# HOW: In frame 1 it sends a message to the battle and sets the sign by which the summon's lasting tasks end. In frame 2 it has the
#      battle start the rings, one target after the other.
# Entry: nothing; the running task. Exit: the task ends with that.
.section .text.StartHadesTargetRings, "ax", @progbits
.globl StartHadesTargetRings
StartHadesTargetRings:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    bne $v0, $zero, .L801BA340
     sw $s0, 0x10($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801BA300
     ori $v0, $zero, 0x2
    jal NewEffectMessage
     ori $a0, $zero, 0x2
    lui $v0, %hi(summon_over)
    lw $v0, %lo(summon_over)($v0)
    lui $v1, 0x8000
    or $v0, $v0, $v1
    lui $at, %hi(summon_over)
    sw $v0, %lo(summon_over)($at)
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x2
.L801BA300:
    bne $v1, $v0, .L801BA330
     nop
    lui $a0, %hi(summon_targets)
    lw $a0, %lo(summon_targets)($a0)
    lui $a1, %hi(summon_caller)
    lw $a1, %lo(summon_caller)($a1)
    lui $a3, %hi(StartHadesRingsOnTarget)
    addiu $a3, $a3, %lo(StartHadesRingsOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x2
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801BA330:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801BA340:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
