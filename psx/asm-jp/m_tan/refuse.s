# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tan 801B006C DrawRefuseSplash
# WHAT IT DOES: Draws one splash of refuse at the target.
# HOW: An animated sprite that faces the camera, one picture for each frame.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawRefuseSplash, "ax", @progbits
.globl DrawRefuseSplash
DrawRefuseSplash:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x1C00
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801B2038)
    addiu $v1, $v1, %lo(D_801B2038)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(refuse_packet_pointer)
    lw $a3, %lo(refuse_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(refuse_packet_pointer)
    sw $v0, %lo(refuse_packet_pointer)($at)
    bne $v1, $zero, .L801B0110
     nop
    lhu $v0, 0x2($s0)
    lui $v1, %hi(refuse_splash_frames)
    lw $v1, %lo(refuse_splash_frames)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0110
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0110:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_tan 801B0124 DrawRefuseLump
# WHAT IT DOES: Draws one lump of refuse on its way and moves it on.
# HOW: A sprite whose size comes from a table. It ends after 12 frames.
# Entry: nothing; the running task holds the place, the step and, in valueC, which lump it is. Exit: the packet pointer moves on.
.section .text.DrawRefuseLump, "ax", @progbits
.globl DrawRefuseLump
DrawRefuseLump:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x14($s0)
    addu $a2, $zero, $zero
    sll $v0, $v0, 1
    lui $at, %hi(refuse_lump_sizes)
    addiu $at, $at, %lo(refuse_lump_sizes)
    addu $at, $at, $v0
    lh $a1, 0x0($at)
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $a0, %hi(refuse_lump_request)
    addiu $a0, $a0, %lo(refuse_lump_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(refuse_packet_pointer)
    lw $a3, %lo(refuse_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(refuse_packet_pointer)
    sw $v0, %lo(refuse_packet_pointer)($at)
    bne $v1, $zero, .L801B01FC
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
    sra $v0, $v0, 16
    sh $v1, 0x8($s0)
    ori $v1, $zero, 0xC
    bne $v0, $v1, .L801B01FC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B01FC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_tan 801B0210 RunRefuseSpit
# WHAT IT DOES: Runs the refuse against one target.
# HOW: Each of the first 3 frames starts two lumps, the second half a step behind the first. The hit comes in frame 12. Frames 11 to 19 start one
#      splash each near the target. The splash asks for a body part by the number the battle keeps for a single target, not by this
#      task's own target. The task ends after 40 frames.
# Entry: nothing; the running task holds the start in place, the step, and the target's number in valueD. Exit: nothing.
.section .text.RunRefuseSpit, "ax", @progbits
.globl RunRefuseSpit
RunRefuseSpit:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B04DC
     addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x3
    beq $v0, $zero, .L801B035C
     nop
    addu $s0, $zero, $zero
.L801B0260:
    lui $a0, %hi(DrawRefuseLump)
    addiu $a0, $a0, %lo(DrawRefuseLump)
    jal StartEffectTask
     nop
    lhu $v1, 0xC($s2)
    nop
    sll $v1, $v1, 16
    sra $a0, $v1, 16
    srl $v1, $v1, 31
    addu $a0, $a0, $v1
    sra $a0, $a0, 1
    mult $s0, $a0
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    lhu $v0, 0x4($s2)
    mflo $v1
    subu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lhu $v0, 0xE($s2)
    nop
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    mult $s0, $v1
    lhu $v0, 0x6($s2)
    mflo $v1
    subu $v0, $v0, $v1
    sh $v0, 0x6($s1)
    lhu $v0, 0x10($s2)
    nop
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    mult $s0, $v1
    lhu $v0, 0x8($s2)
    mflo $v1
    subu $v0, $v0, $v1
    sh $v0, 0x8($s1)
    lhu $v0, 0xC($s2)
    nop
    sh $v0, 0xC($s1)
    lhu $v0, 0xE($s2)
    nop
    sh $v0, 0xE($s1)
    lhu $v0, 0x10($s2)
    nop
    sh $v0, 0x10($s1)
    lh $v1, 0x2($s2)
    addiu $v0, $s0, 0x1
    sll $v1, $v1, 1
    addu $v1, $s0, $v1
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L801B0260
     sh $v1, 0x14($s1)
.L801B035C:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0xC
    bne $v1, $v0, .L801B0378
     nop
    lh $a0, 0x18($s2)
    jal ShowTargetHit
     nop
.L801B0378:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0xB
    sltiu $v0, $v0, 0x9
    beq $v0, $zero, .L801B04B8
     nop
    lui $a0, %hi(DrawRefuseSplash)
    addiu $a0, $a0, %lo(DrawRefuseSplash)
    jal StartEffectTask
     lui $s0, 0x51EB
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    ori $s0, $s0, 0x851F
    lui $a1, %hi(singleTargetActor)
    lbu $a1, %lo(singleTargetActor)($a1)
    lh $a0, 0x18($s2)
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    jal func_80042BE0
     nop
    mult $v0, $s0
    lhu $a1, 0x4($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x190
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x4($s1)
    mult $v0, $s0
    lhu $a1, 0x6($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x190
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x6($s1)
    mult $v0, $s0
    lhu $a1, 0x8($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x190
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    sh $a1, 0x8($s1)
.L801B04B8:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x28
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B04DC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B04DC:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_tan 801B04F8 SpitRefuseAtTarget
# WHAT IT DOES: Starts the refuse against one target.
# HOW: Starts the task that runs it at the part of the attacker's body the refuse comes from. The step takes a lump to the target's middle in 12
#      frames.
# Entry: target, attacker. Exit: nothing.
.section .text.SpitRefuseAtTarget, "ax", @progbits
.globl SpitRefuseAtTarget
SpitRefuseAtTarget:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x18($sp)
    lui $a0, %hi(RunRefuseSpit)
    addiu $a0, $a0, %lo(RunRefuseSpit)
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
     addiu $a2, $sp, 0x10
    lui $a0, 0x2AAA
    lh $v1, 0x10($sp)
    lh $v0, 0x4($s0)
    ori $a0, $a0, 0xAAAB
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    sh $v0, 0xC($s0)
    lh $v1, 0x12($sp)
    lh $v0, 0x6($s0)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    sh $v0, 0xE($s0)
    lh $v1, 0x14($sp)
    lh $v0, 0x8($s0)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    sh $s1, 0x18($s0)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    sh $v0, 0x10($s0)
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_tan 801B0634 StartRefuseEffect
# WHAT IT DOES: Starts the attack.
# HOW: Starts the task for the packet buffers, sends two sets of pictures to the texture memory, starts the refuse against each target 4 frames
#      apart and plays the sound. Nothing known in the program calls this routine.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartRefuseEffect, "ax", @progbits
.globl StartRefuseEffect
StartRefuseEffect:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(RefusePacketBufferTask)
    addiu $a0, $a0, %lo(RefusePacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    lui $a0, %hi(refuse_textures)
    addiu $a0, $a0, %lo(refuse_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(refuse_more_textures)
    addiu $a0, $a0, %lo(refuse_more_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    lui $a3, %hi(SpitRefuseAtTarget)
    addiu $a3, $a3, %lo(SpitRefuseAtTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x66
    addu $a1, $s0, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
