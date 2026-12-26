# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_dokufuki 801B006C DrawPoisonBreathCloud
# WHAT IT DOES: Draws one cloud of the poison breath.
# HOW: stepD tells which of the animated sprites it is. The first of them is smaller and is drawn with a texture page of its own when it is in
#      front of the camera; the fifth is darker. The cloud ends with its last picture.
# Entry: nothing; the running task holds the place and the sprite. Exit: the packet pointer moves on.
.section .text.DrawPoisonBreathCloud, "ax", @progbits
.globl DrawPoisonBreathCloud
DrawPoisonBreathCloud:
    addiu $sp, $sp, -0x20
    ori $a1, $zero, 0x3000
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x1A($s0)
    nop
    bne $v0, $zero, .L801B00AC
     addiu $a0, $s0, 0x4
    ori $a1, $zero, 0x2000
.L801B00AC:
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $a0, %hi(D_801C8E84)
    addiu $a0, $a0, %lo(D_801C8E84)
    lhu $v1, 0x2($s0)
    addu $a2, $v0, $zero
    sh $v1, 0x0($a0)
    lh $v1, 0x1A($s0)
    ori $v0, $zero, 0x4
    bne $v1, $v0, .L801B00DC
     ori $a1, $zero, 0x60
    ori $a1, $zero, 0x40
.L801B00DC:
    lui $at, %hi(D_801C8E82)
    sb $a1, %lo(D_801C8E82)($at)
    lui $at, %hi(D_801C8E81)
    sb $a1, %lo(D_801C8E81)($at)
    lui $at, %hi(D_801C8E80)
    sb $a1, %lo(D_801C8E80)($at)
    lh $v0, 0x1A($s0)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(poison_cloud_sprites)
    addiu $at, $at, %lo(poison_cloud_sprites)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    sw $v0, -0x8($a0)
    lh $v0, 0x1A($s0)
    nop
    bne $v0, $zero, .L801B0154
     addiu $s1, $a0, -0x8
    lw $v0, 0x1C($a2)
    nop
    blez $v0, .L801B0154
     sra $v0, $v0, 4
    lui $v1, %hi(battle_frame)
    lw $v1, %lo(battle_frame)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $a0, 0x70($v0)
    jal ChangeTexturePage
     ori $a1, $zero, 0x20
.L801B0154:
    lui $a0, %hi(poison_cloud_request)
    addiu $a0, $a0, %lo(poison_cloud_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(poison_breath_packets)
    lw $a3, %lo(poison_breath_packets)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(poison_breath_packets)
    sw $v0, %lo(poison_breath_packets)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B01D0
     nop
    lhu $v0, 0x2($s0)
    lh $v1, 0x1A($s0)
    addiu $v0, $v0, 0x1
    sll $v1, $v1, 2
    sh $v0, 0x2($s0)
    lui $at, %hi(poison_cloud_sprites)
    addiu $at, $at, %lo(poison_cloud_sprites)
    addu $at, $at, $v1
    lw $v1, 0x0($at)
    sll $v0, $v0, 16
    lw $v1, 0x4($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B01D0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B01D0:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_dokufuki 801B01E8 DrawPoisonBreathPuff
# WHAT IT DOES: Draws one puff of the poison breath and moves it on.
# HOW: It is drawn only while it is in front of the camera. stepD holds which picture it is. It ends after two frames for each picture of the
#      sprite.
# Entry: nothing; the running task holds the place, the step and the picture. Exit: the packet pointer moves on.
.section .text.DrawPoisonBreathPuff, "ax", @progbits
.globl DrawPoisonBreathPuff
DrawPoisonBreathPuff:
    addiu $sp, $sp, -0x30
    ori $a1, $zero, 0x1800
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s1, 0x24($sp)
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
    lhu $v1, 0x1A($s0)
    lui $s1, %hi(D_801C8E98)
    addiu $s1, $s1, %lo(D_801C8E98)
    sh $v1, 0x0($s1)
    lw $v0, 0x1C($v0)
    nop
    blez $v0, .L801B0298
     sra $v0, $v0, 4
    lui $v1, %hi(battle_frame)
    lw $v1, %lo(battle_frame)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $a0, 0x70($v0)
    jal ChangeTexturePage
     ori $a1, $zero, 0x20
    addiu $a0, $s1, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(poison_breath_packets)
    lw $a3, %lo(poison_breath_packets)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(poison_breath_packets)
    sw $v0, %lo(poison_breath_packets)($at)
.L801B0298:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0304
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
    lui $v1, %hi(poison_puff_picture_count)
    lw $v1, %lo(poison_puff_picture_count)($v1)
    sra $v0, $v0, 17
    bne $v0, $v1, .L801B0304
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0304:
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_dokufuki 801B07F8 StartPoisonBreathOnTarget
# WHAT IT DOES: Starts the poison breath on one target.
# HOW: The breath's task gets the place it leaves from, a body part of the attacker that differs between the two forms of the attack, and the
#      target's middle.
# Entry: target, attacker. Exit: one task more.
.section .text.StartPoisonBreathOnTarget, "ax", @progbits
.globl StartPoisonBreathOnTarget
StartPoisonBreathOnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(RunPoisonBreath)
    addiu $a0, $a0, %lo(RunPoisonBreath)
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
    lui $a1, %hi(actor_part_numbers)
    addiu $a1, $a1, %lo(actor_part_numbers)
    addu $v1, $v1, $a1
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    lui $a2, %hi(poison_breath_part)
    lh $a2, %lo(poison_breath_part)($a2)
    addu $s0, $s0, $v0
    addu $v1, $v1, $a2
    lbu $a1, 0x0($v1)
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

# @routine m_dokufuki 801B08C4 StartPoisonBreath
# WHAT IT DOES: Starts the attack Poison Breath.
# HOW: Starts the task that changes the packet buffers, loads the textures and lets every target get its breath, 4 frames apart. The attacker
#      gives one sound, and the sound driver gets one more command. Nothing is known to call it.
# Entry: targets, attacker. Exit: the tasks run.
.section .text.StartPoisonBreath, "ax", @progbits
.globl StartPoisonBreath
StartPoisonBreath:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(PoisonBreathPacketBufferTask)
    addiu $a0, $a0, %lo(PoisonBreathPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(poison_breath_textures)
    addiu $a0, $a0, %lo(poison_breath_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartPoisonBreathOnTarget)
    addiu $a3, $a3, %lo(StartPoisonBreathOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x6B
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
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
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_dokufuki 801B096C StartPoisonBreathFromOtherPart
# WHAT IT DOES: Starts Poison Breath for an attacker whose breath leaves another body part.
# HOW: Sets which part it is, then does the same as the start above. Nothing is known to call it.
# Entry: targets, attacker. Exit: the tasks run.
.section .text.StartPoisonBreathFromOtherPart, "ax", @progbits
.globl StartPoisonBreathFromOtherPart
StartPoisonBreathFromOtherPart:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(PoisonBreathPacketBufferTask)
    addiu $a0, $a0, %lo(PoisonBreathPacketBufferTask)
    ori $v0, $zero, 0x8
    sw $ra, 0x18($sp)
    lui $at, %hi(poison_breath_part)
    sh $v0, %lo(poison_breath_part)($at)
    jal StartEffectTask
     addu $s0, $a1, $zero
    lui $a0, %hi(poison_breath_textures)
    addiu $a0, $a0, %lo(poison_breath_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    lui $a3, %hi(StartPoisonBreathOnTarget)
    addiu $a3, $a3, %lo(StartPoisonBreathOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x6B
    addu $a1, $s0, $zero
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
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
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
