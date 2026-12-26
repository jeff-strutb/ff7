# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_dive 801B0088 FlashDragonDiveScreenTask
# WHAT IT DOES: Lets the screen flash when a dive lands.
# HOW: Adds red and blue to the whole screen. Both grow for five frames; red goes back in the next five, blue in the last five of the 15.
# Entry: nothing. Exit: the packet pointer moves on.
.section .text.FlashDragonDiveScreenTask, "ax", @progbits
.globl FlashDragonDiveScreenTask
FlashDragonDiveScreenTask:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(dragon_dive_flash_red)
    lh $a0, %lo(dragon_dive_flash_red)($a0)
    lui $a2, %hi(dragon_dive_flash_blue)
    lh $a2, %lo(dragon_dive_flash_blue)($a2)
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
    bne $v1, $zero, .L801B0198
     nop
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x5
    beq $v0, $zero, .L801B0118
     nop
    lui $v0, %hi(dragon_dive_flash_red)
    lhu $v0, %lo(dragon_dive_flash_red)($v0)
    lui $v1, %hi(dragon_dive_flash_blue)
    lhu $v1, %lo(dragon_dive_flash_blue)($v1)
    addiu $v0, $v0, 0x18
    addiu $v1, $v1, 0x18
    lui $at, %hi(dragon_dive_flash_red)
    sh $v0, %lo(dragon_dive_flash_red)($at)
    lui $at, %hi(dragon_dive_flash_blue)
    sh $v1, %lo(dragon_dive_flash_blue)($at)
.L801B0118:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, -0x5
    sltiu $v0, $v0, 0x5
    beq $v0, $zero, .L801B0148
     nop
    lui $v0, %hi(dragon_dive_flash_red)
    lhu $v0, %lo(dragon_dive_flash_red)($v0)
    nop
    addiu $v0, $v0, -0x18
    lui $at, %hi(dragon_dive_flash_red)
    sh $v0, %lo(dragon_dive_flash_red)($at)
.L801B0148:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B0174
     ori $v1, $zero, 0xF
    lui $v0, %hi(dragon_dive_flash_blue)
    lhu $v0, %lo(dragon_dive_flash_blue)($v0)
    nop
    addiu $v0, $v0, -0x18
    lui $at, %hi(dragon_dive_flash_blue)
    sh $v0, %lo(dragon_dive_flash_blue)($at)
.L801B0174:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0198
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0198:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_dive 801B01AC DrawDragonDiveSmokeTask
# WHAT IT DOES: Draws one cloud of smoke and lets it rise.
# HOW: An animated sprite, one picture for each frame; ends with the last one.
# Entry: nothing; the running task holds the place and the step upwards. Exit: the packet pointer moves on.
.section .text.DrawDragonDiveSmokeTask, "ax", @progbits
.globl DrawDragonDiveSmokeTask
DrawDragonDiveSmokeTask:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x4000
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
    lui $v1, %hi(D_801BCFAC)
    addiu $v1, $v1, %lo(D_801BCFAC)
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
    bne $v1, $zero, .L801B0260
     nop
    lhu $v1, 0x6($s0)
    lhu $a0, 0xE($s0)
    lhu $v0, 0x2($s0)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sh $v1, 0x6($s0)
    lui $v1, %hi(D_801BA98C)
    lw $v1, %lo(D_801BA98C)($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0260
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0260:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_dive 801B0274 DrawDragonDiveBlastTask
# WHAT IT DOES: Draws the blast where a dive lands and moves it on.
# HOW: In the first five frames the points of the model go from one shape to another, then it grows upwards for five frames. After that it gets
#      narrower and higher. In the first ten frames a cloud of smoke rises beside it in each. At the end, after 15 frames, the model gets its first
#      shape back.
# Entry: nothing; the running task holds the place and the size (steps). Exit: the packet pointer moves on.
.section .text.DrawDragonDiveBlastTask, "ax", @progbits
.globl DrawDragonDiveBlastTask
DrawDragonDiveBlastTask:
    addiu $sp, $sp, -0x88
    lui $a0, %hi(dragon_dive_blast_turn)
    addiu $a0, $a0, %lo(dragon_dive_blast_turn)
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x84($sp)
    sw $s2, 0x80($sp)
    sw $s1, 0x7C($sp)
    sw $s0, 0x78($sp)
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     addu $s1, $v0, $v1
    lh $v0, 0xC($s1)
    nop
    sw $v0, 0x50($sp)
    lh $v0, 0xE($s1)
    addiu $a0, $sp, 0x10
    sw $v0, 0x54($sp)
    lh $v0, 0x10($s1)
    addiu $a1, $sp, 0x50
    jal ScaleMatrix
     sw $v0, 0x58($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addiu $a1, $sp, 0x10
    lh $v0, 0x4($s1)
    addiu $s0, $sp, 0x30
    sw $zero, 0x28($sp)
    sw $v0, 0x24($sp)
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
    lui $a0, %hi(dragon_dive_blast_request)
    addiu $a0, $a0, %lo(dragon_dive_blast_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(dragon_dive_packet_pointer)
    lw $a3, %lo(dragon_dive_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(dragon_dive_packet_pointer)
    sw $v0, %lo(dragon_dive_packet_pointer)($at)
    bne $v1, $zero, .L801B0634
     nop
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B049C
     slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B0478
     addu $t1, $zero, $zero
    lui $t4, %hi(dragon_dive_blast_first_shape)
    addiu $t4, $t4, %lo(dragon_dive_blast_first_shape)
    lui $t5, %hi(dragon_dive_blast_last_shape)
    addiu $t5, $t5, %lo(dragon_dive_blast_last_shape)
    lui $t3, %hi(dragon_dive_blast_points)
    addiu $t3, $t3, %lo(dragon_dive_blast_points)
    lui $t2, 0x6666
    ori $t2, $t2, 0x6667
.L801B039C:
    sll $a0, $t1, 16
    sra $a0, $a0, 13
    addu $a3, $t4, $a0
    addu $a2, $t5, $a0
    lh $v1, 0x0($a2)
    lh $a1, 0x0($a3)
    lh $v0, 0x2($s1)
    subu $v1, $v1, $a1
    addiu $v0, $v0, 0x1
    mult $v1, $v0
    mflo $v1
    mult $v1, $t2
    addu $t0, $t3, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    sh $a1, 0x0($t0)
    lh $v1, 0x2($a2)
    lh $a0, 0x2($a3)
    lh $v0, 0x2($s1)
    subu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    mult $v1, $v0
    mflo $v1
    mult $v1, $t2
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    sh $a0, 0x2($t0)
    lh $v1, 0x4($a2)
    lh $a1, 0x4($a3)
    lh $v0, 0x2($s1)
    subu $v1, $v1, $a1
    addiu $v0, $v0, 0x1
    mult $v1, $v0
    mflo $a0
    mult $a0, $t2
    addiu $v1, $t1, 0x1
    addu $t1, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x7A
    sra $a0, $a0, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $a0
    addu $a1, $a1, $v0
    bne $v1, $zero, .L801B039C
     sh $a1, 0x4($t0)
    j .L801B0488
     nop
.L801B0478:
    lhu $v0, 0xE($s1)
    nop
    addiu $v0, $v0, 0x190
    sh $v0, 0xE($s1)
.L801B0488:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B04C4
     nop
.L801B049C:
    lhu $v0, 0xC($s1)
    lhu $v1, 0xE($s1)
    addiu $v0, $v0, -0x190
    sh $v0, 0xC($s1)
    lhu $v0, 0x10($s1)
    addiu $v1, $v1, 0xC8
    sh $v1, 0xE($s1)
    addiu $v0, $v0, -0x190
    j .L801B05B8
     sh $v0, 0x10($s1)
.L801B04C4:
    lui $a0, %hi(DrawDragonDiveSmokeTask)
    addiu $a0, $a0, %lo(DrawDragonDiveSmokeTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s2, $v0, $v1
    bgez $v0, .L801B04F4
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B04F4:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rsin
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    lhu $v0, 0x4($s1)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    jal rcos
     sh $v0, 0x4($s2)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    lhu $v0, 0x8($s1)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x8($s2)
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    subu $v0, $zero, $v0
    mult $v0, $v1
    addiu $v1, $zero, -0x190
    sh $v1, 0xE($s2)
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    sh $v0, 0x6($s2)
.L801B05B8:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0xF
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0634
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
    lui $t4, %hi(dragon_dive_blast_first_shape)
    addiu $t4, $t4, %lo(dragon_dive_blast_first_shape)
    lui $t3, %hi(dragon_dive_blast_points)
    addiu $t3, $t3, %lo(dragon_dive_blast_points)
    addu $t1, $zero, $zero
.L801B05F0:
    sll $v0, $t1, 16
    sra $v0, $v0, 13
    addu $a3, $t4, $v0
    lhu $v1, 0x0($a3)
    addu $t0, $t3, $v0
    sh $v1, 0x0($t0)
    lhu $v0, 0x2($a3)
    nop
    sh $v0, 0x2($t0)
    addiu $v0, $t1, 0x1
    addu $t1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lhu $v1, 0x4($a3)
    slti $v0, $v0, 0x7A
    bne $v0, $zero, .L801B05F0
     sh $v1, 0x4($t0)
.L801B0634:
    lw $ra, 0x84($sp)
    lw $s2, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x88
    jr $ra
     nop

# @routine m_dive 801B0650 DragonDiveStrikeTask
# WHAT IT DOES: Lets one dive strike.
# HOW: Keeps the attacker at this dive's place for 28 frames. In frame 10 the battle is told of the hit, with the number of the dive, and the hit
#      mark and a sound start; in frame 15 the blast and the flash, with another sound.
# Entry: nothing; the running task holds the place, the turn (valueC), the dive's number (stepD), the target (valueE) and the attacker (valueF).
#        Exit: the attacker's place and turn.
.section .text.DragonDiveStrikeTask, "ax", @progbits
.globl DragonDiveStrikeTask
DragonDiveStrikeTask:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x40
    sw $s1, 0x34($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x38($sp)
    sw $s0, 0x30($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B08D0
     addu $s0, $v0, $s1
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0xA
    bne $v1, $v0, .L801B06DC
     ori $v0, $zero, 0xF
    jal NewEffectMessage
     ori $a0, $zero, 0xA
    lhu $v1, 0x1C($s0)
    ori $a1, $zero, 0x23
    sh $v1, 0x0($v0)
    lhu $v1, 0x1A($s0)
    ori $a2, $zero, 0x1000
    sh $v1, 0x10($v0)
    lh $a0, 0x1C($s0)
    addiu $v0, $zero, -0xD2
    jal StartHitMarkScaled
     sh $v0, 0xE($s0)
    ori $a0, $zero, 0x15A
    lh $a1, 0x1E($s0)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0xF
.L801B06DC:
    bne $v1, $v0, .L801B07CC
     nop
    lui $a0, %hi(DrawDragonDiveBlastTask)
    addiu $a0, $a0, %lo(DrawDragonDiveBlastTask)
    jal StartEffectTask
     nop
    lh $a1, 0x1C($s0)
    sll $v0, $v0, 5
    sll $a0, $a1, 1
    addu $a0, $a0, $a1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    lui $at, %hi(D_80151E48)
    addiu $at, $at, %lo(D_80151E48)
    addu $at, $at, $v1
    lhu $v1, 0x0($at)
    addu $v0, $v0, $s1
    sh $v1, 0x4($v0)
    lh $a1, 0x1C($s0)
    nop
    sll $a0, $a1, 1
    addu $a0, $a0, $a1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    lui $at, %hi(D_80151E4A)
    addiu $at, $at, %lo(D_80151E4A)
    addu $at, $at, $v1
    lhu $v1, 0x0($at)
    nop
    sh $v1, 0x6($v0)
    lh $a2, 0x1C($s0)
    lui $a0, %hi(FlashDragonDiveScreenTask)
    addiu $a0, $a0, %lo(FlashDragonDiveScreenTask)
    sll $a1, $a2, 1
    addu $a1, $a1, $a2
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a2
    sll $v1, $v1, 2
    lui $at, %hi(D_80151E4C)
    addiu $at, $at, %lo(D_80151E4C)
    addu $at, $at, $v1
    lhu $a1, 0x0($at)
    ori $v1, $zero, 0x7D0
    sh $v1, 0xC($v0)
    sh $v1, 0xE($v0)
    sh $v1, 0x10($v0)
    jal StartEffectTask
     sh $a1, 0x8($v0)
    ori $a0, $zero, 0xFA
    lh $a1, 0x1E($s0)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
.L801B07CC:
    lhu $v0, 0x2($s0)
    ori $v1, $zero, 0x1C
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B07F0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B07F0:
    lh $a0, 0x1E($s0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    lhu $v1, 0x4($s0)
    sll $v0, $v0, 2
    lui $at, %hi(D_80151E48)
    addiu $at, $at, %lo(D_80151E48)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lh $a0, 0x1E($s0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    lhu $v1, 0x6($s0)
    sll $v0, $v0, 2
    lui $at, %hi(D_80151E4A)
    addiu $at, $at, %lo(D_80151E4A)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lh $a0, 0x1E($s0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    lhu $v1, 0x8($s0)
    sll $v0, $v0, 2
    lui $at, %hi(D_80151E4C)
    addiu $at, $at, %lo(D_80151E4C)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lh $a0, 0x1E($s0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    lhu $v1, 0x14($s0)
    sll $v0, $v0, 2
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
.L801B08D0:
    lw $ra, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_dive 801B08E8 DirectDragonDiveTask
# WHAT IT DOES: Runs the limit break frame by frame.
# HOW: Each of the six dives starts in a frame of its own out of a table. It goes to the next target in the battle's list, and lands 3500 in front
#      of the target's body as seen from the attacker's old place. In frame 240 the attacker gets his old place and turn back and the task ends.
# Entry: nothing; the running task holds the attacker (valueF) and his old place and turn. Exit: a task for each dive.
.section .text.DirectDragonDiveTask, "ax", @progbits
.globl DirectDragonDiveTask
DirectDragonDiveTask:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x48
    sw $s0, 0x30($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x40($sp)
    sw $s3, 0x3C($sp)
    sw $s2, 0x38($sp)
    sw $s1, 0x34($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0BB4
     addu $s3, $v0, $s0
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x36
    bne $v1, $v0, .L801B0940
     ori $a0, $zero, 0x30
    lh $a1, 0x1E($s3)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
.L801B0940:
    lui $v1, %hi(dragon_dive_count)
    lh $v1, %lo(dragon_dive_count)($v1)
    nop
    slti $v0, $v1, 0x6
    beq $v0, $zero, .L801B0AAC
     sll $v0, $v1, 1
    lh $v1, 0x2($s3)
    lui $at, %hi(dragon_dive_start_frames)
    addiu $at, $at, %lo(dragon_dive_start_frames)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    bne $v1, $v0, .L801B0AAC
     nop
    lui $a0, %hi(DragonDiveStrikeTask)
    addiu $a0, $a0, %lo(DragonDiveStrikeTask)
    jal StartEffectTask
     nop
    sll $s2, $v0, 5
    lhu $v0, 0x1E($s3)
    lui $a0, %hi(dragon_dive_count)
    lh $a0, %lo(dragon_dive_count)($a0)
    addu $s2, $s2, $s0
    sh $v0, 0x1E($s2)
    lui $at, %hi(effectTargetList)
    addiu $at, $at, %lo(effectTargetList)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    lui $a1, %hi(D_80151E48)
    addiu $a1, $a1, %lo(D_80151E48)
    sh $a0, 0x1A($s2)
    sh $v1, 0x1C($s2)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $s1, $v0, 5
    subu $s1, $s1, $v0
    sll $s1, $s1, 3
    subu $s1, $s1, $v1
    sll $s1, $s1, 2
    addu $a1, $s1, $a1
    lhu $a0, 0x0($a1)
    nop
    sh $a0, 0x10($sp)
    lhu $v0, 0x2($a1)
    sll $a0, $a0, 16
    sh $v0, 0x12($sp)
    lhu $a1, 0x4($a1)
    sra $a0, $a0, 16
    sh $a1, 0x14($sp)
    lh $v0, 0x4($s3)
    sll $a1, $a1, 16
    subu $a0, $a0, $v0
    lh $v0, 0x8($s3)
    sra $a1, $a1, 16
    jal ratan2
     subu $a1, $a1, $v0
    addiu $s0, $v0, 0x800
    sh $s0, 0x14($s2)
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $s1
    lhu $s1, 0x0($at)
    addu $a0, $s0, $zero
    jal rsin
     addiu $s1, $s1, 0xDAC
    sll $s1, $s1, 16
    sra $s1, $s1, 16
    mult $v0, $s1
    addu $a0, $s0, $zero
    lhu $v1, 0x10($sp)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x10($sp)
    sh $v1, 0x4($s2)
    jal rcos
     sh $zero, 0x6($s2)
    mult $v0, $s1
    lui $v0, %hi(dragon_dive_count)
    lhu $v0, %lo(dragon_dive_count)($v0)
    lhu $v1, 0x14($sp)
    addiu $v0, $v0, 0x1
    lui $at, %hi(dragon_dive_count)
    sh $v0, %lo(dragon_dive_count)($at)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x14($sp)
    sh $v1, 0x8($s2)
.L801B0AAC:
    lhu $v0, 0x2($s3)
    ori $v1, $zero, 0xF0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0BB4
     nop
    lh $a0, 0x1E($s3)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    lhu $v1, 0x4($s3)
    sll $v0, $v0, 2
    lui $at, %hi(D_80151E48)
    addiu $at, $at, %lo(D_80151E48)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lh $a0, 0x1E($s3)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    lhu $v1, 0x6($s3)
    sll $v0, $v0, 2
    lui $at, %hi(D_80151E4A)
    addiu $at, $at, %lo(D_80151E4A)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lh $a0, 0x1E($s3)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    lhu $v1, 0x8($s3)
    sll $v0, $v0, 2
    lui $at, %hi(D_80151E4C)
    addiu $at, $at, %lo(D_80151E4C)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lh $a0, 0x1E($s3)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    lhu $v1, 0x14($s3)
    sll $v0, $v0, 2
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B0BB4:
    lw $ra, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine m_dive 801B0BD4 StartDragonDive
# WHAT IT DOES: Starts the limit break.
# HOW: Starts the task of the packet buffer, loads the textures, and starts the task that runs the dives. Keeps where the attacker stands and how
#      he is turned.
# Entry: the targets (not used), the attacker. Exit: two tasks more.
.section .text.StartDragonDive, "ax", @progbits
.globl StartDragonDive
StartDragonDive:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $a0, %hi(DragonDivePacketBufferTask)
    addiu $a0, $a0, %lo(DragonDivePacketBufferTask)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    lui $a0, %hi(dragon_dive_textures)
    addiu $a0, $a0, %lo(dragon_dive_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(DirectDragonDiveTask)
    addiu $a0, $a0, %lo(DirectDragonDiveTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    sll $a0, $s0, 1
    addu $a0, $a0, $s0
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $s0
    sll $v1, $v1, 2
    sh $s0, 0x1E($v0)
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $v1
    lhu $a0, 0x0($at)
    nop
    sh $a0, 0x14($v0)
    lui $a0, %hi(D_80151E48)
    addiu $a0, $a0, %lo(D_80151E48)
    addu $v1, $v1, $a0
    lhu $a0, 0x0($v1)
    nop
    sh $a0, 0x4($v0)
    lhu $a0, 0x2($v1)
    nop
    sh $a0, 0x6($v0)
    lhu $v1, 0x4($v1)
    nop
    sh $v1, 0x8($v0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
