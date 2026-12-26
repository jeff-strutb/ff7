# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_rmissile 801B04C8 DrawMissileVolleyUnusedExplosion
# WHAT IT DOES: Draws one explosion. Nothing in this program starts it.
# HOW: An animated sprite that faces the camera, one picture for each frame. It ends with its last picture.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawMissileVolleyUnusedExplosion, "ax", @progbits
.globl DrawMissileVolleyUnusedExplosion
DrawMissileVolleyUnusedExplosion:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x2000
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
    lui $v1, %hi(D_801D47CC)
    addiu $v1, $v1, %lo(D_801D47CC)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(missile_volley_packets)
    lw $a3, %lo(missile_volley_packets)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(missile_volley_packets)
    sw $v0, %lo(missile_volley_packets)($at)
    bne $v1, $zero, .L801B0570
     nop
    lhu $v0, 0x2($s0)
    lui $v1, %hi(missile_volley_unused_explosion_picture_count)
    lw $v1, %lo(missile_volley_unused_explosion_picture_count)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B0570
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0570:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_rmissile 801B1720 StartMissileVolleyOnTargets
# WHAT IT DOES: Starts the volley of missiles.
# HOW: Starts the task that changes the packet buffers, loads the textures and lets the attacks on the targets follow each other, 4 frames apart.
# Entry: targets, attacker. Exit: the tasks run.
.section .text.StartMissileVolleyOnTargets, "ax", @progbits
.globl StartMissileVolleyOnTargets
StartMissileVolleyOnTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(MissileVolleyPacketBufferTask)
    addiu $a0, $a0, %lo(MissileVolleyPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(missile_volley_textures)
    addiu $a0, $a0, %lo(missile_volley_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartMissileVolleyOnTarget)
    addiu $a3, $a3, %lo(StartMissileVolleyOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
