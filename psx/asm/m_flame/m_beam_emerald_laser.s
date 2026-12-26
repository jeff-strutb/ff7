# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_flame 801B0138 StartSecondTwinFlames
# WHAT IT DOES: Calls StartTwinFlames, which starts two streams of fire from two body parts of the attacker to the middle of all targets.
# HOW: Notes first that the fire has its second set of colours.
# Entry and exit: those of what it calls.
.section .text.StartSecondTwinFlames, "ax", @progbits
.globl StartSecondTwinFlames
StartSecondTwinFlames:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x1
    sw $ra, 0x10($sp)
    lui $at, %hi(flame_thrower_kind)
    sw $v0, %lo(flame_thrower_kind)($at)
    jal StartTwinFlames
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
