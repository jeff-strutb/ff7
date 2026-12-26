# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_kama2 801B007C DrawKama2Spark
# WHAT IT DOES: Draws one spark at the target.
# HOW: One of five sprites that face the camera, one picture for each frame. It ends after the last picture.
# Entry: nothing; the running task holds the place, and in valueD which sprite it is. Exit: the packet pointer moves on.
.section .text.DrawKama2Spark, "ax", @progbits
.globl DrawKama2Spark
DrawKama2Spark:
    addiu $sp, $sp, -0x28
    ori $a1, $zero, 0x3000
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
    lui $v1, %hi(D_801D12FC)
    addiu $v1, $v1, %lo(D_801D12FC)
    addiu $a0, $v1, -0x8
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $a2, $zero, 0xC
    sh $v0, 0x0($v1)
    lh $v0, 0x18($s0)
    lui $a3, %hi(kama2_packet_pointer)
    lw $a3, %lo(kama2_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(kama2_spark_animations)
    addiu $at, $at, %lo(kama2_spark_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, -0x8($v1)
    lui $at, %hi(kama2_packet_pointer)
    sw $v0, %lo(kama2_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(kama2_spark_animations)
    addiu $s1, $s1, %lo(kama2_spark_animations)
    bne $v0, $zero, .L801B0158
     nop
    lhu $v0, 0x2($s0)
    lh $v1, 0x18($s0)
    addiu $v0, $v0, 0x1
    sll $v1, $v1, 2
    addu $v1, $v1, $s1
    sh $v0, 0x2($s0)
    lw $v1, 0x0($v1)
    sll $v0, $v0, 16
    lw $v1, 0x4($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B0158
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0158:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_kama2 801B0170 DrawKama2Puff
# WHAT IT DOES: Draws one puff at the attacker.
# HOW: A sprite that faces the camera and rises by 50 a frame, one picture for each frame. It ends after the last picture.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawKama2Puff, "ax", @progbits
.globl DrawKama2Puff
DrawKama2Puff:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x1600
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
    lui $v1, %hi(D_801D131C)
    addiu $v1, $v1, %lo(D_801D131C)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(kama2_packet_pointer)
    lw $a3, %lo(kama2_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(kama2_packet_pointer)
    sw $v0, %lo(kama2_packet_pointer)($at)
    bne $v1, $zero, .L801B0224
     nop
    lhu $v0, 0x6($s0)
    lhu $v1, 0x2($s0)
    addiu $v0, $v0, -0x32
    addiu $v1, $v1, 0x1
    sh $v1, 0x2($s0)
    sll $v1, $v1, 16
    sh $v0, 0x6($s0)
    lui $v0, %hi(kama2_puff_animation)
    lw $v0, %lo(kama2_puff_animation)($v0)
    sra $v1, $v1, 16
    slt $v1, $v1, $v0
    bne $v1, $zero, .L801B0224
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0224:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_kama2 801B09D4 StartKama2Effect
# WHAT IT DOES: Starts the attack.
# HOW: Starts the task for the drawing memory, sends the pictures to the texture memory, starts one attack for each target with four frames between
#      them, and plays the sound.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartKama2Effect, "ax", @progbits
.globl StartKama2Effect
StartKama2Effect:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(Kama2PacketBufferTask)
    addiu $a0, $a0, %lo(Kama2PacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(kama2_textures)
    addiu $a0, $a0, %lo(kama2_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartKama2OnTarget)
    addiu $a3, $a3, %lo(StartKama2OnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x83
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
