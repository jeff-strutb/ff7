# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine submar 800A44A4 DrawEnemySubs
# WHAT IT DOES: Draws the enemies that can be seen.
# HOW: Those are the sinking ones, and the living ones in range whose alarm is on.
# Entry: the enemies. Exit: the packets of their models; the camera's matrix is set again.
.section .text.DrawEnemySubs, "ax", @progbits
.globl DrawEnemySubs
DrawEnemySubs:
    addiu $sp, $sp, -0x28
    sw $s1, 0x14($sp)
    lui $s1, %hi(enemy_subs)
    addiu $s1, $s1, %lo(enemy_subs)
    sw $s3, 0x1C($sp)
    lui $s3, %hi(sub_model_place)
    addiu $s3, $s3, %lo(sub_model_place)
    sw $s2, 0x18($sp)
    lui $s2, %hi(sub_model_turn)
    addiu $s2, $s2, %lo(sub_model_turn)
    sw $s0, 0x10($sp)
    addiu $s0, $s1, 0x54
    lui $v0, %hi(sub_draw_buffer)
    lh $v0, %lo(sub_draw_buffer)($v0)
    lui $a0, %hi(enemy_model_packets)
    addiu $a0, $a0, %lo(enemy_model_packets)
    sw $ra, 0x20($sp)
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 7
    addu $a0, $v1, $a0
.L800A4508:
    lw $a1, -0x20($s0)
    nop
    andi $v0, $a1, 0x20
    bne $v0, $zero, .L800A4540
     andi $v0, $a1, 0x3
    beq $v0, $zero, .L800A45A4
     andi $v0, $a1, 0x10
    beq $v0, $zero, .L800A45A4
     nop
    lw $v0, -0x1C($s0)
    nop
    andi $v0, $v0, 0xF00
    beq $v0, $zero, .L800A45A4
     nop
.L800A4540:
    lw $v0, 0x0($s1)
    nop
    sra $v0, $v0, 12
    sh $v0, 0x0($s3)
    lw $v0, -0x50($s0)
    nop
    sra $v0, $v0, 12
    sh $v0, 0x2($s3)
    lw $v0, -0x4C($s0)
    nop
    sra $v0, $v0, 12
    sh $v0, 0x4($s3)
    lhu $v0, -0x38($s0)
    nop
    sh $v0, 0x0($s2)
    lhu $v0, -0x36($s0)
    nop
    sh $v0, 0x2($s2)
    lhu $v0, -0x34($s0)
    nop
    sh $v0, 0x4($s2)
    lw $a1, 0x0($s0)
    jal SubModelDraw
     nop
    addu $a0, $v0, $zero
.L800A45A4:
    addiu $s1, $s1, 0x74
    lui $v0, %hi(sea_map)
    addiu $v0, $v0, %lo(sea_map)
    sltu $v0, $s1, $v0
    bne $v0, $zero, .L800A4508
     addiu $s0, $s0, 0x74
    lui $v0, %hi(sub_camera_matrix)
    addiu $v0, $v0, %lo(sub_camera_matrix)
    lw $t4, 0x0($v0)
    lw $t5, 0x4($v0)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($v0)
    lw $t5, 0xC($v0)
    lw $t6, 0x10($v0)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($v0)
    lw $t5, 0x18($v0)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($v0)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine submar 800A4624 DrawEnemyDepthLines
# WHAT IT DOES: Draws a line from the ground up to each enemy.
# HOW: In pieces of 64, each of a colour that follows from its height. The alarm chooses between a strong or weak
#      yellow and a green; one behind the player is blue. All pieces but the last are two dots wide at their end.
# Entry: the camera's matrix is set. Exit: the packets in the order table.
.section .text.DrawEnemyDepthLines, "ax", @progbits
.globl DrawEnemyDepthLines
DrawEnemyDepthLines:
    lui $t3, %hi(enemy_subs)
    addiu $t3, $t3, %lo(enemy_subs)
    addiu $t1, $t3, 0x38
    lui $v1, %hi(sub_draw_buffer)
    lh $v1, %lo(sub_draw_buffer)($v1)
    lui $a0, %hi(sub_order_tables)
    addiu $a0, $a0, %lo(sub_order_tables)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 11
    addu $t4, $v0, $a0
    lui $a0, %hi(enemy_line_packets)
    addiu $a0, $a0, %lo(enemy_line_packets)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    addu $a2, $v0, $a0
.L800A4670:
    lw $v1, -0x4($t1)
    nop
    andi $v0, $v1, 0x3
    beq $v0, $zero, .L800A48F4
     andi $v0, $v1, 0x10
    beq $v0, $zero, .L800A48F4
     nop
    lw $v0, 0x0($t1)
    nop
    andi $v0, $v0, 0xF00
    beq $v0, $zero, .L800A48F4
     nop
    lw $v1, -0x30($t1)
    lw $v0, 0x38($t1)
    lw $a0, -0x34($t1)
    srl $v1, $v1, 12
    sll $v0, $v0, 4
    sra $t0, $a0, 12
    lui $at, %hi(D_800B5F5A)
    addiu $at, $at, %lo(D_800B5F5A)
    addu $at, $at, $v0
    lhu $a1, 0x0($at)
    mtc2 $v1, $1
    mtc2 $v1, $3
    mtc2 $v1, $5
    lw $v0, 0x0($t3)
    nop
    sra $v1, $v0, 12
    sltu $v0, $t0, $a1
    beq $v0, $zero, .L800A48F4
     sll $v0, $a1, 16
    andi $t2, $v1, 0xFFFF
    addiu $a3, $a2, 0x10
.L800A46F4:
    or $v0, $v0, $t2
    mtc2 $v0, $0
    addiu $a1, $a1, -0x40
    sltu $v0, $t0, $a1
    bne $v0, $zero, .L800A4714
     sll $v0, $a1, 16
    addu $a1, $t0, $zero
    sll $v0, $a1, 16
.L800A4714:
    or $v0, $v0, $t2
    mtc2 $v0, $2
    mtc2 $v0, $4
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    srl $v0, $a1, 2
    lw $v1, 0xC($t1)
    nop
    bgtz $v1, .L800A4754
     andi $a0, $v0, 0xFF
    srl $v0, $a0, 1
    srl $v1, $a0, 2
    addu $v0, $v0, $v1
    j .L800A47B8
     sll $a0, $v0, 16
.L800A4754:
    lw $v1, 0x0($t1)
    ori $v0, $zero, 0x200
    beq $v1, $v0, .L800A47A4
     sltiu $v0, $v1, 0x201
    beq $v0, $zero, .L800A477C
     ori $v0, $zero, 0x100
    beq $v1, $v0, .L800A47B4
     srl $v0, $a0, 1
    j .L800A47B8
     nop
.L800A477C:
    ori $v0, $zero, 0x400
    beq $v1, $v0, .L800A479C
     ori $v0, $zero, 0x800
    bne $v1, $v0, .L800A47B8
     srl $v1, $a0, 1
    srl $v0, $a0, 2
    j .L800A47B8
     addu $a0, $v1, $v0
.L800A479C:
    j .L800A47A8
     srl $v0, $a0, 1
.L800A47A4:
    srl $v0, $a0, 2
.L800A47A8:
    sll $v1, $v0, 8
    j .L800A47B8
     or $a0, $v0, $v1
.L800A47B4:
    sll $a0, $v0, 8
.L800A47B8:
    beq $a1, $t0, .L800A47D8
     lui $v0, 0x4A00
    or $a0, $a0, $v0
    sw $a0, -0xC($a3)
    lui $a0, 0x5555
    ori $a0, $a0, 0x5555
    j .L800A47E4
     sw $a0, 0x4($a3)
.L800A47D8:
    lui $v0, 0x4200
    or $a0, $a0, $v0
    sw $a0, -0xC($a3)
.L800A47E4:
    .word 0x4842F800         # cfc2 $v0, $31
    nop
    bltz $v0, .L800A48E8
     nop
    beq $a1, $t0, .L800A4884
     nop
    swc2 $12, 0x8($a2)
    mfc2 $v1, $13
    nop
    srl $v0, $v1, 16
    sll $v0, $v0, 16
    sw $v1, -0x4($a3)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    addiu $v1, $v1, 0x2
    andi $v1, $v1, 0xFFFF
    or $v1, $v0, $v1
    sw $v1, 0x0($a3)
    mfc2 $v1, $17
    mfc2 $a0, $18
    nop
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800A484C
     sra $a0, $a0, 2
    addu $a0, $v1, $zero
    sra $a0, $a0, 2
.L800A484C:
    slti $v0, $a0, 0x600
    beq $v0, $zero, .L800A48F4
     sll $a0, $a0, 2
    addu $a0, $t4, $a0
    addiu $a3, $a3, 0x18
    lw $v0, 0x0($a0)
    lui $v1, 0x500
    sll $v0, $v0, 8
    srl $v0, $v0, 8
    or $v0, $v0, $v1
    sw $v0, 0x0($a2)
    sll $v0, $a2, 8
    j .L800A48E0
     addiu $a2, $a2, 0x18
.L800A4884:
    swc2 $12, 0x8($a2)
    swc2 $13, 0xC($a2)
    mfc2 $v1, $17
    mfc2 $a0, $18
    nop
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800A48AC
     sra $a0, $a0, 2
    addu $a0, $v1, $zero
    sra $a0, $a0, 2
.L800A48AC:
    slti $v0, $a0, 0x600
    beq $v0, $zero, .L800A48F4
     sll $a0, $a0, 2
    addu $a0, $t4, $a0
    addiu $a3, $a3, 0x10
    lw $v0, 0x0($a0)
    lui $v1, 0x300
    sll $v0, $v0, 8
    srl $v0, $v0, 8
    or $v0, $v0, $v1
    sw $v0, 0x0($a2)
    sll $v0, $a2, 8
    addiu $a2, $a2, 0x10
.L800A48E0:
    srl $v0, $v0, 8
    sw $v0, 0x0($a0)
.L800A48E8:
    sltu $v0, $t0, $a1
    bne $v0, $zero, .L800A46F4
     sll $v0, $a1, 16
.L800A48F4:
    addiu $t3, $t3, 0x74
    lui $v0, %hi(sea_map)
    addiu $v0, $v0, %lo(sea_map)
    sltu $v0, $t3, $v0
    bne $v0, $zero, .L800A4670
     addiu $t1, $t1, 0x74
    jr $ra
     nop

# @routine submar 800A4914 DrawEnemyFrames
# WHAT IT DOES: Draws a square frame around every enemy whose alarm is on.
# HOW: Two lines of three points make the square. The nearer the enemy, the larger it is, by a table of eight sizes.
#      The alarm chooses the colour, and an enemy behind the player gets blue. The lines hang in a list of their own.
# Entry: the camera's matrix is set. Exit: the list enemy_frame_packets.
.section .text.DrawEnemyFrames, "ax", @progbits
.globl DrawEnemyFrames
DrawEnemyFrames:
    lui $t4, %hi(enemy_subs)
    addiu $t4, $t4, %lo(enemy_subs)
    lui $t5, 0x5555
    ori $t5, $t5, 0x5555
    lui $t6, 0x500
    addiu $t3, $t4, 0x40
    lui $v0, %hi(sub_draw_buffer)
    lh $v0, %lo(sub_draw_buffer)($v0)
    lui $a0, %hi(enemy_frame_packets)
    addiu $a0, $a0, %lo(enemy_frame_packets)
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    addu $t2, $v1, $a0
    addu $t1, $t2, $zero
.L800A4950:
    lw $a0, -0x8($t3)
    nop
    beq $a0, $zero, .L800A4B20
     nop
    lw $v1, 0x0($t4)
    lw $v0, -0x3C($t3)
    sra $v1, $v1, 12
    andi $v1, $v1, 0xFFFF
    sra $v0, $v0, 12
    sll $v0, $v0, 16
    or $v1, $v1, $v0
    mtc2 $v1, $0
    lw $v0, -0x38($t3)
    nop
    sra $v0, $v0, 12
    andi $v1, $v0, 0xFFFF
    mtc2 $v1, $1
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    nop
    ori $v0, $zero, 0x200
    beq $a0, $v0, .L800A49EC
     sltiu $v0, $a0, 0x201
    beq $v0, $zero, .L800A49C8
     ori $v0, $zero, 0x100
    beq $a0, $v0, .L800A49F4
     nop
    j .L800A49F8
     nop
.L800A49C8:
    ori $v0, $zero, 0x400
    beq $a0, $v0, .L800A49E4
     ori $v0, $zero, 0x800
    bne $a0, $v0, .L800A49F8
     nop
    j .L800A49F8
     ori $v1, $zero, 0xC0
.L800A49E4:
    j .L800A49F8
     ori $v1, $zero, 0x8080
.L800A49EC:
    j .L800A49F8
     ori $v1, $zero, 0x4040
.L800A49F4:
    ori $v1, $zero, 0x8000
.L800A49F8:
    lw $v0, 0x4($t3)
    nop
    bgtz $v0, .L800A4A0C
     lui $v0, 0x4A00
    lui $v1, 0xC0
.L800A4A0C:
    or $v1, $v1, $v0
    sw $v1, 0x4($t1)
    sw $v1, 0x1C($t1)
    sw $t5, 0x14($t1)
    sw $t5, 0x2C($t1)
    .word 0x4842F800         # cfc2 $v0, $31
    nop
    bltz $v0, .L800A4B20
     nop
    mfc2 $v1, $14
    nop
    lw $a1, 0x0($t3)
    sll $v0, $v1, 16
    sra $a2, $v0, 16
    bgez $a1, .L800A4A50
     sra $v1, $v1, 16
    addiu $a1, $a1, 0x3F
.L800A4A50:
    sra $v0, $a1, 6
    addu $t0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L800A4A74
     sll $v0, $t0, 16
    ori $t0, $zero, 0x7
    sll $v0, $t0, 16
.L800A4A74:
    bgez $v0, .L800A4A84
     sll $v0, $t0, 16
    addu $t0, $zero, $zero
    sll $v0, $t0, 16
.L800A4A84:
    sra $v0, $v0, 15
    lui $at, %hi(enemy_frame_sizes)
    addiu $at, $at, %lo(enemy_frame_sizes)
    addu $at, $at, $v0
    lhu $t0, 0x0($at)
    sll $v0, $t1, 8
    sw $t6, 0x0($t1)
    subu $a3, $a2, $t0
    subu $a1, $v1, $t0
    addu $a2, $a2, $t0
    addu $a0, $v1, $t0
    sh $a3, 0x8($t1)
    sh $a1, 0xA($t1)
    sh $a1, 0xE($t1)
    sh $a2, 0xC($t1)
    sh $a2, 0x10($t1)
    sh $a0, 0x12($t1)
    lbu $v1, 0x3($t2)
    srl $v0, $v0, 8
    sll $v1, $v1, 24
    or $v1, $v1, $v0
    sw $v1, 0x0($t2)
    addu $t2, $t1, $zero
    addiu $t1, $t2, 0x18
    sll $v0, $t1, 8
    lbu $v1, 0x3($t2)
    srl $v0, $v0, 8
    sh $a3, 0x20($t2)
    sh $a1, 0x22($t2)
    sh $a3, 0x24($t2)
    sh $a0, 0x26($t2)
    sh $a2, 0x28($t2)
    sh $a0, 0x2A($t2)
    sw $t6, 0x18($t2)
    sll $v1, $v1, 24
    or $v1, $v1, $v0
    sw $v1, 0x0($t2)
    addu $t2, $t1, $zero
    addiu $t1, $t2, 0x18
.L800A4B20:
    addiu $t4, $t4, 0x74
    lui $v0, %hi(sea_map)
    addiu $v0, $v0, %lo(sea_map)
    sltu $v0, $t4, $v0
    bne $v0, $zero, .L800A4950
     addiu $t3, $t3, 0x74
    lui $v1, 0xFF
    lw $v0, 0x0($t2)
    ori $v1, $v1, 0xFFFF
    or $v0, $v0, $v1
    jr $ra
     sw $v0, 0x0($t2)
