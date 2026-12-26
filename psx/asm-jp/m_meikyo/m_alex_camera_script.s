# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_meikyo 801B0000 StartClearTranquil
# WHAT IT DOES: Calls StartClearTranquilTask, which begins Clear Tranquil.
# HOW: The same few steps as AlexanderEntry of m_alex.
# Entry and exit: those of what it calls.
.section .text.StartClearTranquil, "ax", @progbits
.globl StartClearTranquil
StartClearTranquil:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartClearTranquilTask
     nop
    lui $v0, %hi(clear_tranquil_data)
    addiu $v0, $v0, %lo(clear_tranquil_data)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
