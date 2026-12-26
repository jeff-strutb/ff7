# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_mod 801B1350 StartDragonLimitTargets
# WHAT IT DOES: Starts the limit break with the dragon.
# HOW: Starts the task that changes the packet buffers, loads the textures and starts the limit break at each target, 4 frames apart.
# Entry: targets, attacker. Exit: the tasks run.
.section .text.StartDragonLimitTargets, "ax", @progbits
.globl StartDragonLimitTargets
StartDragonLimitTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(DragonLimitPacketBufferTask)
    addiu $a0, $a0, %lo(DragonLimitPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(dragon_limit_textures)
    addiu $a0, $a0, %lo(dragon_limit_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartDragonLimitOnTarget)
    addiu $a3, $a3, %lo(StartDragonLimitOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
