# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_sailess 801B03FC StartSilenceTasks
# WHAT IT DOES: Starts Silence.
# HOW: Starts the task that changes the packet buffers, loads the textures, lets the signs at the targets follow each other one frame apart, and
#      gives a sound from the targets' side.
# Entry: the targets as bits, the attacker's number. Exit: the tasks run.
.section .text.StartSilenceTasks, "ax", @progbits
.globl StartSilenceTasks
StartSilenceTasks:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(SilencePacketBufferTask)
    addiu $a0, $a0, %lo(SilencePacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $a0, %hi(silence_textures)
    addiu $a0, $a0, %lo(silence_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(silence_packet_buffer_task)
    sw $v0, %lo(silence_packet_buffer_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartSilenceOnTarget)
    addiu $a3, $a3, %lo(StartSilenceOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x1
    jal GetTargetsSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x54
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
