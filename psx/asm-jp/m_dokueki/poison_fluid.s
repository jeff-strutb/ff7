# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_dokueki 801B008C DrawPoisonFluidSplash
# WHAT IT DOES: Draws one splash on the target.
# HOW: stepD tells which animated sprite it is; a fifth one would be darker. Ends with the sprite's last picture.
# Entry: nothing; the running task holds the place and the sprite. Exit: the packet pointer moves on.
.section .text.DrawPoisonFluidSplash, "ax", @progbits
.globl DrawPoisonFluidSplash
DrawPoisonFluidSplash:
    addiu $sp, $sp, -0x28
    ori $a1, $zero, 0x2000
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lhu $v0, 0x2($s0)
    lui $t0, %hi(D_801C0D1C)
    addiu $t0, $t0, %lo(D_801C0D1C)
    sh $v0, 0x0($t0)
    lh $v1, 0x1A($s0)
    ori $v0, $zero, 0x4
    bne $v1, $v0, .L801B00E8
     ori $a1, $zero, 0x60
    ori $a1, $zero, 0x40
.L801B00E8:
    addiu $a0, $t0, -0x8
    ori $a2, $zero, 0xC
    lui $at, %hi(D_801C0D1A)
    sb $a1, %lo(D_801C0D1A)($at)
    lui $at, %hi(D_801C0D19)
    sb $a1, %lo(D_801C0D19)($at)
    lui $at, %hi(D_801C0D18)
    sb $a1, %lo(D_801C0D18)($at)
    lh $v0, 0x1A($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(poison_fluid_packet_pointer)
    lw $a3, %lo(poison_fluid_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(poison_fluid_splash_animations)
    addiu $at, $at, %lo(poison_fluid_splash_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, -0x8($t0)
    lui $at, %hi(poison_fluid_packet_pointer)
    sw $v0, %lo(poison_fluid_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(poison_fluid_splash_animations)
    addiu $s1, $s1, %lo(poison_fluid_splash_animations)
    bne $v0, $zero, .L801B0190
     nop
    lhu $v0, 0x2($s0)
    lh $v1, 0x1A($s0)
    addiu $v0, $v0, 0x1
    sll $v1, $v1, 2
    addu $v1, $v1, $s1
    sh $v0, 0x2($s0)
    lw $v1, 0x0($v1)
    sll $v0, $v0, 16
    lw $v1, 0x4($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0190
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0190:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_dokueki 801B01A8 DrawPoisonFluidDrop
# WHAT IT DOES: Draws one drop of the jet and moves it on.
# HOW: stepD holds which picture of the sprite it is. Ends after two frames for each picture.
# Entry: nothing; the running task holds the place, the step and the picture. Exit: the packet pointer moves on.
.section .text.DrawPoisonFluidDrop, "ax", @progbits
.globl DrawPoisonFluidDrop
DrawPoisonFluidDrop:
    addiu $sp, $sp, -0x28
    ori $a1, $zero, 0x1800
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    addiu $a0, $s0, 0x4
    lh $v1, 0x18($s0)
    ori $v0, $zero, 0x4000
    sw $v0, 0x18($sp)
    sw $v0, 0x14($sp)
    jal PlaceScaledBillboard
     sw $v1, 0x10($sp)
    lui $v1, %hi(D_801C0D30)
    addiu $v1, $v1, %lo(D_801C0D30)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x1A($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(poison_fluid_packet_pointer)
    lw $a3, %lo(poison_fluid_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(poison_fluid_packet_pointer)
    sw $v0, %lo(poison_fluid_packet_pointer)($at)
    bne $v1, $zero, .L801B0290
     nop
    lhu $v0, 0x4($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x6($s0)
    lhu $a1, 0xE($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v1, 0x6($s0)
    lhu $v1, 0x8($s0)
    lhu $a0, 0x10($s0)
    sh $v0, 0x4($s0)
    lhu $v0, 0x2($s0)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sh $v1, 0x8($s0)
    lui $v1, %hi(D_801C0940)
    lw $v1, %lo(D_801C0940)($v1)
    sra $v0, $v0, 17
    bne $v0, $v1, .L801B0290
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0290:
    lw $ra, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_dokueki 801B02A4 RunPoisonFluidJet
# WHAT IT DOES: Lets the jet give one drop in each frame.
# HOW: The drop's step points to the target; it swings to the side with a sine wave while the jet lasts. Later drops start with a later picture.
#      Ends after 32 frames.
# Entry: nothing; the running task holds the place, the way as an angle (valueC) and the speed (valueD). Exit: one task more.
.section .text.RunPoisonFluidJet, "ax", @progbits
.globl RunPoisonFluidJet
RunPoisonFluidJet:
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
    bne $v1, $zero, .L801B03C0
     addu $s1, $v0, $s0
    lui $a0, %hi(DrawPoisonFluidDrop)
    addiu $a0, $a0, %lo(DrawPoisonFluidDrop)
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
    bgez $v0, .L801B0364
     addiu $a0, $sp, 0x10
    addiu $v0, $v0, 0xF
.L801B0364:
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
    bne $v0, $v1, .L801B03C0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B03C0:
    lw $ra, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_dokueki 801B03DC RunPoisonFluid
# WHAT IT DOES: Runs the attack on one target.
# HOW: The jet starts in frame 0, its speed so that a drop is at the target in 24 frames. From 41 to 47 two splashes start in each frame, one on a
#      circle round the target's middle and one at a chance place. The hit and its sound come in 50; the task ends in 60.
# Entry: nothing; the running task holds the source (place), the target's middle (step) and the target. Exit: nothing.
.section .text.RunPoisonFluid, "ax", @progbits
.globl RunPoisonFluid
RunPoisonFluid:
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
    bne $v1, $zero, .L801B0758
     addu $s4, $v0, $s5
    lh $v0, 0x2($s4)
    nop
    bne $v0, $zero, .L801B04FC
     nop
    lui $a0, %hi(RunPoisonFluidJet)
    addiu $a0, $a0, %lo(RunPoisonFluidJet)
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
.L801B04FC:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x32
    bne $v1, $v0, .L801B0544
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
.L801B0544:
    lhu $s0, 0x2($s4)
    nop
    addiu $v0, $s0, -0x29
    sltiu $v0, $v0, 0x7
    beq $v0, $zero, .L801B0734
     sll $s0, $s0, 16
    lui $s2, %hi(DrawPoisonFluidSplash)
    addiu $s2, $s2, %lo(DrawPoisonFluidSplash)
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
    jal func_80042BE0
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
    jal func_80042BE0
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
    jal func_80042BE0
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
.L801B0734:
    lhu $v0, 0x2($s4)
    ori $v1, $zero, 0x3C
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0758
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B0758:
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

# @routine m_dokueki 801B0780 StartPoisonFluidOnTarget
# WHAT IT DOES: Starts the poison at one target.
# HOW: Its task starts with one of the attacker's body parts as its place, the middle of the target's body in step, and the target's number.
# Entry: the target's number, the attacker's number. Exit: nothing.
.section .text.StartPoisonFluidOnTarget, "ax", @progbits
.globl StartPoisonFluidOnTarget
StartPoisonFluidOnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(RunPoisonFluid)
    addiu $a0, $a0, %lo(RunPoisonFluid)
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
    lui $at, %hi(D_80151D13)
    addiu $at, $at, %lo(D_80151D13)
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
    sh $s1, 0x1C($s0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_dokueki 801B0840 PlayPoisonFluid
# WHAT IT DOES: Starts the attack.
# HOW: Loads the textures, lets every target get its jet, 4 frames apart, and gives the attack's sound.
# Entry: targets, attacker. Exit: the tasks run.
.section .text.PlayPoisonFluid, "ax", @progbits
.globl PlayPoisonFluid
PlayPoisonFluid:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(poison_fluid_textures)
    addiu $a0, $a0, %lo(poison_fluid_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartPoisonFluidOnTarget)
    addiu $a3, $a3, %lo(StartPoisonFluidOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $v0, $zero, 0x28
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0xB2
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lui $a0, %hi(PoisonFluidPacketBufferTask)
    addiu $a0, $a0, %lo(PoisonFluidPacketBufferTask)
    jal StartEffectTask
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
