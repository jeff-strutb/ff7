# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_sldfang 801B0054 StartSledFang
# WHAT IT DOES: Calls StartFangLimit, which starts Sled Fang or Blood Fang.
# HOW: The same few steps as ConfusionStart of m_conf.
# Entry and exit: those of what it calls.
.section .text.StartSledFang, "ax", @progbits
.globl StartSledFang
StartSledFang:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartFangLimit
     addu $a2, $zero, $zero
    lui $v0, %hi(fang_battle_data)
    addiu $v0, $v0, %lo(fang_battle_data)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
