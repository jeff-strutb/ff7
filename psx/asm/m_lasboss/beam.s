# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_lasboss 801B1B6C DrawLasboss1Debris
# WHAT IT DOES: A task that draws and moves one piece that is thrown up.
# HOW: It rises faster in every frame and runs through its animation once.
# Entry: nothing; the running task has the place and the step. Exit: nothing.
.section .text.DrawLasboss1Debris, "ax", @progbits
.globl DrawLasboss1Debris
DrawLasboss1Debris:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x2000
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
    lui $v1, %hi(D_801D6B08)
    addiu $v1, $v1, %lo(D_801D6B08)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(lasboss1_next_packet)
    lw $a3, %lo(lasboss1_next_packet)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(lasboss1_next_packet)
    sw $v0, %lo(lasboss1_next_packet)($at)
    bne $v1, $zero, .L801B1C4C
     nop
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    lhu $a0, 0xE($s0)
    lhu $a1, 0x10($s0)
    addu $v0, $v0, $v1
    lhu $v1, 0x8($s0)
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x8($s0)
    lhu $v1, 0xE($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s0)
    lhu $v0, 0x2($s0)
    addiu $v1, $v1, -0x32
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sh $v1, 0xE($s0)
    lui $v1, %hi(D_801D6354)
    lw $v1, %lo(D_801D6354)($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1C4C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B1C4C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_lasboss 801B1C60 DrawLasboss1Shell
# WHAT IT DOES: A task that draws the turning shell left when the orb bursts.
# HOW: Six times the size of its model, for 60 frames. It turns about two axes at once.
# Entry: nothing; the running task has the place. Exit: nothing.
.section .text.DrawLasboss1Shell, "ax", @progbits
.globl DrawLasboss1Shell
DrawLasboss1Shell:
    addiu $sp, $sp, -0x68
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x2($s1)
    addiu $a0, $sp, 0x50
    sll $v0, $v0, 8
    sh $v0, 0x50($sp)
    lhu $v0, 0x2($s1)
    addiu $a1, $sp, 0x10
    sh $zero, 0x54($sp)
    sll $v0, $v0, 8
    jal RotMatrixYXZ
     sh $v0, 0x52($sp)
    lui $a1, %hi(lasboss1_shell_scale)
    addiu $a1, $a1, %lo(lasboss1_shell_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x10
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(lasboss1_shell_request)
    addiu $a0, $a0, %lo(lasboss1_shell_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(lasboss1_next_packet)
    lw $a3, %lo(lasboss1_next_packet)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(lasboss1_next_packet)
    sw $v0, %lo(lasboss1_next_packet)($at)
    bne $v1, $zero, .L801B1D70
     ori $v1, $zero, 0x3C
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1D70
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1D70:
    lw $ra, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_lasboss 801B1D88 RunLasboss1Spray
# WHAT IT DOES: A task that throws up pieces at one place for ten frames.
# HOW: One in every second frame, near the place and a little above the ground, away from the beam's end.
# Entry: nothing; the running task has the place. Exit: the tasks it starts.
.section .text.RunLasboss1Spray, "ax", @progbits
.globl RunLasboss1Spray
RunLasboss1Spray:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    lui $s3, %hi(effect_tasks)
    addiu $s3, $s3, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B1EE4
     addu $s2, $v0, $s3
    lhu $v0, 0x2($s2)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B1EC0
     nop
    lui $a0, %hi(DrawLasboss1Debris)
    addiu $a0, $a0, %lo(DrawLasboss1Debris)
    jal StartEffectTask
     lui $s1, 0x51EB
    ori $s1, $s1, 0x851F
    sll $s0, $v0, 5
    lhu $v0, 0x4($s2)
    addu $s0, $s0, $s3
    jal func_80042DA8
     sh $v0, 0x4($s0)
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    lhu $a0, 0x8($s2)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x190
    jal func_80042DA8
     sh $a0, 0x8($s0)
    subu $v0, $zero, $v0
    mult $v0, $s1
    ori $v1, $zero, 0x64
    sh $v1, 0xC($s0)
    addiu $v1, $zero, -0x190
    sh $v1, 0xE($s0)
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x6($s0)
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v1, $zero, -0x190
    subu $v1, $v1, $v0
    sh $v1, 0x10($s0)
.L801B1EC0:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0xA
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1EE4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B1EE4:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_lasboss 801B1F04 DrawLasboss1Beam
# WHAT IT DOES: A task that draws the beam while it grows longer.
# HOW: Its model is stretched by 1600 more in each of 20 frames. In the first 15 a place 800 further along throws up pieces.
# Entry: nothing; the running task has the place. Exit: the tasks it starts.
.section .text.DrawLasboss1Beam, "ax", @progbits
.globl DrawLasboss1Beam
DrawLasboss1Beam:
    addiu $sp, $sp, -0x60
    lui $a0, %hi(lasboss1_beam_turn)
    addiu $a0, $a0, %lo(lasboss1_beam_turn)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $a1, $sp, 0x10
    sw $s2, 0x58($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x5C($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     addu $s1, $v0, $s2
    addiu $a0, $sp, 0x10
    lui $a2, %hi(D_801D6B30)
    addiu $a2, $a2, %lo(D_801D6B30)
    lh $v1, 0x2($s1)
    addiu $a1, $a2, -0x4
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    jal ScaleMatrix
     sw $v0, 0x0($a2)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(lasboss1_beam_request)
    addiu $a0, $a0, %lo(lasboss1_beam_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(lasboss1_next_packet)
    lw $a3, %lo(lasboss1_next_packet)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(lasboss1_next_packet)
    sw $v0, %lo(lasboss1_next_packet)($at)
    bne $v1, $zero, .L801B207C
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0xF
    beq $v0, $zero, .L801B2058
     nop
    lui $a0, %hi(RunLasboss1Spray)
    addiu $a0, $a0, %lo(RunLasboss1Spray)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $v0, $v0, $s2
    ori $v1, $zero, 0x7D0
    sh $v1, 0x4($v0)
    lh $a0, 0x2($s1)
    lhu $a1, 0x8($s1)
    sh $zero, 0x6($v0)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    addu $a1, $a1, $v1
    sh $a1, 0x8($v0)
.L801B2058:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x14
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B207C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B207C:
    lw $ra, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_lasboss 801B2098 DrawLasboss1Ring
# WHAT IT DOES: A task that draws one ring and moves it along the beam.
# HOW: Ten steps of 698. Its width is the same for all rings at a time and gets smaller at the end.
# Entry: nothing; the running task has the place, lasboss1_ring_width the width. Exit: nothing.
.section .text.DrawLasboss1Ring, "ax", @progbits
.globl DrawLasboss1Ring
DrawLasboss1Ring:
    addiu $sp, $sp, -0x70
    lui $a0, %hi(lasboss1_ring_turn)
    addiu $a0, $a0, %lo(lasboss1_ring_turn)
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     addu $s1, $v0, $v1
    addiu $a0, $sp, 0x10
    addiu $a1, $sp, 0x50
    lui $v1, %hi(lasboss1_ring_width)
    lh $v1, %lo(lasboss1_ring_width)($v1)
    ori $v0, $zero, 0x5000
    sw $v0, 0x54($sp)
    sw $v1, 0x58($sp)
    jal ScaleMatrix
     sw $v1, 0x50($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(lasboss1_ring_request)
    addiu $a0, $a0, %lo(lasboss1_ring_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(lasboss1_next_packet)
    lw $a3, %lo(lasboss1_next_packet)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(lasboss1_next_packet)
    sw $v0, %lo(lasboss1_next_packet)($at)
    bne $v1, $zero, .L801B21B0
     nop
    lhu $v0, 0x8($s1)
    lhu $v1, 0x2($s1)
    addiu $v0, $v0, 0x2BA
    addiu $v1, $v1, 0x1
    sh $v1, 0x2($s1)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sh $v0, 0x8($s1)
    ori $v0, $zero, 0xA
    bne $v1, $v0, .L801B21B0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B21B0:
    lw $ra, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop
