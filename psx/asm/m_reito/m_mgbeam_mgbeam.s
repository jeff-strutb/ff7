# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_reito 801B1C2C DrawFreezeSplinter
# WHAT IT DOES: Moves and draws one piece of ice on its way to the target.
# HOW: The model is laid along the line of fire. Ends after 7 frames. While the battle is paused it is drawn but does not move.
# Entry: nothing; the running task holds place and step. Exit: the packet pointer moves on.
.section .text.DrawFreezeSplinter, "ax", @progbits
.globl DrawFreezeSplinter
DrawFreezeSplinter:
    addiu $sp, $sp, -0x58
    lui $a0, %hi(freeze_splinter_turn)
    addiu $a0, $a0, %lo(freeze_splinter_turn)
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    jal RotMatrix
     addu $s0, $v0, $v1
    lui $a0, %hi(freeze_ray_matrix)
    addiu $a0, $a0, %lo(freeze_ray_matrix)
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    lui $a1, %hi(freeze_splinter_scale)
    addiu $a1, $a1, %lo(freeze_splinter_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x10
    lh $v0, 0x4($s0)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s0)
    addiu $a1, $sp, 0x10
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s0)
    addu $a2, $a1, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(freeze_splinter_request)
    addiu $a0, $a0, %lo(freeze_splinter_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(freeze_ray_packets)
    lw $a3, %lo(freeze_ray_packets)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(freeze_ray_packets)
    sw $v0, %lo(freeze_ray_packets)($at)
    bne $v1, $zero, .L801B1D60
     nop
    lhu $v0, 0x4($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x6($s0)
    lhu $a1, 0xE($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v1, 0x6($s0)
    lhu $v1, 0x8($s0)
    lhu $a0, 0x10($s0)
    sh $v0, 0x4($s0)
    lhu $v0, 0x2($s0)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x8($s0)
    ori $v1, $zero, 0x7
    bne $v0, $v1, .L801B1D60
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B1D60:
    lw $ra, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop
