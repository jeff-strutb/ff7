# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_todo 801B04E8 StartToadTasks
# WHAT IT DOES: Begins Toad.
# HOW: Starts the task that changes the packet buffer, loads the textures, starts the spell on every target, one frame apart, and plays the sound.
# Entry: the targets as bits, the attacker. Exit: the puffs begin at their first place.
.section .text.StartToadTasks, "ax", @progbits
.globl StartToadTasks
StartToadTasks:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(ToadPacketBufferTask)
    addiu $a0, $a0, %lo(ToadPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(toad_textures)
    addiu $a0, $a0, %lo(toad_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $at, %hi(toad_packet_task)
    sw $v0, %lo(toad_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartToadOnTarget)
    addiu $a3, $a3, %lo(StartToadOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x1
    lui $at, %hi(toad_next_puff)
    sw $zero, %lo(toad_next_puff)($at)
    jal GetTargetsSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x134
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
