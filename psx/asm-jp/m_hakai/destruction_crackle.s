# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hakai 801B008C DrawDestructionCrackleSpark
# WHAT IT DOES: Draws one spark of electricity on the target.
# HOW: One of two entries in a table of sprites. Ends after the last picture of the sprite.
# Entry: nothing; in the running task valueD is the size, valueC how much nearer to the camera it is drawn, stepC the sprite.
# Exit: the packet pointer moves on.
.section .text.DrawDestructionCrackleSpark, "ax", @progbits
.globl DrawDestructionCrackleSpark
DrawDestructionCrackleSpark:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a1, 0x18($s0)
    lh $a2, 0x14($s0)
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $a0, %hi(crackle_spark_request)
    addiu $a0, $a0, %lo(crackle_spark_request)
    lh $v0, 0x16($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(crackle_packet_pointer)
    lw $a3, %lo(crackle_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(crackle_spark_animations)
    addiu $at, $at, %lo(crackle_spark_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    ori $a2, $zero, 0xC
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($s0)
    nop
    lui $at, %hi(D_801B675C)
    sh $v0, %lo(D_801B675C)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(crackle_packet_pointer)
    sw $v0, %lo(crackle_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(crackle_spark_animations)
    addiu $s1, $s1, %lo(crackle_spark_animations)
    bne $v0, $zero, .L801B0168
     nop
    lhu $v0, 0x2($s0)
    lh $v1, 0x16($s0)
    addiu $v0, $v0, 0x1
    sll $v1, $v1, 2
    addu $v1, $v1, $s1
    sh $v0, 0x2($s0)
    lw $v1, 0x0($v1)
    sll $v0, $v0, 16
    lw $v1, 0x4($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0168
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0168:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_hakai 801B0180 RunDestructionCrackle
# WHAT IT DOES: Runs the crackle of destruction on one target frame by frame.
# HOW: Brightens the screen with blue, 32 and 64 in turn, also while the battle is paused. In each of the first 22 frames a spark starts
#      at a random body part of the target. Its size goes with the target's body, up to a limit, and is up to twice as large by chance.
#      Frame 30 tells the battle of the hit and ends the task.
# Entry: nothing; the running task knows the target. Exit: the battle's packet pointer moves on.
.section .text.RunDestructionCrackle, "ax", @progbits
.globl RunDestructionCrackle
RunDestructionCrackle:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addu $a0, $zero, $zero
    sw $s0, 0x18($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    lhu $v0, 0x2($s1)
    addu $a1, $zero, $zero
    sll $v0, $v0, 16
    sra $a2, $v0, 16
    srl $v0, $v0, 31
    addu $v0, $a2, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $a2, $a2, $v0
    sll $a2, $a2, 16
    sra $a2, $a2, 11
    addiu $a2, $a2, 0x20
    sll $a2, $a2, 16
    jal AddScreenColour
     sra $a2, $a2, 16
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B03D8
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x16
    beq $v0, $zero, .L801B03A4
     nop
    lui $a0, %hi(DrawDestructionCrackleSpark)
    addiu $a0, $a0, %lo(DrawDestructionCrackleSpark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    jal func_80042BE0
     addu $s2, $v0, $s0
    lh $a0, 0x1C($s1)
    nop
    sll $a1, $a0, 1
    addu $a1, $a1, $a0
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(actor_bodies)
    addiu $at, $at, %lo(actor_bodies)
    addu $at, $at, $v1
    lh $v1, 0x0($at)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B027C
     nop
    break 7
.L801B027C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0294
     lui $at, 0x8000
    bne $v0, $at, .L801B0294
     nop
    break 6
.L801B0294:
    mfhi $a1
    jal GetActorBonePosition
     addiu $a2, $s2, 0x4
    lh $a0, 0x1C($s1)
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
    lhu $v0, 0x0($at)
    nop
    subu $v0, $zero, $v0
    sh $v0, 0x14($s2)
    lh $a0, 0x1C($s1)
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
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $v0
    lhu $s0, 0x0($at)
    slti $v1, $v1, 0xAAB
    bne $v1, $zero, .L801B0334
     nop
    ori $s0, $zero, 0xAAA
.L801B0334:
    jal func_80042BE0
     nop
    sll $a0, $s0, 16
    sra $a0, $a0, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0360
     nop
    break 7
.L801B0360:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0378
     lui $at, 0x8000
    bne $v0, $at, .L801B0378
     nop
    break 6
.L801B0378:
    mfhi $a0
    nop
    addu $v1, $v1, $a0
    jal func_80042BE0
     sh $v1, 0x18($s2)
    srl $v1, $v0, 31
    addu $v1, $v0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    sh $v0, 0x16($s2)
.L801B03A4:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x1E
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B03D8
     nop
    lh $a0, 0x1C($s1)
    jal ShowTargetHit
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B03D8:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_hakai 801B03F4 StartDestructionCrackleOnTarget
# WHAT IT DOES: Starts the task of the crackle of destruction for one target.
# HOW: The task keeps the target and the attacker.
# Entry: the target, the attacker. Exit: nothing.
.section .text.StartDestructionCrackleOnTarget, "ax", @progbits
.globl StartDestructionCrackleOnTarget
StartDestructionCrackleOnTarget:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(RunDestructionCrackle)
    addiu $a0, $a0, %lo(RunDestructionCrackle)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    sh $s0, 0x1C($v0)
    sh $s1, 0x1E($v0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_hakai 801B0448 StartDestructionCrackle
# WHAT IT DOES: Starts the task of every target and the sound of the crackle of destruction.
# HOW: Loads the textures and starts the task that changes the packet buffer. The targets follow each other with a pause of 4.
# Entry: the mask of the targets, the attacker. Exit: nothing.
.section .text.StartDestructionCrackle, "ax", @progbits
.globl StartDestructionCrackle
StartDestructionCrackle:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(DestructionCracklePacketBufferTask)
    addiu $a0, $a0, %lo(DestructionCracklePacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(crackle_textures)
    addiu $a0, $a0, %lo(crackle_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartDestructionCrackleOnTarget)
    addiu $a3, $a3, %lo(StartDestructionCrackleOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x186
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
