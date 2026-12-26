# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_toybox 801B04EC DrawToyBoxHammerTask
# WHAT IT DOES: Draws the hammer, swings it down and shows the hit on every target.
# HOW: It stands to the side of the targets, a quarter turn from the way to the attacker. It grows for 8 frames, swings by a quarter turn in frames
#      10 to 13, shows the hits in frame 16 and ends in frame 26. The request for its model is made in the fast RAM.
# Entry: nothing; the running task holds the hammer. Exit: the packet pointer moves on.
.section .text.DrawToyBoxHammerTask, "ax", @progbits
.globl DrawToyBoxHammerTask
DrawToyBoxHammerTask:
    addiu $sp, $sp, -0x88
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s1, 0x7C($sp)
    addiu $s1, $sp, 0x28
    sw $ra, 0x84($sp)
    sw $s2, 0x80($sp)
    sw $s0, 0x78($sp)
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sll $v1, $v1, 5
    addu $s2, $v1, $v0
    lhu $v0, 0xC($s2)
    addu $a1, $s1, $zero
    jal RotMatrix
     sh $v0, 0x14($sp)
    addiu $a0, $sp, 0x18
    lhu $v0, 0x16($s2)
    addiu $s0, $sp, 0x48
    sh $zero, 0x22($sp)
    sh $zero, 0x24($sp)
    sh $zero, 0x18($sp)
    sh $v0, 0x20($sp)
    lhu $v0, 0x10($s2)
    addu $a1, $s0, $zero
    sh $zero, 0x1C($sp)
    addiu $v0, $v0, 0x400
    jal RotMatrix
     sh $v0, 0x1A($sp)
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    jal MulMatrix0
     addu $a2, $s1, $zero
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x20
    jal ApplyMatrix
     addiu $a2, $sp, 0x3C
    lh $v0, 0x4($s2)
    lw $v1, 0x3C($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x3C($sp)
    lh $v0, 0x6($s2)
    lh $v1, 0x18($s2)
    lw $a0, 0x40($sp)
    subu $v0, $v0, $v1
    addu $v0, $v0, $a0
    sw $v0, 0x40($sp)
    lh $v0, 0x8($s2)
    lw $v1, 0x44($sp)
    addiu $a1, $sp, 0x68
    addu $v0, $v0, $v1
    sw $v0, 0x44($sp)
    lh $v0, 0x12($s2)
    addu $a0, $s1, $zero
    sw $v0, 0x70($sp)
    sw $v0, 0x6C($sp)
    jal ScaleMatrix
     sw $v0, 0x68($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s1, $zero
    jal CompMatrix
     addu $a2, $s1, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(toy_box_packet)
    lw $a3, %lo(toy_box_packet)($a3)
    lui $v0, %hi(toy_box_hammer_model)
    addiu $v0, $v0, %lo(toy_box_hammer_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $zero, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $zero, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s2)
    lui $at, %hi(toy_box_packet)
    sw $v0, %lo(toy_box_packet)($at)
    slti $v1, $v1, 0x1A
    bne $v1, $zero, .L801B0680
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0680:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0740
     ori $v0, $zero, 0x10
    lh $v1, 0x2($s2)
    nop
    bne $v1, $v0, .L801B06DC
     nop
    addu $s0, $zero, $zero
    ori $s1, $zero, 0x1
.L801B06AC:
    lui $v1, %hi(toy_box_targets)
    lw $v1, %lo(toy_box_targets)($v1)
    sllv $v0, $s1, $s0
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B06CC
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B06CC:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B06AC
     nop
.L801B06DC:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0xA
    sltiu $v0, $v0, 0x4
    beq $v0, $zero, .L801B0708
     nop
    lhu $v0, 0xC($s2)
    lhu $v1, 0xE($s2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0xC($s2)
.L801B0708:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L801B0730
     nop
    lhu $v0, 0x12($s2)
    lhu $v1, 0x14($s2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x12($s2)
.L801B0730:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B0740:
    lw $ra, 0x84($sp)
    lw $s2, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x88
    jr $ra
     nop

# @routine m_toybox 801B0B1C StartToyBoxHammerPuffsTask
# WHAT IT DOES: Throws up dust when the hammer comes down.
# HOW: Frames 14 to 17 each start twelve puffs in random level directions, on a ring round the middle of the targets, that drift outwards. The
#      task ends in frame 26.
# Entry: nothing; the running task holds the ring, the size and the speed. Exit: nothing.
.section .text.StartToyBoxHammerPuffsTask, "ax", @progbits
.globl StartToyBoxHammerPuffsTask
StartToyBoxHammerPuffsTask:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0D14
     addu $s0, $v0, $v1
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, -0xE
    sltiu $v0, $v0, 0x4
    beq $v0, $zero, .L801B0CEC
     nop
    addu $s2, $zero, $zero
.L801B0B70:
    lui $a0, %hi(DrawToyBoxHammerPuffTask)
    addiu $a0, $a0, %lo(DrawToyBoxHammerPuffTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s1, $v0, $v1
    addu $v1, $v0, $zero
    bgez $v1, .L801B0BA8
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B0BA8:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    sw $v0, 0x10($sp)
    jal func_80042BE0
     sw $zero, 0x14($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0BD0
     addiu $a0, $sp, 0x10
    addiu $v0, $v1, 0xFFF
.L801B0BD0:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    addu $a1, $a0, $zero
    jal func_80039EC4
     sw $v0, 0x18($sp)
    jal func_80042BE0
     nop
    lh $a1, 0xE($s0)
    nop
    sll $v1, $a1, 1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0C10
     nop
    break 7
.L801B0C10:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0C28
     lui $at, 0x8000
    bne $v0, $at, .L801B0C28
     nop
    break 6
.L801B0C28:
    mfhi $v1
    lh $a0, 0xC($s0)
    nop
    subu $a0, $a0, $a1
    lw $v0, 0x10($sp)
    addu $a0, $a0, $v1
    mult $a0, $v0
    lhu $v1, 0x4($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s0)
    nop
    sh $v0, 0x6($s1)
    lw $v0, 0x18($sp)
    nop
    mult $a0, $v0
    lhu $v1, 0x8($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x8($s1)
    lhu $v0, 0x12($s0)
    jal func_80042BE0
     sh $v0, 0x12($s1)
    lh $a0, 0x14($s0)
    bgez $v0, .L801B0CA0
     addu $v1, $v0, $zero
    addiu $v1, $v0, 0x1F
.L801B0CA0:
    sra $v1, $v1, 5
    sll $v1, $v1, 5
    subu $v1, $v0, $v1
    lw $v0, 0x10($sp)
    addu $v1, $a0, $v1
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x16($s1)
    lw $v0, 0x18($sp)
    nop
    mult $v1, $v0
    addiu $s2, $s2, 0x1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x18($s1)
    slti $v0, $s2, 0xC
    bne $v0, $zero, .L801B0B70
     nop
.L801B0CEC:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x1A
    bne $v0, $zero, .L801B0D04
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0D04:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0D14:
    lw $ra, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_toybox 801B0F40 SetUpToyBoxHammerTask
# WHAT IT DOES: Sets the hammer up between the targets, with its dust and its sound.
# HOW: The way to the attacker is an angle from a fixed axis; it is negative when the two turn the other way round. The task ends itself.
# Entry: nothing; the targets and the attacker are kept. Exit: nothing.
.section .text.SetUpToyBoxHammerTask, "ax", @progbits
.globl SetUpToyBoxHammerTask
SetUpToyBoxHammerTask:
    addiu $sp, $sp, -0x48
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(toy_box_targets)
    lw $a0, %lo(toy_box_targets)($a0)
    addiu $v1, $zero, -0x1
    sw $ra, 0x40($sp)
    sw $s1, 0x3C($sp)
    sw $s0, 0x38($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal GetTargetsCentre
     addiu $a1, $sp, 0x10
    lui $a0, %hi(toy_box_attacker)
    lw $a0, %lo(toy_box_attacker)($a0)
    lui $s1, %hi(toy_box_attacker_place)
    addiu $s1, $s1, %lo(toy_box_attacker_place)
    sh $zero, 0x12($sp)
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
     addu $a2, $s1, $zero
    addiu $s0, $sp, 0x18
    addu $a0, $s0, $zero
    addu $a1, $s0, $zero
    sw $zero, 0x1C($sp)
    lh $v0, 0x0($s1)
    lh $a2, 0x10($sp)
    lui $v1, %hi(D_801D9A44)
    lh $v1, %lo(D_801D9A44)($v1)
    lh $a3, 0x14($sp)
    subu $v0, $v0, $a2
    subu $v1, $v1, $a3
    sw $v0, 0x18($sp)
    jal func_80039EC4
     sw $v1, 0x20($sp)
    lui $a0, %hi(toy_box_hammer_axis)
    addiu $a0, $a0, %lo(toy_box_hammer_axis)
    addu $a1, $s0, $zero
    jal AngleBetweenVectors
     addiu $a2, $sp, 0x28
    addu $s0, $v0, $zero
    lw $v0, 0x2C($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    bgez $v0, .L801B1030
     nop
    subu $s0, $zero, $s0
.L801B1030:
    lui $a0, %hi(DrawToyBoxHammerTask)
    addiu $a0, $a0, %lo(DrawToyBoxHammerTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s1
    lwl $v0, 0x13($sp)
    lwr $v0, 0x10($sp)
    lwl $v1, 0x17($sp)
    lwr $v1, 0x14($sp)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lui $a0, %hi(StartToyBoxHammerPuffsTask)
    addiu $a0, $a0, %lo(StartToyBoxHammerPuffsTask)
    addiu $v0, $zero, -0x100
    sh $v0, 0xE($a2)
    ori $v0, $zero, 0x49B
    sh $v0, 0x14($a2)
    ori $v0, $zero, 0x7C9
    sh $v0, 0x16($a2)
    ori $v0, $zero, 0x5A0
    sh $zero, 0xC($a2)
    sh $s0, 0x10($a2)
    sh $zero, 0x12($a2)
    jal StartEffectTask
     sh $v0, 0x18($a2)
    sll $v0, $v0, 5
    addu $a2, $v0, $s1
    lwl $v0, 0x13($sp)
    lwr $v0, 0x10($sp)
    lwl $v1, 0x17($sp)
    lwr $v1, 0x14($sp)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lui $a0, %hi(toy_box_targets)
    lw $a0, %lo(toy_box_targets)($a0)
    ori $v0, $zero, 0x279
    sh $v0, 0xC($a2)
    ori $v0, $zero, 0x13C
    sh $v0, 0xE($a2)
    ori $v0, $zero, 0x39DF
    sh $v0, 0x12($a2)
    ori $v0, $zero, 0x74
    jal GetTargetsSoundPan
     sh $v0, 0x14($a2)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0xA4
    lw $ra, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop
