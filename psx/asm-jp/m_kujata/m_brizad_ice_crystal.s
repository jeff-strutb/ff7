# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_kujata 801B7F24 StartKjataWaveRider
# WHAT IT DOES: Starts the task that lets one actor go up and down with the wave.
# HOW: The task gets the target's number. The summon has the battle call it for the actors 4 to 9.
# Entry: the target's number. Exit: nothing.
.section .text.StartKjataWaveRider, "ax", @progbits
.globl StartKjataWaveRider
StartKjataWaveRider:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(RunKjataWaveRider)
    addiu $a0, $a0, %lo(RunKjataWaveRider)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $s0, 0x0($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
