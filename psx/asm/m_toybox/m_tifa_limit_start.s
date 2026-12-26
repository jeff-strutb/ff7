# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_toybox 801B0074 StartToyBoxQuestionAction
# WHAT IT DOES: Calls StartToyBox, which starts Toy Box with the question mark.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartToyBoxQuestionAction, "ax", @progbits
.globl StartToyBoxQuestionAction
StartToyBoxQuestionAction:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartToyBox
     ori $a2, $zero, 0x1
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_toybox 801B0094 StartToyBoxFatChocoboAction
# WHAT IT DOES: Calls StartToyBox, which starts Toy Box with the fat chocobo.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartToyBoxFatChocoboAction, "ax", @progbits
.globl StartToyBoxFatChocoboAction
StartToyBoxFatChocoboAction:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartToyBox
     ori $a2, $zero, 0x2
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_toybox 801B00B4 StartToyBoxHellHouseAction
# WHAT IT DOES: Calls StartToyBox, which starts Toy Box with the Hell House.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartToyBoxHellHouseAction, "ax", @progbits
.globl StartToyBoxHellHouseAction
StartToyBoxHellHouseAction:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartToyBox
     ori $a2, $zero, 0x3
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
