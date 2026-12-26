# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_queir 801B2DCC StartQuake2Tasks
# WHAT IT DOES: Starts the spell.
# HOW: Starts the task that gives out the packet buffers, loads the textures and starts the task that picks the course.
# Entry: the targets as bits. Exit: the targets, and the task of the packet buffers, in the effect's globals.
.section .text.StartQuake2Tasks, "ax", @progbits
.globl StartQuake2Tasks
StartQuake2Tasks:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(Quake2PacketBufferTask)
    addiu $a0, $a0, %lo(Quake2PacketBufferTask)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    lui $a0, %hi(quake2_textures)
    addiu $a0, $a0, %lo(quake2_textures)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(quake2_packet_buffer_task)
    sw $v0, %lo(quake2_packet_buffer_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(SetUpQuake2)
    addiu $a0, $a0, %lo(SetUpQuake2)
    jal StartEffectTask
     nop
    lui $at, %hi(quake2_targets)
    sw $s0, %lo(quake2_targets)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
