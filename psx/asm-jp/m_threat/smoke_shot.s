# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_threat 801B0020 DrawKemu1Puff
# WHAT IT DOES: Draws one puff of smoke until its animation ends.
# HOW: It does not move and shows a new picture in each frame.
# Entry: nothing; the running task holds the place and the size in valueC. Exit: the packet pointer moves on.
.section .text.DrawKemu1Puff, "ax", @progbits
.globl DrawKemu1Puff
DrawKemu1Puff:
    addiu $sp, $sp, -0x18
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a1, 0x14($s0)
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801B8550)
    addiu $v1, $v1, %lo(D_801B8550)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(smoke_shot_packet_pointer)
    lw $a3, %lo(smoke_shot_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(smoke_shot_packet_pointer)
    sw $v0, %lo(smoke_shot_packet_pointer)($at)
    bne $v1, $zero, .L801B00C8
     nop
    lhu $v0, 0x2($s0)
    lui $v1, %hi(D_801B8454)
    lw $v1, %lo(D_801B8454)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B00C8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B00C8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_threat 801B00DC RunKemu1
# WHAT IT DOES: Moves the smoke from the attacker to the target.
# HOW: Leaves a puff at each place it comes to. After 16 frames it is at the target, starts a mark on it, tells the battle of the hit and ends.
# Entry: nothing; the running task holds the place, the step and the target's number in stepC. Exit: the tasks it starts.
.section .text.RunKemu1, "ax", @progbits
.globl RunKemu1
RunKemu1:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B01C0
     addu $s0, $v0, $s1
    lui $a0, %hi(DrawKemu1Puff)
    addiu $a0, $a0, %lo(DrawKemu1Puff)
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    lhu $a1, 0xE($s0)
    lhu $a2, 0x10($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    lhu $v1, 0x8($s0)
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sh $v0, 0x6($s0)
    jal StartEffectTask
     sh $v1, 0x8($s0)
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
    ori $v1, $zero, 0x2000
    sh $v1, 0x14($v0)
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L801B01C0
     nop
    lh $a0, 0x16($s0)
    jal StartHitMark
     ori $a1, $zero, 0x32
    lh $a0, 0x16($s0)
    jal ShowTargetHit
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B01C0:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_threat 801B01D8 StartKemu1OnTarget
# WHAT IT DOES: Starts the smoke that goes to one target.
# HOW: It begins at a part of the attacker. The way to the target's middle is divided among 16 frames.
# Entry: the target's number, the attacker's number. Exit: nothing.
.section .text.StartKemu1OnTarget, "ax", @progbits
.globl StartKemu1OnTarget
StartKemu1OnTarget:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x18($sp)
    lui $a0, %hi(RunKemu1)
    addiu $a0, $a0, %lo(RunKemu1)
    sw $ra, 0x20($sp)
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
    sll $v0, $v0, 5
    lui $at, %hi(D_80151D13)
    addiu $at, $at, %lo(D_80151D13)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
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
     addiu $a2, $sp, 0x10
    lh $v1, 0x10($sp)
    lh $v0, 0x4($s0)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B0298
     nop
    addiu $v0, $v0, 0xF
.L801B0298:
    sra $v0, $v0, 4
    sh $v0, 0xC($s0)
    lh $v1, 0x12($sp)
    lh $v0, 0x6($s0)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B02BC
     nop
    addiu $v0, $v0, 0xF
.L801B02BC:
    sra $v0, $v0, 4
    sh $v0, 0xE($s0)
    lh $v1, 0x14($sp)
    lh $v0, 0x8($s0)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B02E0
     nop
    addiu $v0, $v0, 0xF
.L801B02E0:
    sra $v0, $v0, 4
    sh $v0, 0x10($s0)
    sh $s1, 0x16($s0)
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_threat 801B0364 StartKemu1Effect
# WHAT IT DOES: Starts the attack.
# HOW: Loads the textures, starts the task that changes the packet buffers, has the battle start the smoke to each target 4 frames apart, and plays
#      the sound from the attacker's direction.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartKemu1Effect, "ax", @progbits
.globl StartKemu1Effect
StartKemu1Effect:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    lui $a0, %hi(smoke_shot_textures)
    addiu $a0, $a0, %lo(smoke_shot_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(SmokeShotPacketBufferTask)
    addiu $a0, $a0, %lo(SmokeShotPacketBufferTask)
    jal StartEffectTask
     nop
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    lui $a3, %hi(StartKemu1OnTarget)
    addiu $a3, $a3, %lo(StartKemu1OnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $s0
    sll $a0, $a0, 2
    lui $v0, %hi(D_80151E48)
    addiu $v0, $v0, %lo(D_80151E48)
    jal GetSoundPan
     addu $a0, $a0, $v0
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x31
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
