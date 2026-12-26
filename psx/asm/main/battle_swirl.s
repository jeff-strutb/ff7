# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 80013C9C SwirlStep
# WHAT IT DOES: Works out the next picture of the swirl.
# HOW: Shows the picture drawn last. For 47 steps the pieces are laid over the old picture, each fifth
#      time brighter. After that they grow darker, and at step 79 the swirl turns itself off. The
#      corners are turned 3 further and made larger by an amount that grows, and the new places are
#      written into the pieces.
# Entry: the swirl's memory at 8019C000. Exit: the list to draw is its current one.
.section .text.SwirlStep, "ax", @progbits
.globl SwirlStep
SwirlStep:
    addiu $sp, $sp, -0x40
    lui $a0, %hi(swirl_copy_area)
    addiu $a0, $a0, %lo(swirl_copy_area)
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x8
    sw $ra, 0x3C($sp)
    sw $s6, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    jal MoveImage
     sw $s0, 0x20($sp)
    lui $a0, 0x8019
    lui $v1, %hi(D_8019DA94)
    lw $v1, %lo(D_8019DA94)($v1)
    ori $a0, $a0, 0xC000
    addiu $v1, $v1, 0x1
    lui $at, %hi(D_8019DA94)
    sw $v1, %lo(D_8019DA94)($at)
    andi $v1, $v1, 0x1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $a1, $v0, 2
    lui $v1, %hi(D_8019DA9C)
    lw $v1, %lo(D_8019DA9C)($v1)
    addu $s5, $a1, $a0
    lui $at, %hi(D_8019D5E8)
    sw $s5, %lo(D_8019D5E8)($at)
    addiu $v0, $v1, 0x1
    slti $v1, $v1, 0x2F
    lui $at, %hi(D_8019DA9C)
    sw $v0, %lo(D_8019DA9C)($at)
    bne $v1, $zero, .L80013DF8
     addu $s3, $zero, $zero
    lui $v0, %hi(D_8019DAA4)
    lw $v0, %lo(D_8019DAA4)($v0)
    nop
    beq $v0, $zero, .L80013D64
     addiu $v0, $v0, -0x1
    lui $at, %hi(D_8019DAA4)
    sw $v0, %lo(D_8019DAA4)($at)
    addu $s3, $zero, $zero
.L80013D64:
    lui $at, %hi(D_8019C00B)
    addu $at, $a1, $at
    lbu $v1, %lo(D_8019C00B)($at)
    lui $v0, %hi(D_8019DAA4)
    lw $v0, %lo(D_8019DAA4)($v0)
    addu $t1, $zero, $zero
    sb $v1, 0x13($sp)
    sb $v0, 0x10($sp)
    sb $v0, 0x11($sp)
    sb $v0, 0x12($sp)
.L80013D8C:
    addu $s0, $zero, $zero
    addu $t0, $t1, $zero
    addu $a3, $s5, $zero
.L80013D98:
    addu $v0, $t0, $a3
    lwl $v1, 0x13($sp)
    lwr $v1, 0x10($sp)
    nop
    swl $v1, 0xB($v0)
    swr $v1, 0x8($v0)
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L80013D98
     addiu $a3, $a3, 0x118
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x7
    bne $v0, $zero, .L80013D8C
     addiu $t1, $t1, 0x28
    lui $v0, %hi(D_8019DA9C)
    lw $v0, %lo(D_8019DA9C)($v0)
    nop
    slti $v0, $v0, 0x4F
    bne $v0, $zero, .L80013E80
     nop
    lui $at, %hi(blank_picture)
    sh $zero, %lo(blank_picture)($at)
    j .L80013E84
     lui $a0, 0x8019
.L80013DF8:
    addu $s2, $zero, $zero
.L80013DFC:
    addu $s0, $zero, $zero
    addu $s1, $s2, $zero
.L80013E04:
    lui $v0, 0x6666
    lui $a1, %hi(D_8019DA9C)
    lw $a1, %lo(D_8019DA9C)($a1)
    ori $v0, $v0, 0x6667
    mult $a1, $v0
    ori $a0, $zero, 0x2
    addiu $a2, $zero, -0x40
    addu $a3, $zero, $zero
    sll $v0, $s0, 5
    and $a2, $v0, $a2
    addiu $s0, $s0, 0x1
    sra $v0, $a1, 31
    mfhi $t2
    sra $v1, $t2, 1
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    subu $a1, $a1, $v0
    sltiu $a1, $a1, 0x1
    subu $a1, $zero, $a1
    jal GetTPage
     andi $a1, $a1, 0x3
    addu $v1, $s5, $s1
    sh $v0, 0x1A($v1)
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L80013E04
     addiu $s1, $s1, 0x118
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x7
    bne $v0, $zero, .L80013DFC
     addiu $s2, $s2, 0x28
.L80013E80:
    lui $a0, 0x8019
.L80013E84:
    ori $a0, $a0, 0xDA0C
    lui $s0, %hi(swirl_matrix)
    addiu $s0, $s0, %lo(swirl_matrix)
    jal RotMatrix
     addu $a1, $s0, $zero
    addu $a0, $s0, $zero
    lui $a1, 0x8019
    jal ScaleMatrix
     ori $a1, $a1, 0xDA14
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $s3, $zero, $zero
    lui $s6, 0x8019
    ori $s6, $s6, 0xD8AC
    lui $s4, 0x8019
    ori $s4, $s4, 0xD5EC
    lui $v0, %hi(D_8019DA10)
    lhu $v0, %lo(D_8019DA10)($v0)
    lui $a0, %hi(D_8019DA98)
    lw $a0, %lo(D_8019DA98)($a0)
    lui $v1, %hi(D_8019DA18)
    lw $v1, %lo(D_8019DA18)($v1)
    addiu $v0, $v0, -0x3
    lui $at, %hi(D_8019DA10)
    sh $v0, %lo(D_8019DA10)($at)
    addiu $v0, $a0, 0xA
    sra $a0, $a0, 4
    lui $at, %hi(D_8019DA98)
    sw $v0, %lo(D_8019DA98)($at)
    lui $v0, %hi(D_8019DA14)
    lw $v0, %lo(D_8019DA14)($v0)
    addu $v1, $v1, $a0
    lui $at, %hi(D_8019DA18)
    sw $v1, %lo(D_8019DA18)($at)
    addu $v0, $v0, $a0
    lui $at, %hi(D_8019DA14)
    sw $v0, %lo(D_8019DA14)($at)
.L80013F20:
    addu $s0, $zero, $zero
    addu $s2, $s6, $zero
    addu $s1, $s4, $zero
.L80013F2C:
    addu $a0, $s1, $zero
    addu $a1, $s2, $zero
    addiu $a2, $sp, 0x18
    jal RotTransPers
     addiu $a3, $sp, 0x1C
    addiu $s2, $s2, 0x20
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xB
    bne $v0, $zero, .L80013F2C
     addiu $s1, $s1, 0x40
    addiu $s6, $s6, 0x4
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x8
    bne $v0, $zero, .L80013F20
     addiu $s4, $s4, 0x8
    addu $a0, $s5, $zero
    jal ClearOTag
     ori $a1, $zero, 0x1
    addu $s3, $zero, $zero
    ori $s2, $zero, 0x4
    addu $s1, $zero, $zero
.L80013F80:
    addu $s0, $zero, $zero
    sll $s4, $s3, 2
    sll $a1, $s0, 3
.L80013F8C:
    addu $a1, $a1, $s0
    sll $a1, $a1, 2
    subu $a1, $a1, $s0
    sll $a1, $a1, 3
    addu $a2, $a1, $s5
    sll $a0, $s0, 5
    addu $v0, $s4, $a0
    addu $a2, $s1, $a2
    addiu $t0, $s0, 0x1
    sll $a3, $t0, 5
    lui $at, %hi(D_8019D8AC)
    addu $at, $v0, $at
    lhu $v1, %lo(D_8019D8AC)($at)
    addu $a0, $s2, $a0
    sh $v1, 0xC($a2)
    lui $at, %hi(D_8019D8AE)
    addu $at, $v0, $at
    lhu $v0, %lo(D_8019D8AE)($at)
    addu $v1, $s4, $a3
    sh $v0, 0xE($a2)
    lui $at, %hi(D_8019D8AC)
    addu $at, $v1, $at
    lhu $v0, %lo(D_8019D8AC)($at)
    addiu $a1, $a1, 0x4
    sh $v0, 0x14($a2)
    lui $at, %hi(D_8019D8AE)
    addu $at, $v1, $at
    lhu $v0, %lo(D_8019D8AE)($at)
    addu $a1, $s5, $a1
    sh $v0, 0x16($a2)
    lui $at, %hi(D_8019D8AC)
    addu $at, $a0, $at
    lhu $v0, %lo(D_8019D8AC)($at)
    addu $a1, $a1, $s1
    sh $v0, 0x1C($a2)
    lui $at, %hi(D_8019D8AE)
    addu $at, $a0, $at
    lhu $v0, %lo(D_8019D8AE)($at)
    addu $a3, $s2, $a3
    sh $v0, 0x1E($a2)
    lui $at, %hi(D_8019D8AC)
    addu $at, $a3, $at
    lhu $v0, %lo(D_8019D8AC)($at)
    addu $s0, $t0, $zero
    sh $v0, 0x24($a2)
    lui $at, %hi(D_8019D8AE)
    addu $at, $a3, $at
    lhu $v0, %lo(D_8019D8AE)($at)
    addu $a0, $s5, $zero
    jal AddPrim
     sh $v0, 0x26($a2)
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L80013F8C
     sll $a1, $s0, 3
    addiu $s2, $s2, 0x4
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x7
    bne $v0, $zero, .L80013F80
     addiu $s1, $s1, 0x28
    lw $ra, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine main 800140A4 SwirlDraw
# WHAT IT DOES: Goes on with the swirl. The blank of the screen calls it.
# HOW: At each second blank it draws the list that is ready and works out the next one.
# Entry: nothing. Exit: nothing.
.section .text.SwirlDraw, "ax", @progbits
.globl SwirlDraw
SwirlDraw:
    lui $v0, %hi(D_8019DAA0)
    lw $v0, %lo(D_8019DAA0)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_8019DAA0)
    sw $v0, %lo(D_8019DAA0)($at)
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800140E4
     nop
    lui $a0, %hi(D_8019D5E8)
    lw $a0, %lo(D_8019D5E8)($a0)
    jal DrawOTag
     nop
    jal SwirlStep
     nop
.L800140E4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 800140F4 SwirlStart
# WHAT IT DOES: Starts the swirl.
# HOW: Sets the screen to one picture, with the drawing going straight to the other. Copies the old
#      picture strip by strip with the bit set that lets it be blended. Then it sets up the corners,
#      the pieces and the numbers of the turn, and leaves the rest to the blank of the screen.
# Entry: screen_buffer says which picture is shown. Exit: blank_picture is 3.
.section .text.SwirlStart, "ax", @progbits
.globl SwirlStart
SwirlStart:
    addiu $sp, $sp, -0x58
    sw $ra, 0x54($sp)
    sw $fp, 0x50($sp)
    sw $s7, 0x4C($sp)
    sw $s6, 0x48($sp)
    sw $s5, 0x44($sp)
    sw $s4, 0x40($sp)
    sw $s3, 0x3C($sp)
    sw $s2, 0x38($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    lui $at, %hi(blank_picture)
    sh $zero, %lo(blank_picture)($at)
    jal VSync
     addu $a0, $zero, $zero
    lui $a0, 0x8019
    jal GetDispEnv
     ori $a0, $a0, 0xDA80
    lui $a0, 0x8019
    ori $a0, $a0, 0xDA80
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xE8
    ori $a3, $zero, 0x140
    lui $s0, %hi(D_8019DA8A)
    lh $s0, %lo(D_8019DA8A)($s0)
    ori $v0, $zero, 0xF0
    sw $v0, 0x10($sp)
    slti $s0, $s0, 0x11
    xori $s0, $s0, 0x1
    subu $s0, $zero, $s0
    jal SetDefDispEnv
     andi $s0, $s0, 0x18
    lui $a0, 0x8019
    ori $a0, $a0, 0xDA24
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xF0
    ori $a3, $zero, 0x140
    ori $v0, $zero, 0xE0
    jal SetDefDrawEnv
     sw $v0, 0x10($sp)
    lui $a0, 0x8019
    ori $v0, $zero, 0x1
    lui $at, %hi(D_8019DA8A)
    sh $s0, %lo(D_8019DA8A)($at)
    lui $at, %hi(D_8019DA91)
    sb $zero, %lo(D_8019DA91)($at)
    lui $at, %hi(D_8019DA3A)
    sb $zero, %lo(D_8019DA3A)($at)
    lui $at, %hi(D_8019DA3B)
    sb $v0, %lo(D_8019DA3B)($at)
    lui $at, %hi(D_8019DA3C)
    sb $zero, %lo(D_8019DA3C)($at)
    lui $at, %hi(D_8019DA38)
    sh $zero, %lo(D_8019DA38)($at)
    jal PutDispEnv
     ori $a0, $a0, 0xDA80
    lui $a0, 0x8019
    jal PutDrawEnv
     ori $a0, $a0, 0xDA24
    ori $a0, $zero, 0x9F
    jal SetGeomOffset
     ori $a1, $zero, 0x77
    jal SetGeomScreen
     ori $a0, $zero, 0x1E0
    lui $v0, %hi(screen_buffer)
    lhu $v0, %lo(screen_buffer)($v0)
    lui $at, %hi(D_8019DAA0)
    sw $zero, %lo(D_8019DAA0)($at)
    bne $v0, $zero, .L8001423C
     addu $s1, $zero, $zero
    addiu $a0, $sp, 0x18
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xF0
    ori $v0, $zero, 0x8
    sh $v0, 0x1A($sp)
    ori $v0, $zero, 0x140
    sh $v0, 0x1C($sp)
    ori $v0, $zero, 0xE0
    sh $zero, 0x18($sp)
    jal MoveImage
     sh $v0, 0x1E($sp)
    addu $s1, $zero, $zero
.L8001423C:
    lui $s5, 0x8000
    ori $s5, $s5, 0x8000
    ori $s3, $zero, 0xF0
.L80014248:
    lwl $v0, 0x1B($sp)
    lwr $v0, 0x18($sp)
    lwl $v1, 0x1F($sp)
    lwr $v1, 0x1C($sp)
    swl $v0, 0x23($sp)
    swr $v0, 0x20($sp)
    swl $v1, 0x27($sp)
    swr $v1, 0x24($sp)
    addu $s0, $s4, $zero
    lui $s4, 0x801B
    ori $s4, $s4, 0x8000
    ori $v0, $zero, 0x140
    sh $v0, 0x1C($sp)
    ori $v0, $zero, 0x4A
    sh $v0, 0x1E($sp)
    andi $v0, $s1, 0x1
    sh $zero, 0x18($sp)
    beq $v0, $zero, .L80014298
     sh $s3, 0x1A($sp)
    lui $s4, 0x801B
.L80014298:
    jal DrawSync
     addu $a0, $zero, $zero
    blez $s1, .L800142D4
     addu $v1, $s0, $zero
    addu $s2, $zero, $zero
.L800142AC:
    lw $v0, 0x0($v1)
    addiu $s2, $s2, 0x1
    or $v0, $v0, $s5
    sw $v0, 0x0($v1)
    slti $v0, $s2, 0x2E40
    bne $v0, $zero, .L800142AC
     addiu $v1, $v1, 0x4
    addiu $a0, $sp, 0x20
    jal LoadImage
     addu $a1, $s0, $zero
.L800142D4:
    slti $v0, $s1, 0x3
    beq $v0, $zero, .L800142E8
     addiu $a0, $sp, 0x18
    jal StoreImage
     addu $a1, $s4, $zero
.L800142E8:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x4
    bne $v0, $zero, .L80014248
     addiu $s3, $s3, 0x4A
    addu $s2, $zero, $zero
    lui $a3, 0x8019
    ori $a3, $a3, 0xD5EC
    addiu $a2, $zero, -0x70
    ori $v0, $zero, 0x820
    lui $at, %hi(D_8019DA14)
    sw $v0, %lo(D_8019DA14)($at)
    lui $at, %hi(D_8019DA18)
    sw $v0, %lo(D_8019DA18)($at)
    ori $v0, $zero, 0x1000
    lui $at, %hi(D_8019DA1C)
    sw $v0, %lo(D_8019DA1C)($at)
    ori $v0, $zero, 0x4
    lui $at, %hi(D_8019DA98)
    sw $v0, %lo(D_8019DA98)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_8019DA0C)
    sh $zero, %lo(D_8019DA0C)($at)
    lui $at, %hi(D_8019DA0E)
    sh $zero, %lo(D_8019DA0E)($at)
    lui $at, %hi(D_8019DA10)
    sh $zero, %lo(D_8019DA10)($at)
    lui $at, %hi(D_8019DA9C)
    sw $zero, %lo(D_8019DA9C)($at)
    lui $at, %hi(D_8019DAA4)
    sw $v0, %lo(D_8019DAA4)($at)
.L80014360:
    addu $s1, $zero, $zero
    addu $a1, $a2, $zero
    addiu $a0, $zero, -0xA0
    sll $v1, $s2, 3
.L80014370:
    addu $v0, $v1, $a3
    sh $a0, 0x0($v0)
    addiu $a0, $a0, 0x20
    lui $at, %hi(D_8019D5EE)
    addu $at, $v1, $at
    sh $a1, %lo(D_8019D5EE)($at)
    lui $at, %hi(D_8019D5F0)
    addu $at, $v1, $at
    sh $zero, %lo(D_8019D5F0)($at)
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0xB
    bne $v0, $zero, .L80014370
     addiu $v1, $v1, 0x40
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x8
    bne $v0, $zero, .L80014360
     addiu $a2, $a2, 0x20
    lui $t0, 0x8019
    ori $t0, $t0, 0xC000
    sw $t0, 0x28($sp)
    addu $s2, $zero, $zero
    ori $fp, $zero, 0x80
    ori $s7, $zero, 0x27
    ori $s6, $zero, 0x8
    addu $s5, $zero, $zero
.L800143D4:
    addu $s1, $zero, $zero
    lw $s4, 0x28($sp)
    ori $s3, $zero, 0x4
.L800143E0:
    lw $t0, 0x28($sp)
    nop
    addu $s0, $t0, $s3
    addu $s0, $s0, $s5
    jal SetPolyFT4
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    addu $a0, $s0, $zero
    jal SetShadeTex
     addu $a1, $zero, $zero
    addu $v0, $s5, $s4
    addiu $s4, $s4, 0x118
    sll $v1, $s1, 5
    addiu $s1, $s1, 0x1
    andi $v1, $v1, 0x3F
    addiu $a0, $v1, 0x1F
    sb $fp, 0x8($v0)
    sb $fp, 0x9($v0)
    sb $fp, 0xA($v0)
    sb $v1, 0x10($v0)
    sb $s6, 0x11($v0)
    sb $a0, 0x18($v0)
    sb $s6, 0x19($v0)
    sb $v1, 0x20($v0)
    sb $s7, 0x21($v0)
    sb $a0, 0x28($v0)
    sb $s7, 0x29($v0)
    slti $v0, $s1, 0xA
    bne $v0, $zero, .L800143E0
     addiu $s3, $s3, 0x118
    addiu $s7, $s7, 0x20
    addiu $s6, $s6, 0x20
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x7
    bne $v0, $zero, .L800143D4
     addiu $s5, $s5, 0x28
    lui $a0, 0x8019
    ori $a0, $a0, 0xCAF4
    lui $a1, 0x8019
    ori $a1, $a1, 0xC000
    jal CopyWords
     ori $a2, $zero, 0xAF4
    jal SwirlStep
     nop
    ori $v0, $zero, 0x3
    lui $at, %hi(blank_picture)
    sh $v0, %lo(blank_picture)($at)
    lw $ra, 0x54($sp)
    lw $fp, 0x50($sp)
    lw $s7, 0x4C($sp)
    lw $s6, 0x48($sp)
    lw $s5, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop
