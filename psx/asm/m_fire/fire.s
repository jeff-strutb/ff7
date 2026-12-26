# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_fire 801B0000 DrawFireFlame
# WHAT IT DOES: Draws one flame of Fire.
# HOW: An animated sprite, one picture in each frame, for 14 frames.
# Entry: nothing; the running task has the place. Exit: the packet pointer moves on.
.section .text.DrawFireFlame, "ax", @progbits
.globl DrawFireFlame
DrawFireFlame:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x1000
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a2, 0x12($s0)
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x8
    lui $v1, %hi(D_801C0600)
    addiu $v1, $v1, %lo(D_801C0600)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(fire_packet_pointer)
    lw $a3, %lo(fire_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(fire_packet_pointer)
    sw $v0, %lo(fire_packet_pointer)($at)
    bne $v1, $zero, .L801B00A4
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xE
    bne $v0, $zero, .L801B00A4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B00A4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_fire 801B00B8 RunFire
# WHAT IT DOES: Starts the flames of Fire on one target, and tells the battle of the hit in its first frame.
# HOW: One flame in every second of five frames, each on a body part 1 to 16 further than the last one.
# Entry: nothing; the running task has the target. Exit: nothing.
.section .text.RunFire, "ax", @progbits
.globl RunFire
RunFire:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x30
    sw $s2, 0x28($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x2C($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B01F4
     addu $s1, $v0, $s2
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B010C
     nop
    lh $a0, 0x4($s1)
    jal ShowTargetHit
     nop
.L801B010C:
    lhu $v0, 0x2($s1)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B01CC
     nop
    lui $a0, %hi(DrawFireFlame)
    addiu $a0, $a0, %lo(DrawFireFlame)
    jal StartEffectTask
     nop
    sll $s0, $v0, 5
    jal func_80042DA8
     addu $s0, $s0, $s2
    andi $v0, $v0, 0xF
    lh $a0, 0x6($s1)
    lh $a1, 0x4($s1)
    addu $a0, $a0, $v0
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(actor_bodies)
    addiu $at, $at, %lo(actor_bodies)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addiu $a0, $a0, 0x1
    div $zero, $a0, $v0
    bne $v0, $zero, .L801B018C
     nop
    break 7
.L801B018C:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B01A4
     lui $at, 0x8000
    bne $a0, $at, .L801B01A4
     nop
    break 6
.L801B01A4:
    mfhi $a1
    lh $a0, 0x4($s1)
    addiu $a2, $s0, 0x8
    sh $a1, 0x6($s1)
    sll $a1, $a1, 16
    jal GetActorBonePosition
     sra $a1, $a1, 16
    lhu $v0, 0x12($s1)
    nop
    sh $v0, 0x12($s0)
.L801B01CC:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x5
    bne $v0, $zero, .L801B01F4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B01F4:
    lw $ra, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_fire 801B0210 StartFireOnTarget
# WHAT IT DOES: Starts Fire on one target.
# HOW: The flames are drawn nearer to the camera by the radius of the target.
# Entry: the target. Exit: nothing.
.section .text.StartFireOnTarget, "ax", @progbits
.globl StartFireOnTarget
StartFireOnTarget:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(RunFire)
    addiu $a0, $a0, %lo(RunFire)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    sll $a0, $s0, 1
    addu $a0, $a0, $s0
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $s0
    sll $v1, $v1, 2
    sh $s0, 0x4($v0)
    sh $zero, 0x6($v0)
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $v1
    lhu $v1, 0x0($at)
    nop
    subu $v1, $zero, $v1
    sh $v1, 0x12($v0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_fire 801B0294 ChooseFirePacketBuffer
# WHAT IT DOES: Gives the spell the buffer it may fill with drawing commands in this frame.
# HOW: Follows the battle's own change between two pictures. It ends its task when fewer than two effects' tasks are left.
# Entry: nothing. Exit: the packet pointer is at the start of the buffer.
.section .text.ChooseFirePacketBuffer, "ax", @progbits
.globl ChooseFirePacketBuffer
ChooseFirePacketBuffer:
    lui $a1, %hi(D_801C4604)
    addiu $a1, $a1, %lo(D_801C4604)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_frame_side)
    lw $a0, %lo(battle_frame_side)($a0)
    sll $v0, $v0, 5
    beq $a0, $zero, .L801B02C4
     addu $v1, $v0, $v1
    addiu $a1, $a1, -0x4000
.L801B02C4:
    lui $v0, %hi(effect_task_count)
    lh $v0, %lo(effect_task_count)($v0)
    lui $at, %hi(fire_packet_pointer)
    sw $a1, %lo(fire_packet_pointer)($at)
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L801B02E4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($v1)
.L801B02E4:
    jr $ra
     nop

# @routine m_fire 801B02EC StartFireOnTargets
# WHAT IT DOES: Starts the spell Fire on all its targets at once.
# HOW: Loads the textures, starts the flames and the task that changes the packet buffers, and plays the sound from the targets' side.
# Entry: the targets as bits, the attacker. Exit: nothing.
.section .text.StartFireOnTargets, "ax", @progbits
.globl StartFireOnTargets
StartFireOnTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(fire_textures)
    addiu $a0, $a0, %lo(fire_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartFireOnTarget)
    addiu $a3, $a3, %lo(StartFireOnTarget)
    jal ForEachTarget
     addu $a2, $zero, $zero
    lui $a0, %hi(ChooseFirePacketBuffer)
    addiu $a0, $a0, %lo(ChooseFirePacketBuffer)
    jal StartEffectTask
     nop
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x9
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
