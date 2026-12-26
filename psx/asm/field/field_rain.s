# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800AB4AC RainInit
# WHAT IT DOES: Makes the rain's drops and lines ready in one buffer.
# HOW: Every drop starts off, with a life of 0 to 7 so that they do not all fall at once. The lines are dark and
#      are added to the picture behind them.
# Entry: the buffer. Exit: nothing.
.section .text.RainInit, "ax", @progbits
.globl RainInit
RainInit:
    addiu $sp, $sp, -0x38
    sw $s4, 0x28($sp)
    addu $s4, $a0, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $zero, $zero
    sw $s5, 0x2C($sp)
    ori $s5, $zero, 0x10
    sw $s3, 0x24($sp)
    addu $s3, $s4, $zero
    sw $s2, 0x20($sp)
    addu $s2, $zero, $zero
    sw $ra, 0x30($sp)
    sw $s0, 0x18($sp)
.L800AB4E0:
    sll $v0, $s1, 2
    lui $at, %hi(D_800E42EE)
    addiu $at, $at, %lo(D_800E42EE)
    addu $at, $at, $s2
    sh $zero, 0x0($at)
    lui $at, %hi(D_800E42EA)
    addiu $at, $at, %lo(D_800E42EA)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    bgez $s1, .L800AB510
     addu $v1, $s1, $zero
    addiu $v1, $s1, 0x7
.L800AB510:
    lui $v0, 0x1
    ori $v0, $v0, 0x749C
    sll $s0, $s1, 4
    addu $s0, $s0, $v0
    addu $s0, $s4, $s0
    sra $v0, $v1, 3
    sll $v0, $v0, 3
    subu $v0, $s1, $v0
    lui $at, %hi(D_800E42E8)
    addiu $at, $at, %lo(D_800E42E8)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal SetLineF2
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    lui $at, 0x1
    addu $at, $s3, $at
    sb $s5, 0x74A0($at)
    lui $at, 0x1
    addu $at, $s3, $at
    sb $s5, 0x74A1($at)
    lui $at, 0x1
    addu $at, $s3, $at
    sb $s5, 0x74A2($at)
    addiu $s3, $s3, 0x10
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x40
    bne $v0, $zero, .L800AB4E0
     addiu $s2, $s2, 0x18
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    addu $a2, $zero, $zero
    jal GetTPage
     addu $a3, $zero, $zero
    lui $a0, 0x1
    ori $a0, $a0, 0x7490
    sw $zero, 0x10($sp)
    addu $a0, $s4, $a0
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal SetDrawMode
     andi $a3, $v0, 0xFFFF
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

# @routine field 800AB5E8 RainDraw
# WHAT IT DOES: Draws the rain.
# HOW: Projects both ends of every drop that falls and links its line, then the drawing mode before them all.
# Entry: the ordering table's entry, the first line, the view's matrix, the drawing mode. Exit: nothing.
.section .text.RainDraw, "ax", @progbits
.globl RainDraw
RainDraw:
    addiu $sp, $sp, -0x40
    sw $s6, 0x30($sp)
    addu $s6, $a0, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $a1, $zero
    sw $s0, 0x18($sp)
    addu $s0, $a2, $zero
    sw $s7, 0x34($sp)
    addu $s7, $a3, $zero
    sw $ra, 0x38($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    jal PushMatrix
     sw $s2, 0x20($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $s4, $zero, $zero
    addiu $s5, $sp, 0x14
    lui $v0, %hi(rain_drops)
    addiu $v0, $v0, %lo(rain_drops)
    addiu $s3, $v0, 0x8
    addu $s2, $v0, $zero
    addu $s0, $zero, $zero
.L800AB650:
    lui $at, %hi(D_800E42EE)
    addiu $at, $at, %lo(D_800E42EE)
    addu $at, $at, $s0
    lh $v1, 0x0($at)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800AB6A0
     addiu $s0, $s0, 0x18
    addu $a0, $s2, $zero
    addiu $a1, $s1, 0x8
    addiu $a2, $sp, 0x10
    jal RotTransPers
     addu $a3, $s5, $zero
    addu $a0, $s3, $zero
    addiu $a1, $s1, 0xC
    addiu $a2, $sp, 0x10
    jal RotTransPers
     addu $a3, $s5, $zero
    addu $a0, $s6, $zero
    jal AddPrim
     addu $a1, $s1, $zero
.L800AB6A0:
    addiu $s1, $s1, 0x10
    addiu $s3, $s3, 0x18
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0x40
    bne $v0, $zero, .L800AB650
     addiu $s2, $s2, 0x18
    jal PopMatrix
     nop
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    lui $a1, 0xFF00
    lw $v1, 0x0($s7)
    lw $v0, 0x0($s6)
    and $v1, $v1, $a1
    and $v0, $v0, $a0
    or $v1, $v1, $v0
    sw $v1, 0x0($s7)
    lw $v0, 0x0($s6)
    and $a0, $s7, $a0
    and $v0, $v0, $a1
    or $v0, $v0, $a0
    sw $v0, 0x0($s6)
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

# @routine field 800AB728 RainMove
# WHAT IT DOES: Lets the rain fall for one picture.
# HOW: The rain grows or fades by one step a picture, and a quarter of that many drops may fall. A drop that is
#      done gets a new place around the player from the table of chance numbers and falls for 8 pictures.
# Entry: nothing. Exit: nothing.
.section .text.RainMove, "ax", @progbits
.globl RainMove
RainMove:
    lui $v0, %hi(rainSetting)
    lbu $v0, %lo(rainSetting)($v0)
    nop
    andi $v0, $v0, 0x80
    bne $v0, $zero, .L800AB75C
     ori $v0, $zero, 0xFF
    lui $v0, %hi(rain_level)
    lbu $v0, %lo(rain_level)($v0)
    nop
    beq $v0, $zero, .L800AB778
     addiu $v0, $v0, -0x1
    j .L800AB770
     nop
.L800AB75C:
    lui $v1, %hi(rain_level)
    lbu $v1, %lo(rain_level)($v1)
    nop
    beq $v1, $v0, .L800AB778
     addiu $v0, $v1, 0x1
.L800AB770:
    lui $at, %hi(rain_level)
    sb $v0, %lo(rain_level)($at)
.L800AB778:
    ori $t4, $zero, 0x1
    lui $v0, %hi(rain_drops)
    addiu $v0, $v0, %lo(rain_drops)
    addiu $a3, $v0, 0x10
    addu $t1, $v0, $zero
    addiu $t0, $t1, 0x14
    addu $a2, $zero, $zero
    lui $v0, %hi(rain_level)
    lbu $v0, %lo(rain_level)($v0)
    lui $v1, %hi(player_model)
    lh $v1, %lo(player_model)($v1)
    srl $t3, $v0, 2
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $t2, $v0, 2
.L800AB7B4:
    lh $v0, 0x0($a3)
    nop
    bne $v0, $zero, .L800AB948
     sll $v0, $t3, 1
    addu $v0, $v0, $t3
    sll $v0, $v0, 3
    lui $v1, %hi(D_800E42E8)
    addiu $v1, $v1, %lo(D_800E42E8)
    addu $v0, $v0, $v1
    slt $v0, $a3, $v0
    beq $v0, $zero, .L800AB934
     nop
    lui $at, %hi(D_800E42EA)
    addiu $at, $at, %lo(D_800E42EA)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    lui $at, %hi(D_800E42EE)
    addiu $at, $at, %lo(D_800E42EE)
    addu $at, $at, $a2
    sh $t4, 0x0($at)
    addiu $v0, $v0, 0x1
    sh $v0, 0x12($t1)
    ori $v0, $zero, 0x7
    sh $v0, 0x0($a3)
    lui $at, %hi(D_800E42EA)
    addiu $at, $at, %lo(D_800E42EA)
    addu $at, $at, $a2
    lh $v0, 0x0($at)
    lui $at, %hi(D_80074EB0)
    addiu $at, $at, %lo(D_80074EB0)
    addu $at, $at, $t2
    lw $v1, 0x0($at)
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    lui $at, %hi(D_800E42EA)
    addiu $at, $at, %lo(D_800E42EA)
    addu $at, $at, $a2
    lbu $v0, 0x0($at)
    sra $v1, $v1, 12
    lui $at, %hi(random_numbers)
    addiu $at, $at, %lo(random_numbers)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    andi $a1, $a1, 0xFF
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x600
    lui $at, %hi(D_800E42E0)
    addiu $at, $at, %lo(D_800E42E0)
    addu $at, $at, $a2
    sh $v1, 0x0($at)
    lui $at, %hi(D_80074EB4)
    addiu $at, $at, %lo(D_80074EB4)
    addu $at, $at, $t2
    lw $v1, 0x0($at)
    lui $at, %hi(random_numbers)
    addiu $at, $at, %lo(random_numbers)
    addu $at, $at, $a1
    lbu $a0, 0x0($at)
    sra $v1, $v1, 12
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v1, $v1, $v0
    lui $at, %hi(D_800E42E0)
    addiu $at, $at, %lo(D_800E42E0)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    addiu $v1, $v1, -0x600
    lui $at, %hi(D_800E42E2)
    addiu $at, $at, %lo(D_800E42E2)
    addu $at, $at, $a2
    sh $v1, 0x0($at)
    lui $at, %hi(D_800E42E2)
    addiu $at, $at, %lo(D_800E42E2)
    addu $at, $at, $a2
    lhu $v1, 0x0($at)
    lui $at, %hi(rain_drops)
    addiu $at, $at, %lo(rain_drops)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    lui $at, %hi(D_800E42DA)
    addiu $at, $at, %lo(D_800E42DA)
    addu $at, $at, $a2
    sh $v1, 0x0($at)
    lui $at, %hi(D_80074EB8)
    addiu $at, $at, %lo(D_80074EB8)
    addu $at, $at, $t2
    lw $v0, 0x0($at)
    nop
    sra $v0, $v0, 12
    addiu $v0, $v0, -0x300
    j .L800AB948
     sh $v0, 0x0($t0)
.L800AB934:
    sh $t4, 0x0($a3)
    lui $at, %hi(D_800E42EE)
    addiu $at, $at, %lo(D_800E42EE)
    addu $at, $at, $a2
    sh $zero, 0x0($at)
.L800AB948:
    lhu $v0, 0x0($a3)
    lhu $v1, 0x0($t0)
    andi $v0, $v0, 0x7
    sll $v0, $v0, 7
    addu $v1, $v1, $v0
    lui $at, %hi(D_800E42E4)
    addiu $at, $at, %lo(D_800E42E4)
    addu $at, $at, $a2
    sh $v1, 0x0($at)
    lhu $v0, 0x0($a3)
    lhu $v1, 0x0($t0)
    addiu $t0, $t0, 0x18
    andi $v0, $v0, 0x7
    sll $v0, $v0, 7
    addiu $v0, $v0, 0x100
    addu $v1, $v1, $v0
    lui $at, %hi(D_800E42DC)
    addiu $at, $at, %lo(D_800E42DC)
    addu $at, $at, $a2
    sh $v1, 0x0($at)
    lhu $v0, 0x0($a3)
    addiu $a3, $a3, 0x18
    addiu $a2, $a2, 0x18
    addiu $v0, $v0, -0x1
    sh $v0, 0x10($t1)
    lui $v0, %hi(D_800E48E8)
    addiu $v0, $v0, %lo(D_800E48E8)
    slt $v0, $a3, $v0
    bne $v0, $zero, .L800AB7B4
     addiu $t1, $t1, 0x18
    jr $ra
     nop
