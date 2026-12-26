# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine highway 800B0148 TakeHighwayEffectPlace
# WHAT IT DOES: takes a free place for an effect from the pool.
# HOW: the first of the chain of free ones; there is no test for the pool's end.
# Entry: nothing. Exit: the place's number.
.section .text.TakeHighwayEffectPlace, "ax", @progbits
.globl TakeHighwayEffectPlace
TakeHighwayEffectPlace:
    lui $v0, %hi(first_free_effect)
    lh $v0, %lo(first_free_effect)($v0)
    nop
    sll $v1, $v0, 1
    lui $at, %hi(next_free_effects)
    addiu $at, $at, %lo(next_free_effects)
    addu $at, $at, $v1
    lhu $v1, 0x0($at)
    nop
    lui $at, %hi(first_free_effect)
    sh $v1, %lo(first_free_effect)($at)
    jr $ra
     nop

# @routine highway 800B017C GiveBackHighwayEffectPlace
# WHAT IT DOES: gives an effect's place back to the pool.
# HOW: puts it in front of the chain of free ones.
# Entry: slot = the place's number. Exit: first_free_effect, next_free_effects.
.section .text.GiveBackHighwayEffectPlace, "ax", @progbits
.globl GiveBackHighwayEffectPlace
GiveBackHighwayEffectPlace:
    lui $v0, %hi(first_free_effect)
    lhu $v0, %lo(first_free_effect)($v0)
    lui $at, %hi(first_free_effect)
    sh $a0, %lo(first_free_effect)($at)
    sll $a0, $a0, 16
    sra $a0, $a0, 15
    lui $at, %hi(next_free_effects)
    addiu $at, $at, %lo(next_free_effects)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    jr $ra
     nop
