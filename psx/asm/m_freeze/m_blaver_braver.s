# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_freeze 801B17D0 StartFreeze
# WHAT IT DOES: Starts the spell Freeze.
# HOW: Loads the textures, starts the task that gives out the packet buffers, and has the battle start it at every target.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartFreeze, "ax", @progbits
.globl StartFreeze
StartFreeze:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(freeze_textures)
    addiu $a0, $a0, %lo(freeze_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(FreezePacketBufferTask)
    addiu $a0, $a0, %lo(FreezePacketBufferTask)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartFreezeOnTarget)
    addiu $a3, $a3, %lo(StartFreezeOnTarget)
    jal ForEachTarget
     addu $a2, $zero, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
