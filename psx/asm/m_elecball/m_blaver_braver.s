# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_elecball 801B0B10 StartElectricShockOnTarget
# WHAT IT DOES: Starts the attack Electric Shock at one target.
# HOW: The task gets the numbers of both actors.
# Entry: the target's number, the attacker's number. Exit: nothing.
.section .text.StartElectricShockOnTarget, "ax", @progbits
.globl StartElectricShockOnTarget
StartElectricShockOnTarget:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(RunElectricShockOnTarget)
    addiu $a0, $a0, %lo(RunElectricShockOnTarget)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    sh $s0, 0x4($v0)
    sh $s1, 0x6($v0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
