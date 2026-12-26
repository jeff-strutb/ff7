# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_zenbaku 801B0860 StartFullBlastTasks
# WHAT IT DOES: Starts Full Blast.
# HOW: Starts the task that gives out the packet buffers, loads the textures and starts the task that works out the field of the explosions.
# Entry: the targets as bits. Exit: the targets, and the task of the packet buffers, in the effect's globals.
.section .text.StartFullBlastTasks, "ax", @progbits
.globl StartFullBlastTasks
StartFullBlastTasks:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(GiveFullBlastPacketBuffer)
    addiu $a0, $a0, %lo(GiveFullBlastPacketBuffer)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    lui $a0, %hi(full_blast_textures)
    addiu $a0, $a0, %lo(full_blast_textures)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(full_blast_packet_task)
    sw $v0, %lo(full_blast_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(PrepareFullBlast)
    addiu $a0, $a0, %lo(PrepareFullBlast)
    jal StartEffectTask
     nop
    lui $at, %hi(full_blast_targets)
    sw $s0, %lo(full_blast_targets)($at)
    lui $at, %hi(full_blast_next_place)
    sw $zero, %lo(full_blast_next_place)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
