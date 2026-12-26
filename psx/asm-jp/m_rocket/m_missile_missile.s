# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_rocket 801B1784 StartRocketOnTargets
# WHAT IT DOES: Starts the attack.
# HOW: Starts the task that gives out the packet buffers, loads the textures, has the battle start the attack at every target, and plays the
#      sound of the shot.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartRocketOnTargets, "ax", @progbits
.globl StartRocketOnTargets
StartRocketOnTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(RocketPacketBufferTask)
    addiu $a0, $a0, %lo(RocketPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(rocket_textures)
    addiu $a0, $a0, %lo(rocket_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartRocketOnTarget)
    addiu $a3, $a3, %lo(StartRocketOnTarget)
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
