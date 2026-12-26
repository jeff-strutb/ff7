# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_onsen 801B05AC RunHotSpringEffect
# WHAT IT DOES: Runs the attack on one target and lays a grey over the picture, for 70 frames.
# HOW: The grey gets brighter in the first 16 frames and goes again in the last 15. The fountain starts at once, and the battle hears of the hit at
#      frame 60.
# Entry: nothing; the running task has the target in valueD and counts the frames. Exit: the packet pointer moves on.
.section .text.RunHotSpringEffect, "ax", @progbits
.globl RunHotSpringEffect
RunHotSpringEffect:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(hot_spring_light)
    lh $a0, %lo(hot_spring_light)($a0)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    addu $a1, $a0, $zero
    jal AddScreenColour
     addu $a2, $a0, $zero
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B06B4
     nop
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B0628
     slti $v0, $v0, 0x10
    lui $a0, %hi(RunHotSpringDrops)
    addiu $a0, $a0, %lo(RunHotSpringDrops)
    jal StartEffectTask
     nop
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x10
.L801B0628:
    beq $v0, $zero, .L801B0648
     nop
    lui $v0, %hi(hot_spring_light)
    lhu $v0, %lo(hot_spring_light)($v0)
    nop
    addiu $v0, $v0, 0x4
    lui $at, %hi(hot_spring_light)
    sh $v0, %lo(hot_spring_light)($at)
.L801B0648:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x37
    bne $v0, $zero, .L801B0674
     nop
    lui $v0, %hi(hot_spring_light)
    lhu $v0, %lo(hot_spring_light)($v0)
    nop
    addiu $v0, $v0, -0x4
    lui $at, %hi(hot_spring_light)
    sh $v0, %lo(hot_spring_light)($at)
.L801B0674:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x3C
    bne $v1, $v0, .L801B0690
     nop
    lh $a0, 0x18($s0)
    jal ShowTargetHit
     nop
.L801B0690:
    lhu $v0, 0x2($s0)
    ori $v1, $zero, 0x46
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B06B4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B06B4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
