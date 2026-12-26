# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_sennkoku 801B0054 StartDeathSentenceEffect
# WHAT IT DOES: Calls BeginRoulette, which starts Death Sentence.
# HOW: Hands the data that belongs to it back to the battle.
# Entry: that of what it calls. Exit: the address of the data.
.section .text.StartDeathSentenceEffect, "ax", @progbits
.globl StartDeathSentenceEffect
StartDeathSentenceEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $at, %hi(roulette_with_marker)
    sw $zero, %lo(roulette_with_marker)($at)
    jal BeginRoulette
     nop
    lui $v0, %hi(roulette_battle_data)
    addiu $v0, $v0, %lo(roulette_battle_data)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_sennkoku 801B0084 StartRouletteEffect
# WHAT IT DOES: Calls BeginRoulette, which starts Roulette.
# HOW: Hands the data that belongs to it back to the battle.
# Entry: that of what it calls. Exit: the address of the data.
.section .text.StartRouletteEffect, "ax", @progbits
.globl StartRouletteEffect
StartRouletteEffect:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x1
    sw $ra, 0x10($sp)
    lui $at, %hi(roulette_with_marker)
    sw $v0, %lo(roulette_with_marker)($at)
    jal BeginRoulette
     nop
    lui $v0, %hi(roulette_battle_data)
    addiu $v0, $v0, %lo(roulette_battle_data)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
