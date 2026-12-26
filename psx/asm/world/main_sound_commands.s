# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800A7F18 FinishWorldBlockLoad
# WHAT IT DOES: Calls CancelWorldBlockLoad, which stops the loading of map sections and gives up the one that is being read.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.FinishWorldBlockLoad, "ax", @progbits
.globl FinishWorldBlockLoad
FinishWorldBlockLoad:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal CancelWorldBlockLoad
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800B22E4 RunChocoboPathSearch
# WHAT IT DOES: Calls SearchChocoboPath, which does one step of the search for the path.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.RunChocoboPathSearch, "ax", @progbits
.globl RunChocoboPathSearch
RunChocoboPathSearch:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal SearchChocoboPath
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
