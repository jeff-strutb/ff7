# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hvshot 801B0F88 StartBigShotOnTarget
# WHAT IT DOES: Starts the limit break Big Shot at one target.
# HOW: The task gets the numbers of both actors.
# Entry: the target's number, the attacker's number. Exit: nothing.
.section .text.StartBigShotOnTarget, "ax", @progbits
.globl StartBigShotOnTarget
StartBigShotOnTarget:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(RunBigShot)
    addiu $a0, $a0, %lo(RunBigShot)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    sh $s0, 0x4($v0)
    sh $s1, 0x6($v0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_hvshot 801B103C StartBigShot
# WHAT IT DOES: Starts the limit break Big Shot.
# HOW: Loads the textures, starts the task that gives out the packet buffers, and has the battle start it at every target.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartBigShot, "ax", @progbits
.globl StartBigShot
StartBigShot:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(big_shot_textures)
    addiu $a0, $a0, %lo(big_shot_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(BigShotPacketBufferTask)
    addiu $a0, $a0, %lo(BigShotPacketBufferTask)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartBigShotOnTarget)
    addiu $a3, $a3, %lo(StartBigShotOnTarget)
    jal ForEachTarget
     addu $a2, $zero, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
