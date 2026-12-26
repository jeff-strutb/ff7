# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wpea 801B11E8 BeginAerithWeaponFlight
# WHAT IT DOES: First step of the throw: takes the places of thrower and target and starts the task for the way the weapon flies.
# HOW: Both places are the body parts that effects are aimed at. The turn of the thrower is kept beside its place and gives the direction it faces.
#      Motion 0 is the first way to fly, motion 1 the second. It runs once.
# Entry: nothing. Exit: the places, the direction the thrower faces.
.section .text.BeginAerithWeaponFlight, "ax", @progbits
.globl BeginAerithWeaponFlight
BeginAerithWeaponFlight:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(aerith_throw_target)
    lw $a0, %lo(aerith_throw_target)($a0)
    addiu $sp, $sp, -0x48
    sw $s2, 0x40($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x44($sp)
    sw $s1, 0x3C($sp)
    sw $s0, 0x38($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $s2
    addiu $v0, $zero, -0x1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sh $v0, 0x0($s1)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    lui $a2, %hi(aerith_throw_target_place)
    addiu $a2, $a2, %lo(aerith_throw_target_place)
    jal GetActorBonePosition
     nop
    lui $a0, %hi(aerith_throw_thrower)
    lw $a0, %lo(aerith_throw_thrower)($a0)
    nop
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
    lui $a2, %hi(aerith_throw_start_place)
    addiu $a2, $a2, %lo(aerith_throw_start_place)
    jal GetActorBonePosition
     nop
    addiu $a0, $sp, 0x10
    lui $a1, %hi(aerith_throw_thrower)
    lw $a1, %lo(aerith_throw_thrower)($a1)
    addiu $s0, $sp, 0x18
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addu $a1, $s0, $zero
    sh $zero, 0x10($sp)
    sh $zero, 0x14($sp)
    lui $at, %hi(D_801CF8F2)
    sh $v0, %lo(D_801CF8F2)($at)
    jal RotMatrix
     sh $v0, 0x12($sp)
    lui $a1, %hi(aerith_model_axis)
    addiu $a1, $a1, %lo(aerith_model_axis)
    lui $a2, %hi(aerith_throw_facing)
    addiu $a2, $a2, %lo(aerith_throw_facing)
    jal ApplyMatrixLV
     addu $a0, $s0, $zero
    lui $v1, %hi(aerith_throw_motion)
    lw $v1, %lo(aerith_throw_motion)($v1)
    nop
    beq $v1, $zero, .L801B133C
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L801B134C
     nop
    j .L801B1368
     sh $zero, 0x1C($s1)
.L801B133C:
    lui $a0, %hi(RunAerithStraightFlight)
    addiu $a0, $a0, %lo(RunAerithStraightFlight)
    j .L801B1354
     nop
.L801B134C:
    lui $a0, %hi(RunAerithSpinningFlight)
    addiu $a0, $a0, %lo(RunAerithSpinningFlight)
.L801B1354:
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s2
    sh $zero, 0x1C($s1)
.L801B1368:
    lw $ra, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine m_wpea 801B1384 StartAerithWeaponThrow
# WHAT IT DOES: Starts the throw of the weapon that is chosen.
# HOW: Starts the task that changes the buffers for drawing commands, takes the lowest actor of the mask as the target and starts the task that
#      begins the flight.
# Entry: the mask of the targets, the actor that throws. Exit: both are kept.
.section .text.StartAerithWeaponThrow, "ax", @progbits
.globl StartAerithWeaponThrow
StartAerithWeaponThrow:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(AerithThrowPacketBufferTask)
    addiu $a0, $a0, %lo(AerithThrowPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $at, %hi(aerith_packet_task)
    sw $v0, %lo(aerith_packet_task)($at)
    lui $at, %hi(aerith_throw_target_mask)
    sw $s0, %lo(aerith_throw_target_mask)($at)
    srav $v0, $s0, $a0
.L801B13D8:
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B13F8
     nop
    addiu $a1, $a1, 0x1
    bne $a1, $a2, .L801B13F8
     nop
    lui $at, %hi(aerith_throw_target)
    sw $a0, %lo(aerith_throw_target)($at)
.L801B13F8:
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0xA
    bne $v0, $zero, .L801B13D8
     srav $v0, $s0, $a0
    lui $at, %hi(aerith_throw_thrower)
    sw $s1, %lo(aerith_throw_thrower)($at)
    lui $a0, %hi(BeginAerithWeaponFlight)
    addiu $a0, $a0, %lo(BeginAerithWeaponFlight)
    jal StartEffectTask
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
