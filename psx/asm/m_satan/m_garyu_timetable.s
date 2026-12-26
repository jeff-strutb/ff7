# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_satan 801B672C ResumeSatanSlam
# WHAT IT DOES: Lets the second part of Satan Slam run.
# HOW: Starts the task that waits for it and takes the bit away that holds the effect. If the attacker is the only target, the effect is told to end
#      at once.
# Entry: targets as bits, attacker. Exit: both are kept in globals.
.section .text.ResumeSatanSlam, "ax", @progbits
.globl ResumeSatanSlam
ResumeSatanSlam:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(WaitForSatanSlamPart)
    addiu $a0, $a0, %lo(WaitForSatanSlamPart)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a1, 0xBFFF
    ori $a1, $a1, 0xFFFF
    sll $v0, $v0, 5
    ori $v1, $zero, 0x80
    lui $at, %hi(D_8016298C)
    addiu $at, $at, %lo(D_8016298C)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    ori $v0, $zero, 0x1
    lui $a0, %hi(satan_state)
    lw $a0, %lo(satan_state)($a0)
    sllv $v0, $v0, $s1
    and $a0, $a0, $a1
    lui $at, %hi(satan_state)
    sw $a0, %lo(satan_state)($at)
    bne $s0, $v0, .L801B67A0
     lui $v0, 0x2000
    or $v0, $a0, $v0
    lui $at, %hi(satan_state)
    sw $v0, %lo(satan_state)($at)
.L801B67A0:
    lui $at, %hi(satan_targets)
    sw $s0, %lo(satan_targets)($at)
    lui $at, %hi(satan_attacker)
    sw $s1, %lo(satan_attacker)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
