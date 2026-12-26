# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_jinrai 801B02B0 StartGreasedLightningTargets
# WHAT IT DOES: Starts the limit break.
# HOW: Loads the textures and has the battle start it at every target in turn, four frames apart.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartGreasedLightningTargets, "ax", @progbits
.globl StartGreasedLightningTargets
StartGreasedLightningTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(greased_lightning_textures)
    addiu $a0, $a0, %lo(greased_lightning_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartGreasedLightningOnTarget)
    addiu $a3, $a3, %lo(StartGreasedLightningOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
