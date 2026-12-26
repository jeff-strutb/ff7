# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_queik 801B0330 StartQuake1Tasks
# WHAT IT DOES: Starts the spell Quake.
# HOW: Starts the task that changes the packet buffers, sends the textures to video RAM, and lets the ground rise under each target, one frame after
#      the other.
# Entry: the targets as bits, the attacker. Exit: nothing.
.section .text.StartQuake1Tasks, "ax", @progbits
.globl StartQuake1Tasks
StartQuake1Tasks:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(Quake1PacketBufferTask)
    addiu $a0, $a0, %lo(Quake1PacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $a0, %hi(quake1_textures)
    addiu $a0, $a0, %lo(quake1_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(quake1_packet_task)
    sw $v0, %lo(quake1_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartQuake1OnTarget)
    addiu $a3, $a3, %lo(StartQuake1OnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x1
    jal GetTargetsSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x47
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
