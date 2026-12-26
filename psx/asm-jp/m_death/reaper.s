# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_death 801B1AF4 RunDeathReaperOnOne
# WHAT IT DOES: Leads the reaper against one target.
# HOW: The battle is told in frame 1 to show it, turned to face the target, and in frame 55 to take it away. The trail of the blade shows from
#      frame 24 to 39 and stops growing in frame 31. In frame 40 the damage shows, with a sound if anything was hit.
# Entry: nothing; the running task holds the place and the angle. Exit: nothing.
.section .text.RunDeathReaperOnOne, "ax", @progbits
.globl RunDeathReaperOnOne
RunDeathReaperOnOne:
    addiu $sp, $sp, -0x58
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801B1B8C
     ori $v0, $zero, 0x37
    jal NewEffectMessage
     ori $a0, $zero, 0x1
    lwl $v1, 0x7($s2)
    lwr $v1, 0x4($s2)
    lwl $a0, 0xB($s2)
    lwr $a0, 0x8($s2)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
    lhu $v1, 0xC($s2)
    addiu $a0, $s2, 0x4
    addiu $v1, $v1, 0x800
    andi $v1, $v1, 0xFFF
    jal GetSoundPan
     sh $v1, 0x10($v0)
    ori $a0, $zero, 0x29
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1A4
    j .L801B1B9C
     nop
.L801B1B8C:
    bne $v1, $v0, .L801B1B9C
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x2
.L801B1B9C:
    lhu $v1, 0x2($s2)
    nop
    addiu $v0, $v1, -0x18
    sltiu $v0, $v0, 0x10
    beq $v0, $zero, .L801B1BE4
     sll $v0, $v1, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1F
    beq $v0, $zero, .L801B1BD4
     nop
    jal DrawDeathScytheTrail
     ori $a0, $zero, 0x1
    j .L801B1C28
     nop
.L801B1BD4:
    jal DrawDeathScytheTrail
     addu $a0, $zero, $zero
    j .L801B1C28
     nop
.L801B1BE4:
    sra $v0, $v0, 16
    ori $v1, $zero, 0x1
    bne $v0, $v1, .L801B1C28
     ori $v0, $zero, 0x1E0
    lui $at, %hi(death_trail_newest)
    sw $zero, %lo(death_trail_newest)($at)
    lui $at, %hi(death_trail_oldest)
    sw $zero, %lo(death_trail_oldest)($at)
    lui $at, %hi(death_trail_count)
    sw $zero, %lo(death_trail_count)($at)
.L801B1C0C:
    lui $at, %hi(D_801D668A)
    addiu $at, $at, %lo(D_801D668A)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    addiu $v0, $v0, -0x20
    bgez $v0, .L801B1C0C
     nop
.L801B1C28:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x18
    bne $v1, $v0, .L801B1C58
     ori $v0, $zero, 0x28
    jal GetSoundPan
     addiu $a0, $s2, 0x4
    ori $a0, $zero, 0x29
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1A3
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x28
.L801B1C58:
    bne $v1, $v0, .L801B1CD8
     addu $s1, $zero, $zero
    addu $s0, $zero, $zero
    ori $s3, $zero, 0x1
.L801B1C68:
    lui $v1, %hi(death_targets)
    lw $v1, %lo(death_targets)($v1)
    sllv $v0, $s3, $s0
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B1CA8
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
    lui $v0, %hi(hitTargetMask)
    lh $v0, %lo(hitTargetMask)($v0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B1CA8
     nop
    addiu $s1, $s1, 0x1
.L801B1CA8:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B1C68
     nop
    beq $s1, $zero, .L801B1CD8
     nop
    jal GetSoundPan
     addiu $a0, $s2, 0x4
    ori $a0, $zero, 0x29
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1A8
.L801B1CD8:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x41
    bne $v0, $zero, .L801B1CF0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B1CF0:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    lw $ra, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_death 801B1D20 RunDeathReaperOnAll
# WHAT IT DOES: Leads the reaper against several targets.
# HOW: As RunDeathReaperOnOne, but the reaper looks the other way, the wide sweep shows in place of the blade's trail, from frame 25 to 43, and the
#      sound of the hit always plays.
# Entry: nothing; the running task holds the place and the angle. Exit: nothing.
.section .text.RunDeathReaperOnAll, "ax", @progbits
.globl RunDeathReaperOnAll
RunDeathReaperOnAll:
    addiu $sp, $sp, -0x50
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801B1DAC
     ori $v0, $zero, 0x37
    jal NewEffectMessage
     ori $a0, $zero, 0x1
    lwl $v1, 0x7($s1)
    lwr $v1, 0x4($s1)
    lwl $a0, 0xB($s1)
    lwr $a0, 0x8($s1)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
    lhu $v1, 0xC($s1)
    addiu $a0, $s1, 0x4
    jal GetSoundPan
     sh $v1, 0x10($v0)
    ori $a0, $zero, 0x29
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1A4
    j .L801B1DBC
     nop
.L801B1DAC:
    bne $v1, $v0, .L801B1DBC
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x2
.L801B1DBC:
    lhu $v1, 0x2($s1)
    nop
    addiu $v0, $v1, -0x19
    sltiu $v0, $v0, 0x13
    beq $v0, $zero, .L801B1E04
     sll $v0, $v1, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1F
    beq $v0, $zero, .L801B1DF4
     nop
    jal DrawDeathSweep
     ori $a0, $zero, 0x1
    j .L801B1E48
     nop
.L801B1DF4:
    jal DrawDeathSweep
     addu $a0, $zero, $zero
    j .L801B1E48
     nop
.L801B1E04:
    sra $v0, $v0, 16
    ori $v1, $zero, 0x1
    bne $v0, $v1, .L801B1E48
     ori $v0, $zero, 0x1E0
    lui $at, %hi(death_trail_newest)
    sw $zero, %lo(death_trail_newest)($at)
    lui $at, %hi(death_trail_oldest)
    sw $zero, %lo(death_trail_oldest)($at)
    lui $at, %hi(death_trail_count)
    sw $zero, %lo(death_trail_count)($at)
.L801B1E2C:
    lui $at, %hi(D_801D668A)
    addiu $at, $at, %lo(D_801D668A)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    addiu $v0, $v0, -0x20
    bgez $v0, .L801B1E2C
     nop
.L801B1E48:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x18
    bne $v1, $v0, .L801B1E78
     ori $v0, $zero, 0x28
    jal GetSoundPan
     addiu $a0, $s1, 0x4
    ori $a0, $zero, 0x29
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1A3
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x28
.L801B1E78:
    bne $v1, $v0, .L801B1ED0
     nop
    addu $s0, $zero, $zero
    ori $s2, $zero, 0x1
.L801B1E88:
    lui $v1, %hi(death_targets)
    lw $v1, %lo(death_targets)($v1)
    sllv $v0, $s2, $s0
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B1EA8
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B1EA8:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B1E88
     nop
    jal GetSoundPan
     addiu $a0, $s1, 0x4
    ori $a0, $zero, 0x29
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1A8
.L801B1ED0:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x41
    bne $v0, $zero, .L801B1EE8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1EE8:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    lw $ra, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_death 801B2E14 PlaceDeathReaper
# WHAT IT DOES: Finds the place of the reaper and starts all that shows it.
# HOW: Against one target it stands before the target, 224 beyond its body. Against several, or when the actor's action is of kind 20, it stands
#      before the actor, 448 beyond its body, and turns towards the targets' middle. Never more than 1900 away. The place is 300 lower than
#      the body part it is taken from, but never below the ground.
# Entry: nothing. Exit: a task runs with the place, the angle and which of the two kinds it is.
.section .text.PlaceDeathReaper, "ax", @progbits
.globl PlaceDeathReaper
PlaceDeathReaper:
    addiu $sp, $sp, -0x68
    addu $v1, $zero, $zero
    addu $a0, $zero, $zero
    lui $a2, %hi(death_targets)
    lw $a2, %lo(death_targets)($a2)
    ori $a1, $zero, 0x1
    sw $ra, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sllv $v0, $a1, $v1
.L801B2E44:
    and $v0, $v0, $a2
    beq $v0, $zero, .L801B2E60
     nop
    addiu $a0, $a0, 0x1
    bne $a0, $a1, .L801B2E60
     nop
    addu $s1, $v1, $zero
.L801B2E60:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B2E44
     sllv $v0, $a1, $v1
    addiu $v1, $zero, -0x1
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    ori $v0, $zero, 0x1
    bne $a0, $v0, .L801B2F80
     nop
    lui $a0, %hi(death_actor)
    lw $a0, %lo(death_actor)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D03)
    addiu $at, $at, %lo(D_80151D03)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x14
    beq $v1, $v0, .L801B2F80
     nop
    lui $a0, %hi(RunDeathSmoke)
    addiu $a0, $a0, %lo(RunDeathSmoke)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s2, $v0, $s0
    addu $a0, $s1, $zero
    sll $v1, $s1, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $s0, $v0, 2
    lui $at, %hi(D_80151D15)
    addiu $at, $at, %lo(D_80151D15)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s2, 0x4
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    addiu $s3, $v0, 0xE0
    slti $v0, $s3, 0x76D
    bne $v0, $zero, .L801B2F60
     nop
    ori $s3, $zero, 0x76C
.L801B2F60:
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    sh $s3, 0x10($s2)
    sh $zero, 0x12($s2)
    j .L801B30CC
     sh $zero, 0x18($s2)
.L801B2F80:
    lui $a0, %hi(RunDeathSmoke)
    addiu $a0, $a0, %lo(RunDeathSmoke)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $a0, %hi(death_actor)
    lw $a0, %lo(death_actor)($a0)
    addu $s2, $v0, $v1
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
     addiu $a2, $s2, 0x4
    lui $a0, %hi(death_actor)
    lw $a0, %lo(death_actor)($a0)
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
    lh $v0, 0x0($at)
    nop
    addiu $s3, $v0, 0x1C0
    slti $v0, $s3, 0x76D
    bne $v0, $zero, .L801B302C
     nop
    ori $s3, $zero, 0x76C
.L801B302C:
    lui $s1, %hi(death_targets_middle)
    addiu $s1, $s1, %lo(death_targets_middle)
    addu $a1, $s1, $zero
    lui $a0, %hi(death_targets)
    lw $a0, %lo(death_targets)($a0)
    ori $v0, $zero, 0x1
    sh $s3, 0x10($s2)
    sh $zero, 0x12($s2)
    jal GetTargetsCentre
     sh $v0, 0x18($s2)
    lui $s0, %hi(death_way)
    addiu $s0, $s0, %lo(death_way)
    lh $v0, 0x0($s1)
    lh $v1, 0x4($s2)
    addu $a0, $s0, $zero
    lui $at, %hi(D_801D6D04)
    sw $zero, %lo(D_801D6D04)($at)
    subu $v0, $v0, $v1
    sw $v0, 0x0($s0)
    lui $v0, %hi(D_801D6D14)
    lh $v0, %lo(D_801D6D14)($v0)
    lh $v1, 0x8($s2)
    nop
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D6D08)
    sw $v0, %lo(D_801D6D08)($at)
    jal func_80039EC4
     addu $a1, $s0, $zero
    lui $a0, %hi(death_straight_way)
    addiu $a0, $a0, %lo(death_straight_way)
    addu $a1, $s0, $zero
    jal AngleBetweenVectors
     addiu $a2, $sp, 0x40
    addu $v1, $v0, $zero
    sh $v1, 0xC($s2)
    lw $v0, 0x44($sp)
    nop
    bgez $v0, .L801B30D4
     addiu $a0, $sp, 0x10
    subu $v0, $zero, $v1
.L801B30CC:
    sh $v0, 0xC($s2)
    addiu $a0, $sp, 0x10
.L801B30D4:
    addiu $s0, $sp, 0x20
    sh $zero, 0x10($sp)
    lhu $v0, 0xC($s2)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x18
    addu $a2, $a1, $zero
    subu $v0, $zero, $s3
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    jal ApplyMatrixSV
     sh $v0, 0x1C($sp)
    lhu $v0, 0x4($s2)
    lhu $v1, 0x18($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s2)
    lhu $v0, 0x6($s2)
    lhu $v1, 0x1A($sp)
    addiu $v0, $v0, 0x12C
    addu $v0, $v0, $v1
    sh $v0, 0x6($s2)
    lhu $v0, 0x8($s2)
    lhu $v1, 0x1C($sp)
    lh $a0, 0x6($s2)
    addu $v0, $v0, $v1
    blez $a0, .L801B3154
     sh $v0, 0x8($s2)
    sh $zero, 0x6($s2)
.L801B3154:
    lui $a1, %hi(death_reaper_place)
    addiu $a1, $a1, %lo(death_reaper_place)
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x3($a1)
    swr $v0, 0x0($a1)
    swl $v1, 0x7($a1)
    swr $v1, 0x4($a1)
    jal GetSoundPan
     addiu $a0, $s2, 0x4
    ori $a0, $zero, 0x28
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1A5
    lw $ra, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_death 801B31B4 StartDeathOnTargets
# WHAT IT DOES: Starts the magic Death.
# HOW: Starts the task that changes the packet buffers, loads the textures and lets a task find the reaper's place in the next frame.
# Entry: the targets as bits, the actor that casts it. Exit: nothing.
.section .text.StartDeathOnTargets, "ax", @progbits
.globl StartDeathOnTargets
StartDeathOnTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(DeathPacketBufferTask)
    addiu $a0, $a0, %lo(DeathPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(death_textures)
    addiu $a0, $a0, %lo(death_textures)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(death_buffer_task)
    sw $v0, %lo(death_buffer_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(PlaceDeathReaper)
    addiu $a0, $a0, %lo(PlaceDeathReaper)
    jal StartEffectTask
     nop
    lui $at, %hi(death_targets)
    sw $s0, %lo(death_targets)($at)
    lui $at, %hi(death_actor)
    sw $s1, %lo(death_actor)($at)
    lui $at, %hi(death_next_puff)
    sw $zero, %lo(death_next_puff)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
