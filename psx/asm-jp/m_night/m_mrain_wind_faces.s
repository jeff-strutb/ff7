# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_night 801B0948 PrepareNightmareWind
# WHAT IT DOES: Gets the model of the whirl ready.
# HOW: Finds the list of faces behind the corners and has the texture laid round them. The stack stands at the end of the fast RAM meanwhile.
# Entry: the work area with the model in it. Exit: the work area's result, which nothing here sets.
.section .text.PrepareNightmareWind, "ax", @progbits
.globl PrepareNightmareWind
PrepareNightmareWind:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lw $a1, 0x0($s0)
    lui $v1, 0xFFFF
    lw $a2, 0x0($a1)
    addiu $a1, $a1, 0x4
    addu $a2, $a1, $a2
    lw $v0, 0x0($a2)
    lui $a3, 0x1F80
    ori $a3, $a3, 0x3FC
    and $v0, $v0, $v1
    sw $v0, 0x10($s0)
    addu $t0, $a3, $zero
    sw $sp, 0x0($t0)
    addiu $t0, $t0, -0x4
    addu $sp, $t0, $zero
    jal MapNightmareWindFaces
     addiu $a2, $a2, 0x4
    addiu $sp, $sp, 0x4
    lw $sp, 0x0($sp)
    lw $v0, 0xC($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
