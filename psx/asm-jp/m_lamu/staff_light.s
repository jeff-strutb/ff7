# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_lamu 801B24A8 DrawRamuhStaffGlow
# WHAT IT DOES: Draws a round glow in the plane of the matrix that is set.
# HOW: Sixteen shaded triangles around the middle, which has the colour given; the edge is black. They lie behind all else.
# Entry: the colour and the kind of the packets in one word. Exit: the triangles in the picture.
.section .text.DrawRamuhStaffGlow, "ax", @progbits
.globl DrawRamuhStaffGlow
DrawRamuhStaffGlow:
    addiu $sp, $sp, -0x40
    sw $s6, 0x30($sp)
    addu $s6, $a0, $zero
    sw $s7, 0x34($sp)
    lui $s7, 0x1F80
    ori $s7, $s7, 0x8
    sw $s4, 0x28($sp)
    lui $s4, 0x1F80
    ori $s4, $s4, 0xC
    sw $s2, 0x20($sp)
    addu $s2, $zero, $zero
    lui $a0, 0x1F80
    lui $a1, 0x1F80
    ori $a1, $a1, 0x8
    addiu $a2, $sp, 0x10
    sw $s0, 0x18($sp)
    addiu $s0, $sp, 0x14
    sw $s5, 0x2C($sp)
    lui $s5, %hi(D_1F800002)
    sw $ra, 0x38($sp)
    sw $s3, 0x24($sp)
    sw $s1, 0x1C($sp)
    sh $zero, %lo(D_1F800000)($s5)
    lui $at, %hi(D_1F800002)
    sh $zero, %lo(D_1F800002)($at)
    lui $at, %hi(D_1F800004)
    sh $zero, %lo(D_1F800004)($at)
    jal RotTransPers
     addu $a3, $s0, $zero
    lui $a0, 0x1F80
    lui $a1, 0x1F80
    ori $a1, $a1, 0xC
    addiu $a2, $sp, 0x10
    ori $v0, $zero, 0x640
    lui $at, %hi(D_1F800002)
    sh $v0, %lo(D_1F800002)($at)
    jal RotTransPers
     addu $a3, $s0, $zero
    lui $s1, %hi(battle_packet_pointer)
    lw $s1, %lo(battle_packet_pointer)($s1)
    addu $s3, $zero, $zero
    addiu $s0, $s1, 0x18
    addiu $s2, $s2, 0x100
.L801B2554:
    lui $v0, 0x600
    sw $v0, 0x0($s1)
    sw $s6, -0x14($s0)
    sw $zero, -0x4($s0)
    sw $zero, -0xC($s0)
    lw $v0, 0x0($s7)
    addu $a0, $s2, $zero
    sw $v0, -0x10($s0)
    lw $v0, 0x0($s4)
    addiu $s3, $s3, 0x1
    jal rsin
     sw $v0, -0x8($s0)
    addu $a0, $s2, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 6
    jal rcos
     sh $v1, %lo(D_1F800000)($s5)
    addu $a0, $s5, $zero
    addu $a1, $s4, $zero
    addiu $a2, $sp, 0x10
    addiu $a3, $sp, 0x14
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    sra $v1, $v1, 12
    jal RotTransPers
     sh $v1, %lo(D_1F800002)($s5)
    addu $a1, $s1, $zero
    lw $v0, 0x0($s4)
    addiu $s1, $s1, 0x1C
    sw $v0, 0x0($s0)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addiu $s0, $s0, 0x1C
    jal AddPrim
     addiu $a0, $a0, 0x4084
    slti $v0, $s3, 0x10
    bne $v0, $zero, .L801B2554
     addiu $s2, $s2, 0x100
    addiu $s2, $s2, -0x100
    lui $at, %hi(battle_packet_pointer)
    sw $s1, %lo(battle_packet_pointer)($at)
    lw $ra, 0x38($sp)
    lw $s7, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_lamu 801B2640 DrawRamuhStaffBurst
# WHAT IT DOES: A task that draws the lightning that bursts from the tip of the staff.
# HOW: Grows for five frames, behind all else, and takes the pictures of its animation in turn.
# Entry: nothing; the running task has the place. Exit: nothing.
.section .text.DrawRamuhStaffBurst, "ax", @progbits
.globl DrawRamuhStaffBurst
DrawRamuhStaffBurst:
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
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B2698
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 11
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    j .L801B26A4
     subu $v0, $v0, $v1
.L801B2698:
    addiu $v0, $zero, -0x1
    j .L801B2748
     sh $v0, 0x0($s0)
.L801B26A4:
    addiu $a0, $s0, 0x4
    sll $a1, $v0, 16
    sra $a1, $a1, 16
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lh $v0, 0x2($s0)
    lui $v1, %hi(D_801D4018)
    lbu $v1, %lo(D_801D4018)($v1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B26D8
     nop
    break 7
.L801B26D8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B26F0
     lui $at, 0x8000
    bne $v0, $at, .L801B26F0
     nop
    break 6
.L801B26F0:
    mfhi $v1
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    lui $v0, %hi(D_801E7D3C)
    addiu $v0, $v0, %lo(D_801E7D3C)
    addiu $a0, $v0, -0x8
    addiu $a1, $a1, 0x4084
    jal DrawRamuhBurstFrame
     sh $v1, 0x0($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B2748
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B2748:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_lamu 801B275C RunRamuhStaffGlow
# WHAT IT DOES: A task that draws the glow around the tip of the staff.
# HOW: Grows for ten frames, then stays as large and fades out in five. The colour has no blue.
# Entry: nothing; the running task has the place. Exit: nothing.
.section .text.RunRamuhStaffGlow, "ax", @progbits
.globl RunRamuhStaffGlow
RunRamuhStaffGlow:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $a0, 0x2($s1)
    nop
    slti $v0, $a0, 0xA
    beq $v0, $zero, .L801B27C0
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $a0, 11
    mult $v1, $v0
    lui $s0, 0x3200
    ori $s0, $s0, 0xFFFF
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    j .L801B2818
     subu $a1, $v0, $v1
.L801B27C0:
    addiu $a0, $a0, -0xA
    slti $v0, $a0, 0x5
    beq $v0, $zero, .L801B280C
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $a0, 8
    subu $v1, $a0, $v1
    mult $v1, $v0
    ori $a1, $zero, 0x2000
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    addiu $s0, $v0, 0xFF
    sll $v1, $s0, 8
    lui $v0, 0x3200
    or $v0, $s0, $v0
    j .L801B2818
     or $s0, $v1, $v0
.L801B280C:
    addiu $v0, $zero, -0x1
    j .L801B2858
     sh $v0, 0x0($s1)
.L801B2818:
    addiu $a0, $s1, 0x4
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    jal DrawRamuhStaffGlow
     addu $a0, $s0, $zero
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B2858
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B2858:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
