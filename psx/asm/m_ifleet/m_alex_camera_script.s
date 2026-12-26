# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_ifleet 801B0040 StartIfritEffect
# WHAT IT DOES: Calls SetUpIfritScene, which sets the summon up: its textures, its place, its timetable and its camera.
# HOW: Hands the summon's data back to the battle.
# Entry: that of what it calls. Exit: the address of the data.
.section .text.StartIfritEffect, "ax", @progbits
.globl StartIfritEffect
StartIfritEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal SetUpIfritScene
     nop
    lui $v0, %hi(ifrit_data)
    addiu $v0, $v0, %lo(ifrit_data)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_ifleet 801B0068 ReadIfritCameraLength
# WHAT IT DOES: Reads the next number of a script.
# HOW: A number below zero stands for a variable, whose value is given in its place.
# Entry: where the script's place is kept. Exit: the number; the place moves on.
.section .text.ReadIfritCameraLength, "ax", @progbits
.globl ReadIfritCameraLength
ReadIfritCameraLength:
    lw $v1, 0x0($a0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0x0($a0)
    lh $v1, 0x0($v1)
    nop
    bgez $v1, .L801B009C
     nop
    lui $v0, %hi(camera_script_variables)
    addiu $v0, $v0, %lo(camera_script_variables)
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    lh $v1, 0x0($v0)
.L801B009C:
    jr $ra
     addu $v0, $v1, $zero

# @routine m_ifleet 801B11BC StartIfritCameraScript
# WHAT IT DOES: Starts the task that runs a camera script.
# HOW: Takes a free task and gives it what the script needs.
# Entry: the script, the matrix its places are measured in, the actor it means by 0. Exit: nothing.
.section .text.StartIfritCameraScript, "ax", @progbits
.globl StartIfritCameraScript
StartIfritCameraScript:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s2, 0x18($sp)
    lui $a0, %hi(RunIfritCameraScript)
    addiu $a0, $a0, %lo(RunIfritCameraScript)
    sw $ra, 0x1C($sp)
    jal StartEffectTask
     addu $s2, $a2, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    sw $s0, 0xC($v0)
    sw $s1, 0x10($v0)
    sh $s2, 0x14($v0)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
