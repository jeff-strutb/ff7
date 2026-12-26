# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_laser2 801B065C GetBlueLaserRayPlace
# WHAT IT DOES: Gives the place of a ray's tip.
# HOW: The tip goes round the ray's middle, level with it, at the angle and the distance the task holds.
# Entry: the ray, where to put the place. Exit: the place.
.section .text.GetBlueLaserRayPlace, "ax", @progbits
.globl GetBlueLaserRayPlace
GetBlueLaserRayPlace:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    lh $a0, 0x14($s0)
    jal rcos
     addu $s1, $a1, $zero
    lh $v1, 0x18($s0)
    nop
    mult $v0, $v1
    lhu $v1, 0x4($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x0($s1)
    lhu $v0, 0x6($s0)
    nop
    sh $v0, 0x2($s1)
    lh $a0, 0x14($s0)
    jal rsin
     nop
    lh $v1, 0x18($s0)
    nop
    mult $v0, $v1
    lhu $v1, 0x8($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x4($s1)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_laser2 801B0D30 StartBlueLaserOnTarget
# WHAT IT DOES: Starts the effect on one target.
# HOW: It goes from the part the caster throws from to the target's middle. When that is forward, the rays go round the other way.
# Entry: the target, the caster. Exit: two running tasks.
.section .text.StartBlueLaserOnTarget, "ax", @progbits
.globl StartBlueLaserOnTarget
StartBlueLaserOnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(RunBlueLaserEffect)
    addiu $a0, $a0, %lo(RunBlueLaserEffect)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    addu $a0, $s0, $zero
    sll $a1, $a0, 1
    addu $a1, $a1, $a0
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    lui $at, %hi(D_80151917)
    addiu $at, $at, %lo(D_80151917)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    addu $a0, $s1, $zero
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0xC
    lh $v1, 0x8($s0)
    lh $v0, 0x10($s0)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B0DF8
     sh $s1, 0x1C($s0)
    addiu $v0, $zero, -0x1
    lui $at, %hi(blue_laser_winding_side)
    sh $v0, %lo(blue_laser_winding_side)($at)
.L801B0DF8:
    lui $a0, %hi(RunBlueLaserPieces)
    addiu $a0, $a0, %lo(RunBlueLaserPieces)
    jal StartEffectTask
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
