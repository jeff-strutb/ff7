# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tbreath 801B063C RunElectricBlastBlue
# WHAT IT DOES: Turns the whole picture blue and back again.
# HOW: The blue grows by 15 a frame for 16 frames and sinks the same way from frame 17 on. The task ends after 32 frames.
# Entry: nothing; the running task counts the frames. Exit: the blue in a global; the battle's packet pointer moves on.
.section .text.RunElectricBlastBlue, "ax", @progbits
.globl RunElectricBlastBlue
RunElectricBlastBlue:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $a0, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a2, %hi(electric_blast_blue)
    lh $a2, %lo(electric_blast_blue)($a2)
    addu $a1, $zero, $zero
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    jal AddScreenColour
     addu $s0, $v0, $v1
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B0708
     nop
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x10
    beq $v0, $zero, .L801B06B8
     nop
    lui $v0, %hi(electric_blast_blue)
    lhu $v0, %lo(electric_blast_blue)($v0)
    nop
    addiu $v0, $v0, 0xF
    lui $at, %hi(electric_blast_blue)
    sh $v0, %lo(electric_blast_blue)($at)
.L801B06B8:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x11
    bne $v0, $zero, .L801B06E4
     ori $v1, $zero, 0x20
    lui $v0, %hi(electric_blast_blue)
    lhu $v0, %lo(electric_blast_blue)($v0)
    nop
    addiu $v0, $v0, -0xF
    lui $at, %hi(electric_blast_blue)
    sh $v0, %lo(electric_blast_blue)($at)
.L801B06E4:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0708
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0708:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
