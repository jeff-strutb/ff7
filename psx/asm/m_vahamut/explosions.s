# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_vahamut 801B1C48 DrawBahamutLight
# WHAT IT DOES: Draws one flash.
# HOW: One flat model that is turned to the camera, drawn before everything else. It grows for four frames and fades out in four.
# Entry: nothing; the running task holds its place and its size (valueC). Exit: the packet pointer moves on.
.section .text.DrawBahamutLight, "ax", @progbits
.globl DrawBahamutLight
DrawBahamutLight:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x4
    beq $v0, $zero, .L801B1CA0
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 7
    lui $at, %hi(D_801EF146)
    sh $zero, %lo(D_801EF146)($at)
    j .L801B1CCC
     addiu $a0, $v0, 0x200
.L801B1CA0:
    addiu $v1, $v1, -0x4
    slti $v0, $v1, 0x4
    beq $v0, $zero, .L801B1CC0
     sll $v0, $v1, 10
    lui $at, %hi(D_801EF146)
    sh $v0, %lo(D_801EF146)($at)
    j .L801B1CCC
     ori $a0, $zero, 0x1800
.L801B1CC0:
    addiu $v0, $zero, -0x1
    j .L801B1D4C
     sh $v0, 0x0($s0)
.L801B1CCC:
    lh $v0, 0x14($s0)
    nop
    mult $a0, $v0
    addu $a2, $zero, $zero
    addiu $a0, $s0, 0x4
    mflo $a1
    sll $a1, $a1, 4
    jal PlaceBahamutBillboard
     sra $a1, $a1, 16
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(flash_request)
    addiu $a0, $a0, %lo(flash_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4084
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B1D4C
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B1D4C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_vahamut 801B1D60 TurnBahamutBlast
# WHAT IT DOES: Makes a matrix from three angles, turned round y first, then x, then z.
# HOW: Sony's routine makes the turn round y; the two others are multiplied in.
# Entry: the angles, the matrix. Exit: the matrix's turn.
.section .text.TurnBahamutBlast, "ax", @progbits
.globl TurnBahamutBlast
TurnBahamutBlast:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $a1, $zero
    addiu $a0, $sp, 0x10
    sw $ra, 0x20($sp)
    sh $zero, 0x10($sp)
    lhu $v0, 0x2($s0)
    sh $zero, 0x14($sp)
    jal RotMatrixYXZ
     sh $v0, 0x12($sp)
    lh $a0, 0x0($s0)
    jal RotMatrixX
     addu $a1, $s1, $zero
    lh $a0, 0x4($s0)
    jal RotMatrixZ
     addu $a1, $s1, $zero
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_vahamut 801B1DC0 DrawBahamutBlastRing
# WHAT IT DOES: Draws and grows the blast wave of one explosion.
# HOW: Solid for ten frames, then it fades out in five. Its growth loses a sixteenth in each frame.
# Entry: nothing; the running task holds place, turn (step), size (valueC) and growth (stepC). Exit: the packet pointer moves on.
.section .text.DrawBahamutBlastRing, "ax", @progbits
.globl DrawBahamutBlastRing
DrawBahamutBlastRing:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    lui $s2, 0x1F80
    ori $s2, $s2, 0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B1E18
     lui $s1, %hi(D_1F80001C)
    lui $at, %hi(D_801EF156)
    sh $zero, %lo(D_801EF156)($at)
    j .L801B1E60
     addiu $a0, $s0, 0xC
.L801B1E18:
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B1E54
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    lui $at, %hi(D_801EF156)
    sh $v0, %lo(D_801EF156)($at)
    j .L801B1E60
     addiu $a0, $s0, 0xC
.L801B1E54:
    addiu $v0, $zero, -0x1
    j .L801B1F54
     sh $v0, 0x0($s0)
.L801B1E60:
    lh $v0, 0x14($s0)
    addu $a1, $s1, $zero
    sw $v0, 0x8($s2)
    sw $v0, 0x4($s2)
    jal TurnBahamutBlast
     sw $v0, 0x0($s2)
    lh $v0, 0x4($s0)
    nop
    sw $v0, %lo(D_1F800014)($s1)
    lh $v0, 0x6($s0)
    addu $a0, $s1, $zero
    sw $v0, %lo(D_1F800018)($s1)
    lh $v0, 0x8($s0)
    addu $a1, $s2, $zero
    jal ScaleMatrix
     sw $v0, %lo(D_1F80001C)($s1)
    lui $a0, %hi(summon_space)
    addiu $a0, $a0, %lo(summon_space)
    addu $a1, $s1, $zero
    jal CompMatrix
     addu $a2, $s1, $zero
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s1, $zero
    jal CompMatrix
     addu $a2, $s1, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(blast_wave_request)
    addiu $a0, $a0, %lo(blast_wave_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B1F54
     nop
    lhu $a1, 0x2($s0)
    lhu $v0, 0x14($s0)
    lhu $v1, 0x16($s0)
    lh $a0, 0x16($s0)
    addiu $a1, $a1, 0x1
    addu $v0, $v0, $v1
    sh $v0, 0x14($s0)
    sll $v0, $a0, 4
    subu $v0, $v0, $a0
    sra $v0, $v0, 4
    sh $v0, 0x16($s0)
    sh $a1, 0x2($s0)
.L801B1F54:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_vahamut 801B1F70 DrawBahamutBlast
# WHAT IT DOES: Draws and grows the ball of fire of one explosion.
# HOW: Starts all orange and comes to its own colours in 15 frames, then it fades to black in ten. Its growth loses a sixteenth in each
#      frame, and it turns slowly.
# Entry: nothing; the running task holds place, turn (step), size (valueC) and growth (stepC). Exit: the packet pointer moves on.
.section .text.DrawBahamutBlast, "ax", @progbits
.globl DrawBahamutBlast
DrawBahamutBlast:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $s1, 0x2($s0)
    nop
    slti $v0, $s1, 0xF
    beq $v0, $zero, .L801B1FF4
     ori $a0, $zero, 0xFF
    ori $a1, $zero, 0x80
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $s1, 12
    subu $v1, $zero, $v1
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1000
    lui $at, %hi(D_801EF166)
    sh $v0, %lo(D_801EF166)($at)
    j .L801B204C
     nop
.L801B1FF4:
    addiu $s1, $s1, -0xF
    slti $v0, $s1, 0xA
    beq $v0, $zero, .L801B2040
     addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $s1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    lui $at, %hi(D_801EF166)
    sh $v0, %lo(D_801EF166)($at)
    j .L801B204C
     nop
.L801B2040:
    addiu $v0, $zero, -0x1
    j .L801B2158
     sh $v0, 0x0($s0)
.L801B204C:
    lui $a1, %hi(fireball_work)
    lw $a1, %lo(fireball_work)($a1)
    addiu $a0, $s0, 0xC
    jal TurnBahamutBlast
     addiu $a1, $a1, 0x18
    lui $v0, %hi(fireball_work)
    lw $v0, %lo(fireball_work)($v0)
    lh $v1, 0x4($s0)
    nop
    sw $v1, 0x2C($v0)
    lh $v1, 0x6($s0)
    nop
    sw $v1, 0x30($v0)
    lh $v1, 0x8($s0)
    addiu $a0, $v0, 0x18
    sw $v1, 0x34($v0)
    lh $v1, 0x14($s0)
    addiu $a1, $v0, 0x8
    sw $v1, 0x10($v0)
    sw $v1, 0xC($v0)
    jal ScaleMatrix
     sw $v1, 0x8($v0)
    lui $a1, %hi(fireball_work)
    lw $a1, %lo(fireball_work)($a1)
    lui $a0, %hi(summon_view)
    addiu $a0, $a0, %lo(summon_view)
    addiu $a1, $a1, 0x18
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(fireball_work)
    lw $a0, %lo(fireball_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(fireball_work)
    lw $a0, %lo(fireball_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(fireball_request)
    addiu $a0, $a0, %lo(fireball_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B2158
     nop
    lhu $a1, 0x2($s0)
    lhu $v0, 0x14($s0)
    lhu $v1, 0x16($s0)
    lh $a0, 0x16($s0)
    addiu $a1, $a1, 0x1
    addu $v0, $v0, $v1
    sh $v0, 0x14($s0)
    sll $v0, $a0, 4
    subu $v0, $v0, $a0
    lhu $v1, 0xE($s0)
    sra $v0, $v0, 4
    sh $v0, 0x16($s0)
    sh $a1, 0x2($s0)
    addiu $v1, $v1, 0x40
    sh $v1, 0xE($s0)
.L801B2158:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_vahamut 801B2170 DrawBahamutBomb
# WHAT IT DOES: Shows one animated burst, over sixteen frames.
# HOW: A sprite turned to the camera; each frame is an animation of its own from a table.
# Entry: nothing; the running task holds its place and its size (valueC). Exit: the packet pointer moves on.
.section .text.DrawBahamutBomb, "ax", @progbits
.globl DrawBahamutBomb
DrawBahamutBomb:
    addiu $sp, $sp, -0x18
    addiu $a2, $zero, -0x100
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a1, 0x14($s0)
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $a0, %hi(burst_request)
    addiu $a0, $a0, %lo(burst_request)
    ori $a2, $zero, 0xC
    lh $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(burst_frames)
    addiu $at, $at, %lo(burst_frames)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, 0x0($a0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B2224
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L801B2224
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B2224:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_vahamut 801B2238 StartBahamutBombs
# WHAT IT DOES: Lets bursts go off for fifteen frames.
# HOW: Two in each frame, at random places round the targets and up to 4000 above the ground, with random sizes. The rate could also be a
#      broken number: what is left over from the frames before is counted in 256ths.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.StartBahamutBombs, "ax", @progbits
.globl StartBahamutBombs
StartBahamutBombs:
    addiu $sp, $sp, -0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B2438
     addu $s5, $v0, $v1
    lui $s1, 0x1F80
    ori $s1, $s1, 0x8
    lui $s6, 0x1F80
    ori $s6, $s6, 0x18
    lui $s0, %hi(summon_space)
    addiu $s0, $s0, %lo(summon_space)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    ori $s2, $zero, 0x200
    slti $v0, $s2, 0x100
    bne $v0, $zero, .L801B2410
     lui $s3, %hi(D_1F800004)
    lui $s4, 0x1062
    ori $s4, $s4, 0x4DD3
.L801B22C0:
    lui $a0, %hi(DrawBahamutBomb)
    addiu $a0, $a0, %lo(DrawBahamutBomb)
    jal StartEffectTask
     addiu $s2, $s2, -0x100
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $s0, $v0
    mult $v0, $s4
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0xFA0
    jal func_80042DA8
     sh $v0, %lo(D_1F800000)($s3)
    mult $v0, $s4
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0xFA0
    jal func_80042DA8
     sh $v0, %lo(D_1F800002)($s3)
    lui $v1, 0x68DB
    ori $v1, $v1, 0x8BAD
    mult $v0, $v1
    addu $a0, $s3, $zero
    sra $v1, $v0, 31
    addu $a2, $s6, $zero
    mfhi $a1
    sra $a1, $a1, 12
    subu $a1, $a1, $v1
    sll $v1, $a1, 2
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 4
    addu $v1, $v1, $a1
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1388
    addu $a1, $s1, $zero
    jal RotTrans
     sh $v0, %lo(D_1F800004)($s3)
    lhu $v0, 0x0($s1)
    nop
    sh $v0, 0x4($s0)
    lhu $v0, 0x4($s1)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s1)
    jal func_80042DA8
     sh $v0, 0x8($s0)
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 13
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 11
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0x3000
    sh $v0, 0x14($s0)
    slti $v0, $s2, 0x100
    beq $v0, $zero, .L801B22C0
     nop
.L801B2410:
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xF
    bne $v0, $zero, .L801B2438
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B2438:
    lw $ra, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop
