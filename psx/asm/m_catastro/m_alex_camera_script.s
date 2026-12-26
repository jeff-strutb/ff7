# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_catastro 801B0058 CatastropheEntry
# WHAT IT DOES: Calls StartCatastrophe, which starts Catastrophe.
# HOW: The same few steps as AlexanderEntry of m_alex.
# Entry and exit: those of what it calls.
.section .text.CatastropheEntry, "ax", @progbits
.globl CatastropheEntry
CatastropheEntry:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartCatastrophe
     nop
    lui $v0, %hi(catastrophe_battle_data)
    addiu $v0, $v0, %lo(catastrophe_battle_data)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_catastro 801B0B40 ReadCatastropheFrames
# WHAT IT DOES: Reads the next number of a script.
# HOW: A number below zero stands for a variable, whose value is given in its place.
# Entry: where the script's place is kept. Exit: the number; the place moves on.
.section .text.ReadCatastropheFrames, "ax", @progbits
.globl ReadCatastropheFrames
ReadCatastropheFrames:
    lw $v1, 0x0($a0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0x0($a0)
    lh $v1, 0x0($v1)
    nop
    bgez $v1, .L801B0B74
     nop
    lui $v0, %hi(camera_script_variables)
    addiu $v0, $v0, %lo(camera_script_variables)
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    lh $v1, 0x0($v0)
.L801B0B74:
    jr $ra
     addu $v0, $v1, $zero

# @routine m_catastro 801B1C9C StartCatastropheCamera
# WHAT IT DOES: Starts the task that runs a camera script.
# HOW: Takes a free task and gives it what the script needs.
# Entry: the script, the matrix its places are measured in, the actor it means by 0. Exit: nothing.
.section .text.StartCatastropheCamera, "ax", @progbits
.globl StartCatastropheCamera
StartCatastropheCamera:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s2, 0x18($sp)
    lui $a0, %hi(RunCatastropheCamera)
    addiu $a0, $a0, %lo(RunCatastropheCamera)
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
