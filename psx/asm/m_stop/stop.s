# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_stop 801B0DB8 StartStopTasks
# WHAT IT DOES: Starts the magic Stop.
# HOW: Starts the task for the packet buffers and keeps where it is, sends the pictures to the texture memory, lets the effect begin at each
#      target one frame apart, and plays the sound from the targets' side.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartStopTasks, "ax", @progbits
.globl StartStopTasks
StartStopTasks:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(StopPacketBufferTask)
    addiu $a0, $a0, %lo(StopPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $a0, %hi(stop_textures)
    addiu $a0, $a0, %lo(stop_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(stop_effect_task)
    sw $v0, %lo(stop_effect_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartStopOnTarget)
    addiu $a3, $a3, %lo(StartStopOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x1
    jal GetTargetsSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x57
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
