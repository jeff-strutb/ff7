# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_sflea 801B0F7C RunShadowFlareOrbs
# WHAT IT DOES: Runs the orbs of the attack, its flash, its sounds and the hit.
# HOW: One orb in each of the first 18 frames flies to the target, by a table of angles. Sparks appear round the target in frames 25 to 36.
#      From frame 46 on eight orbs in each frame fly off, four by the table and four at random. The target is told of the hit in frame 65.
# Entry: the running task: the target's place, its size, and in step.vx the next line of the table. Exit: the flash's level.
.section .text.RunShadowFlareOrbs, "ax", @progbits
.globl RunShadowFlareOrbs
RunShadowFlareOrbs:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x60
    sw $ra, 0x5C($sp)
    sw $s6, 0x58($sp)
    sw $s5, 0x54($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    bne $v0, $zero, .L801B179C
     sw $s0, 0x40($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s3, $v0, $s0
    lh $v0, 0xC($s3)
    nop
    slti $v0, $v0, 0x12
    beq $v0, $zero, .L801B114C
     nop
    lui $a0, %hi(DrawShadowFlareOrb)
    addiu $a0, $a0, %lo(DrawShadowFlareOrb)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lh $v1, 0xC($s3)
    addu $s4, $v0, $s0
    sll $v1, $v1, 1
    lui $at, %hi(shadow_flare_orb_angles)
    addiu $at, $at, %lo(shadow_flare_orb_angles)
    addu $at, $at, $v1
    lhu $v1, 0x0($at)
    addiu $a0, $sp, 0x10
    sh $v1, 0x10($sp)
    lh $v0, 0xC($s3)
    addiu $s0, $sp, 0x20
    sll $v0, $v0, 1
    lui $at, %hi(shadow_flare_orb_second_angles)
    addiu $at, $at, %lo(shadow_flare_orb_second_angles)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x18
    addu $a2, $a1, $zero
    ori $v0, $zero, 0x1450
    sh $v0, 0x18($sp)
    sh $zero, 0x1A($sp)
    jal ApplyMatrixSV
     sh $zero, 0x1C($sp)
    lhu $v0, 0x18($sp)
    lhu $v1, 0x4($s3)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x18($sp)
    lhu $v0, 0x1A($sp)
    lhu $v1, 0x6($s3)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x1A($sp)
    lhu $v0, 0x1C($sp)
    lhu $v1, 0x8($s3)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x1C($sp)
    lwl $v0, 0x1B($sp)
    lwr $v0, 0x18($sp)
    lwl $v1, 0x1F($sp)
    lwr $v1, 0x1C($sp)
    swl $v0, 0x7($s4)
    swr $v0, 0x4($s4)
    swl $v1, 0xB($s4)
    swr $v1, 0x8($s4)
    lh $v1, 0x4($s3)
    lh $v0, 0x18($sp)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B10D4
     nop
    addiu $v0, $v0, 0x7
.L801B10D4:
    sra $v0, $v0, 3
    sh $v0, 0xC($s4)
    lh $v1, 0x6($s3)
    lh $v0, 0x1A($sp)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B10F8
     nop
    addiu $v0, $v0, 0x7
.L801B10F8:
    sra $v0, $v0, 3
    sh $v0, 0xE($s4)
    lh $v1, 0x8($s3)
    lh $v0, 0x1C($sp)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B111C
     nop
    addiu $v0, $v0, 0x7
.L801B111C:
    sra $v0, $v0, 3
    sh $v0, 0x10($s4)
    lhu $v0, 0x14($s3)
    sh $zero, 0x18($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 18
    subu $v0, $zero, $v0
    sh $v0, 0x14($s4)
    lhu $v0, 0xC($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0xC($s3)
.L801B114C:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, -0x19
    sltiu $v0, $v0, 0xC
    beq $v0, $zero, .L801B1268
     nop
    ori $s1, $zero, 0xA28
    ori $s2, $zero, 0x514
    addu $s5, $zero, $zero
.L801B1170:
    lui $a0, %hi(DrawShadowFlareFlicker)
    addiu $a0, $a0, %lo(DrawShadowFlareFlicker)
    jal StartEffectTask
     addiu $s5, $s5, 0x1
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $s0, $v0
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B11A4
     nop
    break 7
.L801B11A4:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B11BC
     lui $at, 0x8000
    bne $v0, $at, .L801B11BC
     nop
    break 6
.L801B11BC:
    mfhi $v1
    lhu $v0, 0x4($s3)
    nop
    addu $v0, $v0, $v1
    subu $v0, $v0, $s2
    jal func_80042DA8
     sh $v0, 0x4($s0)
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B11E8
     nop
    break 7
.L801B11E8:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B1200
     lui $at, 0x8000
    bne $v0, $at, .L801B1200
     nop
    break 6
.L801B1200:
    mfhi $v1
    lhu $v0, 0x6($s3)
    nop
    addu $v0, $v0, $v1
    subu $v0, $v0, $s2
    jal func_80042DA8
     sh $v0, 0x6($s0)
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B122C
     nop
    break 7
.L801B122C:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B1244
     lui $at, 0x8000
    bne $v0, $at, .L801B1244
     nop
    break 6
.L801B1244:
    mfhi $v1
    lhu $v0, 0x8($s3)
    nop
    addu $v0, $v0, $v1
    subu $v0, $v0, $s2
    sh $v0, 0x8($s0)
    slti $v0, $s5, 0x2
    bne $v0, $zero, .L801B1170
     nop
.L801B1268:
    lh $v0, 0xC($s3)
    nop
    slti $v0, $v0, 0x3E
    beq $v0, $zero, .L801B1620
     nop
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x2E
    bne $v0, $zero, .L801B1620
     addiu $s1, $sp, 0x20
    addu $s5, $zero, $zero
    lui $s0, 0x30C3
    ori $s0, $s0, 0xC31
.L801B129C:
    lh $v0, 0xC($s3)
    lui $a0, %hi(DrawShadowFlareOrb)
    addiu $a0, $a0, %lo(DrawShadowFlareOrb)
    jal StartEffectTask
     addiu $s2, $v0, -0x12
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s4, $v0, $v1
    sll $v1, $s2, 1
    lui $at, %hi(shadow_flare_orb_angles)
    addiu $at, $at, %lo(shadow_flare_orb_angles)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    addiu $a0, $sp, 0x10
    sh $v0, 0x10($sp)
    lui $at, %hi(shadow_flare_orb_second_angles)
    addiu $at, $at, %lo(shadow_flare_orb_second_angles)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    addu $a1, $s1, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    addu $a0, $s1, $zero
    addiu $a1, $sp, 0x18
    addu $a2, $a1, $zero
    ori $v0, $zero, 0x1450
    sh $v0, 0x18($sp)
    sh $zero, 0x1A($sp)
    jal ApplyMatrixSV
     sh $zero, 0x1C($sp)
    lhu $v0, 0x18($sp)
    lhu $v1, 0x4($s3)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x18($sp)
    lhu $v0, 0x1A($sp)
    lhu $v1, 0x6($s3)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x1A($sp)
    lhu $v0, 0x1C($sp)
    lhu $v1, 0x8($s3)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x1C($sp)
    lwl $v0, 0x7($s3)
    lwr $v0, 0x4($s3)
    lwl $v1, 0xB($s3)
    lwr $v1, 0x8($s3)
    swl $v0, 0x7($s4)
    swr $v0, 0x4($s4)
    swl $v1, 0xB($s4)
    swr $v1, 0x8($s4)
    lh $v1, 0x18($sp)
    lh $v0, 0x4($s3)
    nop
    subu $v1, $v1, $v0
    mult $v1, $s0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0xC($s4)
    lh $v1, 0x1A($sp)
    lh $v0, 0x6($s3)
    nop
    subu $v1, $v1, $v0
    mult $v1, $s0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0xE($s4)
    lh $v1, 0x1C($sp)
    lh $v0, 0x8($s3)
    nop
    subu $v1, $v1, $v0
    mult $v1, $s0
    sh $zero, 0x14($s4)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x10($s4)
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    mult $v0, $v1
    ori $v1, $zero, 0x1
    sra $a0, $v0, 31
    sh $v1, 0x18($s4)
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 12
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 10
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0x400
    sh $v0, 0x16($s4)
    lhu $v0, 0xC($s3)
    addiu $s5, $s5, 0x1
    addiu $v0, $v0, 0x1
    sh $v0, 0xC($s3)
    slti $v0, $s5, 0x4
    bne $v0, $zero, .L801B129C
     addu $s6, $s1, $zero
    addu $s5, $zero, $zero
    lui $s0, 0x30C3
    ori $s0, $s0, 0xC31
.L801B1460:
    lui $a0, %hi(DrawShadowFlareOrb)
    addiu $a0, $a0, %lo(DrawShadowFlareOrb)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s4, $v0, $v1
    addu $v1, $v0, $zero
    bgez $v1, .L801B1494
     nop
    addiu $v0, $v1, 0xFFF
.L801B1494:
    sra $s1, $v0, 12
    sll $v0, $s1, 12
    jal func_80042DA8
     subu $s1, $v1, $v0
    addu $a0, $v0, $zero
    bgez $a0, .L801B14B4
     addu $a1, $s6, $zero
    addiu $v0, $a0, 0xFFF
.L801B14B4:
    sra $s2, $v0, 12
    sll $v0, $s2, 12
    subu $s2, $a0, $v0
    addiu $a0, $sp, 0x10
    sh $s1, 0x10($sp)
    sh $s2, 0x12($sp)
    jal RotMatrix
     sh $zero, 0x14($sp)
    addu $a0, $s6, $zero
    addiu $a1, $sp, 0x18
    addu $a2, $a1, $zero
    ori $v0, $zero, 0x1450
    sh $v0, 0x18($sp)
    sh $zero, 0x1A($sp)
    jal ApplyMatrixSV
     sh $zero, 0x1C($sp)
    lhu $v0, 0x18($sp)
    lhu $v1, 0x4($s3)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x18($sp)
    lhu $v0, 0x1A($sp)
    lhu $v1, 0x6($s3)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x1A($sp)
    lhu $v0, 0x1C($sp)
    lhu $v1, 0x8($s3)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x1C($sp)
    lwl $v0, 0x7($s3)
    lwr $v0, 0x4($s3)
    lwl $v1, 0xB($s3)
    lwr $v1, 0x8($s3)
    swl $v0, 0x7($s4)
    swr $v0, 0x4($s4)
    swl $v1, 0xB($s4)
    swr $v1, 0x8($s4)
    lh $v1, 0x18($sp)
    lh $v0, 0x4($s3)
    nop
    subu $v1, $v1, $v0
    mult $v1, $s0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0xC($s4)
    lh $v1, 0x1A($sp)
    lh $v0, 0x6($s3)
    nop
    subu $v1, $v1, $v0
    mult $v1, $s0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0xE($s4)
    lh $v1, 0x1C($sp)
    lh $v0, 0x8($s3)
    nop
    subu $v1, $v1, $v0
    mult $v1, $s0
    sh $zero, 0x14($s4)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x10($s4)
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    mult $v0, $v1
    addiu $s5, $s5, 0x1
    ori $v1, $zero, 0x1
    sra $a0, $v0, 31
    sh $v1, 0x18($s4)
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 12
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 10
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0x400
    sh $v0, 0x16($s4)
    slti $v0, $s5, 0x4
    bne $v0, $zero, .L801B1460
     nop
.L801B1620:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x18
    bne $v1, $v0, .L801B1648
     ori $v0, $zero, 0x2D
    jal GetSoundPan
     addiu $a0, $s3, 0x4
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    j .L801B1664
     ori $a2, $zero, 0x175
.L801B1648:
    bne $v1, $v0, .L801B166C
     nop
    jal GetSoundPan
     addiu $a0, $s3, 0x4
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    ori $a2, $zero, 0x176
.L801B1664:
    jal PlayEffectSound
     nop
.L801B166C:
    lh $a0, 0x2($s3)
    nop
    slti $v0, $a0, 0xA
    beq $v0, $zero, .L801B16C8
     ori $v0, $zero, 0xFF
    lui $at, %hi(D_801EBD5E)
    sb $v0, %lo(D_801EBD5E)($at)
    lui $at, %hi(D_801EBD5D)
    sb $v0, %lo(D_801EBD5D)($at)
    lui $at, %hi(shadow_flare_flash)
    sb $v0, %lo(shadow_flare_flash)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_801EBD5F)
    sb $v0, %lo(D_801EBD5F)($at)
    lh $a0, 0x2($s3)
    nop
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    j .L801B1710
     addu $s0, $v0, $a0
.L801B16C8:
    slti $v0, $a0, 0x47
    bne $v0, $zero, .L801B1710
     ori $s0, $zero, 0x1000
    addiu $a0, $a0, -0x47
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v1, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 1
    ori $v1, $zero, 0x1000
    subu $v1, $v1, $v0
    addu $s0, $v1, $zero
    sll $v1, $v1, 16
    bgez $v1, .L801B1710
     nop
    addu $s0, $zero, $zero
.L801B1710:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x41
    bne $v1, $v0, .L801B1764
     nop
    lui $v0, %hi(barrier_targets)
    lh $v0, %lo(barrier_targets)($v0)
    lui $v1, %hi(shadow_flare_target)
    lw $v1, %lo(shadow_flare_target)($v1)
    nop
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B1748
     ori $a0, $zero, 0x9
    ori $a0, $zero, 0x6
.L801B1748:
    jal NewEffectMessage
     nop
    addu $v1, $v0, $zero
    lui $v0, %hi(shadow_flare_target)
    lhu $v0, %lo(shadow_flare_target)($v0)
    nop
    sh $v0, 0x0($v1)
.L801B1764:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x4D
    bne $v0, $zero, .L801B1784
     addiu $v0, $zero, -0x1
    lui $at, %hi(D_801EBD5F)
    sb $zero, %lo(D_801EBD5F)($at)
    sh $v0, 0x0($s3)
.L801B1784:
    lui $at, %hi(D_801EBD60)
    sh $s0, %lo(D_801EBD60)($at)
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B179C:
    lw $ra, 0x5C($sp)
    lw $s6, 0x58($sp)
    lw $s5, 0x54($sp)
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_sflea 801B17C8 SetUpShadowFlare
# WHAT IT DOES: Starts the orbs and the blast at the target, with the sound.
# HOW: The blast's size is the target's radius and 512, at most 1900, and its place that far above the ground.
# Entry: the running task, which ends. Exit: nothing.
.section .text.SetUpShadowFlare, "ax", @progbits
.globl SetUpShadowFlare
SetUpShadowFlare:
    addiu $sp, $sp, -0x20
    lui $a0, %hi(RunShadowFlareOrbs)
    addiu $a0, $a0, %lo(RunShadowFlareOrbs)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartEffectTask
     nop
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s0, $v0, $s1
    lui $a0, %hi(shadow_flare_target)
    lw $a0, %lo(shadow_flare_target)($a0)
    addiu $s2, $s0, 0x4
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
     addu $a2, $s2, $zero
    lui $a0, %hi(shadow_flare_target)
    lw $a0, %lo(shadow_flare_target)($a0)
    sh $zero, 0xC($s0)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x200
    sh $v0, 0x14($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x76D
    bne $v0, $zero, .L801B18B8
     ori $v0, $zero, 0x76C
    sh $v0, 0x14($s0)
.L801B18B8:
    lhu $v0, 0x14($s0)
    lui $a0, %hi(StartShadowFlareBlast)
    addiu $a0, $a0, %lo(StartShadowFlareBlast)
    subu $v0, $zero, $v0
    jal StartEffectTask
     sh $v0, 0x6($s0)
    sll $v0, $v0, 5
    addu $v0, $v0, $s1
    lwl $v1, 0x7($s0)
    lwr $v1, 0x4($s0)
    lwl $a0, 0xB($s0)
    lwr $a0, 0x8($s0)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
    lhu $v1, 0x14($s0)
    addu $a0, $s2, $zero
    sll $v1, $v1, 1
    jal GetSoundPan
     sh $v1, 0x14($v0)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x174
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_sflea 801B1938 RunShadowFlareScene
# WHAT IT DOES: Runs the stage of the attack: all actors and the stage go dark, and come back at the end.
# HOW: Keeps the actors' fade colours, sets them to black, fades in 8 frames and back from frame 85 on. While the flash runs its colour stands
#      behind the actors in place of the stage.
# Entry: the running task. Exit: nothing.
.section .text.RunShadowFlareScene, "ax", @progbits
.globl RunShadowFlareScene
RunShadowFlareScene:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    lui $s0, %hi(D_801EBD5F)
    addiu $s0, $s0, %lo(D_801EBD5F)
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    lbu $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L801B19C8
     nop
    lui $a0, %hi(shadow_flare_flash)
    lbu $a0, %lo(shadow_flare_flash)($a0)
    lui $a1, %hi(D_801EBD5D)
    lbu $a1, %lo(D_801EBD5D)($a1)
    lui $a2, %hi(D_801EBD5E)
    lbu $a2, %lo(D_801EBD5E)($a2)
    jal SetFarColor
     nop
    addiu $a0, $sp, 0x10
    lui $a1, %hi(D_801EBD60)
    lh $a1, %lo(D_801EBD60)($a1)
    addu $a2, $a0, $zero
    sb $zero, 0x12($sp)
    sb $zero, 0x11($sp)
    jal DpqColor
     sb $zero, 0x10($sp)
    lbu $a0, 0x10($sp)
    lbu $a1, 0x11($sp)
    lbu $a2, 0x12($sp)
    ori $v0, $zero, 0x1
    jal FillShadowFlareBackground
     sb $v0, 0x0($s0)
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    j .L801B19D8
     ori $v0, $v0, 0x7
.L801B19C8:
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    nop
    andi $v0, $v0, 0xF8
.L801B19D8:
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1D24
     nop
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B1B10
     addu $v1, $zero, $zero
    addu $t1, $zero, $zero
    lui $v0, %hi(battleModels)
    addiu $v0, $v0, %lo(battleModels)
    addiu $t0, $v0, 0x28
    addu $a1, $v0, $zero
    addiu $a3, $v0, 0x14
    addiu $a2, $a1, 0x25
    addu $a0, $zero, $zero
.L801B1A3C:
    lhu $v0, 0x0($a3)
    nop
    lui $at, %hi(shadow_flare_saved_colours)
    addiu $at, $at, %lo(shadow_flare_saved_colours)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_80151908)
    addiu $at, $at, %lo(D_80151908)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(D_801EBD66)
    addiu $at, $at, %lo(D_801EBD66)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lbu $v0, 0x0($t0)
    nop
    lui $at, %hi(D_801EBD68)
    addiu $at, $at, %lo(D_801EBD68)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $at, %hi(D_8015190D)
    addiu $at, $at, %lo(D_8015190D)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    addiu $t1, $t1, 0x1
    lui $at, %hi(D_801EBD69)
    addiu $at, $at, %lo(D_801EBD69)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $at, %hi(D_8015190E)
    addiu $at, $at, %lo(D_8015190E)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    addiu $a0, $a0, 0xB9C
    lui $at, %hi(D_801EBD6A)
    addiu $at, $at, %lo(D_801EBD6A)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lbu $v0, 0x0($a2)
    addiu $v1, $v1, 0x8
    ori $v0, $v0, 0x1
    sb $v0, 0x0($a2)
    sh $zero, 0x0($a3)
    sb $zero, 0x2A($a1)
    sb $zero, 0x29($a1)
    sb $zero, 0x0($t0)
    addiu $t0, $t0, 0xB9C
    addiu $a1, $a1, 0xB9C
    addiu $a3, $a3, 0xB9C
    slti $v0, $t1, 0xA
    bne $v0, $zero, .L801B1A3C
     addiu $a2, $a2, 0xB9C
.L801B1B10:
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B1B4C
     sll $v0, $v1, 9
    ori $a0, $zero, 0x687C
.L801B1B28:
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    addiu $a0, $a0, -0xB9C
    bltz $a0, .L801B1B8C
     nop
    j .L801B1B28
     nop
.L801B1B4C:
    slti $v0, $v1, 0x55
    bne $v0, $zero, .L801B1B8C
     addiu $v0, $v1, -0x55
    sll $v0, $v0, 9
    ori $v1, $zero, 0x1000
    subu $v0, $v1, $v0
    bgez $v0, .L801B1B70
     ori $a0, $zero, 0x687C
    addu $v0, $zero, $zero
.L801B1B70:
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    addiu $a0, $a0, -0xB9C
    bgez $a0, .L801B1B70
     nop
.L801B1B8C:
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B1BB8
     sll $v0, $v1, 25
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1001
    bne $v0, $zero, .L801B1BEC
     sll $s0, $v1, 9
    j .L801B1BEC
     ori $s0, $zero, 0x1000
.L801B1BB8:
    slti $v0, $v1, 0x55
    bne $v0, $zero, .L801B1BE8
     ori $s0, $zero, 0x1000
    addiu $v1, $v1, -0x55
    sll $v1, $v1, 9
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $v1
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    bgez $v0, .L801B1BE8
     nop
    addu $s0, $zero, $zero
.L801B1BE8:
    lh $v1, 0x2($s1)
.L801B1BEC:
    ori $v0, $zero, 0x8
    bne $v1, $v0, .L801B1C08
     nop
    lui $a0, %hi(SetUpShadowFlare)
    addiu $a0, $a0, %lo(SetUpShadowFlare)
    jal StartEffectTask
     nop
.L801B1C08:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x5D
    bne $v0, $zero, .L801B1D0C
     nop
    addu $t1, $zero, $zero
    addu $a0, $zero, $zero
    lui $a1, %hi(D_80151909)
    addiu $a1, $a1, %lo(D_80151909)
    addu $v1, $zero, $zero
.L801B1C30:
    lbu $v0, 0x0($a1)
    nop
    andi $v0, $v0, 0xFE
    sb $v0, 0x0($a1)
    lui $at, %hi(shadow_flare_saved_colours)
    addiu $at, $at, %lo(shadow_flare_saved_colours)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801EBD66)
    addiu $at, $at, %lo(D_801EBD66)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(D_80151908)
    addiu $at, $at, %lo(D_80151908)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $at, %hi(D_801EBD68)
    addiu $at, $at, %lo(D_801EBD68)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    addiu $t1, $t1, 0x1
    lui $at, %hi(D_8015190C)
    addiu $at, $at, %lo(D_8015190C)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $at, %hi(D_801EBD69)
    addiu $at, $at, %lo(D_801EBD69)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    addiu $a1, $a1, 0xB9C
    lui $at, %hi(D_8015190D)
    addiu $at, $at, %lo(D_8015190D)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $at, %hi(D_801EBD6A)
    addiu $at, $at, %lo(D_801EBD6A)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    addiu $a0, $a0, 0x8
    lui $at, %hi(D_8015190E)
    addiu $at, $at, %lo(D_8015190E)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    slti $v0, $t1, 0xA
    bne $v0, $zero, .L801B1C30
     addiu $v1, $v1, 0xB9C
    addu $s0, $zero, $zero
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1D0C:
    lui $at, %hi(stage_fade_level)
    sh $s0, %lo(stage_fade_level)($at)
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B1D24:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_sflea 801B1D3C BeginShadowFlare
# WHAT IT DOES: Starts Shadow Flare on the first of the targets.
# HOW: Starts the task that changes the packet buffers, loads the textures, finds the lowest target and starts the stage's task.
# Entry: a bit for each target. Exit: nothing.
.section .text.BeginShadowFlare, "ax", @progbits
.globl BeginShadowFlare
BeginShadowFlare:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(ShadowFlarePacketBufferTask)
    addiu $a0, $a0, %lo(ShadowFlarePacketBufferTask)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $a0, %hi(shadow_flare_textures)
    addiu $a0, $a0, %lo(shadow_flare_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(shadow_flare_buffer_task)
    sw $v0, %lo(shadow_flare_buffer_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $v1, $zero, $zero
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    srav $v0, $s0, $v1
.L801B1D9C:
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B1DBC
     nop
    addiu $a0, $a0, 0x1
    bne $a0, $a1, .L801B1DBC
     nop
    lui $at, %hi(shadow_flare_target)
    sw $v1, %lo(shadow_flare_target)($at)
.L801B1DBC:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B1D9C
     srav $v0, $s0, $v1
    lui $a0, %hi(RunShadowFlareScene)
    addiu $a0, $a0, %lo(RunShadowFlareScene)
    jal StartEffectTask
     nop
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lui $at, %hi(D_801EBD5F)
    sb $zero, %lo(D_801EBD5F)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
