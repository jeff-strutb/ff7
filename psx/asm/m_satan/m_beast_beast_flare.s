# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_satan 801B00E0 StartSatanSlam
# WHAT IT DOES: Calls StartSatanSlamTasks, which starts the effect.
# HOW: The same few steps as StartBeastFlare of m_beast.
# Entry and exit: those of what it calls.
.section .text.StartSatanSlam, "ax", @progbits
.globl StartSatanSlam
StartSatanSlam:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartSatanSlamTasks
     nop
    addu $v0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_satan 801B0104 ContinueSatanSlam
# WHAT IT DOES: Calls ResumeSatanSlam, which lets the second part of Satan Slam run.
# HOW: The same few steps as StartBeastFlare of m_beast.
# Entry and exit: those of what it calls.
.section .text.ContinueSatanSlam, "ax", @progbits
.globl ContinueSatanSlam
ContinueSatanSlam:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal ResumeSatanSlam
     nop
    addu $v0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
