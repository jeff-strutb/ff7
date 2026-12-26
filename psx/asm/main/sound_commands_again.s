# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 80033A70 OrderUnused
# WHAT IT DOES: The sound orders E0 to E7, FA to FC and FF, which have no meaning: ends the track.
# HOW: Calls OrderEnd, the routine of order A0.
# Entry and exit: those of what it calls.
.section .text.OrderUnused, "ax", @progbits
.globl OrderUnused
OrderUnused:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal OrderEnd
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 800343F0 GetDiscNumber
# WHAT IT DOES: Calls DiscReadNumber, which reads the number of the disc.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.GetDiscNumber, "ax", @progbits
.globl GetDiscNumber
GetDiscNumber:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal DiscReadNumber
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
