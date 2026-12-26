# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_brizag 801B324C StartIce3Tasks
# WHAT IT DOES: Starts the spell.
# HOW: Starts the task that gives out the packet buffers, loads the textures and starts the task that picks the course.
# Entry: the targets as bits. Exit: the targets, and the task of the packet buffers, in the effect's globals.
.section .text.StartIce3Tasks, "ax", @progbits
.globl StartIce3Tasks
StartIce3Tasks:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(Ice3PacketBufferTask)
    addiu $a0, $a0, %lo(Ice3PacketBufferTask)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    lui $a0, %hi(ice3_textures)
    addiu $a0, $a0, %lo(ice3_textures)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(ice3_packet_task)
    sw $v0, %lo(ice3_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(SetUpIce3)
    addiu $a0, $a0, %lo(SetUpIce3)
    jal StartEffectTask
     nop
    lui $at, %hi(ice3_targets)
    sw $s0, %lo(ice3_targets)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
