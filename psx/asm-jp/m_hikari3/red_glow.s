# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hikari3 801B008C DrawRedGlow
# WHAT IT DOES: Lays the red glow over the screen.
# HOW: The glow changes by the same step each frame. The task ends when it is back at 0.
# Entry: nothing. Exit: nothing.
.section .text.DrawRedGlow, "ax", @progbits
.globl DrawRedGlow
DrawRedGlow:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $a1, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(red_glow_level)
    lh $a0, %lo(red_glow_level)($a0)
    addu $a2, $zero, $zero
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    jal AddScreenColour
     addu $s0, $v0, $v1
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B010C
     nop
    lui $v0, %hi(red_glow_level)
    lhu $v0, %lo(red_glow_level)($v0)
    lui $v1, %hi(red_glow_step)
    lhu $v1, %lo(red_glow_step)($v1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(red_glow_level)
    sh $v0, %lo(red_glow_level)($at)
    sll $v0, $v0, 16
    bne $v0, $zero, .L801B010C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B010C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_hikari3 801B0120 StartRedGlow
# WHAT IT DOES: Lets the glow come up.
# HOW: Starts the task that draws the glow, from 0.
# Entry: frames: how long the glow takes to its full strength. Exit: nothing.
.section .text.StartRedGlow, "ax", @progbits
.globl StartRedGlow
StartRedGlow:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    ori $v0, $zero, 0xFF
    div $zero, $v0, $a0
    bne $a0, $zero, .L801B013C
     nop
    break 7
.L801B013C:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801B0154
     lui $at, 0x8000
    bne $v0, $at, .L801B0154
     nop
    break 6
.L801B0154:
    mflo $v0
    addiu $sp, $sp, -0x18
    lui $a0, %hi(DrawRedGlow)
    addiu $a0, $a0, %lo(DrawRedGlow)
    sw $ra, 0x10($sp)
    lui $at, %hi(red_glow_level)
    sh $zero, %lo(red_glow_level)($at)
    lui $at, %hi(red_glow_step)
    sh $v0, %lo(red_glow_step)($at)
    jal StartEffectTask
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_hikari3 801B0190 EndRedGlow
# WHAT IT DOES: Lets the glow go away.
# HOW: Turns the step round; the task that draws the glow ends itself at 0.
# Entry: frames: how long the glow takes. Exit: nothing.
.section .text.EndRedGlow, "ax", @progbits
.globl EndRedGlow
EndRedGlow:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    ori $v0, $zero, 0xFF
    div $zero, $v0, $a0
    bne $a0, $zero, .L801B01AC
     nop
    break 7
.L801B01AC:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801B01C4
     lui $at, 0x8000
    bne $v0, $at, .L801B01C4
     nop
    break 6
.L801B01C4:
    mflo $v0
    ori $v1, $zero, 0xFF
    lui $at, %hi(red_glow_level)
    sh $v1, %lo(red_glow_level)($at)
    subu $v0, $zero, $v0
    lui $at, %hi(red_glow_step)
    sh $v0, %lo(red_glow_step)($at)
    jr $ra
     nop
