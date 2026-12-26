# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hikari3 801B01E8 DrawRedHikariFlash
# WHAT IT DOES: Draws the flash at the attacker.
# HOW: Shows one picture of its sprite each frame and ends the task after the last.
# Entry: nothing; the running task has the place. Exit: nothing.
.section .text.DrawRedHikariFlash, "ax", @progbits
.globl DrawRedHikariFlash
DrawRedHikariFlash:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x1800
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
    lui $v1, %hi(D_801B8A94)
    addiu $v1, $v1, %lo(D_801B8A94)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(red_glow_packet_pointer)
    lw $a3, %lo(red_glow_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(red_glow_packet_pointer)
    sw $v0, %lo(red_glow_packet_pointer)($at)
    bne $v1, $zero, .L801B028C
     nop
    lhu $v0, 0x2($s0)
    lui $v1, %hi(red_glow_flash_frames)
    lw $v1, %lo(red_glow_flash_frames)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B028C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B028C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_hikari3 801B035C RunRedHikari
# WHAT IT DOES: Runs the attack on one target frame by frame.
# HOW: Frame 0 starts the flash, 100 before the attacker. In frames 2 and 3 the stage is dark and every actor halts. A red glow
#      comes in frame 4 and goes from 20 on. Frame 30 tells the battle of the hit, and two explosions a frame open at random
#      places around the target in frames 31 to 34. The task ends at 40.
# Entry: nothing; the running task has the place the flash comes from, a second place where others have their step, and the target in stepD.
# Exit: nothing.
.section .text.RunRedHikari, "ax", @progbits
.globl RunRedHikari
RunRedHikari:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x58
    sw $s0, 0x40($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B076C
     addu $s2, $v0, $s0
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B046C
     nop
    lui $a0, %hi(DrawRedHikariFlash)
    addiu $a0, $a0, %lo(DrawRedHikariFlash)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    sh $zero, 0xC($s1)
    lh $v1, 0xC($s2)
    lh $a0, 0x4($s2)
    lh $v0, 0x10($s2)
    lh $a1, 0x8($s2)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    addiu $a0, $s1, 0xC
    addiu $s0, $sp, 0x18
    addu $a1, $s0, $zero
    sh $v0, 0xE($s1)
    ori $v0, $zero, 0x64
    sh $zero, 0x12($sp)
    sh $zero, 0x10($sp)
    jal RotMatrixYXZ
     sh $v0, 0x14($sp)
    addu $a0, $s0, $zero
    sw $zero, 0x34($sp)
    sw $zero, 0x30($sp)
    jal SetRotMatrix
     sw $zero, 0x2C($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $sp, 0x10
    addu $a1, $a0, $zero
    jal RotTransSV
     addiu $a2, $sp, 0x38
    lhu $v0, 0x4($s2)
    lhu $v1, 0x10($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lhu $v0, 0x6($s2)
    lhu $v1, 0x12($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    lhu $v1, 0x14($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x8($s1)
.L801B046C:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801B0530
     ori $v0, $zero, 0x4
    addu $s0, $zero, $zero
    lui $a2, %hi(red_glow_display_flags)
    addiu $a2, $a2, %lo(red_glow_display_flags)
    ori $v0, $zero, 0x1000
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_fade_level)
    sh $v0, %lo(stage_fade_level)($at)
    sll $a0, $s0, 16
.L801B04B0:
    sra $a0, $a0, 16
    sll $a1, $a0, 1
    addu $v0, $a1, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    addu $a1, $a1, $a2
    sh $v0, 0x0($a1)
    addiu $v0, $s0, 0x1
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    slti $v0, $v0, 0xA
    ori $a0, $a0, 0x2
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v1
    sb $a0, 0x0($at)
    bne $v0, $zero, .L801B04B0
     sll $a0, $s0, 16
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x4
.L801B0530:
    bne $v1, $v0, .L801B05AC
     nop
    lui $at, %hi(stage_fade_level)
    sh $zero, %lo(stage_fade_level)($at)
    jal StartRedGlow
     ori $a0, $zero, 0xF
    addu $s0, $zero, $zero
    lui $a3, %hi(red_glow_display_flags)
    addiu $a3, $a3, %lo(red_glow_display_flags)
    sll $a2, $s0, 16
.L801B0558:
    addiu $a0, $s0, 0x1
    addu $s0, $a0, $zero
    sra $a2, $a2, 16
    sll $a1, $a2, 1
    addu $v1, $a1, $a2
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a2
    addu $a1, $a1, $a3
    sll $v0, $v0, 2
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    lbu $v1, 0x0($a1)
    slti $a0, $a0, 0xA
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    bne $a0, $zero, .L801B0558
     sll $a2, $s0, 16
.L801B05AC:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x14
    bne $v1, $v0, .L801B05CC
     ori $v0, $zero, 0x1E
    jal EndRedGlow
     ori $a0, $zero, 0xF
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x1E
.L801B05CC:
    bne $v1, $v0, .L801B05F0
     nop
    lh $a0, 0x1A($s2)
    jal ShowTargetHit
     nop
    ori $a0, $zero, 0x95
    lh $a1, 0x1A($s2)
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
.L801B05F0:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x1F
    sltiu $v0, $v0, 0x4
    beq $v0, $zero, .L801B0748
     nop
    addu $s0, $zero, $zero
    lui $s3, 0x1062
    ori $s3, $s3, 0x4DD3
.L801B0614:
    lui $a0, %hi(DrawRedHikariExplosion)
    addiu $a0, $a0, %lo(DrawRedHikariExplosion)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lh $a0, 0x1A($s2)
    addu $s1, $v0, $v1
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
     addiu $a2, $s1, 0x4
    jal func_80042DA8
     nop
    mult $v0, $s3
    lhu $a1, 0x4($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x4($s1)
    mult $v0, $s3
    lhu $a1, 0x6($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x6($s1)
    mult $v0, $s3
    addiu $a1, $s0, 0x1
    addu $s0, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    lhu $a2, 0x8($s1)
    slti $a1, $a1, 0x2
    addiu $a2, $a2, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a2, $a2, $v0
    bne $a1, $zero, .L801B0614
     sh $a2, 0x8($s1)
.L801B0748:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x28
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B076C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B076C:
    lw $ra, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_hikari3 801B078C StartRedHikariOnTarget
# WHAT IT DOES: Starts the attack on one target.
# HOW: The flash comes from the attacker's body part 9.
# Entry: target: the actor that is hit. attacker: the actor who attacks. Exit: nothing.
.section .text.StartRedHikariOnTarget, "ax", @progbits
.globl StartRedHikariOnTarget
StartRedHikariOnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(RunRedHikari)
    addiu $a0, $a0, %lo(RunRedHikari)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    addu $a0, $s0, $zero
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151918)
    addiu $at, $at, %lo(D_80151918)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    sh $s1, 0x1A($s0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_hikari3 801B0814 StartRedHikariTasks
# WHAT IT DOES: Loads the textures and starts the attack on every target.
# HOW: Four frames lie between one target and the next.
# Entry: targets: the mask of the targets. attacker: the actor who attacks. Exit: nothing.
.section .text.StartRedHikariTasks, "ax", @progbits
.globl StartRedHikariTasks
StartRedHikariTasks:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(RedHikariPacketBufferTask)
    addiu $a0, $a0, %lo(RedHikariPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    lui $a0, %hi(red_glow_textures_1)
    addiu $a0, $a0, %lo(red_glow_textures_1)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(red_glow_textures_2)
    addiu $a0, $a0, %lo(red_glow_textures_2)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    lui $a3, %hi(StartRedHikariOnTarget)
    addiu $a3, $a3, %lo(StartRedHikariOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x6B
    addu $a1, $s0, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
