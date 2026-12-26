# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_graviga1 801B07D8 DrawDemi3Bolt
# WHAT IT DOES: Draws one bolt.
# HOW: A four-sided face with one corner at the outer end, two beside the inner end and one at the inner end itself, the only one that is not
#      black. In two frames the inner end shoots out of the outer one, in the next two the outer end follows it. Then the place is free again.
# Entry: the bolt. Exit: the packet pointer moves on.
.section .text.DrawDemi3Bolt, "ax", @progbits
.globl DrawDemi3Bolt
DrawDemi3Bolt:
    addiu $sp, $sp, -0x38
    sw $s1, 0x2C($sp)
    addu $s1, $a0, $zero
    lui $t1, 0x1F80
    sw $ra, 0x30($sp)
    sw $s0, 0x28($sp)
    lhu $v0, 0xC($s1)
    ori $t1, $t1, 0x8
    sh $v0, 0x0($t1)
    lhu $a3, 0x4($s1)
    lui $a0, %hi(D_1F800008)
    subu $v1, $v0, $a3
    sh $a3, %lo(D_1F800000)($a0)
    lui $at, %hi(D_1F800010)
    sh $v1, %lo(D_1F800010)($at)
    lhu $v0, 0xE($s1)
    nop
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    lhu $t0, 0x6($s1)
    lui $at, %hi(D_1F800004)
    sh $zero, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F80000C)
    sh $zero, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F800014)
    sh $zero, %lo(D_1F800014)($at)
    subu $a2, $v0, $t0
    lui $at, %hi(D_1F800002)
    sh $t0, %lo(D_1F800002)($at)
    lui $at, %hi(D_1F800012)
    sh $a2, %lo(D_1F800012)($at)
    lh $a1, 0x2($s1)
    nop
    slti $v0, $a1, 0x2
    beq $v0, $zero, .L801B08B8
     sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $a1
    mflo $v1
    sll $v0, $a2, 16
    sra $v0, $v0, 16
    mult $v0, $a1
    srl $v0, $v1, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    addu $v1, $a3, $v1
    sh $v1, 0x0($t1)
    mflo $v0
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    addu $v0, $t0, $v0
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    j .L801B0924
     addiu $a1, $a0, %lo(D_1F800008)
.L801B08B8:
    addiu $a1, $a1, -0x2
    slti $v0, $a1, 0x2
    beq $v0, $zero, .L801B0918
     sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $a1
    mflo $v1
    sll $v0, $a2, 16
    sra $v0, $v0, 16
    mult $v0, $a1
    srl $v0, $v1, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    addu $v1, $a3, $v1
    sh $v1, %lo(D_1F800000)($a0)
    mflo $v0
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    addu $v0, $t0, $v0
    lui $at, %hi(D_1F800002)
    sh $v0, %lo(D_1F800002)($at)
    j .L801B0924
     addiu $a1, $a0, %lo(D_1F800008)
.L801B0918:
    addiu $v0, $zero, -0x1
    j .L801B0A1C
     sh $v0, 0x0($s1)
.L801B0924:
    addiu $v0, $sp, 0x20
    sw $v0, 0x18($sp)
    addiu $v0, $sp, 0x24
    lui $s0, %hi(demi_3_packet_pointer)
    lw $s0, %lo(demi_3_packet_pointer)($s0)
    addu $a2, $a1, $zero
    sw $v0, 0x1C($sp)
    addiu $v0, $s0, 0x18
    addiu $a3, $s0, 0x10
    sw $v0, 0x10($sp)
    jal RotTransPers3
     sw $v0, 0x14($sp)
    addu $a0, $v0, $zero
    lw $v0, 0x24($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B09F8
     lui $v1, 0x3A60
    ori $v1, $v1, 0x6060
    lui $v0, 0x800
    sw $v0, 0x0($s0)
    lui $v0, 0x3A00
    sw $v0, 0x1C($s0)
    sw $v0, 0xC($s0)
    sw $v0, 0x4($s0)
    lhu $v0, 0x18($s0)
    addu $a1, $s0, $zero
    sw $v1, 0x14($s0)
    lhu $v1, 0x14($s1)
    sra $a0, $a0, 2
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    lhu $v0, 0x1A($s0)
    lhu $v1, 0x16($s1)
    sll $a0, $a0, 2
    addu $v0, $v0, $v1
    sh $v0, 0xA($s0)
    lhu $v0, 0x18($s0)
    lhu $v1, 0x1C($s1)
    addiu $a0, $a0, 0x70
    addu $v0, $v0, $v1
    sh $v0, 0x20($s0)
    lhu $v0, 0x1A($s0)
    lui $v1, %hi(battle_frame)
    lw $v1, %lo(battle_frame)($v1)
    lhu $a2, 0x1E($s1)
    addu $a0, $a0, $v1
    addu $v0, $v0, $a2
    jal AddPrim
     sh $v0, 0x22($s0)
    addiu $v0, $s0, 0x24
    lui $at, %hi(demi_3_packet_pointer)
    sw $v0, %lo(demi_3_packet_pointer)($at)
.L801B09F8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0A1C
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0A1C:
    lw $ra, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_graviga1 801B0A34 DrawDemi3Bolts
# WHAT IT DOES: Draws all bolts there are.
# HOW: Goes through the 20 places.
# Entry: nothing. Exit: how many there were.
.section .text.DrawDemi3Bolts, "ax", @progbits
.globl DrawDemi3Bolts
DrawDemi3Bolts:
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    addu $s3, $zero, $zero
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    sw $s4, 0x20($sp)
    addiu $s4, $zero, -0x1
    sw $s1, 0x14($sp)
    lui $s1, %hi(demi_3_bolts)
    addiu $s1, $s1, %lo(demi_3_bolts)
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    sw $ra, 0x24($sp)
.L801B0A68:
    lui $at, %hi(demi_3_bolts)
    addiu $at, $at, %lo(demi_3_bolts)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    beq $v0, $s4, .L801B0A90
     addiu $s0, $s0, 0x24
    jal DrawDemi3Bolt
     addu $a0, $s1, $zero
    addiu $s3, $s3, 0x1
.L801B0A90:
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x14
    bne $v0, $zero, .L801B0A68
     addiu $s1, $s1, 0x24
    addu $v0, $s3, $zero
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_graviga1 801B0AC8 RunDemi3Bolts
# WHAT IT DOES: Sends out the bolts and draws them.
# HOW: In the first 40 frames five new bolts take free places. Each points at the middle from a chance side; its inner end is 500 to 1999 away and
#      its outer end 1000 to 1999 further. The two corners beside the inner end lie at right angles to each other. The bolts are
#      drawn in the plane that faces the camera, between two changes of the texture page: they take their light away from the picture, what
#      comes after them adds again. A packet that is put in later is drawn earlier, so the change for the bolts stands last here. The task
#      ends when no bolt is left.
# Entry: nothing; the running task has the place. Exit: the packet pointer moves on.
.section .text.RunDemi3Bolts, "ax", @progbits
.globl RunDemi3Bolts
RunDemi3Bolts:
    addiu $sp, $sp, -0x48
    sw $s5, 0x34($sp)
    lui $s5, 0x1F80
    ori $s5, $s5, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $fp, 0x40($sp)
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
    sw $v0, 0x10($sp)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $fp, %hi(D_1F800004)
    sw $ra, 0x44($sp)
    sw $s7, 0x3C($sp)
    sw $s6, 0x38($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    bne $v0, $zero, .L801B0DA8
     sw $s0, 0x20($sp)
    lw $a3, 0x10($sp)
    nop
    lh $v0, 0x2($a3)
    nop
    slti $v0, $v0, 0x28
    beq $v0, $zero, .L801B0D94
     nop
    sw $zero, 0x18($sp)
.L801B0B48:
    addu $a1, $zero, $zero
    lui $s3, %hi(D_801D17C0)
    addiu $s3, $s3, %lo(D_801D17C0)
    addiu $s7, $s3, -0x8
    addiu $s6, $s3, -0x6
    addiu $a0, $s3, -0xC
    addu $s4, $zero, $zero
.L801B0B64:
    lh $v1, 0x0($a0)
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L801B0D5C
     addiu $a1, $a1, 0x1
    lui $at, %hi(D_801D17B6)
    addiu $at, $at, %lo(D_801D17B6)
    addu $at, $at, $s4
    sh $zero, 0x0($at)
    jal func_80042DA8
     sh $zero, 0x0($a0)
    lui $v1, 0x576
    ori $v1, $v1, 0x19F1
    addu $s2, $v0, $zero
    mult $s2, $v1
    sra $v0, $s2, 31
    mfhi $v1
    sra $v1, $v1, 5
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $s2, $s2, $v0
    jal func_80042DA8
     addiu $s2, $s2, 0x1F4
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    addu $s1, $v0, $zero
    mult $s1, $v1
    sra $v0, $s1, 31
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $v0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $s1, $s1, $v0
    addiu $s1, $s1, 0x3E8
    jal func_80042DA8
     addu $s1, $s2, $s1
    andi $s0, $v0, 0xFFF
    jal rsin
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    jal rcos
     addu $s0, $v0, $zero
    mult $s1, $s0
    mflo $a2
    mult $s1, $v0
    mflo $v1
    mult $s2, $s0
    mflo $a1
    mult $s2, $v0
    addu $a0, $fp, $zero
    sra $a2, $a2, 12
    sh $a2, 0x0($s7)
    sra $v1, $v1, 12
    sh $v1, 0x0($s6)
    sra $a1, $a1, 12
    sh $a1, 0x0($s3)
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801D17C2)
    addiu $at, $at, %lo(D_801D17C2)
    addu $at, $at, $s4
    sh $v0, 0x0($at)
    sll $v0, $v0, 16
    lh $v1, 0x0($s6)
    sra $v0, $v0, 16
    subu $v0, $v0, $v1
    sw $v0, %lo(D_1F800000)($fp)
    lh $v0, 0x0($s7)
    lh $v1, 0x0($s3)
    addu $a1, $s5, $zero
    sw $zero, %lo(D_1F800008)($fp)
    subu $v0, $v0, $v1
    jal VectorNormalS
     sw $v0, %lo(D_1F800004)($fp)
    lhu $v0, 0x2($s5)
    lh $v1, 0x0($s5)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addu $v1, $v1, $v0
    sra $v1, $v1, 12
    lui $at, %hi(D_801D17C8)
    addiu $at, $at, %lo(D_801D17C8)
    addu $at, $at, $s4
    sh $v1, 0x0($at)
    lhu $v0, 0x2($s5)
    lh $v1, 0x0($s5)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    lui $at, %hi(D_801D17CA)
    addiu $at, $at, %lo(D_801D17CA)
    addu $at, $at, $s4
    sh $v0, 0x0($at)
    lhu $v0, 0x2($s5)
    lh $v1, 0x0($s5)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    lui $at, %hi(D_801D17D0)
    addiu $at, $at, %lo(D_801D17D0)
    addu $at, $at, $s4
    sh $v0, 0x0($at)
    lhu $v0, 0x2($s5)
    lh $v1, 0x0($s5)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $zero, $v0
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    lui $at, %hi(D_801D17D2)
    addiu $at, $at, %lo(D_801D17D2)
    addu $at, $at, $s4
    sh $v0, 0x0($at)
    j .L801B0D78
     nop
.L801B0D5C:
    addiu $s3, $s3, 0x24
    addiu $s7, $s7, 0x24
    addiu $s6, $s6, 0x24
    addiu $a0, $a0, 0x24
    slti $v0, $a1, 0x14
    bne $v0, $zero, .L801B0B64
     addiu $s4, $s4, 0x24
.L801B0D78:
    lw $a3, 0x18($sp)
    nop
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x5
    bne $v0, $zero, .L801B0B48
     sw $a3, 0x18($sp)
    lw $a3, 0x10($sp)
.L801B0D94:
    nop
    lhu $v0, 0x2($a3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($a3)
.L801B0DA8:
    ori $a1, $zero, 0x1000
    lw $a3, 0x10($sp)
    addu $a2, $zero, $zero
    jal PlaceScaledBillboard
     addiu $a0, $a3, 0x8
    addu $s0, $v0, $zero
    ori $a1, $zero, 0x20
    lw $a0, 0x1C($s0)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    sra $a0, $a0, 4
    sll $a0, $a0, 2
    addiu $a0, $a0, 0x70
    jal ChangeTexturePage
     addu $a0, $a0, $v0
    jal DrawDemi3Bolts
     nop
    bne $v0, $zero, .L801B0E00
     ori $a1, $zero, 0x40
    lw $a3, 0x10($sp)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($a3)
.L801B0E00:
    lw $a0, 0x1C($s0)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    sra $a0, $a0, 4
    sll $a0, $a0, 2
    addiu $a0, $a0, 0x70
    jal ChangeTexturePage
     addu $a0, $a0, $v0
    lw $ra, 0x44($sp)
    lw $fp, 0x40($sp)
    lw $s7, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop
