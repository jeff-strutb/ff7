# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_magend 801B03F4 StartMagendOnTarget
# WHAT IT DOES: Starts the task that throws the pieces and hits one target.
# HOW: The task keeps the target and the attacker.
# Entry: the target, the attacker. Exit: nothing.
.section .text.StartMagendOnTarget, "ax", @progbits
.globl StartMagendOnTarget
StartMagendOnTarget:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(RunMagend)
    addiu $a0, $a0, %lo(RunMagend)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    sh $s0, 0x1C($v0)
    sh $s1, 0x1E($v0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
