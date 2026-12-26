# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 8002CF4C SpuCallbackClear
# WHAT IT DOES: Sets that nothing is called when samples have been sent. Nothing is known to call it.
# HOW: Calls SpuSetTransferCallback with 0.
# Entry and exit: those of what it calls.
.section .text.SpuCallbackClear, "ax", @progbits
.globl SpuCallbackClear
SpuCallbackClear:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal SpuSetTransferCallback
     addu $a0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80034E84 MovieDecoderReset
# WHAT IT DOES: Calls DecDCTReset.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.MovieDecoderReset, "ax", @progbits
.globl MovieDecoderReset
MovieDecoderReset:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal DecDCTReset
     addu $a0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
