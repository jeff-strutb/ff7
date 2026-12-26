# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_sumi 801B0B38 StartInkOnTargets
# WHAT IT DOES: Starts the attack Ink on all its targets, one after the other.
# HOW: Starts the task of the packet buffers, loads the textures and has the battle start the ink on one target after the other, 4 frames apart.
#      The sound comes from the attacker.
# Entry: the targets as bits, the attacker. Exit: the tasks run.
.section .text.StartInkOnTargets, "ax", @progbits
.globl StartInkOnTargets
StartInkOnTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(InkPacketBufferTask)
    addiu $a0, $a0, %lo(InkPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(ink_textures)
    addiu $a0, $a0, %lo(ink_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(InkTargetStart)
    addiu $a3, $a3, %lo(InkTargetStart)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x8A
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
