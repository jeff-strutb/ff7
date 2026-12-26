# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_vahamut2 801B606C RunNeoBahamutBlownStone
# WHAT IT DOES: Draws one stone that is pulled to the summon's mouth and blown back.
# HOW: It lives for 30 frames and fades out in the last ten. A push against its way is added to its step in each frame, and the step itself gets a
#      32nd less. All stones have one turn and one size between them, which each of them turns further.
# Entry: nothing; the running task holds place, step, push and shape. Exit: the packet pointer moves on.
.section .text.RunNeoBahamutBlownStone, "ax", @progbits
.globl RunNeoBahamutBlownStone
RunNeoBahamutBlownStone:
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
    slti $v0, $v1, 0x14
    beq $v0, $zero, .L801B60B4
     addiu $v1, $v1, -0x14
    lui $at, %hi(D_801EF452)
    sh $zero, %lo(D_801EF452)($at)
    j .L801B60F8
     nop
.L801B60B4:
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B60EC
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $a1, $v0, $v1
    lui $at, %hi(D_801EF452)
    sh $a1, %lo(D_801EF452)($at)
    j .L801B60F8
     nop
.L801B60EC:
    addiu $v0, $zero, -0x1
    j .L801B6320
     sh $v0, 0x0($s0)
.L801B60F8:
    lui $a1, %hi(blown_stone_work)
    lw $a1, %lo(blown_stone_work)($a1)
    lw $a0, 0x1C($s0)
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x18
    lui $v0, %hi(blown_stone_work)
    lw $v0, %lo(blown_stone_work)($v0)
    lh $v1, 0x4($s0)
    nop
    sw $v1, 0x2C($v0)
    lh $v1, 0x6($s0)
    nop
    sw $v1, 0x30($v0)
    lh $v1, 0x8($s0)
    nop
    sw $v1, 0x34($v0)
    lw $v1, 0x1C($s0)
    addiu $a0, $v0, 0x18
    lh $v1, 0x10($v1)
    addiu $a1, $v0, 0x8
    sw $v1, 0x10($v0)
    sw $v1, 0xC($v0)
    jal ScaleMatrix
     sw $v1, 0x8($v0)
    lui $a1, %hi(blown_stone_work)
    lw $a1, %lo(blown_stone_work)($a1)
    lui $a0, %hi(neo_bahamut_view)
    addiu $a0, $a0, %lo(neo_bahamut_view)
    addiu $a1, $a1, 0x18
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(blown_stone_work)
    lw $a0, %lo(blown_stone_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(blown_stone_work)
    lw $a0, %lo(blown_stone_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x18
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(blown_stone_request)
    addiu $a0, $a0, %lo(blown_stone_request)
    ori $a2, $zero, 0xC
    lh $v0, 0x0($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(stone_models)
    addiu $at, $at, %lo(stone_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sw $v0, 0x0($a0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B6320
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    addiu $a1, $zero, -0x2E0
    lh $a3, 0x2($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x6($s0)
    lhu $a2, 0xE($s0)
    sll $a3, $a3, 12
    mult $a3, $v0
    lhu $v0, 0x4($s0)
    addu $v1, $v1, $a2
    sh $v1, 0x6($s0)
    lhu $v1, 0x10($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s0)
    lhu $v0, 0x8($s0)
    lh $a0, 0xC($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    sll $v0, $a0, 5
    subu $v0, $v0, $a0
    sra $v0, $v0, 5
    lhu $v1, 0x14($s0)
    lh $a0, 0xE($s0)
    addu $v0, $v0, $v1
    sh $v0, 0xC($s0)
    sll $v0, $a0, 5
    subu $v0, $v0, $a0
    lh $v1, 0x10($s0)
    sra $v0, $v0, 5
    sh $v0, 0xE($s0)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    lhu $v1, 0x18($s0)
    sra $v0, $v0, 5
    addu $v0, $v0, $v1
    sh $v0, 0x10($s0)
    mfhi $a0
    addu $a0, $a0, $a3
    sra $a0, $a0, 4
    sra $a3, $a3, 31
    jal EaseNeoBahamutValue
     subu $a0, $a0, $a3
    addu $a1, $v0, $zero
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v0, $v0, 4
    addu $v0, $v0, $a1
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    lw $a0, 0x1C($s0)
    sll $v0, $v0, 1
    lhu $v1, 0x0($a0)
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x0($a0)
    lw $v1, 0x1C($s0)
    nop
    lhu $v0, 0x2($v1)
    nop
    sh $v0, 0x2($v1)
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    lw $a0, 0x1C($s0)
    addu $v0, $v0, $a1
    lhu $v1, 0x4($a0)
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x4($a0)
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B6320:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_vahamut2 801B6334 StartNeoBahamutBlownStones
# WHAT IT DOES: Pulls stones up to the summon's mouth for 40 frames.
# HOW: One in each frame, from a random place up to 3000 away on the ground. It starts straight at the mouth with a speed of 300 to 499, and the push
#      against it is 70 to 99. The way is halved until it is short enough to be made one long.
# Entry: nothing; the running task counts the frames. Exit: the stones' shape gets a new random size.
.section .text.StartNeoBahamutBlownStones, "ax", @progbits
.globl StartNeoBahamutBlownStones
StartNeoBahamutBlownStones:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B66A4
     addu $s3, $v0, $v1
    addu $s1, $zero, $zero
    lui $s2, 0x576
    ori $s2, $s2, 0x19F1
    lui $s4, %hi(neo_bahamut_mouth)
    addiu $s4, $s4, %lo(neo_bahamut_mouth)
.L801B6388:
    lui $a0, %hi(RunNeoBahamutBlownStone)
    addiu $a0, $a0, %lo(RunNeoBahamutBlownStone)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $v0, $v1
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x0($s0)
    mult $v0, $s2
    sra $v1, $v0, 31
    sh $zero, 0x6($s0)
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0xBB8
    jal func_80042DA8
     sh $v0, 0x4($s0)
    mult $v0, $s2
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0xBB8
    sh $v0, 0x8($s0)
    lh $v0, 0x0($s4)
    lh $v1, 0x4($s0)
    lui $a1, %hi(blown_stone_way)
    lw $a1, %lo(blown_stone_way)($a1)
    subu $v0, $v0, $v1
    sw $v0, 0x0($a1)
    lh $v0, 0x2($s4)
    lh $v1, 0x6($s0)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x4($a1)
    lh $a0, 0x4($s4)
    lh $v1, 0x8($s0)
    lw $v0, 0x0($a1)
    subu $a0, $a0, $v1
    addiu $v0, $v0, 0x4000
    ori $v1, $zero, 0x8000
    sltu $v0, $v1, $v0
    bne $v0, $zero, .L801B64CC
     sw $a0, 0x8($a1)
    lw $v0, 0x4($a1)
    nop
    addiu $v0, $v0, 0x4000
    sltu $v0, $v1, $v0
    bne $v0, $zero, .L801B64CC
     addiu $v0, $a0, 0x4000
    sltu $v0, $v1, $v0
    beq $v0, $zero, .L801B6530
     nop
.L801B64CC:
    lui $a0, %hi(blown_stone_way)
    lw $a0, %lo(blown_stone_way)($a0)
    ori $a1, $zero, 0x8000
    lw $v1, 0x4($a0)
    lw $v0, 0x0($a0)
    sra $v1, $v1, 1
    sw $v1, 0x4($a0)
    lw $v1, 0x8($a0)
    sra $v0, $v0, 1
    sw $v0, 0x0($a0)
    lw $v0, 0x0($a0)
    sra $v1, $v1, 1
    addiu $v0, $v0, 0x4000
    sltu $v0, $a1, $v0
    bne $v0, $zero, .L801B64CC
     sw $v1, 0x8($a0)
    lw $v0, 0x4($a0)
    nop
    addiu $v0, $v0, 0x4000
    sltu $v0, $a1, $v0
    bne $v0, $zero, .L801B64CC
     addiu $v0, $v1, 0x4000
    sltu $v0, $a1, $v0
    bne $v0, $zero, .L801B64CC
     nop
.L801B6530:
    lui $a0, %hi(blown_stone_way)
    lw $a0, %lo(blown_stone_way)($a0)
    jal func_8003A08C
     addu $a1, $a0, $zero
    jal func_80042DA8
     nop
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    lui $a0, %hi(blown_stone_way)
    lw $a0, %lo(blown_stone_way)($a0)
    subu $v0, $v0, $v1
    lw $v1, 0x0($a0)
    addiu $a2, $v0, 0x12C
    mult $a2, $v1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0xC($s0)
    lw $v0, 0x4($a0)
    nop
    mult $a2, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0xE($s0)
    lw $v0, 0x8($a0)
    nop
    mult $a2, $v0
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x10($s0)
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    sra $a0, $v0, 31
    lui $a1, %hi(blown_stone_way)
    lw $a1, %lo(blown_stone_way)($a1)
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 1
    subu $v0, $v0, $a0
    lw $v1, 0x0($a1)
    addiu $a2, $v0, 0x46
    subu $v1, $zero, $v1
    mult $v1, $a2
    sh $zero, 0x16($s0)
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x14($s0)
    lw $v0, 0x8($a1)
    nop
    subu $v0, $zero, $v0
    mult $v0, $a2
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x18($s0)
    addu $v1, $v0, $zero
    lui $a0, %hi(blown_stone_shape)
    lw $a0, %lo(blown_stone_shape)($a0)
    bgez $v1, .L801B6660
     addiu $s1, $s1, 0x1
    addiu $v0, $v1, 0xFF
.L801B6660:
    sra $v0, $v0, 8
    sll $v0, $v0, 8
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x20
    sh $v0, 0x10($a0)
    blez $s1, .L801B6388
     sw $a0, 0x1C($s0)
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x28
    bne $v0, $zero, .L801B66A4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B66A4:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_vahamut2 801B66C8 RunNeoBahamutFlash
# WHAT IT DOES: Draws the flash high over the ground after the blast.
# HOW: Turned to the camera and behind nearly everything. It grows for 30 frames, slower and slower, and fades out in the last 15.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.RunNeoBahamutFlash, "ax", @progbits
.globl RunNeoBahamutFlash
RunNeoBahamutFlash:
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
    slti $v0, $v1, 0xF
    beq $v0, $zero, .L801B6710
     addiu $v1, $v1, -0xF
    lui $at, %hi(D_801EF46E)
    sh $zero, %lo(D_801EF46E)($at)
    j .L801B6758
     lui $v1, 0x8888
.L801B6710:
    slti $v0, $v1, 0xF
    beq $v0, $zero, .L801B674C
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    lui $at, %hi(D_801EF46E)
    sh $v0, %lo(D_801EF46E)($at)
    j .L801B6758
     lui $v1, 0x8888
.L801B674C:
    addiu $v0, $zero, -0x1
    j .L801B6814
     sh $v0, 0x0($s0)
.L801B6758:
    lh $v0, 0x2($s0)
    ori $v1, $v1, 0x8889
    sll $v0, $v0, 12
    mult $v0, $v1
    addiu $a1, $zero, -0x210
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 4
    sra $v0, $v0, 31
    jal EaseNeoBahamutValue
     subu $a0, $a0, $v0
    lui $a0, %hi(blast_flash_place)
    addiu $a0, $a0, %lo(blast_flash_place)
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $a1, $v1, 4
    subu $a1, $a1, $v1
    sll $a1, $a1, 8
    sra $a1, $a1, 12
    addiu $a1, $a1, 0x500
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    jal PlaceNeoBahamutBillboard
     addu $a2, $zero, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(neo_bahamut_blast_flash_request)
    addiu $a0, $a0, %lo(neo_bahamut_blast_flash_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4060
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B6814
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B6814:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_vahamut2 801B6828 SlantNeoBahamutFall
# WHAT IT DOES: Tells how far to the side something is that falls down from the sky.
# HOW: Everything falls along one slant, which begins 5000 to the side and 20000 up.
# Entry: the height, which is below zero over the ground. Exit: the place along x.
.section .text.SlantNeoBahamutFall, "ax", @progbits
.globl SlantNeoBahamutFall
SlantNeoBahamutFall:
    lui $v0, 0x68DB
    ori $v0, $v0, 0x8BAD
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $zero, $v1
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 13
    jr $ra
     subu $v0, $v1, $v0

# @routine m_vahamut2 801B6868 RunNeoBahamutFallingStone
# WHAT IT DOES: Draws one stone that falls from the sky.
# HOW: It tumbles down along the slant, faster and faster, until it reaches the ground.
# Entry: nothing; the running task holds place, step, turn and size. Exit: the packet pointer moves on.
.section .text.RunNeoBahamutFallingStone, "ax", @progbits
.globl RunNeoBahamutFallingStone
RunNeoBahamutFallingStone:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lbu $v0, 0x14($s0)
    lui $a0, %hi(falling_stone_work)
    lw $a0, %lo(falling_stone_work)($a0)
    sll $v0, $v0, 4
    sh $v0, 0x0($a0)
    lbu $v0, 0x15($s0)
    nop
    sll $v0, $v0, 4
    sh $v0, 0x2($a0)
    lbu $v0, 0x16($s0)
    addiu $a1, $a0, 0x18
    sll $v0, $v0, 4
    jal RotMatrixYXZ
     sh $v0, 0x4($a0)
    lh $a0, 0x6($s0)
    jal SlantNeoBahamutFall
     nop
    lh $v1, 0x4($s0)
    lui $a2, %hi(falling_stone_work)
    lw $a2, %lo(falling_stone_work)($a2)
    addu $v1, $v1, $v0
    sw $v1, 0x2C($a2)
    lh $v0, 0x6($s0)
    nop
    sw $v0, 0x30($a2)
    lh $v0, 0x8($s0)
    addiu $a0, $a2, 0x18
    sw $v0, 0x34($a2)
    lh $v0, 0x18($s0)
    addiu $a1, $a2, 0x8
    sw $v0, 0x10($a2)
    sw $v0, 0xC($a2)
    jal ScaleMatrix
     sw $v0, 0x8($a2)
    lui $a1, %hi(falling_stone_work)
    lw $a1, %lo(falling_stone_work)($a1)
    lui $a0, %hi(neo_bahamut_view)
    addiu $a0, $a0, %lo(neo_bahamut_view)
    addiu $a1, $a1, 0x18
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(falling_stone_work)
    lw $a0, %lo(falling_stone_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(falling_stone_work)
    lw $a0, %lo(falling_stone_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(falling_stone_request)
    addiu $a0, $a0, %lo(falling_stone_request)
    ori $a2, $zero, 0xC
    lh $v0, 0x0($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(stone_models)
    addiu $at, $at, %lo(stone_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sw $v0, 0x0($a0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B6A18
     nop
    lhu $v0, 0x6($s0)
    lhu $v1, 0xE($s0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($s0)
    sll $v0, $v0, 16
    bltz $v0, .L801B69D0
     addiu $v0, $zero, -0x1
    j .L801B6A18
     sh $v0, 0x0($s0)
.L801B69D0:
    lh $v1, 0xE($s0)
    lhu $a0, 0x2($s0)
    sll $v0, $v1, 6
    subu $v0, $v0, $v1
    sra $v0, $v0, 6
    lbu $v1, 0x14($s0)
    addiu $v0, $v0, 0x3C
    sh $v0, 0xE($s0)
    lbu $v0, 0x15($s0)
    addiu $a0, $a0, 0x1
    sh $a0, 0x2($s0)
    addiu $v1, $v1, 0x1
    sb $v1, 0x14($s0)
    lbu $v1, 0x16($s0)
    addiu $v0, $v0, 0x8
    sb $v0, 0x15($s0)
    addiu $v1, $v1, 0x10
    sb $v1, 0x16($s0)
.L801B6A18:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_vahamut2 801B6A2C StartNeoBahamutFallingStones
# WHAT IT DOES: Lets stones fall from the sky for ten frames.
# HOW: Six in each frame, round the middle of the targets.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.StartNeoBahamutFallingStones, "ax", @progbits
.globl StartNeoBahamutFallingStones
StartNeoBahamutFallingStones:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B6BF8
     addu $s3, $v0, $v1
    addu $s1, $zero, $zero
    lui $s2, 0x1062
    ori $s2, $s2, 0x4DD3
.L801B6A74:
    lui $a0, %hi(RunNeoBahamutFallingStone)
    addiu $a0, $a0, %lo(RunNeoBahamutFallingStone)
    jal StartEffectTask
     addiu $s1, $s1, 0x1
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $s0, $v0
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x0($s0)
    mult $v0, $s2
    addiu $v1, $zero, -0x4E20
    sh $v1, 0x6($s0)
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
    addiu $v0, $v0, -0x7D0
    jal func_80042DA8
     sh $v0, 0x4($s0)
    mult $v0, $s2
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
    addiu $v0, $v0, -0x7D0
    jal func_80042DA8
     sh $v0, 0x8($s0)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0xE($s0)
    lui $v1, 0x8421
    ori $v1, $v1, 0x843
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 8
    subu $v1, $v1, $a0
    sll $a0, $v1, 5
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0x50
    jal func_80042DA8
     sh $v0, 0x18($s0)
    lui $v1, 0xFF
    ori $v1, $v1, 0xFFFF
    and $v0, $v0, $v1
    sw $v0, 0x14($s0)
    slti $v0, $s1, 0x6
    bne $v0, $zero, .L801B6A74
     nop
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B6BF8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B6BF8:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
