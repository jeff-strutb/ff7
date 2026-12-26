# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_rollfire 801B08C4 BeginFourFlames
# WHAT IT DOES: Starts the four streams of flames.
# HOW: Loads the textures, keeps who takes part and starts the task of the packet buffer and the one that runs the show.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.BeginFourFlames, "ax", @progbits
.globl BeginFourFlames
BeginFourFlames:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(four_flames_textures)
    addiu $a0, $a0, %lo(four_flames_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(FourFlamesPacketBufferTask)
    addiu $a0, $a0, %lo(FourFlamesPacketBufferTask)
    lui $at, %hi(four_flames_targets)
    sw $s0, %lo(four_flames_targets)($at)
    lui $at, %hi(four_flames_attacker)
    sw $s1, %lo(four_flames_attacker)($at)
    jal StartEffectTask
     nop
    lui $a0, %hi(RunFourFlames)
    addiu $a0, $a0, %lo(RunFourFlames)
    jal StartEffectTask
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
