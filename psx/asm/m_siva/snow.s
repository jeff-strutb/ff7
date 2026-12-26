# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_siva 801B1B5C PushShivaSnowflake
# WHAT IT DOES: Pushes one flake of snow by all the forces of the moment.
# HOW: Goes through the list of forces; a bit of the flake says for each whether it counts. The kinds are a blow that pushes away from a place and
#      only in front of it, weaker with the distance; a pull to a place; a wind; and a swirl round an axis through a place.
# Entry: the flake. Exit: its step.
.section .text.PushShivaSnowflake, "ax", @progbits
.globl PushShivaSnowflake
PushShivaSnowflake:
    addiu $sp, $sp, -0x30
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x18($sp)
    lui $s2, 0x1F80
    ori $s2, $s2, 0x8
    sw $s5, 0x24($sp)
    lui $s5, 0x1F80
    lui $a0, %hi(shiva_snow_forces)
    lw $a0, %lo(shiva_snow_forces)($a0)
    ori $s5, $s5, 0x18
    sw $s6, 0x28($sp)
    addu $s6, $zero, $zero
    sw $s4, 0x20($sp)
    sw $ra, 0x2C($sp)
    sw $s3, 0x1C($sp)
    sw $s0, 0x10($sp)
    lh $v1, 0x0($a0)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L801B204C
     lui $s4, %hi(D_1F800004)
    addu $s3, $zero, $zero
.L801B1BB4:
    lh $v0, 0x0($s1)
    nop
    srav $v0, $v0, $s6
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B2028
     addu $v0, $s3, $a0
    lh $v1, 0x0($v0)
    nop
    sltiu $v0, $v1, 0x5
    beq $v0, $zero, .L801B2028
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0040)
    addu $at, $at, $v0
    lw $v0, %lo(D_801B0040)($at)
    nop
    jr $v0
     nop
.L801B1BF8:
    lui $a0, %hi(shiva_snow_forces)
    lw $a0, %lo(shiva_snow_forces)($a0)
    lh $v0, 0x4($s1)
    addu $a0, $s3, $a0
    lh $v1, 0x4($a0)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x0($s2)
    lh $v0, 0x6($s1)
    lh $v1, 0x6($a0)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x4($s2)
    lh $a1, 0x8($s1)
    lh $v1, 0x8($a0)
    lw $v0, 0x0($s2)
    subu $a1, $a1, $v1
    bgez $v0, .L801B1C48
     nop
    subu $v0, $zero, $v0
.L801B1C48:
    ori $v1, $zero, 0x7FFF
    slt $v0, $v1, $v0
    bne $v0, $zero, .L801B1C90
     sw $a1, 0x8($s2)
    lw $v0, 0x4($s2)
    nop
    bgez $v0, .L801B1C6C
     nop
    subu $v0, $zero, $v0
.L801B1C6C:
    slt $v0, $v1, $v0
    bne $v0, $zero, .L801B1C90
     nop
    bgez $a1, .L801B1C84
     addu $v0, $a1, $zero
    subu $v0, $zero, $v0
.L801B1C84:
    slt $v0, $v1, $v0
    beq $v0, $zero, .L801B1D20
     addu $a0, $s2, $zero
.L801B1C90:
    lw $v0, 0x0($s2)
    lw $a0, 0x8($s2)
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    lw $v1, 0x4($s2)
    sra $v0, $v0, 1
    sw $v0, 0x0($s2)
    srl $v0, $v1, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    srl $v0, $a0, 31
    addu $a0, $a0, $v0
    lw $v0, 0x0($s2)
    sra $a0, $a0, 1
    sw $v1, 0x4($s2)
    ori $v1, $zero, 0x7FFF
    bgez $v0, .L801B1CDC
     nop
    subu $v0, $zero, $v0
.L801B1CDC:
    slt $v0, $v1, $v0
    bne $v0, $zero, .L801B1C90
     sw $a0, 0x8($s2)
    lw $v0, 0x4($s2)
    nop
    bgez $v0, .L801B1CFC
     nop
    subu $v0, $zero, $v0
.L801B1CFC:
    slt $v0, $v1, $v0
    bne $v0, $zero, .L801B1C90
     nop
    bgez $a0, .L801B1D14
     addu $v0, $a0, $zero
    subu $v0, $zero, $v0
.L801B1D14:
    slt $v0, $v1, $v0
    bne $v0, $zero, .L801B1C90
     addu $a0, $s2, $zero
.L801B1D20:
    jal VectorNormalS
     addu $a1, $s4, $zero
    addu $a3, $v0, $zero
    blez $a3, .L801B2028
     nop
    lui $a0, %hi(shiva_snow_forces)
    lw $a0, %lo(shiva_snow_forces)($a0)
    lh $v1, %lo(D_1F800000)($s4)
    addu $a0, $s3, $a0
    lh $v0, 0xC($a0)
    nop
    mult $v1, $v0
    lhu $v0, %lo(D_1F800002)($s4)
    lh $v1, 0xE($a0)
    mflo $a1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v0, $v1
    lhu $v0, %lo(D_1F800004)($s4)
    lh $v1, 0x10($a0)
    mflo $a2
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v0, $v1
    addu $a1, $a1, $a2
    mflo $v0
    addu $s0, $a1, $v0
    blez $s0, .L801B2028
     nop
    jal SquareRoot0
     addu $a0, $a3, $zero
    sra $a1, $s0, 8
    div $zero, $a1, $v0
    bne $v0, $zero, .L801B1DB0
     nop
    break 7
.L801B1DB0:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B1DC8
     lui $at, 0x8000
    bne $a1, $at, .L801B1DC8
     nop
    break 6
.L801B1DC8:
    mflo $a1
    lui $a0, %hi(shiva_snow_forces)
    lw $a0, %lo(shiva_snow_forces)($a0)
    lh $v1, %lo(D_1F800000)($s4)
    addu $a0, $s3, $a0
    lh $v0, 0xC($a0)
    nop
    addu $v0, $v0, $v1
    mult $v0, $a1
    lhu $v1, 0xC($s1)
    mflo $v0
    sra $v0, $v0, 10
    addu $v1, $v1, $v0
    sh $v1, 0xC($s1)
    lhu $v0, %lo(D_1F800002)($s4)
    lh $v1, 0xE($a0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addu $v1, $v1, $v0
    mult $v1, $a1
    lhu $v1, 0xE($s1)
    mflo $v0
    sra $v0, $v0, 10
    addu $v1, $v1, $v0
    sh $v1, 0xE($s1)
    lhu $v0, %lo(D_1F800004)($s4)
    lh $v1, 0x10($a0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addu $v1, $v1, $v0
    mult $v1, $a1
    lhu $v1, 0x10($s1)
    mflo $v0
    j .L801B2020
     sra $v0, $v0, 10
.L801B1E54:
    lui $a1, %hi(shiva_snow_forces)
    lw $a1, %lo(shiva_snow_forces)($a1)
    lh $v1, 0x4($s1)
    addu $a1, $s3, $a1
    lh $v0, 0x4($a1)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x0($s2)
    lh $v0, 0x6($a1)
    lh $v1, 0x6($s1)
    addu $a0, $s2, $zero
    subu $v0, $v0, $v1
    sw $v0, 0x4($s2)
    lh $v0, 0x8($a1)
    lh $v1, 0x8($s1)
    addu $a1, $s4, $zero
    subu $v0, $v0, $v1
    jal VectorNormalS
     sw $v0, 0x8($s2)
    lui $a0, %hi(shiva_snow_forces)
    lw $a0, %lo(shiva_snow_forces)($a0)
    lh $v1, %lo(D_1F800000)($s4)
    addu $a0, $s3, $a0
    lh $v0, 0xC($a0)
    nop
    mult $v1, $v0
    lhu $v1, 0xC($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0xC($s1)
    lhu $v0, %lo(D_1F800002)($s4)
    lh $v1, 0xE($a0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v0, $v1
    lhu $v1, 0xE($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0xE($s1)
    lhu $v0, %lo(D_1F800004)($s4)
    lh $v1, 0x10($a0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v0, $v1
    lhu $v1, 0x10($s1)
    mflo $v0
    j .L801B2020
     sra $v0, $v0, 12
.L801B1F1C:
    lui $a0, %hi(shiva_snow_forces)
    lw $a0, %lo(shiva_snow_forces)($a0)
    lhu $v0, 0xC($s1)
    addu $a0, $s3, $a0
    lhu $v1, 0xC($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0xC($s1)
    lhu $v0, 0xE($s1)
    lhu $v1, 0xE($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0xE($s1)
    lhu $v0, 0x10($s1)
    lhu $v1, 0x10($a0)
    nop
    addu $v0, $v0, $v1
    j .L801B2028
     sh $v0, 0x10($s1)
.L801B1F68:
    lui $a1, %hi(shiva_snow_forces)
    lw $a1, %lo(shiva_snow_forces)($a1)
    lh $v1, 0x4($s1)
    addu $a1, $s3, $a1
    lh $v0, 0x4($a1)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x0($s2)
    lh $v0, 0x6($a1)
    lh $v1, 0x6($s1)
    addu $a0, $s2, $zero
    subu $v0, $v0, $v1
    sw $v0, 0x4($s2)
    lh $v0, 0x8($a1)
    lh $v1, 0x8($s1)
    addu $a1, $s2, $zero
    subu $v0, $v0, $v1
    jal func_8003A08C
     sw $v0, 0x8($s2)
    lui $v1, %hi(shiva_snow_forces)
    lw $v1, %lo(shiva_snow_forces)($v1)
    nop
    addu $v1, $s3, $v1
    lh $v0, 0xC($v1)
    addu $a0, $s2, $zero
    sw $v0, 0x0($s5)
    lh $v0, 0xE($v1)
    addu $a1, $s5, $zero
    sw $v0, 0x4($s5)
    lh $v0, 0x10($v1)
    addu $a2, $s2, $zero
    jal OuterProduct12
     sw $v0, 0x8($s5)
    lw $v0, 0x0($s2)
    lhu $v1, 0xC($s1)
    sra $v0, $v0, 4
    addu $v1, $v1, $v0
    sh $v1, 0xC($s1)
    lw $v0, 0x4($s2)
    lhu $v1, 0xE($s1)
    sra $v0, $v0, 4
    addu $v1, $v1, $v0
    sh $v1, 0xE($s1)
    lw $v0, 0x8($s2)
    lhu $v1, 0x10($s1)
    sra $v0, $v0, 4
.L801B2020:
    addu $v1, $v1, $v0
    sh $v1, 0x10($s1)
.L801B2028:
    addiu $s3, $s3, 0x14
    lui $a0, %hi(shiva_snow_forces)
    lw $a0, %lo(shiva_snow_forces)($a0)
    nop
    addu $v0, $s3, $a0
    lh $v1, 0x0($v0)
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L801B1BB4
     addiu $s6, $s6, 0x1
.L801B204C:
    lw $ra, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @table m_siva 801B0040 D_801B0040
.section .rodata.D_801B0040, "a", @progbits
.globl D_801B0040
D_801B0040:
    .word .L801B2028
    .word .L801B1BF8
    .word .L801B1E54
    .word .L801B1F1C
    .word .L801B1F68

# @routine m_siva 801B2078 DrawShivaWhiteDot
# WHAT IT DOES: Draws a white dot, half clear, two pixels wide. Nothing is known to call it.
# HOW: A flat quad whose other corners are counted from the first.
# Entry: the place; the matrix is set already. Exit: the battle's packet pointer.
.section .text.DrawShivaWhiteDot, "ax", @progbits
.globl DrawShivaWhiteDot
DrawShivaWhiteDot:
    addiu $sp, $sp, -0x28
    addiu $a2, $sp, 0x10
    sw $s0, 0x18($sp)
    lui $s0, %hi(battle_packet_pointer)
    lw $s0, %lo(battle_packet_pointer)($s0)
    addiu $a3, $sp, 0x14
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    jal RotTransPers
     addiu $a1, $s0, 0x8
    addu $s1, $v0, $zero
    lw $v0, 0x14($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B2130
     nop
    jal SetPolyF4
     addu $a0, $s0, $zero
    lui $a2, 0x2
    ori $a2, $a2, 0x2
    addu $a1, $s0, $zero
    ori $v0, $zero, 0xFF
    lui $a0, 0x2
    sb $v0, 0x4($s0)
    sb $v0, 0x5($s0)
    sb $v0, 0x6($s0)
    lbu $v0, 0x7($s0)
    lw $v1, 0x8($s0)
    ori $v0, $v0, 0x2
    sb $v0, 0x7($s0)
    lw $v0, 0x8($s0)
    addiu $v1, $v1, 0x2
    sw $v1, 0xC($s0)
    lw $v1, 0x8($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a2
    sw $v0, 0x10($s0)
    sw $v1, 0x14($s0)
    addiu $s0, $s0, 0x18
    sra $a0, $s1, 2
    sll $a0, $a0, 2
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
.L801B2130:
    lui $at, %hi(battle_packet_pointer)
    sw $s0, %lo(battle_packet_pointer)($at)
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_siva 801B2150 DrawShivaLine
# WHAT IT DOES: Draws a line, half clear, from white to grey. Nothing is known to call it.
# HOW: The first place is brought to the screen twice, as the library takes three.
# Entry: the two places; the matrix is set already. Exit: the battle's packet pointer.
.section .text.DrawShivaLine, "ax", @progbits
.globl DrawShivaLine
DrawShivaLine:
    addiu $sp, $sp, -0x38
    addu $a2, $a1, $zero
    addu $a1, $a0, $zero
    sw $s0, 0x28($sp)
    lui $s0, %hi(battle_packet_pointer)
    lw $s0, %lo(battle_packet_pointer)($s0)
    addiu $v0, $sp, 0x20
    sw $v0, 0x18($sp)
    addiu $v0, $sp, 0x24
    sw $ra, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $v0, 0x1C($sp)
    addiu $a3, $s0, 0x8
    addiu $v0, $s0, 0x10
    sw $a3, 0x10($sp)
    jal RotTransPers3
     sw $v0, 0x14($sp)
    addu $s1, $v0, $zero
    lw $v0, 0x24($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B2204
     nop
    jal SetLineG2
     addu $a0, $s0, $zero
    addu $a1, $s0, $zero
    ori $v0, $zero, 0xFF
    sb $v0, 0x4($s0)
    sb $v0, 0x5($s0)
    sb $v0, 0x6($s0)
    ori $v0, $zero, 0x80
    sra $a0, $s1, 2
    sll $a0, $a0, 2
    lbu $v1, 0x7($s0)
    addiu $a0, $a0, 0x70
    sb $v0, 0xC($s0)
    sb $v0, 0xD($s0)
    sb $v0, 0xE($s0)
    ori $v1, $v1, 0x2
    sb $v1, 0x7($s0)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $s0, $s0, 0x14
    jal AddPrim
     addu $a0, $a0, $v0
.L801B2204:
    lui $at, %hi(battle_packet_pointer)
    sw $s0, %lo(battle_packet_pointer)($at)
    lw $ra, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_siva 801B2224 DrawShivaSnow
# WHAT IT DOES: Moves and draws all the snow of one frame.
# HOW: Each flake is pushed, drawn by its own routine where it will be, and moved there. Its step loses a quarter in each frame. A flake goes when
#      its frames are used up, when it is too far away or when it reaches the ground.
# Entry: nothing. Exit: how many flakes there were.
.section .text.DrawShivaSnow, "ax", @progbits
.globl DrawShivaSnow
DrawShivaSnow:
    addiu $sp, $sp, -0x30
    sw $s5, 0x24($sp)
    addu $s5, $zero, $zero
    sw $s4, 0x20($sp)
    lui $s4, %hi(D_1F800004)
    sw $s0, 0x10($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $a0, $s0, $zero
    sw $ra, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    jal SetRotMatrix
     sw $s1, 0x14($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    ori $s6, $zero, 0x9C40
    lui $v0, %hi(shiva_snowflakes)
    addiu $v0, $v0, %lo(shiva_snowflakes)
    addiu $s1, $v0, 0x2
    addu $s0, $zero, $zero
    addu $s2, $v0, $zero
    addiu $s3, $s2, 0x4
.L801B2284:
    lh $v0, 0x0($s1)
    nop
    beq $v0, $zero, .L801B244C
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B22B0
     nop
    jal PushShivaSnowflake
     addu $a0, $s2, $zero
.L801B22B0:
    lui $at, %hi(D_801F13B8)
    addu $at, $at, $s0
    lhu $v0, %lo(D_801F13B8)($at)
    lui $at, %hi(D_801F13C0)
    addu $at, $at, $s0
    lhu $v1, %lo(D_801F13C0)($at)
    nop
    addu $v0, $v0, $v1
    sh $v0, %lo(D_1F800000)($s4)
    lui $at, %hi(D_801F13BA)
    addu $at, $at, $s0
    lhu $v0, %lo(D_801F13BA)($at)
    lui $at, %hi(D_801F13C2)
    addu $at, $at, $s0
    lhu $v1, %lo(D_801F13C2)($at)
    nop
    addu $v0, $v0, $v1
    sh $v0, %lo(D_1F800002)($s4)
    lui $at, %hi(D_801F13BC)
    addu $at, $at, $s0
    lhu $v0, %lo(D_801F13BC)($at)
    lui $at, %hi(D_801F13C4)
    addu $at, $at, $s0
    lhu $v1, %lo(D_801F13C4)($at)
    addu $a0, $s4, $zero
    addu $v0, $v0, $v1
    sh $v0, %lo(D_1F800004)($s4)
    lui $at, %hi(D_801F13C8)
    addu $at, $at, $s0
    lw $v0, %lo(D_801F13C8)($at)
    lh $a2, 0x0($s1)
    jalr $v0
     addu $a1, $s3, $zero
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B2448
     nop
    lwl $v0, %lo(D_1F800003)($s4)
    lwr $v0, %lo(D_1F800000)($s4)
    lwl $v1, %lo(D_1F800007)($s4)
    lwr $v1, %lo(D_1F800004)($s4)
    swl $v0, 0x3($s3)
    swr $v0, 0x0($s3)
    swl $v1, 0x7($s3)
    swr $v1, 0x4($s3)
    lui $at, %hi(D_801F13C0)
    addu $at, $at, $s0
    lhu $v1, %lo(D_801F13C0)($at)
    lui $at, %hi(D_801F13C2)
    addu $at, $at, $s0
    lhu $a0, %lo(D_801F13C2)($at)
    sll $v0, $v1, 16
    sra $v0, $v0, 18
    subu $v1, $v1, $v0
    sll $v0, $a0, 16
    sra $v0, $v0, 18
    lui $at, %hi(D_801F13C0)
    addu $at, $at, $s0
    sh $v1, %lo(D_801F13C0)($at)
    lui $at, %hi(D_801F13C4)
    addu $at, $at, $s0
    lhu $v1, %lo(D_801F13C4)($at)
    subu $a0, $a0, $v0
    lui $at, %hi(D_801F13C2)
    addu $at, $at, $s0
    sh $a0, %lo(D_801F13C2)($at)
    sll $v0, $v1, 16
    sra $v0, $v0, 18
    subu $v1, $v1, $v0
    lui $at, %hi(D_801F13C4)
    addu $at, $at, $s0
    sh $v1, %lo(D_801F13C4)($at)
    lhu $v0, 0x0($s1)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x2($s2)
    lui $at, %hi(D_801F13B8)
    addu $at, $at, $s0
    lhu $v0, %lo(D_801F13B8)($at)
    nop
    addiu $v0, $v0, 0x4E20
    andi $v0, $v0, 0xFFFF
    sltu $v0, $s6, $v0
    bne $v0, $zero, .L801B2444
     nop
    lui $at, %hi(D_801F13BC)
    addu $at, $at, $s0
    lhu $v0, %lo(D_801F13BC)($at)
    nop
    addiu $v0, $v0, 0x4E20
    andi $v0, $v0, 0xFFFF
    sltu $v0, $s6, $v0
    bne $v0, $zero, .L801B2444
     nop
    lui $at, %hi(D_801F13BA)
    addu $at, $at, $s0
    lh $v0, %lo(D_801F13BA)($at)
    nop
    blez $v0, .L801B2448
     nop
.L801B2444:
    sh $zero, 0x0($s1)
.L801B2448:
    addiu $s5, $s5, 0x1
.L801B244C:
    addiu $s1, $s1, 0x18
    addiu $s0, $s0, 0x18
    addiu $s2, $s2, 0x18
    lui $v0, %hi(D_801F2676)
    addiu $v0, $v0, %lo(D_801F2676)
    slt $v0, $s1, $v0
    bne $v0, $zero, .L801B2284
     addiu $s3, $s3, 0x18
    addu $v0, $s5, $zero
    lw $ra, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_siva 801B249C ClearShivaSnow
# WHAT IT DOES: Takes all the snow away.
# HOW: A flake without frames is a free place.
# Entry: nothing. Exit: nothing.
.section .text.ClearShivaSnow, "ax", @progbits
.globl ClearShivaSnow
ClearShivaSnow:
    ori $v0, $zero, 0x12A8
.L801B24A0:
    lui $at, %hi(D_801F13B6)
    addu $at, $at, $v0
    sh $zero, %lo(D_801F13B6)($at)
    addiu $v0, $v0, -0x18
    bgez $v0, .L801B24A0
     nop
    jr $ra
     nop

# @routine m_siva 801B24C0 AddShivaSnowflake
# WHAT IT DOES: Adds one flake of snow.
# HOW: It takes the first free place in the list. All forces count for it.
# Entry: its place, its step, how many frames it stays. Exit: the flake, or 0 when the list is full.
.section .text.AddShivaSnowflake, "ax", @progbits
.globl AddShivaSnowflake
AddShivaSnowflake:
    addu $t4, $a0, $zero
    addu $t5, $a1, $zero
    addu $v1, $zero, $zero
    addiu $t6, $zero, -0x1
    lui $v0, %hi(D_801F13B8)
    addiu $v0, $v0, %lo(D_801F13B8)
    addiu $t3, $v0, -0x4
    addiu $a3, $v0, -0x2
    addiu $t1, $v0, 0x8
    addu $t0, $v0, $zero
    addu $t2, $zero, $zero
.L801B24EC:
    lh $v0, 0x0($a3)
    nop
    bne $v0, $zero, .L801B2554
     addiu $v1, $v1, 0x1
    lwl $v0, 0x3($t4)
    lwr $v0, 0x0($t4)
    lwl $v1, 0x7($t4)
    lwr $v1, 0x4($t4)
    swl $v0, 0x3($t0)
    swr $v0, 0x0($t0)
    swl $v1, 0x7($t0)
    swr $v1, 0x4($t0)
    lwl $v0, 0x3($t5)
    lwr $v0, 0x0($t5)
    lwl $v1, 0x7($t5)
    lwr $v1, 0x4($t5)
    swl $v0, 0x3($t1)
    swr $v0, 0x0($t1)
    swl $v1, 0x7($t1)
    swr $v1, 0x4($t1)
    addu $v0, $t3, $zero
    lui $at, %hi(shiva_snowflakes)
    addu $at, $at, $t2
    sh $t6, %lo(shiva_snowflakes)($at)
    j .L801B2574
     sh $a2, 0x0($a3)
.L801B2554:
    addiu $t3, $t3, 0x18
    addiu $a3, $a3, 0x18
    addiu $t1, $t1, 0x18
    addiu $t0, $t0, 0x18
    slti $v0, $v1, 0xC8
    bne $v0, $zero, .L801B24EC
     addiu $t2, $t2, 0x18
    addu $v0, $zero, $zero
.L801B2574:
    jr $ra
     nop

# @routine m_siva 801B257C AddShivaSnowForce
# WHAT IT DOES: Puts a new force into the first free place of the list in use. Nothing is known to call it.
# HOW: Looks at five places; one of the kind 0 is free.
# Entry: the kind. Exit: the force, or 0 when no place is free.
.section .text.AddShivaSnowForce, "ax", @progbits
.globl AddShivaSnowForce
AddShivaSnowForce:
    addu $a1, $zero, $zero
    lui $v1, %hi(shiva_snow_forces)
    lw $v1, %lo(shiva_snow_forces)($v1)
.L801B2588:
    nop
    lh $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L801B25A8
     addu $v0, $v1, $zero
    sh $a0, 0x0($v0)
    j .L801B25BC
     sh $zero, 0x2($v0)
.L801B25A8:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x5
    bne $v0, $zero, .L801B2588
     addiu $v1, $v1, 0x14
    addu $v0, $zero, $zero
.L801B25BC:
    jr $ra
     nop
