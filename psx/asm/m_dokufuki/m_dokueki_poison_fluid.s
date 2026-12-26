# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_dokufuki 801B031C RunPoisonBreathJet
# WHAT IT DOES: Lets the jet give one puff in each frame.
# HOW: The puff's step points to the target; it swings to the side with a sine wave while the jet lasts. Later puffs start with a later picture.
#      Ends after 32 frames.
# Entry: nothing; the running task holds the place, the way as an angle (valueC) and the speed (valueD). Exit: one task more.
.section .text.RunPoisonBreathJet, "ax", @progbits
.globl RunPoisonBreathJet
RunPoisonBreathJet:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x50
    sw $s0, 0x40($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0438
     addu $s1, $v0, $s0
    lui $a0, %hi(DrawPoisonBreathPuff)
    addiu $a0, $a0, %lo(DrawPoisonBreathPuff)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s1)
    addu $s2, $v0, $s0
    sh $v1, 0x4($s2)
    lhu $v0, 0x6($s1)
    nop
    sh $v0, 0x6($s2)
    lhu $v0, 0x8($s1)
    nop
    sh $v0, 0x8($s2)
    lhu $v0, 0x2($s1)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    sh $v0, 0x1A($s2)
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    lhu $v0, 0x18($s1)
    sh $zero, 0x10($sp)
    sh $v0, 0x1C($sp)
    lh $v0, 0x2($s1)
    nop
    sll $a0, $v0, 4
    addu $a0, $a0, $v0
    jal rsin
     sll $a0, $a0, 3
    subu $v0, $zero, $v0
    bgez $v0, .L801B03DC
     addiu $a0, $sp, 0x10
    addiu $v0, $v0, 0xF
.L801B03DC:
    addiu $s0, $sp, 0x20
    addu $a1, $s0, $zero
    sra $v0, $v0, 4
    sh $v0, 0x12($sp)
    ori $v0, $zero, 0x200
    jal RotMatrixZYX
     sh $v0, 0x14($sp)
    lh $a0, 0x14($s1)
    jal RotMatrixY
     addu $a1, $s0, $zero
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x18
    jal ApplyMatrixSV
     addiu $a2, $s2, 0xC
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x20
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0438
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0438:
    lw $ra, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_dokufuki 801B0454 RunPoisonBreath
# WHAT IT DOES: Runs the attack on one target.
# HOW: The jet starts in frame 0, its speed so that a puff is at the target in 24 frames. From 41 to 47 two clouds start in each frame, one on a
#      circle round the target's middle and one at a chance place. The hit and its sound come in 50; the task ends in 60.
# Entry: nothing; the running task holds the source (place), the target's middle (step) and the target. Exit: nothing.
.section .text.RunPoisonBreath, "ax", @progbits
.globl RunPoisonBreath
RunPoisonBreath:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x60
    sw $s5, 0x54($sp)
    lui $s5, %hi(effect_tasks)
    addiu $s5, $s5, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B07D0
     addu $s4, $v0, $s5
    lh $v0, 0x2($s4)
    nop
    bne $v0, $zero, .L801B0574
     nop
    lui $a0, %hi(RunPoisonBreathJet)
    addiu $a0, $a0, %lo(RunPoisonBreathJet)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s3, $v0, $s5
    lh $v1, 0xC($s4)
    lh $a0, 0x4($s4)
    lh $v0, 0x10($s4)
    lh $a1, 0x8($s4)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    sh $v0, 0x14($s3)
    lhu $v0, 0x4($s4)
    nop
    sh $v0, 0x4($s3)
    lhu $v0, 0x6($s4)
    nop
    sh $v0, 0x6($s3)
    lhu $v0, 0x8($s4)
    nop
    sh $v0, 0x8($s3)
    lhu $v1, 0xC($s4)
    lhu $v0, 0x4($s3)
    nop
    subu $v1, $v1, $v0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x18($sp)
    lhu $v1, 0x10($s4)
    lhu $v0, 0x8($s3)
    nop
    subu $v1, $v1, $v0
    mflo $a1
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x1C($sp)
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 2
    subu $v1, $v1, $v0
    sh $v1, 0x18($s3)
.L801B0574:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x32
    bne $v1, $v0, .L801B05BC
     nop
    lh $a0, 0x1C($s4)
    jal ShowTargetHit
     nop
    ori $v0, $zero, 0x29
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x95
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
.L801B05BC:
    lhu $s0, 0x2($s4)
    nop
    addiu $v0, $s0, -0x29
    sltiu $v0, $v0, 0x7
    beq $v0, $zero, .L801B07AC
     sll $s0, $s0, 16
    lui $s2, %hi(DrawPoisonBreathCloud)
    addiu $s2, $s2, %lo(DrawPoisonBreathCloud)
    addu $a0, $s2, $zero
    sra $s0, $s0, 7
    jal StartEffectTask
     addiu $s0, $s0, -0x5400
    sll $v0, $v0, 5
    addu $s3, $v0, $s5
    addiu $a2, $s3, 0x4
    lh $a0, 0x1C($s4)
    lui $s1, 0x1B4E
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
     ori $s1, $s1, 0x81B5
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rcos
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 5
    lhu $v0, 0x4($s3)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    jal rsin
     sh $v0, 0x4($s3)
    addu $a0, $s2, $zero
    ori $v1, $zero, 0x1
    sh $v1, 0x1A($s3)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 5
    lhu $v0, 0x6($s3)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    jal StartEffectTask
     sh $v0, 0x6($s3)
    sll $v0, $v0, 5
    lh $a0, 0x1C($s4)
    addu $s3, $v0, $s5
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
     addiu $a2, $s3, 0x4
    jal func_80042DA8
     nop
    mult $v0, $s1
    lhu $a1, 0x4($s3)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x12C
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x4($s3)
    mult $v0, $s1
    lhu $a1, 0x6($s3)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x12C
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x6($s3)
    mult $v0, $s1
    lhu $a1, 0x8($s3)
    sra $a0, $v0, 31
    sh $zero, 0x1A($s3)
    addiu $a1, $a1, -0x12C
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    sh $a1, 0x8($s3)
.L801B07AC:
    lhu $v0, 0x2($s4)
    ori $v1, $zero, 0x3C
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B07D0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B07D0:
    lw $ra, 0x58($sp)
    lw $s5, 0x54($sp)
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop
