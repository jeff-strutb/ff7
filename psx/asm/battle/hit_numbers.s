# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800C2928 HitNumberTask
# WHAT IT DOES: Task: shows the number of a hit over a unit for ten pictures.
# HOW: It starts at the middle part of the unit and stays there on the stage. Each picture projects that place, lifts it
#      by the table of the jump and keeps it inside the screen.
# Entry: nothing. Exit: nothing.
.section .text.HitNumberTask, "ax", @progbits
.globl HitNumberTask
HitNumberTask:
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    addiu $sp, $sp, -0x28
    sw $s2, 0x20($sp)
    lui $s2, %hi(drawTasks)
    addiu $s2, $s2, %lo(drawTasks)
    sw $ra, 0x24($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    lui $at, %hi(D_801621F2)
    addiu $at, $at, %lo(D_801621F2)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    nop
    beq $v1, $zero, .L800C2980
     addu $s1, $v0, $s2
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800C2A70
     nop
    j .L800C2C00
     nop
.L800C2980:
    ori $v0, $zero, 0x1
    sh $v0, 0x2($s1)
    ori $v0, $zero, 0xB
    lw $a0, 0x10($s1)
    lw $a1, 0x10($s1)
    lui $s0, %hi(D_80151240)
    addiu $s0, $s0, %lo(D_80151240)
    sh $v0, 0x4($s1)
    sh $zero, 0xC($s1)
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    sll $a2, $a0, 3
    subu $a2, $a2, $a0
    sll $a2, $a2, 2
    addu $a2, $a2, $a0
    sll $a2, $a2, 2
    addu $a2, $a2, $s0
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    nop
    lui $at, %hi(D_1F800000)
    sw $a1, %lo(D_1F800000)($at)
    jal GetActorBonePosition
     addiu $a2, $a2, 0x28
    lw $v1, 0x10($s1)
    addiu $s0, $s0, -0x40
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $s0, $v0, $s0
    sh $zero, 0x64($s0)
    sh $zero, 0x62($s0)
    lui $at, %hi(D_80151260)
    addiu $at, $at, %lo(D_80151260)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lw $v1, 0x10($s1)
    nop
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(stagePartMatrices)
    addiu $v1, $v1, %lo(stagePartMatrices)
    lui $at, %hi(D_80151270)
    addiu $at, $at, %lo(D_80151270)
    addu $at, $at, $v0
    sw $v1, 0x0($at)
    j .L800C2C00
     nop
.L800C2A70:
    lh $v0, 0x4($s1)
    nop
    bne $v0, $zero, .L800C2A88
     addiu $v0, $zero, -0x1
    j .L800C2C00
     sh $v0, 0x0($s1)
.L800C2A88:
    lw $v0, 0x10($s1)
    lui $s0, %hi(D_80151240)
    addiu $s0, $s0, %lo(D_80151240)
    sll $a1, $v0, 3
    subu $a1, $a1, $v0
    sll $a1, $a1, 2
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    addu $a1, $a1, $s0
    jal RotMatrixYXZ
     addiu $a0, $a1, 0x20
    lw $v0, 0x10($s1)
    nop
    sll $a0, $v0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    jal ApplyChildMatrix
     addu $a0, $a0, $s0
    lui $a0, %hi(no_offset)
    addiu $a0, $a0, %lo(no_offset)
    lui $a1, 0x1F80
    ori $a1, $a1, 0x4
    lui $a2, 0x1F80
    ori $a2, $a2, 0x8
    lui $a3, 0x1F80
    jal RotTransPers
     ori $a3, $a3, 0xC
    lui $a0, 0x1F80
    ori $a0, $a0, 0x4
    lhu $v1, 0x0($a0)
    nop
    sh $v1, 0x6($s1)
    lh $v1, 0x2($a0)
    lh $a0, 0xC($s1)
    lui $at, %hi(D_1F800010)
    sw $v0, %lo(D_1F800010)($at)
    lh $v0, 0x6($s1)
    sh $v1, 0xA($s1)
    lui $at, %hi(hitNumberBounces)
    addiu $at, $at, %lo(hitNumberBounces)
    addu $at, $at, $a0
    lbu $a0, 0x0($at)
    slti $v0, $v0, 0x18
    subu $v1, $v1, $a0
    beq $v0, $zero, .L800C2B50
     sh $v1, 0x8($s1)
    ori $v0, $zero, 0x18
    sh $v0, 0x6($s1)
.L800C2B50:
    lh $v0, 0x6($s1)
    nop
    slti $v0, $v0, 0x129
    bne $v0, $zero, .L800C2B68
     ori $v0, $zero, 0x128
    sh $v0, 0x6($s1)
.L800C2B68:
    lh $v0, 0x8($s1)
    nop
    slti $v0, $v0, 0x10
    beq $v0, $zero, .L800C2B80
     ori $v0, $zero, 0x10
    sh $v0, 0x8($s1)
.L800C2B80:
    lh $v0, 0x8($s1)
    nop
    slti $v0, $v0, 0x97
    bne $v0, $zero, .L800C2B98
     ori $v0, $zero, 0x96
    sh $v0, 0x8($s1)
.L800C2B98:
    lh $a0, 0x6($s1)
    lh $a1, 0x8($s1)
    lhu $v0, 0xC($s1)
    lh $a2, 0xE($s1)
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0xC($s1)
    lui $at, %hi(hitNumberBounces)
    addiu $at, $at, %lo(hitNumberBounces)
    addu $at, $at, $v0
    lbu $a3, 0x0($at)
    lh $v0, 0x14($s1)
    jal DrawHitNumber
     sw $v0, 0x10($sp)
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    nop
    sll $v0, $v0, 5
    lui $at, %hi(D_801621F4)
    addiu $at, $at, %lo(D_801621F4)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    addu $v0, $v0, $s2
    addiu $v1, $v1, -0x1
    sh $v1, 0x4($v0)
.L800C2C00:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800C2C1C DrawHitNumber
# WHAT IT DOES: Draws the number of a hit, or one of three words in its place.
# HOW: The digits go from right to left, 9 pixels each, with the middle at the task's place. The third word has two
#      pieces, and then the case goes on and draws the number as well.
# Entry: the place, which is taken from the task instead, the number, the jump, which is not used, the kind. Exit: nothing.
.section .text.DrawHitNumber, "ax", @progbits
.globl DrawHitNumber
DrawHitNumber:
    addiu $sp, $sp, -0x40
    sll $a2, $a2, 16
    sw $s1, 0x2C($sp)
    sra $s1, $a2, 16
    addu $a0, $s1, $zero
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $a1, %hi(hitNumberDigits)
    addiu $a1, $a1, %lo(hitNumberDigits)
    sw $s0, 0x28($sp)
    lw $s0, 0x50($sp)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x3C($sp)
    sw $s4, 0x38($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
    sll $v0, $v0, 5
    jal GetHitNumberDigits
     addu $s2, $v0, $v1
    andi $v0, $v0, 0xFF
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    addiu $v0, $zero, -0x2
    beq $s1, $v0, .L800C2CEC
     addu $s3, $s0, $zero
    slti $v0, $s1, -0x1
    beq $v0, $zero, .L800C2CA0
     addiu $v0, $zero, -0x3
    beq $s1, $v0, .L800C2D48
     ori $a3, $zero, 0x20
    j .L800C2DE4
     lui $s0, 0x1F80
.L800C2CA0:
    addiu $v0, $zero, -0x1
    bne $s1, $v0, .L800C2DE0
     ori $a3, $zero, 0x80
    lhu $a1, 0x6($s2)
    lh $a2, 0x8($s2)
    ori $v0, $zero, 0x88
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x18
    sw $v0, 0x14($sp)
    ori $v0, $zero, 0xB
    sw $v0, 0x18($sp)
    sll $v0, $s0, 16
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    sra $v0, $v0, 16
    sw $v0, 0x1C($sp)
    addiu $a0, $a0, 0x4084
    j .L800C2D2C
     addiu $a1, $a1, -0xC
.L800C2CEC:
    ori $a3, $zero, 0x20
    lhu $a1, 0x6($s2)
    lh $a2, 0x8($s2)
    ori $v0, $zero, 0xE0
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x20
    sw $v0, 0x14($sp)
    ori $v0, $zero, 0xA
    sw $v0, 0x18($sp)
    sll $v0, $s0, 16
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    sra $v0, $v0, 16
    sw $v0, 0x1C($sp)
    addiu $a0, $a0, 0x4084
    addiu $a1, $a1, -0x10
.L800C2D2C:
    sll $a1, $a1, 16
    jal DrawBattleTexturePiece
     sra $a1, $a1, 16
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    j .L800C2EFC
     nop
.L800C2D48:
    lhu $a1, 0x6($s2)
    lh $a2, 0x8($s2)
    ori $v0, $zero, 0xEA
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x20
    ori $s1, $zero, 0xA
    sll $s0, $s0, 16
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    sra $s0, $s0, 16
    sw $v0, 0x14($sp)
    sw $s1, 0x18($sp)
    sw $s0, 0x1C($sp)
    addiu $a0, $a0, 0x4084
    addiu $a1, $a1, -0x18
    sll $a1, $a1, 16
    jal DrawBattleTexturePiece
     sra $a1, $a1, 16
    lhu $a1, 0x6($s2)
    lh $a2, 0x8($s2)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    ori $a3, $zero, 0x20
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    ori $v0, $zero, 0xF4
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x12
    sw $v0, 0x14($sp)
    sw $s1, 0x18($sp)
    sw $s0, 0x1C($sp)
    addiu $a0, $a0, 0x4084
    addiu $a1, $a1, 0x8
    sll $a1, $a1, 16
    jal DrawBattleTexturePiece
     sra $a1, $a1, 16
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L800C2DE0:
    lui $s0, 0x1F80
.L800C2DE4:
    ori $s0, $s0, 0x8
    lw $v0, 0x0($s0)
    nop
    sll $s1, $v0, 2
    andi $v0, $s3, 0x4
    beq $v0, $zero, .L800C2E60
     ori $a3, $zero, 0x80
    lhu $a1, 0x6($s2)
    lhu $a2, 0x8($s2)
    ori $v0, $zero, 0x93
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0xF
    sw $v0, 0x14($sp)
    ori $v0, $zero, 0x5
    sw $v0, 0x18($sp)
    sll $v0, $s3, 16
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    sra $v0, $v0, 16
    sw $v0, 0x1C($sp)
    addiu $a0, $a0, 0x4084
    addu $a1, $a1, $s1
    addiu $a1, $a1, 0x1
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    addiu $a2, $a2, 0x6
    sll $a2, $a2, 16
    jal DrawBattleTexturePiece
     sra $a2, $a2, 16
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L800C2E60:
    lw $v0, 0x0($s0)
    nop
    blez $v0, .L800C2EFC
     addu $s0, $zero, $zero
    lui $s4, %hi(hitNumberDigits)
    addiu $s4, $s4, %lo(hitNumberDigits)
    sll $v0, $s3, 16
    sra $s3, $v0, 16
    addiu $v1, $s1, -0x8
.L800C2E84:
    addiu $s1, $s1, -0x9
    ori $v0, $zero, 0x3
    subu $v0, $v0, $s0
    sll $v0, $v0, 1
    addu $v0, $v0, $s4
    lhu $a1, 0x6($s2)
    lh $a2, 0x8($s2)
    lh $a3, 0x0($v0)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    ori $v0, $zero, 0x88
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x8
    sw $v0, 0x14($sp)
    ori $v0, $zero, 0xB
    sw $v0, 0x18($sp)
    sw $s3, 0x1C($sp)
    addiu $a0, $a0, 0x4084
    addu $a1, $a1, $v1
    sll $a1, $a1, 16
    jal DrawBattleTexturePiece
     sra $a1, $a1, 16
    lui $v1, %hi(D_1F800008)
    lw $v1, %lo(D_1F800008)($v1)
    addiu $s0, $s0, 0x1
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    slt $v1, $s0, $v1
    bne $v1, $zero, .L800C2E84
     addiu $v1, $s1, -0x8
.L800C2EFC:
    lw $ra, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine battle 800C2F20 GetHitNumberDigits
# WHAT IT DOES: Takes a number apart into the places of its digits in the texture.
# HOW: From the last digit to the first, 8 pixels each. Then the zeros in front are taken out.
# Entry: the number, four digits. Exit: how many digits are left, 1 at least.
.section .text.GetHitNumberDigits, "ax", @progbits
.globl GetHitNumberDigits
GetHitNumberDigits:
    addu $t0, $a1, $zero
    addu $a3, $a0, $zero
    addu $a2, $zero, $zero
    ori $t2, $zero, 0x3
    lui $t1, 0x6666
    ori $t1, $t1, 0x6667
.L800C2F38:
    sll $v0, $a3, 16
    sra $a0, $v0, 16
    mult $a0, $t1
    subu $a1, $t2, $a2
    addiu $a2, $a2, 0x1
    sra $v0, $v0, 31
    sll $a1, $a1, 1
    addu $a1, $a1, $t0
    mfhi $v1
    sra $v1, $v1, 2
    subu $v1, $v1, $v0
    addu $a3, $v1, $zero
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    addiu $a0, $a0, 0x98
    slti $v0, $a2, 0x4
    bne $v0, $zero, .L800C2F38
     sh $a0, 0x0($a1)
    addu $a2, $zero, $zero
    ori $v1, $zero, 0x98
    ori $a0, $zero, 0x4
    addu $a1, $t0, $zero
.L800C2F9C:
    lh $v0, 0x0($a1)
    nop
    beq $v0, $v1, .L800C2FB4
     subu $v0, $a0, $a2
    j .L800C2FCC
     andi $v0, $v0, 0xFF
.L800C2FB4:
    sh $zero, 0x0($a1)
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0x3
    bne $v0, $zero, .L800C2F9C
     addiu $a1, $a1, 0x2
    ori $v0, $zero, 0x1
.L800C2FCC:
    jr $ra
     nop
