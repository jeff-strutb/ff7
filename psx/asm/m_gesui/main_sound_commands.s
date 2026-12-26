# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_gesui 801B0000 StartSewageWaveEffect
# WHAT IT DOES: Calls StartSewageWave, which starts the attack with the wave of sewage.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartSewageWaveEffect, "ax", @progbits
.globl StartSewageWaveEffect
StartSewageWaveEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartSewageWave
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_gesui 801B0020 StartSewageWaveOtherEffect
# WHAT IT DOES: Calls StartSewageWaveOther, which starts the attack with the wave of sewage, as the program's second entry.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartSewageWaveOtherEffect, "ax", @progbits
.globl StartSewageWaveOtherEffect
StartSewageWaveOtherEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartSewageWaveOther
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
