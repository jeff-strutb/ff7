# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine submar 800A9130 DrawPlayerDepthLine
# WHAT IT DOES: Draws a line from the ground up to the player's submarine.
# HOW: In pieces that end at every 64 of height, each of a green that follows from its height. All pieces but the last
#      are two dots wide at their end.
# Entry: the camera's matrix is set. Exit: the packets in the order table.
.section .text.DrawPlayerDepthLine, "ax", @progbits
.globl DrawPlayerDepthLine
DrawPlayerDepthLine:
    addiu $sp, $sp, -0x8
    lui $v1, %hi(sub_draw_buffer)
    lh $v1, %lo(sub_draw_buffer)($v1)
    lui $a1, %hi(player_depth_line_packets)
    addiu $a1, $a1, %lo(player_depth_line_packets)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 8
    addu $a3, $a0, $a1
    lui $a0, %hi(sub_order_tables)
    addiu $a0, $a0, %lo(sub_order_tables)
    sll $v0, $v0, 11
    lui $v1, %hi(D_800AE8D8)
    lw $v1, %lo(D_800AE8D8)($v1)
    addu $t3, $v0, $a0
    srl $v1, $v1, 12
    mtc2 $v1, $1
    mtc2 $v1, $3
    mtc2 $v1, $5
    lui $v0, %hi(D_800AE960)
    lw $v0, %lo(D_800AE960)($v0)
    nop
    sll $v0, $v0, 4
    lui $at, %hi(sea_cells)
    addiu $at, $at, %lo(sea_cells)
    addu $at, $at, $v0
    lhu $a1, 0x0($at)
    lui $v0, %hi(D_800AE8D4)
    lw $v0, %lo(D_800AE8D4)($v0)
    addu $v1, $a1, $zero
    bgez $a1, .L800A91B4
     sra $t0, $v0, 12
    addiu $v1, $a1, 0x3F
.L800A91B4:
    sra $t1, $v1, 6
    sll $v0, $t1, 6
    subu $t1, $a1, $v0
    slt $v0, $v0, $t0
    beq $v0, $zero, .L800A91D0
     nop
    subu $t1, $a1, $t0
.L800A91D0:
    lui $v0, %hi(player_sub)
    lw $v0, %lo(player_sub)($v0)
    nop
    sra $v1, $v0, 12
    slt $v0, $t0, $a1
    beq $v0, $zero, .L800A93A8
     andi $t2, $v1, 0xFFFF
    addiu $a2, $a3, 0x4
    sll $v0, $a1, 16
.L800A91F4:
    or $v0, $v0, $t2
    mtc2 $v0, $0
    subu $a1, $a1, $t1
    subu $t1, $a1, $t0
    slti $v0, $t1, 0x41
    bne $v0, $zero, .L800A9214
     slt $v0, $t0, $a1
    ori $t1, $zero, 0x40
.L800A9214:
    bne $v0, $zero, .L800A9224
     sll $v0, $a1, 16
    addu $a1, $t0, $zero
    sll $v0, $a1, 16
.L800A9224:
    or $v0, $v0, $t2
    mtc2 $v0, $2
    mtc2 $v0, $4
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    beq $a1, $t0, .L800A9308
     nop
    bgez $a1, .L800A9250
     addu $v0, $a1, $zero
    addiu $v0, $a1, 0x3
.L800A9250:
    sll $v0, $v0, 6
    andi $v0, $v0, 0xFF00
    lui $v1, 0x4A00
    or $v0, $v0, $v1
    sw $v0, 0x0($a2)
    lui $v0, 0x5555
    ori $v0, $v0, 0x5555
    sw $v0, 0x10($a2)
    .word 0x4842F800         # cfc2 $v0, $31
    nop
    bltz $v0, .L800A93A0
     slt $v0, $t0, $a1
    swc2 $12, 0x8($a3)
    mfc2 $v1, $13
    nop
    srl $v0, $v1, 16
    sll $v0, $v0, 16
    sw $v1, 0x8($a2)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    addiu $v1, $v1, 0x2
    andi $v1, $v1, 0xFFFF
    or $v1, $v0, $v1
    sw $v1, 0xC($a2)
    mfc2 $v1, $17
    mfc2 $a0, $18
    nop
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800A92D0
     sra $a0, $a0, 2
    addu $a0, $v1, $zero
    sra $a0, $a0, 2
.L800A92D0:
    slti $v0, $a0, 0x600
    beq $v0, $zero, .L800A93A8
     sll $a0, $a0, 2
    addu $a0, $t3, $a0
    addiu $a2, $a2, 0x18
    lw $v0, 0x0($a0)
    lui $v1, 0x500
    sll $v0, $v0, 8
    srl $v0, $v0, 8
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    sll $v0, $a3, 8
    j .L800A9394
     addiu $a3, $a3, 0x18
.L800A9308:
    bgez $a1, .L800A9314
     addu $v0, $a1, $zero
    addiu $v0, $a1, 0x3
.L800A9314:
    sll $v0, $v0, 6
    andi $v0, $v0, 0xFF00
    lui $v1, 0x4200
    or $v0, $v0, $v1
    sw $v0, 0x0($a2)
    .word 0x4842F800         # cfc2 $v0, $31
    nop
    bltz $v0, .L800A93A0
     slt $v0, $t0, $a1
    swc2 $12, 0x8($a3)
    swc2 $13, 0xC($a3)
    mfc2 $v1, $17
    mfc2 $a0, $18
    nop
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800A9360
     sra $a0, $a0, 2
    addu $a0, $v1, $zero
    sra $a0, $a0, 2
.L800A9360:
    slti $v0, $a0, 0x600
    beq $v0, $zero, .L800A93A8
     sll $a0, $a0, 2
    addu $a0, $t3, $a0
    addiu $a2, $a2, 0x10
    lw $v0, 0x0($a0)
    lui $v1, 0x300
    sll $v0, $v0, 8
    srl $v0, $v0, 8
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    sll $v0, $a3, 8
    addiu $a3, $a3, 0x10
.L800A9394:
    srl $v0, $v0, 8
    sw $v0, 0x0($a0)
    slt $v0, $t0, $a1
.L800A93A0:
    bne $v0, $zero, .L800A91F4
     sll $v0, $a1, 16
.L800A93A8:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine submar 800A93B4 PlacePlayerSub
# WHAT IT DOES: Puts the player's submarine to its first place in a stage.
# HOW: The place is given in cells. The view starts with a turn once around the submarine into the first view. The
#      table of speeds is multiplied by the speed of the stage; it is not set back, so it is read with the program.
# Entry: the stage's values for the player. Exit: the player's submarine, the view, the speeds.
.section .text.PlacePlayerSub, "ax", @progbits
.globl PlacePlayerSub
PlacePlayerSub:
    addu $t1, $a0, $zero
    lw $a1, 0x0($t1)
    nop
    sll $a1, $a1, 18
    lui $at, %hi(player_sub)
    sw $a1, %lo(player_sub)($at)
    lw $v0, 0x4($t1)
    nop
    sll $v0, $v0, 18
    lui $at, %hi(D_800AE8D4)
    sw $v0, %lo(D_800AE8D4)($at)
    lw $a3, 0x8($t1)
    nop
    sll $a3, $a3, 18
    lui $at, %hi(D_800AE8D8)
    sw $a3, %lo(D_800AE8D8)($at)
    lw $v0, 0x10($t1)
    nop
    lui $at, %hi(D_800AE8E0)
    sw $v0, %lo(D_800AE8E0)($at)
    lhu $v0, 0x14($t1)
    nop
    lui $at, %hi(D_800AE8E4)
    sh $v0, %lo(D_800AE8E4)($at)
    lui $at, %hi(D_800AE91C)
    sh $v0, %lo(D_800AE91C)($at)
    lhu $v0, 0x16($t1)
    nop
    lui $at, %hi(D_800AE8E6)
    sh $v0, %lo(D_800AE8E6)($at)
    lui $at, %hi(D_800AE91E)
    sh $v0, %lo(D_800AE91E)($at)
    lhu $v0, 0x18($t1)
    nop
    lui $at, %hi(D_800AE8E8)
    sh $v0, %lo(D_800AE8E8)($at)
    lui $at, %hi(D_800AE920)
    sh $v0, %lo(D_800AE920)($at)
    lhu $v0, 0x16($t1)
    nop
    lui $at, %hi(D_800AE92E)
    sh $v0, %lo(D_800AE92E)($at)
    lw $v0, 0x20($t1)
    lui $at, %hi(D_800AE940)
    sw $zero, %lo(D_800AE940)($at)
    lui $at, %hi(D_800AE93C)
    sw $v0, %lo(D_800AE93C)($at)
    lw $v1, 0x20($t1)
    lui $a0, %hi(sub_views)
    addiu $a0, $a0, %lo(sub_views)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $a0
    lhu $t5, 0x0($v0)
    nop
    lui $at, %hi(D_800AE914)
    sh $t5, %lo(D_800AE914)($at)
    lhu $t6, 0x2($v0)
    nop
    lui $at, %hi(D_800AE916)
    sh $t6, %lo(D_800AE916)($at)
    lhu $t7, 0x4($v0)
    nop
    lui $at, %hi(D_800AE918)
    sh $t7, %lo(D_800AE918)($at)
    lw $t4, 0x8($v0)
    addiu $sp, $sp, -0x8
    lui $at, %hi(D_800AE944)
    sw $t4, %lo(D_800AE944)($at)
    lw $v1, 0x10($v0)
    sra $t2, $a1, 12
    lui $at, %hi(D_800AE964)
    sw $v1, %lo(D_800AE964)($at)
    lw $t3, 0xC($v0)
    addiu $t0, $t2, 0x800
    lui $at, %hi(sub_view_length)
    sw $t3, %lo(sub_view_length)($at)
    lw $v1, 0x18($v0)
    lw $a0, 0x1C($v0)
    lw $a1, 0x20($v0)
    lw $a2, 0x24($v0)
    lw $v0, 0x28($v0)
    lui $at, %hi(torpedo_start_side)
    sw $v1, %lo(torpedo_start_side)($at)
    lui $at, %hi(torpedo_start_up)
    sw $a0, %lo(torpedo_start_up)($at)
    lui $at, %hi(sonar_range)
    sw $a1, %lo(sonar_range)($at)
    lui $at, %hi(sonar_ring_width)
    sw $a2, %lo(sonar_ring_width)($at)
    lui $at, %hi(sonar_ring_step)
    sw $v0, %lo(sonar_ring_step)($at)
    bgez $t0, .L800A9534
     sra $a3, $a3, 12
    addiu $t0, $t2, 0x83F
.L800A9534:
    sra $t2, $t0, 6
    ori $t0, $zero, 0x800
    subu $v0, $t0, $a3
    bgez $v0, .L800A9550
     sra $a3, $v0, 6
    addiu $v0, $v0, 0x3F
    sra $a3, $v0, 6
.L800A9550:
    sll $a0, $t5, 16
    sra $a0, $a0, 16
    addiu $a1, $a0, -0x200
    sll $v0, $a3, 6
    addu $v0, $v0, $t2
    lui $v1, %hi(D_800AE978)
    lw $v1, %lo(D_800AE978)($v1)
    addu $a3, $zero, $zero
    lui $at, %hi(D_800AE960)
    sw $v0, %lo(D_800AE960)($at)
    sll $v1, $v1, 2
    lui $at, %hi(player_sub_speeds)
    addiu $at, $at, %lo(player_sub_speeds)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    lui $a2, %hi(player_sub_speeds)
    addiu $a2, $a2, %lo(player_sub_speeds)
    lui $at, %hi(D_800AE97C)
    sw $v0, %lo(D_800AE97C)($at)
    lw $v1, 0x24($t1)
    sll $v0, $t6, 16
    lui $at, %hi(sub_view_change)
    sh $a1, %lo(sub_view_change)($at)
    sra $a1, $v0, 16
    sll $v0, $t7, 16
    lui $at, %hi(D_801BA30E)
    sh $a1, %lo(D_801BA30E)($at)
    lui $at, %hi(D_801BA316)
    sh $a1, %lo(D_801BA316)($at)
    sra $a1, $v0, 16
    ori $v0, $zero, 0x200
    lui $at, %hi(D_801BA31C)
    sh $v0, %lo(D_801BA31C)($at)
    ori $v0, $zero, 0x1000
    lui $at, %hi(D_801BA31E)
    sh $v0, %lo(D_801BA31E)($at)
    addiu $v0, $t4, -0x800
    lui $at, %hi(D_801BA32C)
    sw $v0, %lo(D_801BA32C)($at)
    addiu $v0, $t3, -0x800
    lui $at, %hi(D_801BA338)
    sw $v0, %lo(D_801BA338)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_801BA340)
    sw $v0, %lo(D_801BA340)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_801BA344)
    sw $v0, %lo(D_801BA344)($at)
    lui $v0, %hi(sub_models)
    addiu $v0, $v0, %lo(sub_models)
    lui $at, %hi(D_801BA314)
    sh $a0, %lo(D_801BA314)($at)
    lui $at, %hi(D_801BA310)
    sh $a1, %lo(D_801BA310)($at)
    lui $at, %hi(D_801BA318)
    sh $a1, %lo(D_801BA318)($at)
    lui $at, %hi(D_801BA320)
    sh $zero, %lo(D_801BA320)($at)
    lui $at, %hi(D_801BA324)
    sw $t0, %lo(D_801BA324)($at)
    lui $at, %hi(D_801BA328)
    sw $t4, %lo(D_801BA328)($at)
    lui $at, %hi(D_801BA330)
    sw $t0, %lo(D_801BA330)($at)
    lui $at, %hi(D_801BA334)
    sw $t3, %lo(D_801BA334)($at)
    lui $at, %hi(D_801BA33C)
    sw $zero, %lo(D_801BA33C)($at)
    sll $v1, $v1, 4
    addu $v1, $v1, $v0
    lui $at, %hi(D_800AE980)
    sw $v1, %lo(D_800AE980)($at)
    lw $a0, 0x1C($t1)
.L800A9674:
    lw $v0, 0x0($a2)
    nop
    mult $a0, $v0
    mflo $v0
    bgez $v0, .L800A9690
     nop
    addiu $v0, $v0, 0xF
.L800A9690:
    sra $v0, $v0, 4
    sw $v0, 0x0($a2)
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x13
    bne $v0, $zero, .L800A9674
     addiu $a2, $a2, 0x4
    ori $v0, $zero, 0x1
    lui $at, %hi(D_800AE96C)
    sw $zero, %lo(D_800AE96C)($at)
    lui $at, %hi(D_800AE974)
    sw $v0, %lo(D_800AE974)($at)
    addiu $sp, $sp, 0x8
    jr $ra
     nop
