# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_whirl 801B0000 WaterSpoutEffectStart
# WHAT IT DOES: Calls WaterSpoutTargetsStart, which starts the attack.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.WaterSpoutEffectStart, "ax", @progbits
.globl WaterSpoutEffectStart
WaterSpoutEffectStart:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal WaterSpoutTargetsStart
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
