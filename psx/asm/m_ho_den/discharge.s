# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_ho_den 801B0148 DrawHoDenGlow
# WHAT IT DOES: Draws the light at the attacker's weapon.
# HOW: The light grows for 36 frames and gets darker in the last eight. Two pictures of its sprite take turns.
# Entry: nothing; the running task has the place. Exit: nothing.
.section .text.DrawHoDenGlow, "ax", @progbits
.globl DrawHoDenGlow
DrawHoDenGlow:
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
    lh $v0, 0x2($s0)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x1C
    bne $v0, $zero, .L801B0190
     ori $s1, $zero, 0x8
    ori $v0, $zero, 0x24
    subu $s1, $v0, $v1
.L801B0190:
    addiu $a0, $s0, 0x4
    lh $v0, 0x2($s0)
    addu $a2, $zero, $zero
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 3
    addu $a1, $a1, $v0
    sll $a1, $a1, 3
    addiu $a1, $a1, 0x2000
    sll $a1, $a1, 16
    jal PlaceScaledBillboard
     sra $a1, $a1, 16
    sll $v1, $s1, 4
    lui $t0, %hi(D_801D6C70)
    addiu $t0, $t0, %lo(D_801D6C70)
    addiu $a0, $t0, -0x8
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(ho_den_packet_pointer)
    lw $a3, %lo(ho_den_packet_pointer)($a3)
    ori $a2, $zero, 0xC
    lui $at, %hi(D_801D6C6E)
    sb $v1, %lo(D_801D6C6E)($at)
    lui $at, %hi(D_801D6C6D)
    sb $v1, %lo(D_801D6C6D)($at)
    lui $at, %hi(D_801D6C6C)
    sb $v1, %lo(D_801D6C6C)($at)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    jal DrawEffectSpriteFrame
     sh $v1, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(ho_den_packet_pointer)
    sw $v0, %lo(ho_den_packet_pointer)($at)
    bne $v1, $zero, .L801B0264
     ori $v1, $zero, 0x24
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0264
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0264:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_ho_den 801B027C DrawHoDenShell
# WHAT IT DOES: Draws a shell of light that closes in on the weapon.
# HOW: The same model is drawn twice, in two sizes that turn against each other. Both shrink to nothing in 20 frames.
# Entry: nothing; the running task has the place. Exit: nothing.
.section .text.DrawHoDenShell, "ax", @progbits
.globl DrawHoDenShell
DrawHoDenShell:
    addiu $sp, $sp, -0x78
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s3, 0x64($sp)
    addiu $s3, $sp, 0x50
    sw $ra, 0x70($sp)
    sw $s5, 0x6C($sp)
    sw $s4, 0x68($sp)
    sw $s2, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sll $v0, $v0, 5
    addu $s5, $v0, $v1
    lhu $v0, 0x2($s5)
    addu $a0, $s3, $zero
    sll $v0, $v0, 6
    sh $v0, 0x50($sp)
    lhu $v0, 0x2($s5)
    addiu $a1, $sp, 0x10
    sh $zero, 0x54($sp)
    sll $v0, $v0, 7
    jal RotMatrixYXZ
     sh $v0, 0x52($sp)
    addiu $a0, $sp, 0x10
    lui $s1, %hi(ho_den_shell_scale)
    addiu $s1, $s1, %lo(ho_den_shell_scale)
    lh $a2, 0x2($s5)
    addu $a1, $s1, $zero
    sll $v0, $a2, 1
    addu $v0, $v0, $a2
    sll $v1, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $a2
    ori $v1, $zero, 0x2000
    subu $v1, $v1, $v0
    lui $at, %hi(D_801D6D50)
    sw $v1, %lo(D_801D6D50)($at)
    lui $at, %hi(D_801D6D4C)
    sw $v1, %lo(D_801D6D4C)($at)
    jal ScaleMatrix
     sw $v1, 0x0($s1)
    lui $s4, %hi(battle_camera_matrix)
    addiu $s4, $s4, %lo(battle_camera_matrix)
    addu $a0, $s4, $zero
    lh $v0, 0x4($s5)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s5)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s5)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $t0, %hi(D_801D6C7E)
    addiu $t0, $t0, %lo(D_801D6C7E)
    addiu $s2, $t0, -0xA
    addu $a0, $s2, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(ho_den_packet_pointer)
    lw $a3, %lo(ho_den_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v1, 0x2($s5)
    addiu $a1, $a1, 0x70
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    jal DrawEffectModel
     sh $v0, 0x0($t0)
    lhu $v1, 0x2($s5)
    addu $a0, $s3, $zero
    sll $v1, $v1, 6
    sh $v1, 0x50($sp)
    lhu $v1, 0x2($s5)
    addiu $a1, $sp, 0x10
    lui $at, %hi(ho_den_packet_pointer)
    sw $v0, %lo(ho_den_packet_pointer)($at)
    sh $zero, 0x54($sp)
    subu $v1, $zero, $v1
    sll $v1, $v1, 7
    jal RotMatrixYXZ
     sh $v1, 0x52($sp)
    addiu $a0, $sp, 0x10
    lh $a2, 0x2($s5)
    addu $a1, $s1, $zero
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v1, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $v0, $v0, $a2
    ori $v1, $zero, 0x1800
    subu $v1, $v1, $v0
    lui $at, %hi(D_801D6D50)
    sw $v1, %lo(D_801D6D50)($at)
    lui $at, %hi(D_801D6D4C)
    sw $v1, %lo(D_801D6D4C)($at)
    jal ScaleMatrix
     sw $v1, 0x0($a1)
    lh $v0, 0x4($s5)
    addu $a0, $s4, $zero
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s5)
    addiu $a1, $sp, 0x10
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s5)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s2, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(ho_den_packet_pointer)
    lw $a3, %lo(ho_den_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(ho_den_packet_pointer)
    sw $v0, %lo(ho_den_packet_pointer)($at)
    bne $v1, $zero, .L801B04BC
     ori $v1, $zero, 0x14
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B04BC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B04BC:
    lw $ra, 0x70($sp)
    lw $s5, 0x6C($sp)
    lw $s4, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_ho_den 801B04E4 DrawHoDenBeam
# WHAT IT DOES: Draws the beam.
# HOW: The beam gets longer with each frame until it reaches the target, and goes on beyond him. Seven models take turns. Its light goes
#      down from frame 9 on, and the task ends at 16.
# Entry: nothing; the running task has the place the beam leaves from, and its full length in valueD. Exit: nothing.
.section .text.DrawHoDenBeam, "ax", @progbits
.globl DrawHoDenBeam
DrawHoDenBeam:
    addiu $sp, $sp, -0x60
    lui $a0, %hi(ho_den_beam_turn)
    addiu $a0, $a0, %lo(ho_den_beam_turn)
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     addu $s1, $v0, $v1
    lui $a0, %hi(ho_den_aim_matrix)
    addiu $a0, $a0, %lo(ho_den_aim_matrix)
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    lh $v1, 0x18($s1)
    lh $v0, 0x2($s1)
    nop
    mult $v1, $v0
    mflo $v1
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    mult $v1, $v0
    addiu $a0, $sp, 0x10
    lui $a2, %hi(D_801D6C8C)
    addiu $a2, $a2, %lo(D_801D6C8C)
    addiu $a1, $a2, -0x4
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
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
    lui $a0, 0x9249
    lui $v0, %hi(ho_den_beam_brightness)
    lhu $v0, %lo(ho_den_beam_brightness)($v0)
    lui $t0, %hi(D_801D6CA2)
    addiu $t0, $t0, %lo(D_801D6CA2)
    sll $v0, $v0, 4
    sh $v0, 0x0($t0)
    lhu $v1, 0x2($s1)
    ori $a0, $a0, 0x2493
    sll $v1, $v1, 16
    sra $a1, $v1, 16
    mult $a1, $a0
    ori $a2, $zero, 0xC
    lui $a3, %hi(ho_den_packet_pointer)
    lw $a3, %lo(ho_den_packet_pointer)($a3)
    sra $v1, $v1, 31
    mfhi $v0
    addu $v0, $v0, $a1
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    subu $a1, $a1, $v1
    sll $a1, $a1, 16
    sra $a1, $a1, 14
    lui $at, %hi(ho_den_beam_models)
    addiu $at, $at, %lo(ho_den_beam_models)
    addu $at, $at, $a1
    lw $v0, 0x0($at)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addiu $a0, $t0, -0xA
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sw $v0, -0xA($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(ho_den_packet_pointer)
    sw $v0, %lo(ho_den_packet_pointer)($at)
    bne $v1, $zero, .L801B06AC
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x9
    bne $v0, $zero, .L801B0688
     ori $v1, $zero, 0x10
    lui $v0, %hi(ho_den_beam_brightness)
    lhu $v0, %lo(ho_den_beam_brightness)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(ho_den_beam_brightness)
    sh $v0, %lo(ho_den_beam_brightness)($at)
.L801B0688:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B06AC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B06AC:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_ho_den 801B06C4 DrawHoDenTip
# WHAT IT DOES: Draws the tip of the beam.
# HOW: Works out where the tip is, and draws three models of a ball and a light there. The light goes down from frame 9 on, and the task ends
#      at 16.
# Entry: nothing; the running task has the place the beam leaves from, and the way to the target in valueD. Exit: nothing.
.section .text.DrawHoDenTip, "ax", @progbits
.globl DrawHoDenTip
DrawHoDenTip:
    addiu $sp, $sp, -0x70
    sw $s2, 0x60($sp)
    lui $s2, %hi(ho_den_tip_place)
    addiu $s2, $s2, %lo(ho_den_tip_place)
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x68($sp)
    sw $s3, 0x64($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sh $zero, 0x0($s2)
    lui $at, %hi(D_801D6D5A)
    sh $zero, %lo(D_801D6D5A)($at)
    sll $v1, $v1, 5
    addu $s3, $v1, $v0
    lh $v1, 0x18($s3)
    lh $v0, 0x2($s3)
    nop
    mult $v1, $v0
    mflo $v1
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D6D5C)
    sh $v0, %lo(D_801D6D5C)($at)
    lh $v0, 0x4($s3)
    lui $s0, %hi(D_801D6D78)
    addiu $s0, $s0, %lo(D_801D6D78)
    sw $v0, 0x0($s0)
    lh $v0, 0x6($s3)
    addiu $s0, $s0, -0x14
    lui $at, %hi(D_801D6D7C)
    sw $v0, %lo(D_801D6D7C)($at)
    lh $v0, 0x8($s3)
    nop
    lui $at, %hi(D_801D6D80)
    sw $v0, %lo(D_801D6D80)($at)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s2, $zero
    addu $a1, $s2, $zero
    jal RotTransSV
     addiu $a2, $sp, 0x50
    lui $a0, %hi(ho_den_tip_turn)
    addiu $a0, $a0, %lo(ho_den_tip_turn)
    jal RotMatrixYXZ
     addiu $a1, $sp, 0x10
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    lui $a1, %hi(ho_den_tip_scale)
    addiu $a1, $a1, %lo(ho_den_tip_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x10
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addiu $a1, $sp, 0x10
    addiu $s0, $sp, 0x30
    lh $v0, 0x0($s2)
    lui $v1, %hi(D_801D6D5A)
    lh $v1, %lo(D_801D6D5A)($v1)
    lui $a3, %hi(D_801D6D5C)
    lh $a3, %lo(D_801D6D5C)($a3)
    addu $a2, $s0, $zero
    sw $v0, 0x24($sp)
    sw $v1, 0x28($sp)
    jal CompMatrix
     sw $a3, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $s0, %hi(D_801D6CFE)
    addiu $s0, $s0, %lo(D_801D6CFE)
    addiu $s1, $s0, -0xA
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(ho_den_packet_pointer)
    lw $a3, %lo(ho_den_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(ho_den_tip_model_1)
    addiu $v0, $v0, %lo(ho_den_tip_model_1)
    sw $v0, -0xA($s0)
    lui $v0, %hi(ho_den_tip_brightness)
    lhu $v0, %lo(ho_den_tip_brightness)($v0)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 4
    jal DrawEffectModel
     sh $v0, 0x0($s0)
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(ho_den_tip_model_2)
    addiu $v0, $v0, %lo(ho_den_tip_model_2)
    lui $at, %hi(ho_den_packet_pointer)
    sw $a3, %lo(ho_den_packet_pointer)($at)
    sw $v0, -0xA($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(ho_den_tip_model_3)
    addiu $v0, $v0, %lo(ho_den_tip_model_3)
    lui $at, %hi(ho_den_packet_pointer)
    sw $a3, %lo(ho_den_packet_pointer)($at)
    sw $v0, -0xA($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s2, $zero
    ori $a1, $zero, 0x3000
    lui $at, %hi(ho_den_packet_pointer)
    sw $v0, %lo(ho_den_packet_pointer)($at)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $a1, %hi(D_801D6D08)
    addiu $a1, $a1, %lo(D_801D6D08)
    addiu $a0, $a1, -0x4
    ori $a2, $zero, 0xC
    lui $v1, %hi(ho_den_tip_brightness)
    lh $v1, %lo(ho_den_tip_brightness)($v1)
    lui $a3, %hi(ho_den_packet_pointer)
    lw $a3, %lo(ho_den_packet_pointer)($a3)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_801D6D0A)
    sb $v0, %lo(D_801D6D0A)($at)
    lui $at, %hi(D_801D6D09)
    sb $v0, %lo(D_801D6D09)($at)
    sb $v0, 0x0($a1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lhu $v0, 0x2($s3)
    nop
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    lui $at, %hi(D_801D6D0C)
    sh $v1, %lo(D_801D6D0C)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(ho_den_packet_pointer)
    sw $v0, %lo(ho_den_packet_pointer)($at)
    bne $v1, $zero, .L801B09AC
     nop
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x9
    bne $v0, $zero, .L801B0988
     ori $v1, $zero, 0x10
    lui $v0, %hi(ho_den_tip_brightness)
    lhu $v0, %lo(ho_den_tip_brightness)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(ho_den_tip_brightness)
    sh $v0, %lo(ho_den_tip_brightness)($at)
.L801B0988:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B09AC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B09AC:
    lw $ra, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_ho_den 801B09CC DrawHoDenBolt
# WHAT IT DOES: Draws one bolt at the weapon.
# HOW: The bolt is one of four models and shows for four frames.
# Entry: nothing; the running task has the place, the turn where others have their step, and which model in stepC. Exit: nothing.
.section .text.DrawHoDenBolt, "ax", @progbits
.globl DrawHoDenBolt
DrawHoDenBolt:
    addiu $sp, $sp, -0x60
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    jal RotMatrix
     addiu $a0, $s1, 0xC
    lui $a0, %hi(ho_den_aim_matrix)
    addiu $a0, $a0, %lo(ho_den_aim_matrix)
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    lui $a1, %hi(ho_den_bolt_scale)
    addiu $a1, $a1, %lo(ho_den_bolt_scale)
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
    lui $t0, %hi(D_801D6D32)
    addiu $t0, $t0, %lo(D_801D6D32)
    addiu $a0, $t0, -0xA
    ori $v0, $zero, 0x80
    ori $a2, $zero, 0xC
    lh $v1, 0x2($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    sh $v0, 0x0($t0)
    lh $v0, 0x16($s1)
    lui $a3, %hi(ho_den_packet_pointer)
    lw $a3, %lo(ho_den_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(ho_den_bolt_models)
    addiu $at, $at, %lo(ho_den_bolt_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sw $v0, -0xA($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(ho_den_packet_pointer)
    sw $v0, %lo(ho_den_packet_pointer)($at)
    bne $v1, $zero, .L801B0AF8
     ori $v1, $zero, 0x4
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0AF8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0AF8:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_ho_den 801B0B10 RunHoDen
# WHAT IT DOES: Runs the attack on one target frame by frame.
# HOW: Frame 0 starts the light, frames 0, 4 and 8 a shell each, frames 20 to 27 a bolt each, and frame 20 the beam and its tip. Explosions
#      open at random places round the target in frames 28 to 42, two a frame. Frame 35 tells the battle of the hit. The task ends at 45
#      and the stage gets light again.
# Entry: nothing; the running task has the weapon's place, the target's middle where others have their step, and the target in valueE.
# Exit: nothing.
.section .text.RunHoDen, "ax", @progbits
.globl RunHoDen
RunHoDen:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x40
    sw $s0, 0x28($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x38($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0F50
     addu $s3, $v0, $s0
    lh $v0, 0x2($s3)
    nop
    bne $v0, $zero, .L801B0BA0
     slti $v0, $v0, 0xC
    lui $a0, %hi(DrawHoDenGlow)
    addiu $a0, $a0, %lo(DrawHoDenGlow)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s3)
    addu $s2, $v0, $s0
    sh $v1, 0x4($s2)
    lhu $v0, 0x6($s3)
    nop
    sh $v0, 0x6($s2)
    lhu $v0, 0x8($s3)
    nop
    sh $v0, 0x8($s2)
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0xC
.L801B0BA0:
    beq $v0, $zero, .L801B0BF4
     nop
    lhu $v0, 0x2($s3)
    nop
    andi $v0, $v0, 0x3
    bne $v0, $zero, .L801B0BF4
     nop
    lui $a0, %hi(DrawHoDenShell)
    addiu $a0, $a0, %lo(DrawHoDenShell)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s3)
    addu $s2, $v0, $s0
    sh $v1, 0x4($s2)
    lhu $v0, 0x6($s3)
    nop
    sh $v0, 0x6($s2)
    lhu $v0, 0x8($s3)
    nop
    sh $v0, 0x8($s2)
.L801B0BF4:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, -0x14
    sltiu $v0, $v0, 0x8
    beq $v0, $zero, .L801B0C9C
     nop
    lui $a0, %hi(DrawHoDenBolt)
    addiu $a0, $a0, %lo(DrawHoDenBolt)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x4($s3)
    addu $s2, $v0, $v1
    sh $a0, 0x4($s2)
    lhu $v0, 0x6($s3)
    nop
    sh $v0, 0x6($s2)
    lhu $v0, 0x8($s3)
    jal func_80042DA8
     sh $v0, 0x8($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0C60
     sra $v0, $v0, 2
    addiu $v0, $v1, 0x3
    sra $v0, $v0, 2
.L801B0C60:
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    sh $v0, 0x16($s2)
    addiu $v0, $zero, -0x400
    sh $v0, 0xC($s2)
    jal func_80042DA8
     sh $zero, 0x10($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0C90
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B0C90:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0xE($s2)
.L801B0C9C:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x14
    bne $v1, $v0, .L801B0DD8
     nop
    lui $a0, %hi(DrawHoDenBeam)
    addiu $a0, $a0, %lo(DrawHoDenBeam)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    lhu $v1, 0x4($s3)
    addu $s2, $v0, $s1
    sh $v1, 0x4($s2)
    lhu $v0, 0x6($s3)
    nop
    sh $v0, 0x6($s2)
    lhu $v0, 0x8($s3)
    nop
    sh $v0, 0x8($s2)
    lhu $v1, 0xC($s3)
    lhu $v0, 0x4($s2)
    nop
    subu $v1, $v1, $v0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x10($sp)
    lhu $v1, 0xE($s3)
    lhu $v0, 0x6($s2)
    nop
    subu $v1, $v1, $v0
    mflo $a1
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x12($sp)
    lhu $v1, 0x10($s3)
    lhu $v0, 0x8($s2)
    nop
    subu $v1, $v1, $v0
    mflo $a0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x14($sp)
    addu $a1, $a1, $a0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    lui $a0, 0x576
    ori $a0, $a0, 0x19F1
    addu $s0, $v0, $zero
    sll $v0, $s0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 9
    mult $v1, $a0
    lui $a0, %hi(DrawHoDenTip)
    addiu $a0, $a0, %lo(DrawHoDenTip)
    sra $v1, $v1, 31
    sh $zero, 0x1A($s2)
    mfhi $v0
    sra $v0, $v0, 6
    subu $v0, $v0, $v1
    jal StartEffectTask
     sh $v0, 0x18($s2)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s3)
    addu $s2, $v0, $s1
    sh $v1, 0x4($s2)
    lhu $v0, 0x6($s3)
    nop
    sh $v0, 0x6($s2)
    lhu $v0, 0x8($s3)
    sh $s0, 0x18($s2)
    sh $zero, 0x1A($s2)
    sh $v0, 0x8($s2)
.L801B0DD8:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, -0x1C
    sltiu $v0, $v0, 0xF
    beq $v0, $zero, .L801B0EF4
     nop
    addu $s1, $zero, $zero
    lui $s0, 0x1B4E
    ori $s0, $s0, 0x81B5
.L801B0DFC:
    lui $a0, %hi(DrawHoDenSpark)
    addiu $a0, $a0, %lo(DrawHoDenSpark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s2, $v0, $v1
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0xC($s3)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042DA8
     sh $v1, 0x4($s2)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0xE($s3)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042DA8
     sh $v1, 0x6($s2)
    mult $v0, $s0
    addiu $a1, $s1, 0x1
    addu $s1, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x2
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0x10($s3)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    bne $a1, $zero, .L801B0DFC
     sh $v1, 0x8($s2)
.L801B0EF4:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x23
    bne $v1, $v0, .L801B0F20
     nop
    lh $a0, 0x1C($s3)
    jal ShowTargetHit
     nop
    ori $a0, $zero, 0xFA
    lh $a1, 0x1C($s3)
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
.L801B0F20:
    lhu $v0, 0x2($s3)
    ori $v1, $zero, 0x2D
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0F50
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B0F50:
    lw $ra, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_ho_den 801B0F70 StartHoDenOnTarget
# WHAT IT DOES: Starts the attack on one target.
# HOW: Finds the attacker's body part 9 and the target's middle, works out the turn from one to the other, and lets the stage go dark.
# Entry: target: the actor that is hit. attacker: the actor who attacks. Exit: nothing.
.section .text.StartHoDenOnTarget, "ax", @progbits
.globl StartHoDenOnTarget
StartHoDenOnTarget:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x20($sp)
    addu $s2, $a1, $zero
    lui $a0, %hi(RunHoDen)
    addiu $a0, $a0, %lo(RunHoDen)
    sw $ra, 0x24($sp)
    jal StartEffectTask
     sw $s0, 0x18($sp)
    addu $a0, $s2, $zero
    sll $a1, $s2, 1
    addu $a1, $a1, $s2
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $s2
    sll $v1, $v1, 2
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    lui $at, %hi(D_80151918)
    addiu $at, $at, %lo(D_80151918)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    addu $a0, $s1, $zero
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0xC
    lhu $v0, 0xC($s0)
    lhu $v1, 0x4($s0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x10($sp)
    lhu $v0, 0xE($s0)
    lhu $v1, 0x6($s0)
    addiu $a0, $sp, 0x10
    subu $v0, $v0, $v1
    sh $v0, 0x12($sp)
    lhu $v0, 0x10($s0)
    lhu $v1, 0x8($s0)
    lui $a1, %hi(ho_den_aim_matrix)
    addiu $a1, $a1, %lo(ho_den_aim_matrix)
    subu $v0, $v0, $v1
    jal BuildDirectionMatrix
     sh $v0, 0x14($sp)
    ori $a0, $zero, 0x1000
    sh $s1, 0x1C($s0)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0x14
    ori $a0, $zero, 0x1C8
    addu $a1, $s2, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
