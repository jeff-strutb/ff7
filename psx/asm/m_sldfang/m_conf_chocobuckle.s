# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_sldfang 801B007C StartBloodFang
# WHAT IT DOES: Calls StartFangLimit, which starts Sled Fang or Blood Fang.
# HOW: The same few steps as ChocobuckleStart of m_conf.
# Entry and exit: those of what it calls.
.section .text.StartBloodFang, "ax", @progbits
.globl StartBloodFang
StartBloodFang:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartFangLimit
     ori $a2, $zero, 0x1
    lui $v0, %hi(fang_battle_data)
    addiu $v0, $v0, %lo(fang_battle_data)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
