# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_bushin2 801B0144 DrawOmnislashCut
# WHAT IT DOES: Draws the cut of one of the first fourteen blows of Omnislash.
# HOW: The model is turned as the blow was given. Its size comes nearer to the full one by a part of the rest each frame, and it fades to black in
#      10 frames.
# Entry: nothing; the running task has the full size, the part of it in hundredths, and the part of the rest. Exit: the packet pointer.
.section .text.DrawOmnislashCut, "ax", @progbits
.globl DrawOmnislashCut
DrawOmnislashCut:
    addiu $sp, $sp, -0x78
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x70($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    jal RotMatrix
     addiu $a0, $s1, 0xC
    lh $v1, 0x18($s1)
    lh $v0, 0x1A($s1)
    nop
    mult $v1, $v0
    mflo $v1
    lui $v0, 0x51EB
    ori $v0, $v0, 0x851F
    mult $v1, $v0
    addiu $a0, $sp, 0x10
    addiu $a1, $sp, 0x50
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 5
    subu $v0, $v0, $v1
    sw $v0, 0x58($sp)
    sw $v0, 0x54($sp)
    jal ScaleMatrix
     sw $v0, 0x50($sp)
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
    lui $t1, %hi(D_801DB06A)
    addiu $t1, $t1, %lo(D_801DB06A)
    addiu $a0, $t1, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $t0, 0x2($s1)
    lui $a3, %hi(omnislash_packet_pointer)
    lw $a3, %lo(omnislash_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $t0, 1
    addu $v0, $v0, $t0
    sll $v1, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $t0
    jal DrawEffectModel
     sh $v0, 0x0($t1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(omnislash_packet_pointer)
    sw $v0, %lo(omnislash_packet_pointer)($at)
    bne $v1, $zero, .L801B02D8
     ori $v1, $zero, 0x64
    lh $a0, 0x1A($s1)
    lh $v0, 0x14($s1)
    subu $v1, $v1, $a0
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B028C
     nop
    break 7
.L801B028C:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B02A4
     lui $at, 0x8000
    bne $v1, $at, .L801B02A4
     nop
    break 6
.L801B02A4:
    mflo $v1
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addu $a0, $a0, $v1
    ori $v1, $zero, 0xA
    bne $v0, $v1, .L801B02D8
     sh $a0, 0x1A($s1)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B02D8:
    lw $ra, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_bushin2 801B02F0 DrawOmnislashLastCut
# WHAT IT DOES: Draws one of the four crossed cuts of the last blow of Omnislash.
# HOW: As the other cuts, but with a model of its own; the size runs to the full one in hundred-and-fiftieths and it fades to black in 15 frames.
# Entry: nothing; the running task has the full size, the part of it, and the part of the rest. Exit: the battle's packet pointer.
.section .text.DrawOmnislashLastCut, "ax", @progbits
.globl DrawOmnislashLastCut
DrawOmnislashLastCut:
    addiu $sp, $sp, -0x78
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x70($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    jal RotMatrix
     addiu $a0, $s1, 0xC
    lh $v1, 0x18($s1)
    lh $v0, 0x1A($s1)
    nop
    mult $v1, $v0
    mflo $v1
    lui $v0, 0x1B4E
    ori $v0, $v0, 0x81B5
    mult $v1, $v0
    addiu $a0, $sp, 0x10
    addiu $a1, $sp, 0x50
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 4
    subu $v0, $v0, $v1
    sw $v0, 0x58($sp)
    sw $v0, 0x54($sp)
    jal ScaleMatrix
     sw $v0, 0x50($sp)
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
    lui $t0, %hi(D_801DB07A)
    addiu $t0, $t0, %lo(D_801DB07A)
    addiu $a0, $t0, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v1, 0x2($s1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $v1
    jal DrawEffectModel
     sh $v0, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B047C
     ori $v1, $zero, 0x96
    lh $a0, 0x1A($s1)
    lh $v0, 0x14($s1)
    subu $v1, $v1, $a0
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B0430
     nop
    break 7
.L801B0430:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B0448
     lui $at, 0x8000
    bne $v1, $at, .L801B0448
     nop
    break 6
.L801B0448:
    mflo $v1
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addu $a0, $a0, $v1
    ori $v1, $zero, 0xF
    bne $v0, $v1, .L801B047C
     sh $a0, 0x1A($s1)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B047C:
    lw $ra, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_bushin2 801B0494 DrawOmnislashStreak
# WHAT IT DOES: Draws one streak of light that flies out from a blow, and moves it on.
# HOW: The model points along its flight. Its length grows and shrinks again with half a sine wave over 10 frames, then the task ends.
# Entry: nothing; the running task has the greatest length. Exit: the packet pointer.
.section .text.DrawOmnislashStreak, "ax", @progbits
.globl DrawOmnislashStreak
DrawOmnislashStreak:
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
    jal BuildDirectionMatrix
     addiu $a0, $s1, 0xC
    lh $v0, 0x2($s1)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $v0, $a0, 4
    addu $a0, $a0, $v0
    jal rsin
     sll $a0, $a0, 2
    lh $v1, 0x18($s1)
    nop
    mult $v0, $v1
    addiu $a0, $sp, 0x10
    lui $v1, %hi(D_801DB098)
    addiu $v1, $v1, %lo(D_801DB098)
    addiu $a1, $v1, -0x8
    mflo $v0
    sra $v0, $v0, 12
    jal ScaleMatrix
     sw $v0, 0x0($v1)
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
    lui $a0, %hi(omnislash_streak_request)
    addiu $a0, $a0, %lo(omnislash_streak_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(omnislash_packet_pointer)
    lw $a3, %lo(omnislash_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(omnislash_packet_pointer)
    sw $v0, %lo(omnislash_packet_pointer)($at)
    bne $v1, $zero, .L801B05F4
     nop
    lhu $v0, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $v1, 0x6($s1)
    lhu $a1, 0xE($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v1, 0x6($s1)
    lhu $v1, 0x8($s1)
    lhu $a0, 0x10($s1)
    sh $v0, 0x4($s1)
    lhu $v0, 0x2($s1)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x8($s1)
    ori $v1, $zero, 0xA
    bne $v0, $v1, .L801B05F4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B05F4:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_bushin2 801B0F3C DrawOmnislashWave
# WHAT IT DOES: Draws the wave that spreads from the target from the sixth blow on.
# HOW: The model faces the camera. It grows by 0x2000 in each of the first 2 frames, then fades to black; the task ends after 8 frames.
# Entry: nothing; the running task has the size and how far it is faded. Exit: the packet pointer.
.section .text.DrawOmnislashWave, "ax", @progbits
.globl DrawOmnislashWave
DrawOmnislashWave:
    addiu $sp, $sp, -0x58
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a1, 0x18($s0)
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $v1, %hi(D_801DB146)
    addiu $v1, $v1, %lo(D_801DB146)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0xC
    lhu $v0, 0x1A($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(omnislash_packet_pointer)
    lw $a3, %lo(omnislash_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(omnislash_packet_pointer)
    sw $v0, %lo(omnislash_packet_pointer)($at)
    bne $v1, $zero, .L801B1028
     nop
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L801B0FF4
     nop
    lhu $v0, 0x18($s0)
    lh $v1, 0x2($s0)
    addiu $v0, $v0, 0x2000
    slti $v1, $v1, 0x2
    bne $v1, $zero, .L801B1004
     sh $v0, 0x18($s0)
.L801B0FF4:
    lhu $v0, 0x1A($s0)
    nop
    addiu $v0, $v0, 0x2A8
    sh $v0, 0x1A($s0)
.L801B1004:
    lhu $v0, 0x2($s0)
    ori $v1, $zero, 0x8
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1028
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B1028:
    lw $ra, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_bushin2 801B12E4 DrawOmnislashSpark
# WHAT IT DOES: Draws one spark on a target until its animation ends.
# HOW: A sprite that faces the camera and does not move.
# Entry: nothing; the running task has the place and the size and counts the frames. Exit: the battle's packet pointer.
.section .text.DrawOmnislashSpark, "ax", @progbits
.globl DrawOmnislashSpark
DrawOmnislashSpark:
    addiu $sp, $sp, -0x18
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a1, 0x18($s0)
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801DB160)
    addiu $v1, $v1, %lo(D_801DB160)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B1388
     nop
    lhu $v0, 0x2($s0)
    lui $v1, %hi(omnislash_spark_frame_count)
    lw $v1, %lo(omnislash_spark_frame_count)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1388
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B1388:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_bushin2 801B139C StartOmnislashSparks
# WHAT IT DOES: Starts one spark per frame on a target for a number of frames.
# HOW: The spark stands within the radius of the body along each axis, round the middle of the body.
# Entry: nothing; the running task has the target, the number of frames and the size of the sparks. Exit: nothing.
.section .text.StartOmnislashSparks, "ax", @progbits
.globl StartOmnislashSparks
StartOmnislashSparks:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B1560
     addu $s3, $v0, $s0
    lui $a0, %hi(DrawOmnislashSpark)
    addiu $a0, $a0, %lo(DrawOmnislashSpark)
    jal StartEffectTask
     nop
    sll $s1, $v0, 5
    lh $a0, 0x1C($s3)
    addu $s1, $s1, $s0
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    lh $a0, 0x1C($s3)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $v0
    lhu $s2, 0x0($at)
    jal func_80042BE0
     sll $s0, $s2, 16
    sra $s0, $s0, 16
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B1478
     nop
    break 7
.L801B1478:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B1490
     lui $at, 0x8000
    bne $v0, $at, .L801B1490
     nop
    break 6
.L801B1490:
    mfhi $v1
    lhu $v0, 0x4($s1)
    sll $v1, $v1, 1
    subu $v1, $v1, $s2
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x4($s1)
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B14BC
     nop
    break 7
.L801B14BC:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B14D4
     lui $at, 0x8000
    bne $v0, $at, .L801B14D4
     nop
    break 6
.L801B14D4:
    mfhi $v1
    lhu $v0, 0x6($s1)
    sll $v1, $v1, 1
    subu $v1, $v1, $s2
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x6($s1)
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B1500
     nop
    break 7
.L801B1500:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B1518
     lui $at, 0x8000
    bne $v0, $at, .L801B1518
     nop
    break 6
.L801B1518:
    mfhi $v1
    lhu $v0, 0x8($s1)
    sll $v1, $v1, 1
    subu $v1, $v1, $s2
    addu $v0, $v0, $v1
    sh $v0, 0x8($s1)
    lhu $v0, 0x18($s3)
    nop
    sh $v0, 0x18($s1)
    lhu $v0, 0x2($s3)
    lh $v1, 0x14($s3)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1560
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B1560:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_bushin2 801B1BD0 DrawOmnislashTargetRing
# WHAT IT DOES: Draws the ring on the ground below a target that was hit.
# HOW: It turns by 128 a frame, widens with a quarter of a sine wave and fades to black in 16 frames.
# Entry: nothing; the running task has the place and the full size. Exit: the packet pointer.
.section .text.DrawOmnislashTargetRing, "ax", @progbits
.globl DrawOmnislashTargetRing
DrawOmnislashTargetRing:
    addiu $sp, $sp, -0x60
    lui $a2, %hi(D_801DB1CA)
    addiu $a2, $a2, %lo(D_801DB1CA)
    addiu $a0, $a2, -0x2
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    addiu $a1, $sp, 0x10
    sll $v0, $v0, 7
    jal RotMatrix
     sh $v0, 0x0($a2)
    lh $a0, 0x2($s1)
    jal rsin
     sll $a0, $a0, 6
    lh $v1, 0x18($s1)
    nop
    mult $v0, $v1
    addiu $a0, $sp, 0x10
    lui $a1, %hi(omnislash_target_ring_scale)
    addiu $a1, $a1, %lo(omnislash_target_ring_scale)
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801DB1D8)
    sw $v0, %lo(D_801DB1D8)($at)
    jal ScaleMatrix
     sw $v0, 0x0($a1)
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
    lui $v1, %hi(D_801DB1C2)
    addiu $v1, $v1, %lo(D_801DB1C2)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v0, 0x2($s1)
    lui $a3, %hi(omnislash_packet_pointer)
    lw $a3, %lo(omnislash_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 8
    jal DrawEffectModel
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(omnislash_packet_pointer)
    sw $v0, %lo(omnislash_packet_pointer)($at)
    bne $v1, $zero, .L801B1D14
     ori $v1, $zero, 0x10
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1D14
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1D14:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop
