# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_jibasiri 801B1094 StartJibasiriTargets
# WHAT IT DOES: Starts the attack.
# HOW: Starts the task that changes the packet buffers, loads the textures and starts the attack at each target, 4 frames apart.
# Entry: targets, attacker. Exit: the tasks run.
.section .text.StartJibasiriTargets, "ax", @progbits
.globl StartJibasiriTargets
StartJibasiriTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(JibasiriPacketBufferTask)
    addiu $a0, $a0, %lo(JibasiriPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(jibasiri_textures)
    addiu $a0, $a0, %lo(jibasiri_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartJibasiriOnTarget)
    addiu $a3, $a3, %lo(StartJibasiriOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
