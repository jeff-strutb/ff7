# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo 800AA66C ClearSnowPuffs
# WHAT IT DOES: Takes all puffs of snow away.
# HOW: Clears the mark of use of all eight puffs. The search for a free one begins at the first again.
# Entry: nothing. Exit: nothing.
.section .text.ClearSnowPuffs, "ax", @progbits
.globl ClearSnowPuffs
ClearSnowPuffs:
    lui $at, %hi(next_snow_puff)
    sh $zero, %lo(next_snow_puff)($at)
    lui $v1, %hi(snow_puffs)
    addiu $v1, $v1, %lo(snow_puffs)
    ori $v0, $zero, 0x7
    addiu $a0, $zero, -0x1
.L800AA684:
    sw $zero, 0x0($v1)
    addiu $v0, $v0, -0x1
    bne $v0, $a0, .L800AA684
     addiu $v1, $v1, 0x20
    jr $ra
     nop

# @routine snobo 800AA69C AddSnowPuff
# WHAT IT DOES: Makes a new puff of snow behind the rider, when he is not too slow.
# HOW: Takes the next free one, or the last looked at when none is free. A rider who falls hard makes a brighter and
#      higher one, a fast one a wider one that flies up quickly.
# Entry: the rider. Exit: snow_puffs, next_snow_puff.
.section .text.AddSnowPuff, "ax", @progbits
.globl AddSnowPuff
AddSnowPuff:
    addu $a2, $a0, $zero
    lh $v0, 0x14($a2)
    nop
    slti $v0, $v0, 0x80
    bne $v0, $zero, .L800AA7F4
     nop
    lui $a0, %hi(next_snow_puff)
    lh $a0, %lo(next_snow_puff)($a0)
    nop
    sll $v0, $a0, 5
    lui $at, %hi(snow_puffs)
    addu $at, $at, $v0
    lw $v0, %lo(snow_puffs)($at)
    nop
    beq $v0, $zero, .L800AA708
     ori $v1, $zero, 0x8
    addiu $v1, $v1, -0x1
.L800AA6E0:
    beq $v1, $zero, .L800AA708
     addiu $v0, $a0, 0x1
    andi $a0, $v0, 0x7
    sll $v0, $a0, 5
    lui $at, %hi(snow_puffs)
    addu $at, $at, $v0
    lw $v0, %lo(snow_puffs)($at)
    nop
    bne $v0, $zero, .L800AA6E0
     addiu $v1, $v1, -0x1
.L800AA708:
    sll $v1, $a0, 5
    lui $v0, %hi(snow_puffs)
    addiu $v0, $v0, %lo(snow_puffs)
    addu $a1, $v1, $v0
    ori $v0, $zero, 0x1
    sw $v0, 0x0($a1)
    addiu $v0, $a0, 0x1
    lw $v1, 0x40($a2)
    andi $v0, $v0, 0x7
    lui $at, %hi(next_snow_puff)
    sh $v0, %lo(next_snow_puff)($at)
    sra $v1, $v1, 12
    addiu $v1, $v1, 0x80
    slti $v0, $v1, 0xF1
    bne $v0, $zero, .L800AA74C
     nop
    ori $v1, $zero, 0xF0
.L800AA74C:
    sh $v1, 0x14($a1)
    ori $v1, $zero, 0x10
    sh $v1, 0x16($a1)
    sh $v1, 0x18($a1)
    lhu $v0, 0x14($a2)
    lh $a0, 0x42($a2)
    sh $v1, 0x1C($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 24
    addu $v0, $v0, $a0
    sh $v0, 0x1A($a1)
    lhu $v0, 0x14($a2)
    lh $v1, 0x42($a2)
    sll $v0, $v0, 16
    sra $v0, $v0, 23
    addu $v0, $v0, $v1
    sh $v0, 0x1E($a1)
    lw $v0, 0x34($a2)
    nop
    sra $v0, $v0, 14
    subu $v0, $zero, $v0
    sh $v0, 0xC($a1)
    lhu $v0, 0x14($a2)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 23
    subu $v0, $zero, $v0
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    srl $v0, $v1, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    sh $v1, 0xE($a1)
    lw $v1, 0x3C($a2)
    ori $v0, $zero, 0x8
    sh $zero, 0x4($a1)
    sh $zero, 0x6($a1)
    sh $zero, 0x8($a1)
    sh $v0, 0xA($a1)
    sra $v1, $v1, 14
    subu $v1, $zero, $v1
    sh $v1, 0x10($a1)
.L800AA7F4:
    jr $ra
     nop

# @routine snobo 800AA7FC DrawSnowPuffs
# WHAT IT DOES: Draws the puffs of snow and moves them on. Nothing is known to call it.
# HOW: Each is a square with a picture that faces the camera, 32 pixels wide at first. One that is dark or leaves the
#      picture is given up.
# Entry: the rider, the camera's matrix, the fast RAM, whether they move. Exit: the packets are linked in.
.section .text.DrawSnowPuffs, "ax", @progbits
.globl DrawSnowPuffs
DrawSnowPuffs:
    addiu $sp, $sp, -0x38
    addu $t0, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a2, $zero
    sw $ra, 0x34($sp)
    sw $fp, 0x30($sp)
    sw $s7, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    lw $a0, 0x8($a1)
    lw $a2, 0xC($a1)
    sw $v0, 0x40($s2)
    sw $v1, 0x44($s2)
    sw $a0, 0x48($s2)
    sw $a2, 0x4C($s2)
    lw $v0, 0x10($a1)
    lw $v1, 0x14($a1)
    lw $a0, 0x18($a1)
    lw $a2, 0x1C($a1)
    sw $v0, 0x50($s2)
    sw $v1, 0x54($s2)
    sw $a0, 0x58($s2)
    sw $a2, 0x5C($s2)
    addiu $a0, $s2, 0x40
    lui $s4, %hi(snow_puffs)
    addiu $s4, $s4, %lo(snow_puffs)
    ori $s6, $zero, 0x7
    lui $s5, 0xFF
    ori $s5, $s5, 0xFFFF
    lui $s7, 0xFF00
    ori $v0, $zero, 0x1000
    addu $fp, $a3, $zero
    addiu $s0, $s2, 0x60
    addu $a1, $s0, $zero
    addu $a2, $s0, $zero
    sh $v0, 0x60($s2)
    sh $zero, 0x62($s2)
    sh $zero, 0x64($s2)
    sh $zero, 0x66($s2)
    sh $v0, 0x68($s2)
    sh $zero, 0x6A($s2)
    sh $zero, 0x6C($s2)
    sh $zero, 0x6E($s2)
    sh $v0, 0x70($s2)
    lw $v0, 0x24($t0)
    lui $v1, %hi(piece_origin)
    lw $v1, %lo(piece_origin)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    sw $v0, 0x74($s2)
    lw $v0, 0x28($t0)
    lui $v1, %hi(D_80102850)
    lw $v1, %lo(D_80102850)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    sw $v0, 0x78($s2)
    lw $v0, 0x2C($t0)
    lui $v1, %hi(D_80102854)
    lw $v1, %lo(D_80102854)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    jal CompMatrix
     sw $v0, 0x7C($s2)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $s3, %hi(snowboard_packet)
    lw $s3, %lo(snowboard_packet)($s3)
    addiu $s0, $s4, 0xA
    addiu $s1, $s3, 0x24
.L800AA930:
    lw $v0, 0x0($s4)
    nop
    beq $v0, $zero, .L800AAB38
     addiu $v0, $s4, 0x4
    addu $t4, $v0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addiu $v0, $s2, 0x4
    addu $t4, $v0, $zero
    swc2 $14, 0x0($t4)
    addu $t4, $s2, $zero
    mfc2 $t5, $19
    nop
    sra $t5, $t5, 2
    sw $t5, 0x0($t4)
    lhu $v1, 0x4($s2)
    lhu $a0, 0xE($s0)
    nop
    subu $v0, $v1, $a0
    addu $t0, $v0, $zero
    addu $v1, $v1, $a0
    addu $a1, $v1, $zero
    lh $a0, 0x6($s2)
    lhu $v1, 0x0($s0)
    lhu $v0, 0x12($s0)
    addu $a0, $a0, $v1
    subu $v0, $a0, $v0
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    slti $v0, $v1, -0x78
    bne $v0, $zero, .L800AAAD4
     sll $v0, $a0, 16
    sra $a3, $v0, 16
    slti $v0, $a3, 0x79
    beq $v0, $zero, .L800AAAD4
     lui $a2, 0x78C0
    sll $v1, $v1, 16
    andi $a0, $t0, 0xFFFF
    or $v0, $v1, $a0
    andi $a1, $a1, 0xFFFF
    or $v1, $v1, $a1
    sw $v0, -0x1C($s1)
    sll $v0, $a3, 16
    or $a0, $v0, $a0
    or $v0, $v0, $a1
    sw $v0, -0x4($s1)
    lui $v0, 0x900
    ori $a2, $a2, 0x8000
    sw $v1, -0x14($s1)
    sw $a0, -0xC($s1)
    sw $v0, 0x0($s3)
    lh $a1, 0xA($s0)
    lui $v1, 0x2E00
    sw $a2, -0x18($s1)
    sll $a0, $a1, 16
    sll $v0, $a1, 8
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    or $a0, $a0, $a1
    jal GetGraphType
     sw $a0, -0x20($s1)
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800AAA54
     lui $v0, 0xA5
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800AAA54
     lui $v0, 0x35
    lui $v0, 0xA5
.L800AAA54:
    ori $v0, $v0, 0x801F
    sw $v0, -0x10($s1)
    ori $v0, $zero, 0x8F00
    sw $v0, -0x8($s1)
    ori $v0, $zero, 0x8F1F
    sw $v0, 0x0($s1)
    addiu $s1, $s1, 0x28
    lui $a0, %hi(snowboard_order_table)
    lw $a0, %lo(snowboard_order_table)($a0)
    lw $v1, 0x0($s3)
    lw $v0, 0x4($a0)
    and $v1, $v1, $s7
    and $v0, $v0, $s5
    or $v1, $v1, $v0
    sw $v1, 0x0($s3)
    and $v1, $s3, $s5
    lw $v0, 0x4($a0)
    addiu $s3, $s3, 0x28
    and $v0, $v0, $s7
    or $v0, $v0, $v1
    beq $fp, $zero, .L800AAB38
     sw $v0, 0x4($a0)
    lhu $v0, 0xA($s0)
    lhu $v1, 0xC($s0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xA($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L800AAADC
     nop
.L800AAAD4:
    j .L800AAB38
     sw $zero, 0x0($s4)
.L800AAADC:
    lhu $v0, -0x6($s0)
    lhu $a0, 0x2($s0)
    lhu $v1, -0x4($s0)
    lhu $a1, 0x4($s0)
    addu $v0, $v0, $a0
    sh $v0, -0x6($s0)
    lhu $v0, -0x2($s0)
    lhu $a0, 0x6($s0)
    addu $v1, $v1, $a1
    sh $v1, -0x4($s0)
    lhu $v1, 0xE($s0)
    lhu $a1, 0x10($s0)
    addu $v0, $v0, $a0
    sh $v0, -0x2($s0)
    lhu $v0, 0x12($s0)
    lhu $a0, 0x14($s0)
    addu $v1, $v1, $a1
    sh $v1, 0xE($s0)
    lhu $v1, 0x0($s0)
    addu $v0, $v0, $a0
    addiu $v1, $v1, 0x4
    sh $v0, 0x12($s0)
    sh $v1, 0x0($s0)
.L800AAB38:
    addiu $s0, $s0, 0x20
    addiu $s6, $s6, -0x1
    addiu $v0, $zero, -0x1
    bne $s6, $v0, .L800AA930
     addiu $s4, $s4, 0x20
    lui $at, %hi(snowboard_packet)
    sw $s3, %lo(snowboard_packet)($at)
    lw $ra, 0x34($sp)
    lw $fp, 0x30($sp)
    lw $s7, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine snobo 800AAB88 DrawSnowSpray
# WHAT IT DOES: Draws the snow that flies up at the rider's feet while he is on the ground.
# HOW: A square with one of four pictures, which change every second frame. It is brighter at a higher speed. There is
#      none on ground with bit 4.
# Entry: the rider, the camera's matrix, the fast RAM, whether the race goes on. Exit: the packet is linked in.
.section .text.DrawSnowSpray, "ax", @progbits
.globl DrawSnowSpray
DrawSnowSpray:
    addiu $sp, $sp, -0x28
    addu $t0, $a0, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $a1, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a2, $zero
    sw $ra, 0x20($sp)
    sw $s2, 0x18($sp)
    beq $a3, $zero, .L800AABC8
     sw $s0, 0x10($sp)
    lui $v0, %hi(snow_spray_step)
    lhu $v0, %lo(snow_spray_step)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(snow_spray_step)
    sh $v0, %lo(snow_spray_step)($at)
.L800AABC8:
    lh $v0, 0x12($t0)
    nop
    slti $v0, $v0, 0x3
    beq $v0, $zero, .L800AADFC
     nop
    lui $v0, %hi(ground_kind)
    lbu $v0, %lo(ground_kind)($v0)
    nop
    andi $v0, $v0, 0x4
    bne $v0, $zero, .L800AADFC
     lui $v0, 0x900
    lui $s2, %hi(snowboard_packet)
    lw $s2, %lo(snowboard_packet)($s2)
    nop
    sw $v0, 0x0($s2)
    lhu $v0, 0x14($t0)
    nop
    sll $v0, $v0, 16
    sra $a3, $v0, 19
    sltiu $v0, $a3, 0xF1
    bne $v0, $zero, .L800AAC24
     addu $a0, $s3, $zero
    ori $a3, $zero, 0xF0
.L800AAC24:
    addiu $s0, $s1, 0x10
    addu $a1, $s0, $zero
    sll $v1, $a3, 16
    sll $v0, $a3, 8
    lui $a2, 0x2E00
    or $v0, $v0, $a2
    or $v1, $v1, $v0
    or $v1, $v1, $a3
    addiu $a2, $s1, 0x54
    sw $v1, 0x4($s2)
    lw $v0, 0x24($t0)
    lui $v1, %hi(piece_origin)
    lhu $v1, %lo(piece_origin)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    sh $v0, 0x10($s1)
    lw $v0, 0x28($t0)
    lui $v1, %hi(D_80102850)
    lhu $v1, %lo(D_80102850)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    sh $v0, 0x12($s1)
    lw $v0, 0x2C($t0)
    lui $v1, %hi(D_80102854)
    lhu $v1, %lo(D_80102854)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    jal ApplyMatrix
     sh $v0, 0x14($s1)
    lw $v0, 0x54($s1)
    lw $v1, 0x14($s3)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x54($s1)
    lw $v0, 0x58($s1)
    lw $v1, 0x18($s3)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x58($s1)
    lw $v0, 0x5C($s1)
    lw $v1, 0x1C($s3)
    addiu $a0, $s1, 0x40
    addu $v0, $v0, $v1
    jal SetTransMatrix
     sw $v0, 0x5C($s1)
    sh $zero, 0x14($s1)
    sh $zero, 0x12($s1)
    sh $zero, 0x10($s1)
    addu $t4, $s0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addu $t4, $s1, $zero
    swc2 $14, 0x0($t4)
    addiu $v0, $s1, 0x4
    addu $t4, $v0, $zero
    mfc2 $t5, $19
    nop
    sra $t5, $t5, 2
    sw $t5, 0x0($t4)
    lh $v1, 0x0($s1)
    lh $s0, 0x2($s1)
    lui $v0, %hi(snow_spray_step)
    lhu $v0, %lo(snow_spray_step)($v0)
    addiu $a2, $v1, -0x20
    addiu $v1, $v1, 0x20
    addiu $a0, $s0, -0x28
    addiu $a1, $s0, 0x18
    sll $v0, $v0, 4
    andi $v0, $v0, 0x60
    addiu $s0, $v0, 0x80
    sll $a3, $s0, 8
    sll $a0, $a0, 16
    andi $a2, $a2, 0xFFFF
    or $v0, $a0, $a2
    andi $v1, $v1, 0xFFFF
    or $a0, $a0, $v1
    sll $a1, $a1, 16
    or $a2, $a1, $a2
    or $a1, $a1, $v1
    andi $s1, $a3, 0xFFFF
    sw $v0, 0x8($s2)
    lui $v0, 0x78C0
    or $v0, $s1, $v0
    sw $a0, 0x10($s2)
    sw $a2, 0x18($s2)
    sw $a1, 0x20($s2)
    jal GetGraphType
     sw $v0, 0xC($s2)
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800AADB4
     lui $v0, 0xA5
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800AADB4
     lui $v0, 0x35
    lui $v0, 0xA5
.L800AADB4:
    ori $v0, $v0, 0x1F
    or $a3, $s1, $v0
    addiu $v0, $s0, 0x1F
    sll $v0, $v0, 8
    ori $v1, $v0, 0x1F
    addu $a1, $s2, $zero
    andi $v0, $v0, 0xFF00
    lui $a0, %hi(snowboard_order_table)
    lw $a0, %lo(snowboard_order_table)($a0)
    andi $v1, $v1, 0xFFFF
    sw $a3, 0x14($s2)
    sw $v0, 0x1C($s2)
    sw $v1, 0x24($s2)
    jal AddPrim
     addiu $a0, $a0, 0x4
    addiu $v0, $s2, 0x28
    lui $at, %hi(snowboard_packet)
    sw $v0, %lo(snowboard_packet)($at)
.L800AADFC:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
