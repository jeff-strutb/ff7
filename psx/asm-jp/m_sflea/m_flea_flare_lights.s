# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_sflea 801B0BC4 DrawShadowFlareFlicker
# WHAT IT DOES: Draws a spark near the target.
# HOW: A sprite whose pictures go by a table of twelve.
# Entry: nothing; the running task has the place. Exit: the packet pointer moves on.
.section .text.DrawShadowFlareFlicker, "ax", @progbits
.globl DrawShadowFlareFlicker
DrawShadowFlareFlicker:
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
    lui $v1, %hi(D_801D3C80)
    addiu $v1, $v1, %lo(D_801D3C80)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lh $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(shadow_flare_packets)
    lw $a3, %lo(shadow_flare_packets)($a3)
    sll $v0, $v0, 1
    lui $at, %hi(shadow_flare_flicker_pictures)
    addiu $at, $at, %lo(shadow_flare_flicker_pictures)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lh $v1, 0x2($s0)
    lui $at, %hi(shadow_flare_packets)
    sw $v0, %lo(shadow_flare_packets)($at)
    slti $v1, $v1, 0xB
    bne $v1, $zero, .L801B0C58
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0C58:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0C7C
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0C7C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_sflea 801B0C90 DrawShadowFlareOrb
# WHAT IT DOES: Draws one light and moves it on.
# HOW: One that comes to the target gets smaller and goes through eight pictures. One that leaves it keeps its size, goes through them backwards at
#      half the speed and fades from frame 8 on.
# Entry: nothing; the running task has the place, the step, the size and which of the two it is. Exit: the packet pointer moves on.
.section .text.DrawShadowFlareOrb, "ax", @progbits
.globl DrawShadowFlareOrb
DrawShadowFlareOrb:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x18($s0)
    nop
    beq $v0, $zero, .L801B0D38
     ori $s1, $zero, 0xE
    ori $v1, $zero, 0x7
    lhu $v0, 0x2($s0)
    lhu $a1, 0x16($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    subu $v1, $v1, $v0
    lui $at, %hi(D_801D3C8C)
    sh $v1, %lo(D_801D3C8C)($at)
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x8
    bne $v0, $zero, .L801B0D14
     ori $a0, $zero, 0x80
    addiu $v1, $v1, -0x8
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
.L801B0D14:
    addu $v0, $a0, $zero
    lui $at, %hi(D_801D3C8A)
    sb $v0, %lo(D_801D3C8A)($at)
    lui $at, %hi(D_801D3C89)
    sb $v0, %lo(D_801D3C89)($at)
    lui $at, %hi(D_801D3C88)
    sb $v0, %lo(D_801D3C88)($at)
    j .L801B0D58
     addiu $a0, $s0, 0x4
.L801B0D38:
    ori $s1, $zero, 0x7
    lh $a0, 0x2($s0)
    ori $v0, $zero, 0x2000
    sll $v1, $a0, 9
    subu $a1, $v0, $v1
    lui $at, %hi(D_801D3C8C)
    sh $a0, %lo(D_801D3C8C)($at)
    addiu $a0, $s0, 0x4
.L801B0D58:
    sll $a1, $a1, 16
    lh $a2, 0x14($s0)
    jal PlaceScaledBillboard
     sra $a1, $a1, 16
    lui $a0, %hi(shadow_flare_light_request)
    addiu $a0, $a0, %lo(shadow_flare_light_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(shadow_flare_packets)
    lw $a3, %lo(shadow_flare_packets)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s0)
    lui $at, %hi(shadow_flare_packets)
    sw $v0, %lo(shadow_flare_packets)($at)
    slt $v1, $v1, $s1
    bne $v1, $zero, .L801B0DA8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0DA8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0DF8
     nop
    lhu $v0, 0x4($s0)
    lhu $a2, 0x2($s0)
    lhu $v1, 0xC($s0)
    lhu $a0, 0xE($s0)
    lhu $a1, 0x10($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    lhu $v1, 0x8($s0)
    addiu $a2, $a2, 0x1
    sh $a2, 0x2($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x6($s0)
    sh $v1, 0x8($s0)
.L801B0DF8:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
