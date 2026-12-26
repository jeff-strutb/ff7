# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_erave 801B1784 PlaceEarthRaveAttacker
# WHAT IT DOES: Finds where the attacker stands for one of the later blows.
# HOW: In front of the target, in the direction the target looks, so far that both bodies have room. The attacker looks at the target.
# Entry: which blow. Exit: the target; the place and the turn in the goal's global.
.section .text.PlaceEarthRaveAttacker, "ax", @progbits
.globl PlaceEarthRaveAttacker
PlaceEarthRaveAttacker:
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    lui $s3, %hi(earth_rave_goal)
    addiu $s3, $s3, %lo(earth_rave_goal)
    sw $ra, 0x20($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lui $at, %hi(effectTargetList)
    addiu $at, $at, %lo(effectTargetList)
    addu $at, $at, $a0
    lbu $s2, 0x0($at)
    addu $a2, $s3, $zero
    sll $v0, $s2, 1
    addu $v0, $v0, $s2
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $s2
    sll $s0, $s0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a0, $s2, $zero
    lui $a0, %hi(earth_rave_attacker)
    lw $a0, %lo(earth_rave_attacker)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    lui $at, %hi(D_80151CE6)
    addiu $at, $at, %lo(D_80151CE6)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    mult $v1, $v0
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $s0
    lh $v1, 0x0($at)
    mflo $s1
    lui $at, %hi(D_80151CE6)
    addiu $at, $at, %lo(D_80151CE6)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    mult $v1, $v0
    lui $at, %hi(D_80151CF8)
    addiu $at, $at, %lo(D_80151CF8)
    addu $at, $at, $s0
    lh $s0, 0x0($at)
    nop
    addu $a0, $s0, $zero
    sra $s1, $s1, 12
    mflo $v0
    sra $v0, $v0, 12
    jal rsin
     addu $s1, $s1, $v0
    mult $v0, $s1
    addu $a0, $s0, $zero
    lhu $v1, 0x0($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rcos
     sh $v1, 0x0($s3)
    mult $v0, $s1
    addu $v0, $s2, $zero
    lui $a0, %hi(D_801EC314)
    lhu $a0, %lo(D_801EC314)($a0)
    addiu $s0, $s0, 0x800
    lui $at, %hi(D_801EC316)
    sh $s0, %lo(D_801EC316)($at)
    mflo $v1
    sra $v1, $v1, 12
    subu $a0, $a0, $v1
    lui $at, %hi(D_801EC314)
    sh $a0, %lo(D_801EC314)($at)
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_erave 801B1904 PlaceEarthRaveFirstBlow
# WHAT IT DOES: Finds where the attacker stands for the first blow.
# HOW: On the straight line from its home to the target, so far away that both bodies have room. The attacker looks at the target.
# Entry: which blow. Exit: the target; the place and the turn in the goal's global.
.section .text.PlaceEarthRaveFirstBlow, "ax", @progbits
.globl PlaceEarthRaveFirstBlow
PlaceEarthRaveFirstBlow:
    addiu $sp, $sp, -0x28
    sw $s4, 0x20($sp)
    lui $s4, %hi(earth_rave_goal)
    addiu $s4, $s4, %lo(earth_rave_goal)
    sw $ra, 0x24($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lui $at, %hi(effectTargetList)
    addiu $at, $at, %lo(effectTargetList)
    addu $at, $at, $a0
    lbu $s3, 0x0($at)
    addu $a2, $s4, $zero
    sll $v0, $s3, 1
    addu $v0, $v0, $s3
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $s3
    sll $s0, $s0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a0, $s3, $zero
    lui $a0, %hi(earth_rave_attacker)
    lw $a0, %lo(earth_rave_attacker)($a0)
    nop
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $v1
    lh $a0, 0x0($at)
    lui $at, %hi(D_80151CE6)
    addiu $at, $at, %lo(D_80151CE6)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    mult $a0, $v0
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $s0
    lh $a0, 0x0($at)
    mflo $s2
    lui $at, %hi(D_80151CE6)
    addiu $at, $at, %lo(D_80151CE6)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    mult $a0, $v0
    lui $at, %hi(D_80151E48)
    addiu $at, $at, %lo(D_80151E48)
    addu $at, $at, $s0
    lh $a2, 0x0($at)
    lui $at, %hi(D_80151E4C)
    addiu $at, $at, %lo(D_80151E4C)
    addu $at, $at, $v1
    lh $a1, 0x0($at)
    sra $s2, $s2, 12
    lui $at, %hi(D_80151E48)
    addiu $at, $at, %lo(D_80151E48)
    addu $at, $at, $v1
    lh $a0, 0x0($at)
    lui $at, %hi(D_80151E4C)
    addiu $at, $at, %lo(D_80151E4C)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    subu $a0, $a2, $a0
    subu $a1, $v0, $a1
    mflo $v0
    sra $v0, $v0, 12
    jal ratan2
     addu $s2, $s2, $v0
    addu $s1, $v0, $zero
    ori $s0, $zero, 0x800
    subu $s0, $s0, $s1
    jal rsin
     addu $a0, $s0, $zero
    mult $v0, $s2
    addu $a0, $s0, $zero
    lhu $v1, 0x0($s4)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    jal rcos
     sh $v1, 0x0($s4)
    mult $v0, $s2
    addu $v0, $s3, $zero
    lui $a0, %hi(D_801EC314)
    lhu $a0, %lo(D_801EC314)($a0)
    addiu $s1, $s1, 0x800
    lui $at, %hi(D_801EC316)
    sh $s1, %lo(D_801EC316)($at)
    mflo $v1
    sra $v1, $v1, 12
    addu $a0, $a0, $v1
    lui $at, %hi(D_801EC314)
    sh $a0, %lo(D_801EC314)($at)
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_erave 801B1AD0 DirectEarthRaveTask
# WHAT IT DOES: Runs Earth Rave frame by frame.
# HOW: The background gets red, and dark again from frame 119 on. The attacker walks to the first target in frames 15 to 23 and back home in
#      114 to 125. Tables say in which frames it goes to the next target, when a blow lands, when dust rises at its feet and when a sound
#      comes. For each blow the battle is told of the hit. Frame 135 ends the task.
# Entry: nothing; the running task counts dust in valueC, sounds in stepC and blows in stepD. Exit: the attacker's place and turn.
.section .text.DirectEarthRaveTask, "ax", @progbits
.globl DirectEarthRaveTask
DirectEarthRaveTask:
    addiu $sp, $sp, -0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    bgtz $v1, .L801B1B10
     slti $v0, $v1, 0x11
    j .L801B1B44
     addu $v0, $zero, $zero
.L801B1B10:
    beq $v0, $zero, .L801B1B20
     sll $v0, $v1, 1
    j .L801B1B44
     addu $v0, $v0, $v1
.L801B1B20:
    slti $v0, $v1, 0x77
    bne $v0, $zero, .L801B1B40
     addiu $v0, $v1, -0x77
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    ori $v0, $zero, 0x30
    j .L801B1B44
     subu $v0, $v0, $v1
.L801B1B40:
    ori $v0, $zero, 0x30
.L801B1B44:
    andi $a0, $v0, 0xFF
    addu $a1, $zero, $zero
    jal AddScreenColour
     addu $a2, $zero, $zero
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B21E8
     nop
    lh $a0, 0x2($s1)
    nop
    bne $a0, $zero, .L801B1CA4
     addu $v1, $a0, $zero
    lui $a0, %hi(earth_rave_attacker)
    lw $a0, %lo(earth_rave_attacker)($a0)
    lui $a1, %hi(D_80151E48)
    addiu $a1, $a1, %lo(D_80151E48)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(earth_rave_home)
    addiu $v1, $v1, %lo(earth_rave_home)
    addu $v0, $v0, $a1
    lwl $a0, 0x3($v0)
    lwr $a0, 0x0($v0)
    lwl $a2, 0x7($v0)
    lwr $a2, 0x4($v0)
    swl $a0, 0x3($v1)
    swr $a0, 0x0($v1)
    swl $a2, 0x7($v1)
    swr $a2, 0x4($v1)
    lui $t0, %hi(earth_rave_place)
    addiu $t0, $t0, %lo(earth_rave_place)
    lwl $v0, 0x3($v1)
    lwr $v0, 0x0($v1)
    lwl $a2, 0x7($v1)
    lwr $a2, 0x4($v1)
    swl $v0, 0x3($t0)
    swr $v0, 0x0($t0)
    swl $a2, 0x7($t0)
    swr $a2, 0x4($t0)
    lui $a0, %hi(earth_rave_attacker)
    lw $a0, %lo(earth_rave_attacker)($a0)
    addiu $a1, $a1, -0x8
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lui $a2, %hi(earth_rave_home_turn)
    addiu $a2, $a2, %lo(earth_rave_home_turn)
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x3($a2)
    swr $v1, 0x0($a2)
    swl $a0, 0x7($a2)
    swr $a0, 0x4($a2)
    lh $a0, 0x1A($s1)
    jal PlaceEarthRaveFirstBlow
     nop
    lui $a0, %hi(earth_rave_attacker)
    lw $a0, %lo(earth_rave_attacker)($a0)
    sh $v0, 0x18($s1)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    lui $v1, %hi(D_801EC316)
    lhu $v1, %lo(D_801EC316)($v1)
    sll $v0, $v0, 2
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L801B1E9C
     nop
.L801B1CA4:
    addiu $v0, $v1, -0xF
    sltiu $v0, $v0, 0x6
    beq $v0, $zero, .L801B1D38
     ori $v0, $zero, 0xF
    bne $a0, $v0, .L801B1E1C
     addiu $a0, $sp, 0x10
    lui $v0, %hi(earth_rave_goal)
    lh $v0, %lo(earth_rave_goal)($v0)
    lui $a2, %hi(earth_rave_place)
    lh $a2, %lo(earth_rave_place)($a2)
    lui $v1, %hi(D_801EC314)
    lh $v1, %lo(D_801EC314)($v1)
    lui $a3, %hi(D_801EC30C)
    lh $a3, %lo(D_801EC30C)($a3)
    addu $a1, $a0, $zero
    sw $zero, 0x14($sp)
    subu $v0, $v0, $a2
    subu $v1, $v1, $a3
    sw $v0, 0x10($sp)
    jal func_80039EC4
     sw $v1, 0x18($sp)
    lw $v1, 0x10($sp)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lw $v1, 0x18($sp)
    srl $v0, $v0, 11
    lui $at, %hi(earth_rave_step)
    sh $v0, %lo(earth_rave_step)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    j .L801B1E14
     srl $v0, $v0, 11
.L801B1D38:
    addiu $v0, $v1, -0x15
    sltiu $v0, $v0, 0x3
    beq $v0, $zero, .L801B1DA8
     ori $v0, $zero, 0x15
    bne $a0, $v0, .L801B1E1C
     lui $a2, 0x5555
    lui $a0, %hi(earth_rave_goal)
    lh $a0, %lo(earth_rave_goal)($a0)
    lui $v0, %hi(earth_rave_place)
    lh $v0, %lo(earth_rave_place)($v0)
    ori $a2, $a2, 0x5556
    subu $a0, $a0, $v0
    mult $a0, $a2
    lui $v1, %hi(D_801EC314)
    lh $v1, %lo(D_801EC314)($v1)
    lui $a1, %hi(D_801EC30C)
    lh $a1, %lo(D_801EC30C)($a1)
    mfhi $v0
    subu $v1, $v1, $a1
    mult $v1, $a2
    sra $a0, $a0, 31
    subu $v0, $v0, $a0
    sra $v1, $v1, 31
    lui $at, %hi(earth_rave_step)
    sh $v0, %lo(earth_rave_step)($at)
    mfhi $v0
    j .L801B1E14
     subu $v0, $v0, $v1
.L801B1DA8:
    addiu $v0, $v1, -0x72
    sltiu $v0, $v0, 0x8
    beq $v0, $zero, .L801B1E5C
     ori $v0, $zero, 0x72
    bne $a0, $v0, .L801B1E1C
     nop
    lui $v1, %hi(earth_rave_home)
    lh $v1, %lo(earth_rave_home)($v1)
    lui $v0, %hi(earth_rave_place)
    lh $v0, %lo(earth_rave_place)($v0)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B1DE4
     nop
    addiu $v0, $v0, 0x7
.L801B1DE4:
    lui $a0, %hi(D_801EC324)
    lh $a0, %lo(D_801EC324)($a0)
    lui $v1, %hi(D_801EC30C)
    lh $v1, %lo(D_801EC30C)($v1)
    sra $v0, $v0, 3
    lui $at, %hi(earth_rave_step)
    sh $v0, %lo(earth_rave_step)($at)
    subu $v0, $a0, $v1
    bgez $v0, .L801B1E10
     nop
    addiu $v0, $v0, 0x7
.L801B1E10:
    sra $v0, $v0, 3
.L801B1E14:
    lui $at, %hi(D_801EC31C)
    sh $v0, %lo(D_801EC31C)($at)
.L801B1E1C:
    lui $a2, %hi(earth_rave_place)
    addiu $a2, $a2, %lo(earth_rave_place)
    lhu $v0, 0x0($a2)
    lui $a0, %hi(earth_rave_step)
    lhu $a0, %lo(earth_rave_step)($a0)
    lui $v1, %hi(D_801EC30C)
    lhu $v1, %lo(D_801EC30C)($v1)
    lui $a1, %hi(D_801EC31C)
    lhu $a1, %lo(D_801EC31C)($a1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x0($a2)
    lui $at, %hi(D_801EC30C)
    sh $v1, %lo(D_801EC30C)($at)
    j .L801B1E9C
     nop
.L801B1E5C:
    addiu $v0, $v1, -0x7A
    sltiu $v0, $v0, 0x4
    beq $v0, $zero, .L801B1E9C
     nop
    lui $a1, %hi(earth_rave_home)
    addiu $a1, $a1, %lo(earth_rave_home)
    lui $a0, %hi(earth_rave_place)
    addiu $a0, $a0, %lo(earth_rave_place)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x3($a0)
    swr $v0, 0x0($a0)
    swl $v1, 0x7($a0)
    swr $v1, 0x4($a0)
.L801B1E9C:
    lh $a0, 0x1A($s1)
    lh $v1, 0x2($s1)
    sll $v0, $a0, 2
    lui $at, %hi(earth_rave_step_frames)
    addiu $at, $at, %lo(earth_rave_step_frames)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    bne $v1, $v0, .L801B1F44
     sll $v0, $a0, 2
    slti $v0, $a0, 0x5
    beq $v0, $zero, .L801B1F44
     sll $v0, $a0, 2
    jal PlaceEarthRaveAttacker
     nop
    sh $v0, 0x18($s1)
    lui $v1, %hi(D_801EC314)
    lhu $v1, %lo(D_801EC314)($v1)
    lui $v0, %hi(earth_rave_goal)
    lhu $v0, %lo(earth_rave_goal)($v0)
    lui $a0, %hi(earth_rave_attacker)
    lw $a0, %lo(earth_rave_attacker)($a0)
    lui $at, %hi(D_801EC30C)
    sh $v1, %lo(D_801EC30C)($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    lui $at, %hi(earth_rave_place)
    sh $v0, %lo(earth_rave_place)($at)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    lui $v1, %hi(D_801EC316)
    lhu $v1, %lo(D_801EC316)($v1)
    sll $v0, $v0, 2
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lh $a0, 0x1A($s1)
    lh $v1, 0x2($s1)
    sll $v0, $a0, 2
.L801B1F44:
    lui $at, %hi(earth_rave_blow_frames)
    addiu $at, $at, %lo(earth_rave_blow_frames)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    bne $v1, $v0, .L801B2024
     slti $v0, $a0, 0x5
    beq $v0, $zero, .L801B2024
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0xA
    lhu $v1, 0x18($s1)
    nop
    sh $v1, 0x0($v0)
    lhu $v1, 0x1A($s1)
    lui $a0, %hi(EarthRaveBurstTask)
    addiu $a0, $a0, %lo(EarthRaveBurstTask)
    jal StartEffectTask
     sh $v1, 0x10($v0)
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    lui $a0, %hi(earth_rave_attacker)
    lw $a0, %lo(earth_rave_attacker)($a0)
    addu $s0, $s0, $v0
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D15)
    addiu $at, $at, %lo(D_80151D15)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    lhu $v0, 0x1A($s1)
    nop
    sh $v0, 0x18($s0)
    lh $v1, 0x1A($s1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(pendingHits)
    addiu $at, $at, %lo(pendingHits)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x1A($s0)
    lhu $v0, 0x1A($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x1A($s1)
.L801B2024:
    lh $v0, 0x14($s1)
    lh $v1, 0x2($s1)
    sll $v0, $v0, 2
    lui $at, %hi(earth_rave_dust_frames)
    addiu $at, $at, %lo(earth_rave_dust_frames)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    bne $v1, $v0, .L801B206C
     nop
    lui $a0, %hi(earth_rave_attacker)
    lw $a0, %lo(earth_rave_attacker)($a0)
    jal StartFootDust
     nop
    lhu $v0, 0x14($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x14($s1)
.L801B206C:
    lh $v0, 0x16($s1)
    lh $v1, 0x2($s1)
    sll $v0, $v0, 2
    lui $at, %hi(earth_rave_sound_frames)
    addiu $at, $at, %lo(earth_rave_sound_frames)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    bne $v1, $v0, .L801B2110
     nop
    lui $a0, %hi(earth_rave_attacker)
    lw $a0, %lo(earth_rave_attacker)($a0)
    addiu $s0, $s1, 0x4
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D15)
    addiu $at, $at, %lo(D_80151D15)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a2, $s0, $zero
    jal GetSoundPan
     addu $a0, $s0, $zero
    lh $v1, 0x16($s1)
    ori $a0, $zero, 0x20
    sll $v1, $v1, 2
    lui $at, %hi(earth_rave_sounds)
    addiu $at, $at, %lo(earth_rave_sounds)
    addu $at, $at, $v1
    lw $a2, 0x0($at)
    jal PlayEffectSound
     addu $a1, $v0, $zero
    lhu $v0, 0x16($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x16($s1)
.L801B2110:
    lui $a0, %hi(earth_rave_attacker)
    lw $a0, %lo(earth_rave_attacker)($a0)
    lui $a3, %hi(D_80151E48)
    addiu $a3, $a3, %lo(D_80151E48)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    lui $a2, %hi(earth_rave_place)
    addiu $a2, $a2, %lo(earth_rave_place)
    lwl $v1, 0x3($a2)
    lwr $v1, 0x0($a2)
    lwl $a0, 0x7($a2)
    lwr $a0, 0x4($a2)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x87
    bne $v0, $zero, .L801B21D8
     nop
    lui $a0, %hi(earth_rave_attacker)
    lw $a0, %lo(earth_rave_attacker)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    lui $a2, %hi(earth_rave_home)
    addiu $a2, $a2, %lo(earth_rave_home)
    lwl $v1, 0x3($a2)
    lwr $v1, 0x0($a2)
    lwl $a0, 0x7($a2)
    lwr $a0, 0x4($a2)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B21D8:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B21E8:
    lw $ra, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_erave 801B2200 StartEarthRaveTimetableTask
# WHAT IT DOES: Starts the timetable of Earth Rave one frame after the way in.
# HOW: Ends itself at once and sets the counts of blows, dust and sounds to 0.
# Entry: nothing. Exit: the director's task runs.
.section .text.StartEarthRaveTimetableTask, "ax", @progbits
.globl StartEarthRaveTimetableTask
StartEarthRaveTimetableTask:
    addiu $sp, $sp, -0x18
    addiu $v1, $zero, -0x1
    sw $s0, 0x10($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(DirectEarthRaveTask)
    addiu $a0, $a0, %lo(DirectEarthRaveTask)
    sw $ra, 0x14($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $v0, $v0, $s0
    sh $zero, 0x14($v0)
    sh $zero, 0x16($v0)
    sh $zero, 0x1A($v0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_erave 801B226C StartEarthRave
# WHAT IT DOES: Starts the limit break Earth Rave.
# HOW: Starts the task that changes the packet buffers, loads the textures and starts the attack.
# Entry: targets, attacker. Exit: the tasks run.
.section .text.StartEarthRave, "ax", @progbits
.globl StartEarthRave
StartEarthRave:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(EarthRavePacketBufferTask)
    addiu $a0, $a0, %lo(EarthRavePacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(earth_rave_textures)
    addiu $a0, $a0, %lo(earth_rave_textures)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(earth_rave_buffer_task)
    sw $v0, %lo(earth_rave_buffer_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(StartEarthRaveTimetableTask)
    addiu $a0, $a0, %lo(StartEarthRaveTimetableTask)
    jal StartEffectTask
     nop
    lui $at, %hi(earth_rave_targets)
    sw $s0, %lo(earth_rave_targets)($at)
    lui $at, %hi(earth_rave_attacker)
    sw $s1, %lo(earth_rave_attacker)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
