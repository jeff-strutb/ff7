# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_daisenp 801B007C StartGreatWhirlwindCrossing
# WHAT IT DOES: Calls StartGreatWhirlwind, which starts the whirlwind, in the form that goes across the field.
# HOW: Sets the form first.
# Entry and exit: those of what it calls.
.section .text.StartGreatWhirlwindCrossing, "ax", @progbits
.globl StartGreatWhirlwindCrossing
StartGreatWhirlwindCrossing:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x1
    sw $ra, 0x10($sp)
    lui $at, %hi(whirlwind_crosses_field)
    sw $v0, %lo(whirlwind_crosses_field)($at)
    jal StartGreatWhirlwind
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
