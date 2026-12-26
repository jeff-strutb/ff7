# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hikari2 801B008C DrawBlueGlow
# WHAT IT DOES: Lays the blue glow over the screen.
# HOW: The glow changes by the same step each frame. The task ends when it is back at 0.
# Entry: nothing. Exit: nothing.
.section .text.DrawBlueGlow, "ax", @progbits
.globl DrawBlueGlow
DrawBlueGlow:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $a0, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a2, %hi(blue_glow_level)
    lh $a2, %lo(blue_glow_level)($a2)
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
    bne $v1, $zero, .L801B010C
     nop
    lui $v0, %hi(blue_glow_level)
    lhu $v0, %lo(blue_glow_level)($v0)
    lui $v1, %hi(blue_glow_step)
    lhu $v1, %lo(blue_glow_step)($v1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(blue_glow_level)
    sh $v0, %lo(blue_glow_level)($at)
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

# @routine m_hikari2 801B0120 StartBlueGlow
# WHAT IT DOES: Lets the glow come up and the stage go dark.
# HOW: Starts the task that draws the glow, from 0. The stage takes 15 frames.
# Entry: frames: how long the glow takes to its full strength. Exit: nothing.
.section .text.StartBlueGlow, "ax", @progbits
.globl StartBlueGlow
StartBlueGlow:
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
    lui $a0, %hi(DrawBlueGlow)
    addiu $a0, $a0, %lo(DrawBlueGlow)
    sw $ra, 0x10($sp)
    lui $at, %hi(blue_glow_level)
    sh $zero, %lo(blue_glow_level)($at)
    lui $at, %hi(blue_glow_step)
    sh $v0, %lo(blue_glow_step)($at)
    jal StartEffectTask
     nop
    ori $a0, $zero, 0x1000
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0xF
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_hikari2 801B01B4 EndBlueGlow
# WHAT IT DOES: Lets the glow go away and the stage get light again.
# HOW: Turns the step round; the task that draws the glow ends itself at 0.
# Entry: frames: how long the glow takes. Exit: nothing.
.section .text.EndBlueGlow, "ax", @progbits
.globl EndBlueGlow
EndBlueGlow:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    ori $v0, $zero, 0xFF
    div $zero, $v0, $a0
    bne $a0, $zero, .L801B01D0
     nop
    break 7
.L801B01D0:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801B01E8
     lui $at, 0x8000
    bne $v0, $at, .L801B01E8
     nop
    break 6
.L801B01E8:
    mflo $v0
    addiu $sp, $sp, -0x18
    ori $v1, $zero, 0xFF
    addu $a0, $zero, $zero
    sw $ra, 0x10($sp)
    lui $at, %hi(blue_glow_level)
    sh $v1, %lo(blue_glow_level)($at)
    subu $v0, $zero, $v0
    lui $at, %hi(blue_glow_step)
    sh $v0, %lo(blue_glow_step)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0xF
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_hikari2 801B02E0 DrawBlueGlowExplosion
# WHAT IT DOES: Draws one explosion.
# HOW: Shows one picture of its sprite each frame and ends the task after the last.
# Entry: nothing; the running task has the place. Exit: nothing.
.section .text.DrawBlueGlowExplosion, "ax", @progbits
.globl DrawBlueGlowExplosion
DrawBlueGlowExplosion:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x1800
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801B8AE0)
    addiu $v1, $v1, %lo(D_801B8AE0)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(blue_glow_packet_pointer)
    lw $a3, %lo(blue_glow_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(blue_glow_packet_pointer)
    sw $v0, %lo(blue_glow_packet_pointer)($at)
    bne $v1, $zero, .L801B0388
     nop
    lhu $v0, 0x2($s0)
    lui $v1, %hi(blue_glow_explosion_frames)
    lw $v1, %lo(blue_glow_explosion_frames)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B0388
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0388:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
