# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_yami 801B0D5C StartConfuMissileOnTargets
# WHAT IT DOES: Starts the attack.
# HOW: Starts the task that gives out the packet buffers, loads the textures, has the battle start the attack at every target, and plays the
#      sound of the shot.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartConfuMissileOnTargets, "ax", @progbits
.globl StartConfuMissileOnTargets
StartConfuMissileOnTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(GiveConfuMissilePacketBuffer)
    addiu $a0, $a0, %lo(GiveConfuMissilePacketBuffer)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(confu_missile_textures)
    addiu $a0, $a0, %lo(confu_missile_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(FireConfuMissileAtTarget)
    addiu $a3, $a3, %lo(FireConfuMissileAtTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x82
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
