# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_seija 801B0000 StartDoomOfTheLiving
# WHAT IT DOES: Calls StartDoomOfTheLivingTask, which starts Bloodfest.
# HOW: The same few steps as AlexanderEntry of m_alex.
# Entry and exit: those of what it calls.
.section .text.StartDoomOfTheLiving, "ax", @progbits
.globl StartDoomOfTheLiving
StartDoomOfTheLiving:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartDoomOfTheLivingTask
     nop
    lui $v0, %hi(doom_of_the_living_movements)
    addiu $v0, $v0, %lo(doom_of_the_living_movements)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
