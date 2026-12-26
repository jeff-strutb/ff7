# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_ranto 801B079C StartBigBrawl
# WHAT IT DOES: Starts the whole effect.
# HOW: The buffer for drawing commands, the textures, the middle of the targets and the task that runs it all.
# Entry: the targets as bits, the attacker. Exit: nothing.
.section .text.StartBigBrawl, "ax", @progbits
.globl StartBigBrawl
StartBigBrawl:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(BigBrawlPacketBufferTask)
    addiu $a0, $a0, %lo(BigBrawlPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(big_brawl_textures)
    addiu $a0, $a0, %lo(big_brawl_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    lui $a1, %hi(big_brawl_middle)
    addiu $a1, $a1, %lo(big_brawl_middle)
    lui $at, %hi(big_brawl_targets)
    sh $a0, %lo(big_brawl_targets)($at)
    jal GetTargetsCentre
     nop
    lui $a0, %hi(DirectBigBrawlTask)
    addiu $a0, $a0, %lo(DirectBigBrawlTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $at, %hi(D_80162996)
    addiu $at, $at, %lo(D_80162996)
    addu $at, $at, $v0
    sh $s1, 0x0($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
