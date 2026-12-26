# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine eqipmenu 801D0164 EquipMenuNothing
# WHAT IT DOES: Calls MenuNothing, which does nothing. Nothing is known to call this one.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.EquipMenuNothing, "ax", @progbits
.globl EquipMenuNothing
EquipMenuNothing:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal MenuNothing
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
