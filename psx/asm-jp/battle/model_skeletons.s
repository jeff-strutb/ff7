# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800C76C8 SetupActorSkeleton
# WHAT IT DOES: Sets up the parts of a unit from its model's skeleton.
# HOW: Every part gets its model, hangs on its parent, and starts at the end of the parent's bone.
# Entry: where the count of parts goes, the skeleton, the unit. Exit: nothing.
.section .text.SetupActorSkeleton, "ax", @progbits
.globl SetupActorSkeleton
SetupActorSkeleton:
    addiu $sp, $sp, -0x28
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sll $a2, $a2, 16
    sra $a2, $a2, 16
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a2
    sll $v1, $v0, 2
    lui $v0, %hi(battleModels)
    addiu $v0, $v0, %lo(battleModels)
    addu $v0, $v1, $v0
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
    sh $zero, 0x1A0($v0)
    sh $zero, 0x19E($v0)
    lui $at, %hi(D_80151E7C)
    addiu $at, $at, %lo(D_80151E7C)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lhu $v0, 0x0($s1)
    addu $s4, $a0, $zero
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($s4)
    lui $at, %hi(D_1F800000)
    sw $zero, %lo(D_1F800000)($at)
    lh $v0, 0x0($s4)
    nop
    blez $v0, .L800C7900
     addiu $s1, $s1, 0x4
    addu $s2, $v1, $zero
    lui $t0, %hi(D_1F800000)
.L800C7760:
    lui $a3, %hi(D_80151D1F)
    addiu $a3, $a3, %lo(D_80151D1F)
    lw $v0, %lo(D_1F800000)($t0)
    addu $a2, $s2, $a3
    addu $v0, $a2, $v0
    sb $zero, 0x0($v0)
    lw $v1, %lo(D_1F800000)($t0)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $s1
    lw $a0, 0x4($v0)
    nop
    beq $a0, $zero, .L800C7804
     nop
    bgez $a0, .L800C77E8
     addiu $v0, $a3, 0x39
    lui $a1, 0x7FFF
    ori $a1, $a1, 0xFFFF
    addu $v1, $a2, $v1
    ori $v0, $zero, 0x1
    sb $v0, 0x0($v1)
    addiu $v1, $a3, 0x39
    lw $v0, %lo(D_1F800000)($t0)
    addu $v1, $s2, $v1
    sll $a0, $v0, 2
    sll $v0, $v0, 3
    addu $v0, $v0, $s1
    lw $v0, 0x4($v0)
    addu $a0, $a0, $v1
    and $v0, $v0, $a1
    addiu $v0, $v0, -0x4
    addu $v0, $s1, $v0
    j .L800C7818
     sw $v0, 0x0($a0)
.L800C77E8:
    sll $v1, $v1, 2
    addu $v0, $s2, $v0
    addu $v1, $v1, $v0
    addiu $v0, $a0, -0x4
    addu $v0, $s1, $v0
    j .L800C7818
     sw $v0, 0x0($v1)
.L800C7804:
    addiu $v0, $a3, 0x39
    sll $v1, $v1, 2
    addu $v0, $s2, $v0
    addu $v1, $v1, $v0
    sw $zero, 0x0($v1)
.L800C7818:
    lui $s3, %hi(D_1F800000)
    lw $a2, %lo(D_1F800000)($s3)
    nop
    beq $a2, $zero, .L800C78DC
     sll $v0, $a2, 3
    lui $s0, %hi(actor_part_nodes)
    addiu $s0, $s0, %lo(actor_part_nodes)
    addu $v0, $v0, $s1
    addu $v1, $s2, $s0
    sll $a1, $a2, 1
    addu $a1, $a1, $a2
    sll $a1, $a1, 2
    addu $a1, $a1, $a2
    sll $a1, $a1, 2
    lh $v0, 0x0($v0)
    addu $a1, $v1, $a1
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    jal SetMatrixParent
     addu $a0, $v1, $a0
    lw $v0, %lo(D_1F800000)($s3)
    addiu $s0, $s0, -0x174
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $s2
    addu $s0, $v1, $s0
    sll $v0, $v0, 3
    addu $v0, $v0, $s1
    sh $zero, 0x19E($s0)
    lui $at, %hi(D_80151E7C)
    addiu $at, $at, %lo(D_80151E7C)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lh $v0, 0x0($v0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $s1
    lhu $v0, 0x2($v0)
    nop
    lui $at, %hi(D_80151E80)
    addiu $at, $at, %lo(D_80151E80)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L800C78DC:
    lw $v0, %lo(D_1F800000)($s3)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, %lo(D_1F800000)($s3)
    lh $v1, 0x0($s4)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800C7760
     lui $t0, 0x1F80
.L800C7900:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800C7924 SetupWeaponSkeleton
# WHAT IT DOES: Sets up the parts of a weapon from its model's skeleton.
# HOW: As SetupActorSkeleton does for the unit.
# Entry: where the count of parts goes, the skeleton, the unit. Exit: nothing.
.section .text.SetupWeaponSkeleton, "ax", @progbits
.globl SetupWeaponSkeleton
SetupWeaponSkeleton:
    addiu $sp, $sp, -0x38
    sw $s5, 0x24($sp)
    addu $s5, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    sll $a2, $a2, 16
    sra $v1, $a2, 10
    lui $a0, %hi(actor_weapons)
    addiu $a0, $a0, %lo(actor_weapons)
    addu $v0, $v1, $a0
    sw $ra, 0x30($sp)
    sw $s7, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sh $zero, 0x34($v0)
    sh $zero, 0x32($v0)
    lui $at, %hi(D_800FAB04)
    addiu $at, $at, %lo(D_800FAB04)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lhu $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($s5)
    lui $at, %hi(D_1F800000)
    sw $zero, %lo(D_1F800000)($at)
    lh $v0, 0x0($s5)
    nop
    blez $v0, .L800C7B30
     addiu $s0, $s0, 0x4
    lui $s1, %hi(D_1F800000)
    addu $s3, $v1, $zero
    addiu $v0, $a0, 0x3E
    addu $s4, $s3, $v0
    addiu $v0, $a0, 0x4
    addu $s2, $s3, $v0
    addiu $s7, $a0, 0x8
    addu $s6, $a0, $zero
.L800C79C8:
    lw $v0, %lo(D_1F800000)($s1)
    nop
    addu $v0, $s4, $v0
    sb $zero, 0x0($v0)
    lw $v1, %lo(D_1F800000)($s1)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $s0
    lw $v0, 0x4($v0)
    nop
    beq $v0, $zero, .L800C7A48
     nop
    bgez $v0, .L800C7A30
     lui $a0, 0x7FFF
    addu $v1, $s4, $v1
    ori $v0, $zero, 0x1
    sb $v0, 0x0($v1)
    lw $v0, %lo(D_1F800000)($s1)
    ori $a0, $a0, 0xFFFF
    sll $v1, $v0, 2
    sll $v0, $v0, 3
    addu $v0, $v0, $s0
    lw $v0, 0x4($v0)
    addu $v1, $v1, $s2
    j .L800C7A38
     and $v0, $v0, $a0
.L800C7A30:
    sll $v1, $v1, 2
    addu $v1, $v1, $s2
.L800C7A38:
    addiu $v0, $v0, -0x4
    addu $v0, $s0, $v0
    j .L800C7A54
     sw $v0, 0x0($v1)
.L800C7A48:
    sll $v0, $v1, 2
    addu $v0, $v0, $s2
    sw $zero, 0x0($v0)
.L800C7A54:
    lw $a2, %lo(D_1F800000)($s1)
    nop
    beq $a2, $zero, .L800C7B0C
     sll $v0, $a2, 3
    addu $v0, $v0, $s0
    addu $v1, $s3, $s7
    sll $a1, $a2, 1
    addu $a1, $a1, $a2
    sll $a1, $a1, 2
    addu $a1, $a1, $a2
    sll $a1, $a1, 2
    lh $v0, 0x0($v0)
    addu $a1, $v1, $a1
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    jal SetMatrixParent
     addu $a0, $v1, $a0
    lw $a0, %lo(D_1F800000)($s1)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $s3
    addu $v0, $s6, $v1
    sll $a0, $a0, 3
    addu $a0, $a0, $s0
    sh $zero, 0x32($v0)
    lui $at, %hi(D_800FAB04)
    addiu $at, $at, %lo(D_800FAB04)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lh $v0, 0x0($a0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $s0
    lhu $v0, 0x2($v0)
    nop
    lui $at, %hi(D_800FAB08)
    addiu $at, $at, %lo(D_800FAB08)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L800C7B0C:
    lw $v0, %lo(D_1F800000)($s1)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, %lo(D_1F800000)($s1)
    lh $v1, 0x0($s5)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800C79C8
     nop
.L800C7B30:
    lw $ra, 0x30($sp)
    lw $s7, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine battle 800C7B60 StepActorAnimation
# WHAT IT DOES: Moves the parts of a unit by one picture of an animation.
# HOW: Keeps how far the animation has been read.
# Entry: the unit, the picture, the animation. Exit: 1 when the animation has ended.
.section .text.StepActorAnimation, "ax", @progbits
.globl StepActorAnimation
StepActorAnimation:
    addiu $sp, $sp, -0x18
    addu $a3, $a2, $zero
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sw $s0, 0x10($sp)
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $a0
    sll $s0, $s0, 2
    lui $a0, %hi(actor_part_nodes)
    addiu $a0, $a0, %lo(actor_part_nodes)
    sll $a1, $a1, 16
    sra $a2, $a1, 16
    sw $ra, 0x14($sp)
    lui $at, %hi(D_80151D54)
    addiu $at, $at, %lo(D_80151D54)
    addu $at, $at, $s0
    lw $a1, 0x0($at)
    jal ReadAnimationFrame
     addu $a0, $s0, $a0
    addu $v1, $v0, $zero
    sltiu $v0, $v1, 0x1
    lui $at, %hi(D_80151D54)
    addiu $at, $at, %lo(D_80151D54)
    addu $at, $at, $s0
    sw $v1, 0x0($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800C7BE8 StepWeaponAnimation
# WHAT IT DOES: Moves the parts of a weapon by one picture of an animation.
# HOW: As StepActorAnimation, without an answer.
# Entry: the unit, the picture, the animation. Exit: nothing.
.section .text.StepWeaponAnimation, "ax", @progbits
.globl StepWeaponAnimation
StepWeaponAnimation:
    addiu $sp, $sp, -0x18
    addu $a3, $a2, $zero
    sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 10
    lui $a0, %hi(actorWeapons)
    addiu $a0, $a0, %lo(actorWeapons)
    sll $a1, $a1, 16
    sra $a2, $a1, 16
    sw $ra, 0x14($sp)
    lui $at, %hi(actor_weapons)
    addiu $at, $at, %lo(actor_weapons)
    addu $at, $at, $s0
    lw $a1, 0x0($at)
    jal ReadAnimationFrame
     addu $a0, $s0, $a0
    lui $at, %hi(actor_weapons)
    addiu $at, $at, %lo(actor_weapons)
    addu $at, $at, $s0
    sw $v0, 0x0($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
