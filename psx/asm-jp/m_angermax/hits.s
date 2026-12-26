# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_angermax 801B0028 DrawAngermaxFlash
# WHAT IT DOES: Draws the flash of a hit for one frame.
# HOW: A model that faces the camera, drawn nearer by the target's radius.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawAngermaxFlash, "ax", @progbits
.globl DrawAngermaxFlash
DrawAngermaxFlash:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x800
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a2, 0x18($s0)
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $a0, %hi(angermax_flash_request)
    addiu $a0, $a0, %lo(angermax_flash_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(angermax_packet)
    lw $a3, %lo(angermax_packet)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(angermax_packet)
    sw $v0, %lo(angermax_packet)($at)
    bne $v1, $zero, .L801B009C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B009C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_angermax 801B00B0 DrawAngermaxCloud
# WHAT IT DOES: Draws the cloud of a hit.
# HOW: A sprite with one picture for each frame; it ends after the last picture.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawAngermaxCloud, "ax", @progbits
.globl DrawAngermaxCloud
DrawAngermaxCloud:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x2000
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a2, 0x18($s0)
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801BDDDC)
    addiu $v1, $v1, %lo(D_801BDDDC)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(angermax_packet)
    lw $a3, %lo(angermax_packet)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(angermax_packet)
    sw $v0, %lo(angermax_packet)($at)
    bne $v1, $zero, .L801B015C
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    lui $v1, %hi(D_801BD49C)
    lbu $v1, %lo(D_801BD49C)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B015C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B015C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_angermax 801B0170 DrawAngermaxSpark
# WHAT IT DOES: Draws one spark as a dot of two by two and moves it on.
# HOW: Its colour goes to black in five frames. Each frame it keeps seven eighths of its speed, and it falls.
# Entry: nothing; the running task is the spark. Exit: the packet pointer moves on when the spark can be seen.
.section .text.DrawAngermaxSpark, "ax", @progbits
.globl DrawAngermaxSpark
DrawAngermaxSpark:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addu $a0, $s0, $zero
    sw $s2, 0x18($sp)
    lui $s2, %hi(angermax_packet)
    lw $s2, %lo(angermax_packet)($s2)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    sll $v0, $v0, 5
    jal SetRotMatrix
     addu $s1, $v0, $v1
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x4
    lui $a3, %hi(angermax_spark_work)
    lw $a3, %lo(angermax_spark_work)($a3)
    addiu $a1, $s2, 0x8
    addiu $a2, $a3, 0x4
    jal RotTransPers
     addiu $a3, $a3, 0x8
    lui $v1, %hi(angermax_spark_work)
    lw $v1, %lo(angermax_spark_work)($v1)
    nop
    sw $v0, 0x0($v1)
    lw $v0, 0x8($v1)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B0284
     addu $a1, $zero, $zero
    addu $a0, $zero, $zero
    addu $a2, $zero, $zero
    lui $v0, 0x300
    jal SetFarColor
     sw $v0, 0x0($s2)
    lui $v1, 0x6666
    lh $v0, 0x2($s1)
    ori $v1, $v1, 0x6667
    sll $v0, $v0, 12
    mult $v0, $v1
    addiu $a0, $s1, 0x14
    addiu $a2, $s2, 0x4
    sra $v0, $v0, 31
    mfhi $a1
    sra $a1, $a1, 1
    jal DpqColor
     subu $a1, $a1, $v0
    lui $v0, 0x2
    ori $v0, $v0, 0x2
    sw $v0, 0xC($s2)
    lui $v0, %hi(angermax_spark_work)
    lw $v0, %lo(angermax_spark_work)($v0)
    addu $a1, $s2, $zero
    lw $a0, 0x0($v0)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s2, 0x10
    lui $at, %hi(angermax_packet)
    sw $v0, %lo(angermax_packet)($at)
.L801B0284:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0334
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x5
    bne $v0, $zero, .L801B02C4
     addiu $v0, $zero, -0x1
    j .L801B0334
     sh $v0, 0x0($s1)
.L801B02C4:
    lhu $v0, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $v1, 0x6($s1)
    lhu $a1, 0xE($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s1)
    lhu $v0, 0x8($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s1)
    lhu $v1, 0x10($s1)
    lh $a0, 0xC($s1)
    addu $v0, $v0, $v1
    sh $v0, 0x8($s1)
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    lh $v1, 0xE($s1)
    sra $v0, $v0, 3
    sh $v0, 0xC($s1)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sra $v0, $v0, 3
    lh $v1, 0x10($s1)
    addiu $v0, $v0, 0xA
    sh $v0, 0xE($s1)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sra $v0, $v0, 3
    sh $v0, 0x10($s1)
.L801B0334:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_angermax 801B0350 StartAngermaxBurst
# WHAT IT DOES: Starts what is seen where a shot hits.
# HOW: The place is the middle of the target's body, moved at random by up to half its radius along each axis. A flash and a cloud
#      start there, and 15 sparks. The sparks fly in the way the attacker looks, turned at random round it.
# Entry: the target's number. Exit: nothing.
.section .text.StartAngermaxBurst, "ax", @progbits
.globl StartAngermaxBurst
StartAngermaxBurst:
    addiu $sp, $sp, -0x28
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sw $s0, 0x10($sp)
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $a0
    sll $s0, $s0, 2
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    lui $a2, %hi(angermax_hit_work)
    lw $a2, %lo(angermax_hit_work)($a2)
    jal GetActorBonePosition
     addu $s3, $zero, $zero
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $s0
    lhu $s0, 0x0($at)
    jal func_80042BE0
     sll $s0, $s0, 16
    sra $s2, $s0, 16
    srl $s0, $s0, 31
    addu $s0, $s2, $s0
    sra $s0, $s0, 1
    sll $s1, $s0, 1
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B03E0
     nop
    break 7
.L801B03E0:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B03F8
     lui $at, 0x8000
    bne $v0, $at, .L801B03F8
     nop
    break 6
.L801B03F8:
    mfhi $v1
    lui $a0, %hi(angermax_hit_work)
    lw $a0, %lo(angermax_hit_work)($a0)
    nop
    lhu $v0, 0x0($a0)
    subu $v1, $v1, $s0
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x0($a0)
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B042C
     nop
    break 7
.L801B042C:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B0444
     lui $at, 0x8000
    bne $v0, $at, .L801B0444
     nop
    break 6
.L801B0444:
    mfhi $v1
    lui $a0, %hi(angermax_hit_work)
    lw $a0, %lo(angermax_hit_work)($a0)
    nop
    lhu $v0, 0x2($a0)
    subu $v1, $v1, $s0
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x2($a0)
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B0478
     nop
    break 7
.L801B0478:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B0490
     lui $at, 0x8000
    bne $v0, $at, .L801B0490
     nop
    break 6
.L801B0490:
    mfhi $v1
    lui $a1, %hi(angermax_hit_work)
    lw $a1, %lo(angermax_hit_work)($a1)
    lui $a0, %hi(DrawAngermaxFlash)
    addiu $a0, $a0, %lo(DrawAngermaxFlash)
    lhu $v0, 0x4($a1)
    subu $v1, $v1, $s0
    addu $v0, $v0, $v1
    jal StartEffectTask
     sh $v0, 0x4($a1)
    sll $v0, $v0, 5
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    addu $s1, $v0, $s0
    lui $a0, %hi(DrawAngermaxCloud)
    addiu $a0, $a0, %lo(DrawAngermaxCloud)
    lui $v0, %hi(angermax_hit_work)
    lw $v0, %lo(angermax_hit_work)($v0)
    subu $s2, $zero, $s2
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a1, 0x7($v0)
    lwr $a1, 0x4($v0)
    swl $v1, 0x7($s1)
    swr $v1, 0x4($s1)
    swl $a1, 0xB($s1)
    swr $a1, 0x8($s1)
    jal StartEffectTask
     sh $s2, 0x18($s1)
    sll $v0, $v0, 5
    lui $v1, %hi(angermax_hit_work)
    lw $v1, %lo(angermax_hit_work)($v1)
    addu $s1, $v0, $s0
    lwl $v0, 0x3($v1)
    lwr $v0, 0x0($v1)
    lwl $a0, 0x7($v1)
    lwr $a0, 0x4($v1)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $a0, 0xB($s1)
    swr $a0, 0x8($s1)
    sh $s2, 0x18($s1)
.L801B0538:
    lui $a0, %hi(DrawAngermaxSpark)
    addiu $a0, $a0, %lo(DrawAngermaxSpark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $a0, %hi(angermax_hit_work)
    lw $a0, %lo(angermax_hit_work)($a0)
    addu $s1, $v0, $v1
    lwl $v0, 0x3($a0)
    lwr $v0, 0x0($a0)
    lwl $v1, 0x7($a0)
    lwr $v1, 0x4($a0)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $v1, 0xB($s1)
    swr $v1, 0x8($s1)
    ori $v0, $zero, 0xFF
    jal func_80042BE0
     sb $v0, 0x14($s1)
    sb $v0, 0x15($s1)
    ori $v0, $zero, 0x62
    sb $zero, 0x16($s1)
    jal func_80042BE0
     sb $v0, 0x17($s1)
    andi $v0, $v0, 0xFFF
    lui $a0, %hi(angermax_attacker)
    lw $a0, %lo(angermax_attacker)($a0)
    lui $a1, %hi(angermax_hit_work)
    lw $a1, %lo(angermax_hit_work)($a1)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sh $v0, 0x8($a1)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x400
    jal func_80042BE0
     sh $v0, 0xA($a1)
    addu $v1, $v0, $zero
    lui $a2, %hi(angermax_hit_work)
    lw $a2, %lo(angermax_hit_work)($a2)
    bgez $v1, .L801B060C
     addiu $a0, $a2, 0x8
    addiu $v0, $v1, 0xFF
.L801B060C:
    addiu $a1, $a2, 0x10
    sra $v0, $v0, 8
    sll $v0, $v0, 8
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x300
    jal RotMatrixYXZ
     sh $v0, 0xC($a2)
    jal func_80042BE0
     addiu $s3, $s3, 0x1
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    addiu $a2, $s1, 0xC
    lui $t0, %hi(angermax_hit_work)
    lw $t0, %lo(angermax_hit_work)($t0)
    sra $v1, $v0, 31
    addiu $a0, $t0, 0x10
    addiu $a1, $t0, 0x8
    sh $zero, 0xA($t0)
    sh $zero, 0xC($t0)
    mfhi $a3
    sra $a3, $a3, 6
    subu $a3, $a3, $v1
    sll $v1, $a3, 1
    addu $v1, $v1, $a3
    sll $v1, $v1, 3
    addu $v1, $v1, $a3
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x12C
    jal ApplyMatrixSV
     sh $v0, 0x8($t0)
    slti $v0, $s3, 0xF
    bne $v0, $zero, .L801B0538
     nop
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
