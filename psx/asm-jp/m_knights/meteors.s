# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_knights 801B91C8 RunKnight9Meteor
# WHAT IT DOES: Runs a meteor.
# HOW: It goes along its way in thirty frames, faster at first, and shrinks to nothing meanwhile. It turns by the same small angles
#      in each frame.
# Entry: nothing; the running task holds the meteor. Exit: the packet pointer moves on.
.section .text.RunKnight9Meteor, "ax", @progbits
.globl RunKnight9Meteor
RunKnight9Meteor:
    addiu $sp, $sp, -0x20
    lui $a0, 0x8888
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    ori $a0, $a0, 0x8889
    sll $v0, $v0, 12
    mult $v0, $a0
    ori $a1, $zero, 0x1E0
    mfhi $s0
    addu $s0, $s0, $v0
    sra $s0, $s0, 4
    sra $v0, $v0, 31
    subu $s0, $s0, $v0
    jal EaseKnightsShare
     addu $a0, $s0, $zero
    lbu $v1, 0x14($s2)
    lui $a0, %hi(meteor_work)
    lw $a0, %lo(meteor_work)($a0)
    sll $v1, $v1, 4
    sh $v1, 0x0($a0)
    lbu $v1, 0x15($s2)
    addu $s1, $v0, $zero
    sll $v1, $v1, 4
    sh $v1, 0x2($a0)
    lbu $v1, 0x16($s2)
    addiu $a1, $a0, 0x18
    sll $v1, $v1, 4
    jal RotMatrixYXZ
     sh $v1, 0x4($a0)
    lh $v0, 0xC($s2)
    nop
    mult $v0, $s1
    lui $a2, %hi(meteor_work)
    lw $a2, %lo(meteor_work)($a2)
    lh $v0, 0x4($s2)
    mflo $v1
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    sw $v0, 0x2C($a2)
    lh $v0, 0xE($s2)
    nop
    mult $v0, $s1
    lh $v1, 0x6($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sw $v1, 0x30($a2)
    lh $v0, 0x10($s2)
    nop
    mult $v0, $s1
    addu $a0, $s0, $zero
    addiu $a1, $zero, -0x1E0
    lh $v1, 0x8($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal EaseKnightsShare
     sw $v1, 0x34($a2)
    sll $v0, $v0, 12
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    lh $v1, 0x1C($s2)
    addiu $v0, $v0, 0x1000
    mult $v1, $v0
    lui $v1, %hi(meteor_work)
    lw $v1, %lo(meteor_work)($v1)
    nop
    addiu $a0, $v1, 0x18
    addiu $a1, $v1, 0x8
    mflo $v0
    sra $v0, $v0, 12
    sw $v0, 0x10($v1)
    sw $v0, 0xC($v1)
    jal ScaleMatrix
     sw $v0, 0x8($v1)
    lui $a1, %hi(meteor_work)
    lw $a1, %lo(meteor_work)($a1)
    lui $a0, %hi(knights_view)
    addiu $a0, $a0, %lo(knights_view)
    addiu $a1, $a1, 0x18
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(meteor_work)
    lw $a0, %lo(meteor_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(meteor_work)
    lw $a0, %lo(meteor_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(meteor_request)
    addiu $a0, $a0, %lo(meteor_request)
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
    bne $v1, $zero, .L801B93EC
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B93BC
     addiu $v0, $zero, -0x1
    j .L801B93EC
     sh $v0, 0x0($s2)
.L801B93BC:
    lbu $v0, 0x14($s2)
    lbu $v1, 0x18($s2)
    lbu $a0, 0x19($s2)
    lbu $a1, 0x1A($s2)
    addu $v0, $v0, $v1
    sb $v0, 0x14($s2)
    lbu $v0, 0x15($s2)
    lbu $v1, 0x16($s2)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sb $v0, 0x15($s2)
    sb $v1, 0x16($s2)
.L801B93EC:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_knights 801B9408 SendKnight9Meteors
# WHAT IT DOES: Sends off ten meteors, one in each frame.
# HOW: All follow the same way, but start at random places up to 4000 to each side. The speed, the size and the turn are random
#      too. The place and the step this task was given are not read.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.SendKnight9Meteors, "ax", @progbits
.globl SendKnight9Meteors
SendKnight9Meteors:
    addiu $sp, $sp, -0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B96D8
     addu $s4, $v0, $v1
    ori $s1, $zero, 0x100
    beq $s1, $zero, .L801B96B0
     nop
    lui $s3, 0x1062
    ori $s3, $s3, 0x4DD3
    lui $s2, %hi(meteor_start)
    addiu $s2, $s2, %lo(meteor_start)
    lui $s5, %hi(meteor_aim)
    addiu $s5, $s5, %lo(meteor_aim)
.L801B9470:
    lui $a0, %hi(RunKnight9Meteor)
    addiu $a0, $a0, %lo(RunKnight9Meteor)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s0, $v0, $v1
    mult $v0, $s3
    lui $a1, %hi(meteor_way)
    lw $a1, %lo(meteor_way)($a1)
    sra $v1, $v0, 31
    sh $zero, 0x2($a1)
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
    jal func_80042BE0
     sh $v0, 0x0($a1)
    mult $v0, $s3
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
    lui $a0, %hi(meteor_way)
    lw $a0, %lo(meteor_way)($a0)
    addiu $v0, $v0, -0xFA0
    sh $v0, 0x4($a0)
    lhu $v0, 0x0($s2)
    lhu $v1, 0x0($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x2($s2)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x4($s2)
    lhu $v1, 0x4($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    lhu $v0, 0x0($s5)
    lhu $v1, 0x0($s2)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($a0)
    lhu $v0, 0x2($s5)
    lhu $v1, 0x2($s2)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x2($a0)
    lhu $v0, 0x4($s5)
    lhu $v1, 0x4($s2)
    nop
    subu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x4($a0)
    bgez $v0, .L801B9594
     addu $v1, $v0, $zero
    addiu $v1, $v0, 0x3FF
.L801B9594:
    sra $v1, $v1, 10
    sll $v1, $v1, 10
    lui $a0, %hi(meteor_way)
    lw $a0, %lo(meteor_way)($a0)
    subu $v1, $v0, $v1
    lh $v0, 0x0($a0)
    addiu $v1, $v1, 0x1400
    mult $v0, $v1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0xC($s0)
    lh $v0, 0x2($a0)
    nop
    mult $v0, $v1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0xE($s0)
    lh $v0, 0x4($a0)
    nop
    mult $v0, $v1
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042BE0
     sh $v0, 0x10($s0)
    lui $v1, 0xFF
    ori $v1, $v1, 0xFFFF
    and $v0, $v0, $v1
    jal func_80042BE0
     sw $v0, 0x14($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B961C
     sra $v0, $v0, 2
    addiu $v0, $v1, 0x3
    sra $v0, $v0, 2
.L801B961C:
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x2
    jal func_80042BE0
     sb $v0, 0x18($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B9644
     sra $v0, $v0, 2
    addiu $v0, $v1, 0x3
    sra $v0, $v0, 2
.L801B9644:
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x2
    jal func_80042BE0
     sb $v0, 0x19($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B966C
     sra $v0, $v0, 2
    addiu $v0, $v1, 0x3
    sra $v0, $v0, 2
.L801B966C:
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x2
    jal func_80042BE0
     sb $v0, 0x1A($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B9690
     addiu $s1, $s1, -0x100
    addiu $v0, $v1, 0xFFF
.L801B9690:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x2000
    sh $v0, 0x1C($s0)
    slti $v0, $s1, 0x100
    beq $v0, $zero, .L801B9470
     nop
.L801B96B0:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B96D8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B96D8:
    lw $ra, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_knights 801B9700 RunKnight9Flash
# WHAT IT DOES: Runs the flash where a meteor comes down.
# HOW: It grows for five frames and shrinks for five.
# Entry: nothing; the running task holds the place and the size. Exit: the packet pointer moves on.
.section .text.RunKnight9Flash, "ax", @progbits
.globl RunKnight9Flash
RunKnight9Flash:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a0, 0x2($s0)
    nop
    slti $v0, $a0, 0x5
    beq $v0, $zero, .L801B9768
     lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    sll $v0, $a0, 12
    mult $v0, $v1
    ori $a1, $zero, 0x1FF
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 1
    jal EaseKnightsShare
     subu $a0, $a0, $v0
    lh $v1, 0x1C($s0)
    j .L801B97A8
     mult $v1, $v0
.L801B9768:
    addiu $a0, $a0, -0x5
    slti $v0, $a0, 0x5
    beq $v0, $zero, .L801B97B4
     ori $v1, $v1, 0x6667
    sll $v0, $a0, 12
    mult $v0, $v1
    addiu $a1, $zero, -0x1FF
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 1
    jal EaseKnightsShare
     subu $a0, $a0, $v0
    lh $a0, 0x1C($s0)
    ori $v1, $zero, 0x1000
    subu $v1, $v1, $v0
    mult $a0, $v1
.L801B97A8:
    mflo $v0
    j .L801B97C0
     sra $v0, $v0, 12
.L801B97B4:
    addiu $v0, $zero, -0x1
    j .L801B9820
     sh $v0, 0x0($s0)
.L801B97C0:
    addiu $a0, $s0, 0x4
    sll $a1, $v0, 16
    sra $a1, $a1, 16
    jal SetKnightsSpriteMatrix
     addiu $a2, $zero, -0x1F4
    lui $a0, %hi(meteor_flash_request)
    addiu $a0, $a0, %lo(meteor_flash_request)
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
    bne $v1, $zero, .L801B9820
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B9820:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_knights 801B9834 RunKnight9Attack
# WHAT IT DOES: Runs the ninth knight's magic.
# HOW: The meteors start in the first frame. From frame 30 to 39 a flash is due in every second frame at a random place on the
#      ground, but the task ends after frame 35. The hit is told in frame 30.
# Entry: nothing; the running task holds the end of the staff. Exit: nothing.
.section .text.RunKnight9Attack, "ax", @progbits
.globl RunKnight9Attack
RunKnight9Attack:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x30
    sw $s0, 0x18($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B9A80
     addu $s2, $v0, $s0
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B9938
     nop
    lui $a0, %hi(SendKnight9Meteors)
    addiu $a0, $a0, %lo(SendKnight9Meteors)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s0, $v0, $s0
    lh $v0, 0x4($s2)
    lui $a3, 0x8888
    sll $v0, $v0, 1
    sh $v0, 0x4($s0)
    lh $a2, 0x4($s0)
    ori $a3, $a3, 0x8889
    subu $a2, $zero, $a2
    mult $a2, $a3
    lh $v0, 0x6($s2)
    nop
    sll $v0, $v0, 1
    sh $v0, 0x6($s0)
    lh $a1, 0x6($s0)
    mfhi $v1
    subu $a1, $zero, $a1
    mult $a1, $a3
    lh $v0, 0x8($s2)
    nop
    sll $v0, $v0, 1
    sh $v0, 0x8($s0)
    lh $a0, 0x8($s0)
    mfhi $v0
    subu $a0, $zero, $a0
    mult $a0, $a3
    addu $v1, $v1, $a2
    sra $v1, $v1, 4
    sra $a2, $a2, 31
    subu $v1, $v1, $a2
    sh $v1, 0xC($s0)
    addu $v0, $v0, $a1
    sra $v0, $v0, 4
    sra $a1, $a1, 31
    subu $v0, $v0, $a1
    sh $v0, 0xE($s0)
    mfhi $v0
    addu $v0, $v0, $a0
    sra $v0, $v0, 4
    sra $a0, $a0, 31
    subu $v0, $v0, $a0
    sh $v0, 0x10($s0)
.L801B9938:
    lhu $v1, 0x2($s2)
    nop
    addiu $v0, $v1, -0x1E
    sltiu $v0, $v0, 0xA
    beq $v0, $zero, .L801B9A44
     sll $v0, $v1, 16
    sra $v0, $v0, 9
    addiu $v0, $v0, -0xF00
    andi $v0, $v0, 0xFF
    beq $v0, $zero, .L801B9A44
     addiu $s1, $v0, 0x80
    lui $s3, 0x576
    ori $s3, $s3, 0x19F1
.L801B996C:
    lui $a0, %hi(RunKnight9Flash)
    addiu $a0, $a0, %lo(RunKnight9Flash)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s0, $v0, $v1
    mult $v0, $s3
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
    jal func_80042BE0
     sh $v0, 0x4($s0)
    mult $v0, $s3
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
    jal func_80042BE0
     sh $v0, 0x8($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B9A24
     addiu $s1, $s1, -0x100
    addiu $v0, $v1, 0x7FF
.L801B9A24:
    sra $v0, $v0, 11
    sll $v0, $v0, 11
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x800
    sh $v0, 0x1C($s0)
    slti $v0, $s1, 0x100
    beq $v0, $zero, .L801B996C
     nop
.L801B9A44:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x1E
    bne $v1, $v0, .L801B9A64
     ori $v0, $zero, 0x23
    jal ShowKnightDamage
     nop
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x23
.L801B9A64:
    bne $v1, $v0, .L801B9A70
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B9A70:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B9A80:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_knights 801B9AA0 RunKnight9
# WHAT IT DOES: Moves the ninth knight: it comes round far off, casts its magic, and goes away.
# HOW: For forty frames it grows and gets its colours on part of a flat circle, for forty it stands, and for 15 it moves away.
#      Behind the circle's middle it hangs upside down. The magic starts in frame 71.
# Entry: nothing; the running task holds the knight. Exit: the knight's place, turn, size and bones.
.section .text.RunKnight9, "ax", @progbits
.globl RunKnight9
RunKnight9:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
    lh $v0, 0x2($s4)
    lw $s1, 0x14($s4)
    beq $v0, $zero, .L801B9AF4
     addu $a0, $s1, $zero
    jal DrawKnight
     addu $a0, $s1, $zero
    j .L801B9B18
     nop
.L801B9AF4:
    lui $a2, %hi(knight9_trail_a)
    addiu $a2, $a2, %lo(knight9_trail_a)
    jal StartKnightTrail
     ori $a1, $zero, 0x5F
    addu $a0, $s1, $zero
    lui $a2, %hi(knight9_trail_b)
    addiu $a2, $a2, %lo(knight9_trail_b)
    jal StartKnightTrail
     ori $a1, $zero, 0x5F
.L801B9B18:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B9DCC
     nop
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x47
    bne $v1, $v0, .L801B9B64
     nop
    lui $a0, %hi(RunKnight9Attack)
    addiu $a0, $a0, %lo(RunKnight9Attack)
    jal StartEffectTask
     nop
    addiu $a0, $s1, 0x658
    sll $v0, $v0, 5
    lui $a1, %hi(D_80162D78)
    addiu $a1, $a1, %lo(D_80162D78)
    jal GetKnightPartPlace
     addu $a1, $v0, $a1
.L801B9B64:
    lh $a0, 0x2($s4)
    nop
    slti $v0, $a0, 0x28
    beq $v0, $zero, .L801B9C34
     nop
    bne $a0, $zero, .L801B9B98
     sll $v1, $a0, 12
    ori $v0, $zero, 0x1
    sh $v0, 0xBA8($s1)
    ori $v0, $zero, 0x4E20
    sh $zero, 0x24($s1)
    sh $zero, 0x26($s1)
    sh $v0, 0x28($s1)
.L801B9B98:
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    mult $v1, $v0
    addiu $a1, $zero, -0x3D0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 4
    subu $s0, $v0, $v1
    jal EaseKnightsShare
     addu $a0, $s0, $zero
    addu $a0, $v0, $zero
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 7
    sra $v0, $v0, 12
    addiu $s3, $v0, 0x300
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    sra $v0, $v0, 12
    addiu $s2, $v0, 0x1388
    addu $a0, $s0, $zero
    jal EaseKnightsShare
     addiu $a1, $zero, -0x1FF
    addu $a0, $v0, $zero
    sll $v0, $a0, 9
    subu $v0, $v0, $a0
    sll $v0, $v0, 3
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x8
    sh $v0, 0xBA6($s1)
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $a0
    j .L801B9CCC
     sh $v0, 0xBAA($s1)
.L801B9C34:
    addiu $a0, $a0, -0x28
    slti $v0, $a0, 0x28
    beq $v0, $zero, .L801B9C60
     nop
    bne $a0, $zero, .L801B9C58
     ori $s3, $zero, 0x680
    ori $v0, $zero, 0x1000
    sh $v0, 0xBA6($s1)
    sh $zero, 0xBAA($s1)
.L801B9C58:
    j .L801B9CCC
     ori $s2, $zero, 0x2EE0
.L801B9C60:
    addiu $a0, $a0, -0x28
    slti $v0, $a0, 0xF
    beq $v0, $zero, .L801B9CC0
     lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    sll $v0, $a0, 12
    mult $v0, $v1
    ori $a1, $zero, 0x2FF
    ori $s3, $zero, 0x680
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 3
    sra $v0, $v0, 31
    jal EaseKnightsShare
     subu $a0, $a0, $v0
    addu $a0, $v0, $zero
    sll $v0, $a0, 5
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    sra $v0, $v0, 12
    j .L801B9CCC
     addiu $s2, $v0, 0x2EE0
.L801B9CC0:
    addiu $v0, $zero, -0x1
    j .L801B9DCC
     sh $v0, 0x0($s4)
.L801B9CCC:
    lui $a1, %hi(knight9_work)
    lw $a1, %lo(knight9_work)($a1)
    lui $a0, %hi(knight9_circle_turn)
    addiu $a0, $a0, %lo(knight9_circle_turn)
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x18
    jal rcos
     addu $a0, $s3, $zero
    mult $v0, $s2
    addu $a0, $s3, $zero
    lui $v1, %hi(knight9_work)
    lw $v1, %lo(knight9_work)($v1)
    mflo $v0
    sra $v0, $v0, 12
    jal rsin
     sh $v0, 0x0($v1)
    mult $v0, $s2
    lui $v1, %hi(knight9_work)
    lw $v1, %lo(knight9_work)($v1)
    ori $v0, $zero, 0x1000
    addiu $a0, $v1, 0x18
    addiu $a1, $v1, 0x8
    sw $v0, 0x10($v1)
    sw $v0, 0x8($v1)
    ori $v0, $zero, 0x800
    sh $zero, 0x4($v1)
    sw $v0, 0xC($v1)
    mflo $v0
    sra $v0, $v0, 12
    jal ScaleMatrix
     sh $v0, 0x2($v1)
    lui $a1, %hi(knight9_work)
    lw $a1, %lo(knight9_work)($a1)
    nop
    addiu $a0, $a1, 0x18
    jal ApplyMatrixSV
     addu $a2, $a1, $zero
    lui $v1, %hi(knight9_work)
    lw $v1, %lo(knight9_work)($v1)
    nop
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x2C($s1)
    lhu $v0, 0x2($v1)
    nop
    sh $v0, 0x2E($s1)
    lhu $v0, 0x4($v1)
    nop
    addiu $v0, $v0, 0x4E20
    sh $v0, 0x30($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x4E21
    bne $v0, $zero, .L801B9DB0
     ori $v0, $zero, 0x800
    j .L801B9DB4
     sh $v0, 0xA6C($s1)
.L801B9DB0:
    sh $zero, 0xA6C($s1)
.L801B9DB4:
    jal AdvanceKnight
     addu $a0, $s1, $zero
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B9DCC:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
