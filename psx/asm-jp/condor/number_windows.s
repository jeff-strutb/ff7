# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine condor 800A2D68 UpdateFortUnitCounts
# WHAT IT DOES: Writes the numbers of units left on both sides to the window's texture.
# HOW: Splits each number into two digits, copies their pictures side by side and loads them, own units above enemies.
# Entry: nothing. Exit: nothing.
.section .text.UpdateFortUnitCounts, "ax", @progbits
.globl UpdateFortUnitCounts
UpdateFortUnitCounts:
    addiu $sp, $sp, -0x20
    ori $v0, $zero, 0xF
    lui $v1, %hi(D_80129F78)
    addiu $v1, $v1, %lo(D_80129F78)
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
.L800A2D80:
    sw $zero, 0x0($v1)
    addiu $v0, $v0, -0x1
    bgez $v0, .L800A2D80
     addiu $v1, $v1, -0x4
    lui $v0, %hi(fort_ally_count)
    lw $v0, %lo(fort_ally_count)($v0)
    lui $at, %hi(fort_digit_count)
    sh $zero, %lo(fort_digit_count)($at)
    lui $at, %hi(fort_split_number)
    sw $v0, %lo(fort_split_number)($at)
    jal TakeNextFortDigit
     ori $a0, $zero, 0xA
    ori $a0, $zero, 0x1
    jal TakeNextFortDigit
     sb $v0, 0x10($sp)
    lbu $v1, 0x10($sp)
    sb $v0, 0x11($sp)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800A2E04
     sll $v1, $v1, 2
    addu $a1, $zero, $zero
    lui $a2, 0x8019
    ori $a2, $a2, 0x8880
    lui $a0, %hi(fort_text_pixels)
    addiu $a0, $a0, %lo(fort_text_pixels)
.L800A2DE4:
    addu $v0, $v1, $a2
    addiu $v1, $v1, 0x80
    lw $v0, 0x0($v0)
    addiu $a1, $a1, 0x1
    sw $v0, 0x0($a0)
    slti $v0, $a1, 0x8
    bne $v0, $zero, .L800A2DE4
     addiu $a0, $a0, 0x8
.L800A2E04:
    lbu $v1, 0x11($sp)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800A2E50
     addu $a2, $zero, $zero
    lui $t0, %hi(fort_text_pixels)
    addiu $t0, $t0, %lo(fort_text_pixels)
    lui $a3, 0x8019
    ori $a3, $a3, 0x8880
    sll $a1, $v1, 2
    ori $a0, $zero, 0x4
.L800A2E2C:
    addu $v0, $a1, $a3
    addiu $a1, $a1, 0x80
    addu $v1, $a0, $t0
    lw $v0, 0x0($v0)
    addiu $a2, $a2, 0x1
    sw $v0, 0x0($v1)
    slti $v0, $a2, 0x8
    bne $v0, $zero, .L800A2E2C
     addiu $a0, $a0, 0x8
.L800A2E50:
    lui $a0, %hi(fort_picture_area)
    addiu $a0, $a0, %lo(fort_picture_area)
    lui $s0, %hi(fort_text_pixels)
    addiu $s0, $s0, %lo(fort_text_pixels)
    ori $v0, $zero, 0x3C8
    sh $v0, 0x0($a0)
    ori $v0, $zero, 0x10
    lui $at, %hi(D_8012AF3E)
    sh $v0, %lo(D_8012AF3E)($at)
    ori $v0, $zero, 0x4
    lui $at, %hi(D_8012AF40)
    sh $v0, %lo(D_8012AF40)($at)
    ori $v0, $zero, 0x8
    lui $at, %hi(D_8012AF42)
    sh $v0, %lo(D_8012AF42)($at)
    jal LoadImage
     addu $a1, $s0, $zero
    jal DrawSync
     addu $a0, $zero, $zero
    ori $v0, $zero, 0x1F
    addiu $s0, $s0, 0x7C
.L800A2EA4:
    sw $zero, 0x0($s0)
    addiu $v0, $v0, -0x1
    bgez $v0, .L800A2EA4
     addiu $s0, $s0, -0x4
    lui $v0, %hi(fort_enemy_count)
    lw $v0, %lo(fort_enemy_count)($v0)
    lui $at, %hi(fort_digit_count)
    sh $zero, %lo(fort_digit_count)($at)
    lui $at, %hi(fort_split_number)
    sw $v0, %lo(fort_split_number)($at)
    jal TakeNextFortDigit
     ori $a0, $zero, 0xA
    ori $a0, $zero, 0x1
    jal TakeNextFortDigit
     sb $v0, 0x10($sp)
    lbu $v1, 0x10($sp)
    sb $v0, 0x11($sp)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800A2F28
     sll $v1, $v1, 2
    addu $a1, $zero, $zero
    lui $a2, 0x8019
    ori $a2, $a2, 0x8880
    lui $a0, %hi(fort_text_pixels)
    addiu $a0, $a0, %lo(fort_text_pixels)
.L800A2F08:
    addu $v0, $v1, $a2
    addiu $v1, $v1, 0x80
    lw $v0, 0x0($v0)
    addiu $a1, $a1, 0x1
    sw $v0, 0x0($a0)
    slti $v0, $a1, 0x8
    bne $v0, $zero, .L800A2F08
     addiu $a0, $a0, 0x8
.L800A2F28:
    lbu $v1, 0x11($sp)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800A2F74
     addu $a2, $zero, $zero
    lui $t0, %hi(fort_text_pixels)
    addiu $t0, $t0, %lo(fort_text_pixels)
    lui $a3, 0x8019
    ori $a3, $a3, 0x8880
    sll $a1, $v1, 2
    ori $a0, $zero, 0x4
.L800A2F50:
    addu $v0, $a1, $a3
    addiu $a1, $a1, 0x80
    addu $v1, $a0, $t0
    lw $v0, 0x0($v0)
    addiu $a2, $a2, 0x1
    sw $v0, 0x0($v1)
    slti $v0, $a2, 0x8
    bne $v0, $zero, .L800A2F50
     addiu $a0, $a0, 0x8
.L800A2F74:
    lui $a0, %hi(fort_picture_area)
    addiu $a0, $a0, %lo(fort_picture_area)
    lui $a1, %hi(fort_text_pixels)
    addiu $a1, $a1, %lo(fort_text_pixels)
    ori $v0, $zero, 0x3C8
    sh $v0, 0x0($a0)
    ori $v0, $zero, 0x28
    lui $at, %hi(D_8012AF3E)
    sh $v0, %lo(D_8012AF3E)($at)
    ori $v0, $zero, 0x4
    lui $at, %hi(D_8012AF40)
    sh $v0, %lo(D_8012AF40)($at)
    ori $v0, $zero, 0x8
    lui $at, %hi(D_8012AF42)
    sh $v0, %lo(D_8012AF42)($at)
    jal LoadImage
     nop
    jal DrawSync
     addu $a0, $zero, $zero
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine condor 800A2FD4 SetFortUnitTitle
# WHAT IT DOES: Writes the name and the number of a unit to the window's texture.
# HOW: The names stand in a sheet of six lines; the number's two digits go beside the name. While a unit is being hired
#      the number is the next one of its kind. Without a kind the line is cleared with an empty name.
# Entry: the kind of unit or -1, its slot or -1 for a name without a number. Exit: nothing.
.section .text.SetFortUnitTitle, "ax", @progbits
.globl SetFortUnitTitle
SetFortUnitTitle:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $zero, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    addiu $a2, $zero, -0x1
    bne $a0, $a2, .L800A3060
     sw $ra, 0x20($sp)
    addu $a2, $zero, $zero
    lui $t1, %hi(fort_text_pixels)
    addiu $t1, $t1, %lo(fort_text_pixels)
    lui $t0, 0x8019
    ori $t0, $t0, 0x40
    ori $a3, $zero, 0x7000
.L800A3014:
    addu $a1, $zero, $zero
    addu $a0, $a3, $zero
    sll $v0, $s0, 2
    addu $v1, $v0, $t1
.L800A3024:
    addiu $s0, $s0, 0x1
    addu $v0, $a0, $t0
    addiu $a0, $a0, 0x4
    lw $v0, 0x0($v0)
    addiu $a1, $a1, 0x1
    sw $v0, 0x0($v1)
    slti $v0, $a1, 0xB
    bne $v0, $zero, .L800A3024
     addiu $v1, $v1, 0x4
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0x10
    bne $v0, $zero, .L800A3014
     addiu $a3, $a3, 0x80
    j .L800A31FC
     nop
.L800A3060:
    sll $v0, $a1, 16
    sra $v1, $v0, 16
    bne $v1, $a2, .L800A3080
     sll $v0, $v1, 4
    ori $v0, $zero, 0xB
    sb $v0, 0x10($sp)
    j .L800A3104
     sb $v0, 0x11($sp)
.L800A3080:
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800BE8E1)
    addiu $at, $at, %lo(D_800BE8E1)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    lui $v1, %hi(fort_state)
    lw $v1, %lo(fort_state)($v1)
    lui $at, %hi(fort_split_number)
    sw $v0, %lo(fort_split_number)($at)
    ori $v0, $zero, 0x7
    bne $v1, $v0, .L800A30D0
     nop
    lui $at, %hi(next_fort_unit_numbers)
    addiu $at, $at, %lo(next_fort_unit_numbers)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(fort_split_number)
    sw $v0, %lo(fort_split_number)($at)
.L800A30D0:
    lui $at, %hi(fort_digit_count)
    sh $zero, %lo(fort_digit_count)($at)
    jal TakeNextFortDigit
     ori $a0, $zero, 0xA
    ori $a0, $zero, 0x1
    jal TakeNextFortDigit
     sb $v0, 0x10($sp)
    lbu $v1, 0x10($sp)
    sb $v0, 0x11($sp)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800A3108
     lui $v0, 0x2AAA
    sb $zero, 0x10($sp)
.L800A3104:
    lui $v0, 0x2AAA
.L800A3108:
    ori $v0, $v0, 0xAAAB
    sll $a0, $s1, 16
    sra $a1, $a0, 16
    mult $a1, $v0
    lui $t2, 0x8019
    ori $t2, $t2, 0x9040
    lui $t1, 0x8019
    ori $t1, $t1, 0x8080
    addu $t0, $zero, $zero
    lui $t3, %hi(fort_text_pixels)
    addiu $t3, $t3, %lo(fort_text_pixels)
    sll $v0, $s0, 2
    addu $a3, $v0, $t3
    sra $a0, $a0, 31
    mfhi $v1
    subu $v1, $v1, $a0
    sll $a0, $v1, 16
    sra $a0, $a0, 13
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $a1, $a1, $v0
    sll $a1, $a1, 16
    sra $a1, $a1, 7
    addu $a0, $a0, $a1
    sll $a0, $a0, 2
.L800A3170:
    addu $a1, $zero, $zero
    addu $a2, $a0, $zero
    sll $v0, $s0, 2
    addu $v1, $v0, $t3
.L800A3180:
    addiu $a3, $a3, 0x4
    addiu $s0, $s0, 0x1
    addu $v0, $a2, $t2
    addiu $a2, $a2, 0x4
    lw $v0, 0x0($v0)
    addiu $a1, $a1, 0x1
    sw $v0, 0x0($v1)
    slti $v0, $a1, 0x8
    bne $v0, $zero, .L800A3180
     addiu $v1, $v1, 0x4
    lbu $v0, 0x10($sp)
    addiu $s0, $s0, 0x3
    sll $v0, $v0, 2
    addu $v0, $v0, $t0
    addu $v0, $v0, $t1
    lw $v0, 0x0($v0)
    addiu $a0, $a0, 0x80
    sw $v0, 0x0($a3)
    lbu $v0, 0x11($sp)
    addiu $a3, $a3, 0x4
    sll $v0, $v0, 2
    addu $v0, $v0, $t0
    addu $v0, $v0, $t1
    lw $v0, 0x0($v0)
    addiu $t0, $t0, 0x80
    sw $v0, 0x0($a3)
    addiu $a3, $a3, 0x4
    sw $zero, 0x0($a3)
    slti $v0, $t0, 0x800
    bne $v0, $zero, .L800A3170
     addiu $a3, $a3, 0x4
.L800A31FC:
    lui $a0, %hi(fort_title_area)
    addiu $a0, $a0, %lo(fort_title_area)
    lui $a1, %hi(fort_text_pixels)
    addiu $a1, $a1, %lo(fort_text_pixels)
    ori $v0, $zero, 0x3AA
    sh $v0, 0x0($a0)
    ori $v0, $zero, 0x3
    lui $at, %hi(D_8012AF4E)
    sh $v0, %lo(D_8012AF4E)($at)
    ori $v0, $zero, 0x16
    lui $at, %hi(D_8012AF50)
    sh $v0, %lo(D_8012AF50)($at)
    ori $v0, $zero, 0x10
    lui $at, %hi(D_8012AF52)
    sh $v0, %lo(D_8012AF52)($at)
    jal LoadImage
     nop
    jal DrawSync
     addu $a0, $zero, $zero
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine condor 800A3260 TakeNextFortDigit
# WHAT IT DOES: Takes the next digit off the number in fort_split_number.
# HOW: Divides the number by the value of the place and keeps the rest. A leading zero gives 255, a blank, but the last
#      digit of the number 0 gives 0. fort_digit_count counts the digits that were not blank. The original has this both as a
#      routine and copied into the routines below.
# Entry: the value of the place: 1, 10, 100 and so on. Exit: the digit, or 255 for a blank.
.section .text.TakeNextFortDigit, "ax", @progbits
.globl TakeNextFortDigit
TakeNextFortDigit:
    lui $a2, %hi(fort_split_number)
    lw $a2, %lo(fort_split_number)($a2)
    nop
    bne $a2, $zero, .L800A3298
     nop
    lui $v0, %hi(fort_digit_count)
    lh $v0, %lo(fort_digit_count)($v0)
    nop
    bne $v0, $zero, .L800A3290
     xori $v0, $a0, 0x1
    j .L800A32C8
     sltu $v0, $zero, $v0
.L800A3290:
    j .L800A32FC
     addu $v0, $zero, $zero
.L800A3298:
    divu $zero, $a2, $a0
    bne $a0, $zero, .L800A32A8
     nop
    break 7
.L800A32A8:
    mflo $a1
    nop
    bne $a1, $zero, .L800A32D4
     mult $a1, $a0
    lui $v0, %hi(fort_digit_count)
    lh $v0, %lo(fort_digit_count)($v0)
    nop
    sltiu $v0, $v0, 0x1
.L800A32C8:
    subu $v0, $zero, $v0
    j .L800A32FC
     andi $v0, $v0, 0xFF
.L800A32D4:
    lui $v1, %hi(fort_digit_count)
    lhu $v1, %lo(fort_digit_count)($v1)
    andi $v0, $a1, 0xFF
    addiu $v1, $v1, 0x1
    lui $at, %hi(fort_digit_count)
    sh $v1, %lo(fort_digit_count)($at)
    mflo $v1
    subu $v1, $a2, $v1
    lui $at, %hi(fort_split_number)
    sw $v1, %lo(fort_split_number)($at)
.L800A32FC:
    jr $ra
     nop

# @routine condor 800A3304 SetHireMoney
# WHAT IT DOES: Writes the money that is left and the price of a kind of unit to the hiring window's texture.
# HOW: Splits both into digits, puts the two letters of the currency behind them and copies the pictures.
# Entry: the kind's entry in the data file. Exit: fort_price is the price.
.section .text.SetHireMoney, "ax", @progbits
.globl SetHireMoney
SetHireMoney:
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    ori $t0, $zero, 0x1FF
    lui $v0, %hi(D_8012AF38)
    addiu $v0, $v0, %lo(D_8012AF38)
.L800A3318:
    sw $zero, 0x0($v0)
    addiu $t0, $t0, -0x1
    bgez $t0, .L800A3318
     addiu $v0, $v0, -0x4
    lui $a2, 0xF
    lui $a1, %hi(fort_money)
    lw $a1, %lo(fort_money)($a1)
    lui $at, %hi(fort_digit_count)
    sh $zero, %lo(fort_digit_count)($at)
    lui $at, %hi(fort_split_number)
    sw $a1, %lo(fort_split_number)($at)
    beq $a1, $zero, .L800A336C
     ori $a2, $a2, 0x4240
    divu $zero, $a1, $a2
    bne $a2, $zero, .L800A335C
     nop
    break 7
.L800A335C:
    mflo $v1
    nop
    bne $v1, $zero, .L800A3374
     mult $v1, $a2
.L800A336C:
    j .L800A3390
     ori $v1, $zero, 0xFF
.L800A3374:
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_digit_count)
    sh $v0, %lo(fort_digit_count)($at)
    mflo $v0
    subu $v0, $a1, $v0
    lui $at, %hi(fort_split_number)
    sw $v0, %lo(fort_split_number)($at)
.L800A3390:
    lui $a1, 0x1
    lui $a2, %hi(fort_split_number)
    lw $a2, %lo(fort_split_number)($a2)
    ori $a1, $a1, 0x86A0
    bne $a2, $zero, .L800A33C4
     sb $v1, 0x10($sp)
    lui $v0, %hi(fort_digit_count)
    lh $v0, %lo(fort_digit_count)($v0)
    nop
    beq $v0, $zero, .L800A3428
     ori $v1, $zero, 0xFF
    j .L800A3428
     addu $v1, $zero, $zero
.L800A33C4:
    divu $zero, $a2, $a1
    bne $a1, $zero, .L800A33D4
     nop
    break 7
.L800A33D4:
    mflo $v1
    nop
    bne $v1, $zero, .L800A3400
     mult $v1, $a1
    lui $v0, %hi(fort_digit_count)
    lh $v0, %lo(fort_digit_count)($v0)
    nop
    bne $v0, $zero, .L800A3428
     addu $v1, $zero, $zero
    j .L800A3428
     ori $v1, $zero, 0xFF
.L800A3400:
    lui $v0, %hi(fort_digit_count)
    lhu $v0, %lo(fort_digit_count)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_digit_count)
    sh $v0, %lo(fort_digit_count)($at)
    mflo $v0
    subu $v0, $a2, $v0
    lui $at, %hi(fort_split_number)
    sw $v0, %lo(fort_split_number)($at)
.L800A3428:
    lui $a1, %hi(fort_split_number)
    lw $a1, %lo(fort_split_number)($a1)
    ori $a2, $zero, 0x2710
    bne $a1, $zero, .L800A3458
     sb $v1, 0x11($sp)
    lui $v0, %hi(fort_digit_count)
    lh $v0, %lo(fort_digit_count)($v0)
    nop
    beq $v0, $zero, .L800A34BC
     ori $v1, $zero, 0xFF
    j .L800A34BC
     addu $v1, $zero, $zero
.L800A3458:
    divu $zero, $a1, $a2
    bne $a2, $zero, .L800A3468
     nop
    break 7
.L800A3468:
    mflo $v1
    nop
    bne $v1, $zero, .L800A3494
     mult $v1, $a2
    lui $v0, %hi(fort_digit_count)
    lh $v0, %lo(fort_digit_count)($v0)
    nop
    bne $v0, $zero, .L800A34BC
     addu $v1, $zero, $zero
    j .L800A34BC
     ori $v1, $zero, 0xFF
.L800A3494:
    lui $v0, %hi(fort_digit_count)
    lhu $v0, %lo(fort_digit_count)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_digit_count)
    sh $v0, %lo(fort_digit_count)($at)
    mflo $v0
    subu $v0, $a1, $v0
    lui $at, %hi(fort_split_number)
    sw $v0, %lo(fort_split_number)($at)
.L800A34BC:
    lui $a1, %hi(fort_split_number)
    lw $a1, %lo(fort_split_number)($a1)
    ori $a2, $zero, 0x3E8
    bne $a1, $zero, .L800A34EC
     sb $v1, 0x12($sp)
    lui $v0, %hi(fort_digit_count)
    lh $v0, %lo(fort_digit_count)($v0)
    nop
    beq $v0, $zero, .L800A3550
     ori $v1, $zero, 0xFF
    j .L800A3550
     addu $v1, $zero, $zero
.L800A34EC:
    divu $zero, $a1, $a2
    bne $a2, $zero, .L800A34FC
     nop
    break 7
.L800A34FC:
    mflo $v1
    nop
    bne $v1, $zero, .L800A3528
     mult $v1, $a2
    lui $v0, %hi(fort_digit_count)
    lh $v0, %lo(fort_digit_count)($v0)
    nop
    bne $v0, $zero, .L800A3550
     addu $v1, $zero, $zero
    j .L800A3550
     ori $v1, $zero, 0xFF
.L800A3528:
    lui $v0, %hi(fort_digit_count)
    lhu $v0, %lo(fort_digit_count)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_digit_count)
    sh $v0, %lo(fort_digit_count)($at)
    mflo $v0
    subu $v0, $a1, $v0
    lui $at, %hi(fort_split_number)
    sw $v0, %lo(fort_split_number)($at)
.L800A3550:
    lui $a1, %hi(fort_split_number)
    lw $a1, %lo(fort_split_number)($a1)
    ori $a2, $zero, 0x64
    bne $a1, $zero, .L800A3580
     sb $v1, 0x13($sp)
    lui $v0, %hi(fort_digit_count)
    lh $v0, %lo(fort_digit_count)($v0)
    nop
    beq $v0, $zero, .L800A35E4
     ori $v1, $zero, 0xFF
    j .L800A35E4
     addu $v1, $zero, $zero
.L800A3580:
    divu $zero, $a1, $a2
    bne $a2, $zero, .L800A3590
     nop
    break 7
.L800A3590:
    mflo $v1
    nop
    bne $v1, $zero, .L800A35BC
     mult $v1, $a2
    lui $v0, %hi(fort_digit_count)
    lh $v0, %lo(fort_digit_count)($v0)
    nop
    bne $v0, $zero, .L800A35E4
     addu $v1, $zero, $zero
    j .L800A35E4
     ori $v1, $zero, 0xFF
.L800A35BC:
    lui $v0, %hi(fort_digit_count)
    lhu $v0, %lo(fort_digit_count)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_digit_count)
    sh $v0, %lo(fort_digit_count)($at)
    mflo $v0
    subu $v0, $a1, $v0
    lui $at, %hi(fort_split_number)
    sw $v0, %lo(fort_split_number)($at)
.L800A35E4:
    lui $a1, %hi(fort_split_number)
    lw $a1, %lo(fort_split_number)($a1)
    ori $a2, $zero, 0xA
    bne $a1, $zero, .L800A3614
     sb $v1, 0x14($sp)
    lui $v0, %hi(fort_digit_count)
    lh $v0, %lo(fort_digit_count)($v0)
    nop
    beq $v0, $zero, .L800A3678
     ori $v1, $zero, 0xFF
    j .L800A3678
     addu $v1, $zero, $zero
.L800A3614:
    divu $zero, $a1, $a2
    bne $a2, $zero, .L800A3624
     nop
    break 7
.L800A3624:
    mflo $v1
    nop
    bne $v1, $zero, .L800A3650
     mult $v1, $a2
    lui $v0, %hi(fort_digit_count)
    lh $v0, %lo(fort_digit_count)($v0)
    nop
    bne $v0, $zero, .L800A3678
     addu $v1, $zero, $zero
    j .L800A3678
     ori $v1, $zero, 0xFF
.L800A3650:
    lui $v0, %hi(fort_digit_count)
    lhu $v0, %lo(fort_digit_count)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_digit_count)
    sh $v0, %lo(fort_digit_count)($at)
    mflo $v0
    subu $v0, $a1, $v0
    lui $at, %hi(fort_split_number)
    sw $v0, %lo(fort_split_number)($at)
.L800A3678:
    sb $v1, 0x15($sp)
    lui $v1, %hi(fort_split_number)
    lw $v1, %lo(fort_split_number)($v1)
    nop
    bne $v1, $zero, .L800A3698
     ori $v0, $zero, 0x1
    j .L800A36F4
     addu $a2, $zero, $zero
.L800A3698:
    divu $zero, $v1, $v0
    bne $v0, $zero, .L800A36A8
     nop
    break 7
.L800A36A8:
    mflo $a1
    nop
    bne $a1, $zero, .L800A36D4
     addu $a2, $a1, $zero
    lui $v0, %hi(fort_digit_count)
    lh $v0, %lo(fort_digit_count)($v0)
    nop
    bne $v0, $zero, .L800A36F4
     addu $a2, $zero, $zero
    j .L800A36F4
     ori $a2, $zero, 0xFF
.L800A36D4:
    lui $v0, %hi(fort_digit_count)
    lhu $v0, %lo(fort_digit_count)($v0)
    subu $v1, $v1, $a1
    lui $at, %hi(fort_split_number)
    sw $v1, %lo(fort_split_number)($at)
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_digit_count)
    sh $v0, %lo(fort_digit_count)($at)
.L800A36F4:
    addu $t0, $zero, $zero
    ori $t5, $zero, 0xFF
    ori $t4, $zero, 0xA
    lui $t3, %hi(fort_money_pixels)
    addiu $t3, $t3, %lo(fort_money_pixels)
    lui $t2, 0x8019
    ori $t2, $t2, 0x8880
    addiu $t1, $sp, 0x10
    ori $v0, $zero, 0x8B
    sb $v0, 0x17($sp)
    ori $v0, $zero, 0x8C
    sb $a2, 0x16($sp)
    sb $v0, 0x18($sp)
.L800A3728:
    lbu $v0, 0x0($t1)
    nop
    beq $v0, $t5, .L800A3780
     addiu $a1, $t0, 0xA
    addu $v1, $v0, $zero
    slti $v0, $v1, 0x80
    bne $v0, $zero, .L800A3750
     addu $a3, $zero, $zero
    andi $v0, $v1, 0x7F
    addiu $v1, $v0, 0x100
.L800A3750:
    sll $a2, $v1, 2
    andi $a1, $a1, 0xFF
.L800A3758:
    addu $v1, $a2, $t2
    addiu $a2, $a2, 0x80
    sll $v0, $a1, 2
    addiu $a3, $a3, 0x1
    lw $v1, 0x0($v1)
    addu $v0, $v0, $t3
    sw $v1, 0x0($v0)
    slti $v0, $a3, 0x8
    bne $v0, $zero, .L800A3758
     addu $a1, $a1, $t4
.L800A3780:
    addiu $t0, $t0, 0x1
    slti $v0, $t0, 0x9
    bne $v0, $zero, .L800A3728
     addiu $t1, $t1, 0x1
    lhu $v0, 0x0($a0)
    lhu $a0, 0x0($a0)
    lui $at, %hi(fort_digit_count)
    sh $zero, %lo(fort_digit_count)($at)
    lui $at, %hi(fort_price)
    sw $v0, %lo(fort_price)($at)
    lui $at, %hi(fort_split_number)
    sw $a0, %lo(fort_split_number)($at)
    beq $a0, $zero, .L800A37D8
     ori $a1, $zero, 0x3E8
    divu $zero, $a0, $a1
    bne $a1, $zero, .L800A37C8
     nop
    break 7
.L800A37C8:
    mflo $v1
    nop
    bne $v1, $zero, .L800A37E0
     mult $v1, $a1
.L800A37D8:
    j .L800A37FC
     ori $v1, $zero, 0xFF
.L800A37E0:
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_digit_count)
    sh $v0, %lo(fort_digit_count)($at)
    mflo $v0
    subu $v0, $a0, $v0
    lui $at, %hi(fort_split_number)
    sw $v0, %lo(fort_split_number)($at)
.L800A37FC:
    lui $a0, %hi(fort_split_number)
    lw $a0, %lo(fort_split_number)($a0)
    ori $a1, $zero, 0x64
    bne $a0, $zero, .L800A382C
     sb $v1, 0x10($sp)
    lui $v0, %hi(fort_digit_count)
    lh $v0, %lo(fort_digit_count)($v0)
    nop
    beq $v0, $zero, .L800A3890
     ori $v1, $zero, 0xFF
    j .L800A3890
     addu $v1, $zero, $zero
.L800A382C:
    divu $zero, $a0, $a1
    bne $a1, $zero, .L800A383C
     nop
    break 7
.L800A383C:
    mflo $v1
    nop
    bne $v1, $zero, .L800A3868
     mult $v1, $a1
    lui $v0, %hi(fort_digit_count)
    lh $v0, %lo(fort_digit_count)($v0)
    nop
    bne $v0, $zero, .L800A3890
     addu $v1, $zero, $zero
    j .L800A3890
     ori $v1, $zero, 0xFF
.L800A3868:
    lui $v0, %hi(fort_digit_count)
    lhu $v0, %lo(fort_digit_count)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_digit_count)
    sh $v0, %lo(fort_digit_count)($at)
    mflo $v0
    subu $v0, $a0, $v0
    lui $at, %hi(fort_split_number)
    sw $v0, %lo(fort_split_number)($at)
.L800A3890:
    lui $a0, %hi(fort_split_number)
    lw $a0, %lo(fort_split_number)($a0)
    ori $a1, $zero, 0xA
    bne $a0, $zero, .L800A38C0
     sb $v1, 0x11($sp)
    lui $v0, %hi(fort_digit_count)
    lh $v0, %lo(fort_digit_count)($v0)
    nop
    beq $v0, $zero, .L800A3924
     ori $v1, $zero, 0xFF
    j .L800A3924
     addu $v1, $zero, $zero
.L800A38C0:
    divu $zero, $a0, $a1
    bne $a1, $zero, .L800A38D0
     nop
    break 7
.L800A38D0:
    mflo $v1
    nop
    bne $v1, $zero, .L800A38FC
     mult $v1, $a1
    lui $v0, %hi(fort_digit_count)
    lh $v0, %lo(fort_digit_count)($v0)
    nop
    bne $v0, $zero, .L800A3924
     addu $v1, $zero, $zero
    j .L800A3924
     ori $v1, $zero, 0xFF
.L800A38FC:
    lui $v0, %hi(fort_digit_count)
    lhu $v0, %lo(fort_digit_count)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_digit_count)
    sh $v0, %lo(fort_digit_count)($at)
    mflo $v0
    subu $v0, $a0, $v0
    lui $at, %hi(fort_split_number)
    sw $v0, %lo(fort_split_number)($at)
.L800A3924:
    sb $v1, 0x12($sp)
    lui $v1, %hi(fort_split_number)
    lw $v1, %lo(fort_split_number)($v1)
    nop
    bne $v1, $zero, .L800A3944
     ori $v0, $zero, 0x1
    j .L800A39A0
     addu $a1, $zero, $zero
.L800A3944:
    divu $zero, $v1, $v0
    bne $v0, $zero, .L800A3954
     nop
    break 7
.L800A3954:
    mflo $a0
    nop
    bne $a0, $zero, .L800A3980
     addu $a1, $a0, $zero
    lui $v0, %hi(fort_digit_count)
    lh $v0, %lo(fort_digit_count)($v0)
    nop
    bne $v0, $zero, .L800A39A0
     addu $a1, $zero, $zero
    j .L800A39A0
     ori $a1, $zero, 0xFF
.L800A3980:
    lui $v0, %hi(fort_digit_count)
    lhu $v0, %lo(fort_digit_count)($v0)
    subu $v1, $v1, $a0
    lui $at, %hi(fort_split_number)
    sw $v1, %lo(fort_split_number)($at)
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_digit_count)
    sh $v0, %lo(fort_digit_count)($at)
.L800A39A0:
    addu $t0, $zero, $zero
    ori $t4, $zero, 0xFF
    ori $t3, $zero, 0xA
    lui $t2, %hi(fort_money_pixels)
    addiu $t2, $t2, %lo(fort_money_pixels)
    lui $t1, 0x8019
    ori $t1, $t1, 0x8880
    addiu $a3, $sp, 0x10
    ori $v0, $zero, 0x8B
    sb $v0, 0x14($sp)
    ori $v0, $zero, 0x8C
    sb $a1, 0x13($sp)
    sb $v0, 0x15($sp)
.L800A39D4:
    lbu $v0, 0x0($a3)
    nop
    beq $v0, $t4, .L800A3A2C
     addiu $a0, $t0, 0x7B
    addu $v1, $v0, $zero
    slti $v0, $v1, 0x80
    bne $v0, $zero, .L800A39FC
     addu $a2, $zero, $zero
    andi $v0, $v1, 0x7F
    addiu $v1, $v0, 0x100
.L800A39FC:
    sll $a1, $v1, 2
    andi $a0, $a0, 0xFF
.L800A3A04:
    addu $v1, $a1, $t1
    addiu $a1, $a1, 0x80
    sll $v0, $a0, 2
    addiu $a2, $a2, 0x1
    lw $v1, 0x0($v1)
    addu $v0, $v0, $t2
    sw $v1, 0x0($v0)
    slti $v0, $a2, 0x8
    bne $v0, $zero, .L800A3A04
     addu $a0, $a0, $t3
.L800A3A2C:
    addiu $t0, $t0, 0x1
    slti $v0, $t0, 0x6
    bne $v0, $zero, .L800A39D4
     addiu $a3, $a3, 0x1
    lui $a0, %hi(fort_picture_area)
    addiu $a0, $a0, %lo(fort_picture_area)
    ori $v0, $zero, 0x3E0
    sh $v0, 0x0($a0)
    ori $v0, $zero, 0xC0
    lui $at, %hi(D_8012AF3E)
    sh $v0, %lo(D_8012AF3E)($at)
    ori $v0, $zero, 0x14
    lui $at, %hi(D_8012AF40)
    sh $v0, %lo(D_8012AF40)($at)
    ori $v0, $zero, 0x20
    lui $a1, %hi(fort_money_pixels)
    addiu $a1, $a1, %lo(fort_money_pixels)
    lui $at, %hi(D_8012AF42)
    sh $v0, %lo(D_8012AF42)($at)
    jal LoadImage
     nop
    jal DrawSync
     addu $a0, $zero, $zero
    lw $ra, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine condor 800A3A98 SetHireNumbers
# WHAT IT DOES: Fills the hiring window for a kind of unit: its picture, health, attack and reach, then the prices.
# HOW: A table gives the place of the kind's picture in the sheet. A kind that cannot attack shows a dash. The reach is
#      a dash for none, 1, or from 1 to its value.
# Entry: the kind. Exit: hire_health_shift and hire_attack_shift are the shifts that bring the numbers of health and attack to the
#      middle.
.section .text.SetHireNumbers, "ax", @progbits
.globl SetHireNumbers
SetHireNumbers:
    addiu $sp, $sp, -0x50
    addu $a2, $a0, $zero
    sw $ra, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    lui $a1, %hi(D_800A0038)
    addiu $a1, $a1, %lo(D_800A0038)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    lwl $a0, 0xB($a1)
    lwr $a0, 0x8($a1)
    swl $v0, 0x23($sp)
    swr $v0, 0x20($sp)
    swl $v1, 0x27($sp)
    swr $v1, 0x24($sp)
    swl $a0, 0x2B($sp)
    swr $a0, 0x28($sp)
    lwl $v0, 0xF($a1)
    lwr $v0, 0xC($a1)
    lwl $v1, 0x13($a1)
    lwr $v1, 0x10($a1)
    lwl $a0, 0x17($a1)
    lwr $a0, 0x14($a1)
    swl $v0, 0x2F($sp)
    swr $v0, 0x2C($sp)
    swl $v1, 0x33($sp)
    swr $v1, 0x30($sp)
    swl $a0, 0x37($sp)
    swr $a0, 0x34($sp)
    lwl $v0, 0x1B($a1)
    lwr $v0, 0x18($a1)
    nop
    swl $v0, 0x3B($sp)
    swr $v0, 0x38($sp)
    lui $a3, 0x801A
    ori $a3, $a3, 0x8040
    lui $a0, %hi(hire_text_area)
    addiu $a0, $a0, %lo(hire_text_area)
    sll $v0, $a2, 16
    sra $v0, $v0, 15
    addiu $v1, $sp, 0x10
    addu $v0, $v0, $v1
    lbu $a1, 0x10($v0)
    lbu $v1, 0x11($v0)
    ori $v0, $zero, 0x3C0
    sh $v0, 0x0($a0)
    ori $v0, $zero, 0xC0
    lui $at, %hi(D_8012AF46)
    sh $v0, %lo(D_8012AF46)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(D_8012AF48)
    sh $v0, %lo(D_8012AF48)($at)
    ori $v0, $zero, 0x20
    addu $s0, $a2, $zero
    lui $at, %hi(D_8012AF4A)
    sh $v0, %lo(D_8012AF4A)($at)
    sll $a1, $a1, 1
    sll $v1, $v1, 9
    or $a1, $a1, $v1
    andi $a1, $a1, 0xFFFF
    sll $a1, $a1, 2
    jal LoadImage
     addu $a1, $a1, $a3
    jal DrawSync
     addu $a0, $zero, $zero
    ori $a3, $zero, 0x1FF
    lui $v0, %hi(D_8012A738)
    addiu $v0, $v0, %lo(D_8012A738)
.L800A3BB0:
    sw $zero, 0x0($v0)
    addiu $a3, $a3, -0x1
    bgez $a3, .L800A3BB0
     addiu $v0, $v0, -0x4
    lui $v1, %hi(D_80180000)
    lhu $v0, %lo(D_80180000)($v1)
    nop
    addu $s1, $v0, $v1
    sll $v0, $s0, 16
    sra $v0, $v0, 11
    addu $s1, $s1, $v0
    lbu $a0, 0x2($s1)
    lui $at, %hi(fort_digit_count)
    sh $zero, %lo(fort_digit_count)($at)
    lui $at, %hi(fort_split_number)
    sw $a0, %lo(fort_split_number)($at)
    beq $a0, $zero, .L800A3C18
     ori $a1, $zero, 0x64
    divu $zero, $a0, $a1
    bne $a1, $zero, .L800A3C08
     nop
    break 7
.L800A3C08:
    mflo $v1
    nop
    bne $v1, $zero, .L800A3C20
     mult $v1, $a1
.L800A3C18:
    j .L800A3C3C
     ori $v1, $zero, 0xFF
.L800A3C20:
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_digit_count)
    sh $v0, %lo(fort_digit_count)($at)
    mflo $v0
    subu $v0, $a0, $v0
    lui $at, %hi(fort_split_number)
    sw $v0, %lo(fort_split_number)($at)
.L800A3C3C:
    lui $a0, %hi(fort_split_number)
    lw $a0, %lo(fort_split_number)($a0)
    ori $a1, $zero, 0xA
    bne $a0, $zero, .L800A3C6C
     sb $v1, 0x10($sp)
    lui $v0, %hi(fort_digit_count)
    lh $v0, %lo(fort_digit_count)($v0)
    nop
    beq $v0, $zero, .L800A3CD0
     ori $v1, $zero, 0xFF
    j .L800A3CD0
     addu $v1, $zero, $zero
.L800A3C6C:
    divu $zero, $a0, $a1
    bne $a1, $zero, .L800A3C7C
     nop
    break 7
.L800A3C7C:
    mflo $v1
    nop
    bne $v1, $zero, .L800A3CA8
     mult $v1, $a1
    lui $v0, %hi(fort_digit_count)
    lh $v0, %lo(fort_digit_count)($v0)
    nop
    bne $v0, $zero, .L800A3CD0
     addu $v1, $zero, $zero
    j .L800A3CD0
     ori $v1, $zero, 0xFF
.L800A3CA8:
    lui $v0, %hi(fort_digit_count)
    lhu $v0, %lo(fort_digit_count)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_digit_count)
    sh $v0, %lo(fort_digit_count)($at)
    mflo $v0
    subu $v0, $a0, $v0
    lui $at, %hi(fort_split_number)
    sw $v0, %lo(fort_split_number)($at)
.L800A3CD0:
    sb $v1, 0x11($sp)
    lui $v1, %hi(fort_split_number)
    lw $v1, %lo(fort_split_number)($v1)
    nop
    bne $v1, $zero, .L800A3CF0
     ori $v0, $zero, 0x1
    j .L800A3D4C
     addu $a1, $zero, $zero
.L800A3CF0:
    divu $zero, $v1, $v0
    bne $v0, $zero, .L800A3D00
     nop
    break 7
.L800A3D00:
    mflo $a0
    nop
    bne $a0, $zero, .L800A3D2C
     addu $a1, $a0, $zero
    lui $v0, %hi(fort_digit_count)
    lh $v0, %lo(fort_digit_count)($v0)
    nop
    bne $v0, $zero, .L800A3D4C
     addu $a1, $zero, $zero
    j .L800A3D4C
     ori $a1, $zero, 0xFF
.L800A3D2C:
    lui $v0, %hi(fort_digit_count)
    lhu $v0, %lo(fort_digit_count)($v0)
    subu $v1, $v1, $a0
    lui $at, %hi(fort_split_number)
    sw $v1, %lo(fort_split_number)($at)
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_digit_count)
    sh $v0, %lo(fort_digit_count)($at)
.L800A3D4C:
    sb $a1, 0x12($sp)
    addu $a3, $zero, $zero
    ori $t4, $zero, 0xFF
    ori $t3, $zero, 0x6
    lui $t2, %hi(fort_text_pixels)
    addiu $t2, $t2, %lo(fort_text_pixels)
    lui $t1, 0x8019
    ori $t1, $t1, 0x8880
    addiu $t0, $sp, 0x10
.L800A3D70:
    lbu $v0, 0x0($t0)
    nop
    beq $v0, $t4, .L800A3DC4
     addu $a0, $a3, $zero
    addu $v1, $v0, $zero
    slti $v0, $v1, 0x80
    bne $v0, $zero, .L800A3D94
     addu $a2, $zero, $zero
    ori $v1, $v1, 0x80
.L800A3D94:
    sll $a1, $v1, 2
    andi $a0, $a0, 0xFF
.L800A3D9C:
    addu $v1, $a1, $t1
    addiu $a1, $a1, 0x80
    sll $v0, $a0, 2
    addiu $a2, $a2, 0x1
    lw $v1, 0x0($v1)
    addu $v0, $v0, $t2
    sw $v1, 0x0($v0)
    slti $v0, $a2, 0x8
    bne $v0, $zero, .L800A3D9C
     addu $a0, $a0, $t3
.L800A3DC4:
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x3
    bne $v0, $zero, .L800A3D70
     addiu $t0, $t0, 0x1
    lui $at, %hi(hire_health_shift)
    sh $zero, %lo(hire_health_shift)($at)
    lbu $a0, 0x5($s1)
    nop
    lui $at, %hi(fort_split_number)
    sw $a0, %lo(fort_split_number)($at)
    bne $a0, $zero, .L800A3E8C
     addu $a3, $zero, $zero
    ori $t4, $zero, 0xFF
    ori $t3, $zero, 0x6
    lui $t2, %hi(fort_text_pixels)
    addiu $t2, $t2, %lo(fort_text_pixels)
    lui $t1, 0x8019
    ori $t1, $t1, 0x8880
    addiu $t0, $sp, 0x10
    ori $v0, $zero, 0xFF
    sb $v0, 0x10($sp)
    ori $v0, $zero, 0xE
    sb $v0, 0x11($sp)
.L800A3E20:
    lbu $v0, 0x0($t0)
    nop
    beq $v0, $t4, .L800A3E74
     addiu $a0, $a3, 0x60
    addu $v1, $v0, $zero
    slti $v0, $v1, 0x80
    bne $v0, $zero, .L800A3E44
     addu $a2, $zero, $zero
    ori $v1, $v1, 0x80
.L800A3E44:
    sll $a1, $v1, 2
    andi $a0, $a0, 0xFF
.L800A3E4C:
    addu $v1, $a1, $t1
    addiu $a1, $a1, 0x80
    sll $v0, $a0, 2
    addiu $a2, $a2, 0x1
    lw $v1, 0x0($v1)
    addu $v0, $v0, $t2
    sw $v1, 0x0($v0)
    slti $v0, $a2, 0x8
    bne $v0, $zero, .L800A3E4C
     addu $a0, $a0, $t3
.L800A3E74:
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x2
    bne $v0, $zero, .L800A3E20
     addiu $t0, $t0, 0x1
    j .L800A40A4
     nop
.L800A3E8C:
    ori $a1, $zero, 0x64
    divu $zero, $a0, $a1
    bne $a1, $zero, .L800A3EA0
     nop
    break 7
.L800A3EA0:
    mflo $v1
    lui $at, %hi(fort_digit_count)
    sh $zero, %lo(fort_digit_count)($at)
    bne $v1, $zero, .L800A3EBC
     mult $v1, $a1
    j .L800A3ED8
     ori $v1, $zero, 0xFF
.L800A3EBC:
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_digit_count)
    sh $v0, %lo(fort_digit_count)($at)
    mflo $v0
    subu $v0, $a0, $v0
    lui $at, %hi(fort_split_number)
    sw $v0, %lo(fort_split_number)($at)
.L800A3ED8:
    lui $a0, %hi(fort_split_number)
    lw $a0, %lo(fort_split_number)($a0)
    ori $a1, $zero, 0xA
    bne $a0, $zero, .L800A3F08
     sb $v1, 0x10($sp)
    lui $v0, %hi(fort_digit_count)
    lh $v0, %lo(fort_digit_count)($v0)
    nop
    beq $v0, $zero, .L800A3F6C
     ori $v1, $zero, 0xFF
    j .L800A3F6C
     addu $v1, $zero, $zero
.L800A3F08:
    divu $zero, $a0, $a1
    bne $a1, $zero, .L800A3F18
     nop
    break 7
.L800A3F18:
    mflo $v1
    nop
    bne $v1, $zero, .L800A3F44
     mult $v1, $a1
    lui $v0, %hi(fort_digit_count)
    lh $v0, %lo(fort_digit_count)($v0)
    nop
    bne $v0, $zero, .L800A3F6C
     addu $v1, $zero, $zero
    j .L800A3F6C
     ori $v1, $zero, 0xFF
.L800A3F44:
    lui $v0, %hi(fort_digit_count)
    lhu $v0, %lo(fort_digit_count)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_digit_count)
    sh $v0, %lo(fort_digit_count)($at)
    mflo $v0
    subu $v0, $a0, $v0
    lui $at, %hi(fort_split_number)
    sw $v0, %lo(fort_split_number)($at)
.L800A3F6C:
    sb $v1, 0x11($sp)
    lui $v1, %hi(fort_split_number)
    lw $v1, %lo(fort_split_number)($v1)
    nop
    bne $v1, $zero, .L800A3F8C
     ori $v0, $zero, 0x1
    j .L800A3FE8
     addu $a1, $zero, $zero
.L800A3F8C:
    divu $zero, $v1, $v0
    bne $v0, $zero, .L800A3F9C
     nop
    break 7
.L800A3F9C:
    mflo $a0
    nop
    bne $a0, $zero, .L800A3FC8
     addu $a1, $a0, $zero
    lui $v0, %hi(fort_digit_count)
    lh $v0, %lo(fort_digit_count)($v0)
    nop
    bne $v0, $zero, .L800A3FE8
     addu $a1, $zero, $zero
    j .L800A3FE8
     ori $a1, $zero, 0xFF
.L800A3FC8:
    lui $v0, %hi(fort_digit_count)
    lhu $v0, %lo(fort_digit_count)($v0)
    subu $v1, $v1, $a0
    lui $at, %hi(fort_split_number)
    sw $v1, %lo(fort_split_number)($at)
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_digit_count)
    sh $v0, %lo(fort_digit_count)($at)
.L800A3FE8:
    sb $a1, 0x12($sp)
    addu $a3, $zero, $zero
    ori $t4, $zero, 0xFF
    ori $t3, $zero, 0x6
    lui $t2, %hi(fort_text_pixels)
    addiu $t2, $t2, %lo(fort_text_pixels)
    lui $t1, 0x8019
    ori $t1, $t1, 0x8880
    addiu $t0, $sp, 0x10
.L800A400C:
    lbu $v0, 0x0($t0)
    nop
    beq $v0, $t4, .L800A4060
     addiu $a0, $a3, 0x60
    addu $v1, $v0, $zero
    slti $v0, $v1, 0x80
    bne $v0, $zero, .L800A4030
     addu $a2, $zero, $zero
    ori $v1, $v1, 0x80
.L800A4030:
    sll $a1, $v1, 2
    andi $a0, $a0, 0xFF
.L800A4038:
    addu $v1, $a1, $t1
    addiu $a1, $a1, 0x80
    sll $v0, $a0, 2
    addiu $a2, $a2, 0x1
    lw $v1, 0x0($v1)
    addu $v0, $v0, $t2
    sw $v1, 0x0($v0)
    slti $v0, $a2, 0x8
    bne $v0, $zero, .L800A4038
     addu $a0, $a0, $t3
.L800A4060:
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x3
    bne $v0, $zero, .L800A400C
     addiu $t0, $t0, 0x1
    ori $v0, $zero, 0x8
    lui $at, %hi(hire_attack_shift)
    sh $v0, %lo(hire_attack_shift)($at)
    lbu $v0, 0x11($sp)
    ori $v1, $zero, 0xFF
    beq $v0, $v1, .L800A4094
     ori $v0, $zero, 0x4
    lui $at, %hi(hire_attack_shift)
    sh $v0, %lo(hire_attack_shift)($at)
.L800A4094:
    lbu $v0, 0x10($sp)
    nop
    beq $v0, $v1, .L800A40AC
     nop
.L800A40A4:
    lui $at, %hi(hire_attack_shift)
    sh $zero, %lo(hire_attack_shift)($at)
.L800A40AC:
    lbu $v1, 0x7($s1)
    nop
    sltiu $v0, $v1, 0x2
    lui $at, %hi(fort_split_number)
    sw $v1, %lo(fort_split_number)($at)
    beq $v0, $zero, .L800A4170
     ori $v0, $zero, 0xFF
    sb $v0, 0x10($sp)
    bne $v1, $zero, .L800A40DC
     sb $v0, 0x11($sp)
    j .L800A40E0
     ori $v0, $zero, 0xE
.L800A40DC:
    ori $v0, $zero, 0x1
.L800A40E0:
    sb $v0, 0x12($sp)
    addu $a3, $zero, $zero
    ori $t4, $zero, 0xFF
    ori $t3, $zero, 0x6
    lui $t2, %hi(fort_text_pixels)
    addiu $t2, $t2, %lo(fort_text_pixels)
    lui $t1, 0x8019
    ori $t1, $t1, 0x8880
    addiu $t0, $sp, 0x10
.L800A4104:
    lbu $v0, 0x0($t0)
    nop
    beq $v0, $t4, .L800A4158
     addiu $a0, $a3, -0x40
    addu $v1, $v0, $zero
    slti $v0, $v1, 0x80
    bne $v0, $zero, .L800A4128
     addu $a2, $zero, $zero
    ori $v1, $v1, 0x80
.L800A4128:
    sll $a1, $v1, 2
    andi $a0, $a0, 0xFF
.L800A4130:
    addu $v1, $a1, $t1
    addiu $a1, $a1, 0x80
    sll $v0, $a0, 2
    addiu $a2, $a2, 0x1
    lw $v1, 0x0($v1)
    addu $v0, $v0, $t2
    sw $v1, 0x0($v0)
    slti $v0, $a2, 0x8
    bne $v0, $zero, .L800A4130
     addu $a0, $a0, $t3
.L800A4158:
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x3
    bne $v0, $zero, .L800A4104
     addiu $t0, $t0, 0x1
    j .L800A4210
     nop
.L800A4170:
    addu $a3, $zero, $zero
    ori $t4, $zero, 0xFF
    ori $t3, $zero, 0x6
    lui $t2, %hi(fort_text_pixels)
    addiu $t2, $t2, %lo(fort_text_pixels)
    lui $t1, 0x8019
    ori $t1, $t1, 0x8880
    addiu $t0, $sp, 0x10
    lui $v1, %hi(fort_split_number)
    lbu $v1, %lo(fort_split_number)($v1)
    ori $v0, $zero, 0x1
    sb $v0, 0x10($sp)
    ori $v0, $zero, 0xD
    sb $v0, 0x11($sp)
    sb $v1, 0x12($sp)
.L800A41AC:
    lbu $v0, 0x0($t0)
    nop
    beq $v0, $t4, .L800A4200
     addiu $a0, $a3, -0x40
    addu $v1, $v0, $zero
    slti $v0, $v1, 0x80
    bne $v0, $zero, .L800A41D0
     addu $a2, $zero, $zero
    ori $v1, $v1, 0x80
.L800A41D0:
    sll $a1, $v1, 2
    andi $a0, $a0, 0xFF
.L800A41D8:
    addu $v1, $a1, $t1
    addiu $a1, $a1, 0x80
    sll $v0, $a0, 2
    addiu $a2, $a2, 0x1
    lw $v1, 0x0($v1)
    addu $v0, $v0, $t2
    sw $v1, 0x0($v0)
    slti $v0, $a2, 0x8
    bne $v0, $zero, .L800A41D8
     addu $a0, $a0, $t3
.L800A4200:
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x3
    bne $v0, $zero, .L800A41AC
     addiu $t0, $t0, 0x1
.L800A4210:
    lui $a0, %hi(fort_picture_area)
    addiu $a0, $a0, %lo(fort_picture_area)
    lui $a1, %hi(fort_text_pixels)
    addiu $a1, $a1, %lo(fort_text_pixels)
    ori $v0, $zero, 0x3D8
    sh $v0, 0x0($a0)
    ori $v0, $zero, 0xC0
    lui $at, %hi(D_8012AF3E)
    sh $v0, %lo(D_8012AF3E)($at)
    ori $v0, $zero, 0xC
    lui $at, %hi(D_8012AF40)
    sh $v0, %lo(D_8012AF40)($at)
    ori $v0, $zero, 0x30
    lui $at, %hi(D_8012AF42)
    sh $v0, %lo(D_8012AF42)($at)
    jal LoadImage
     nop
    jal DrawSync
     addu $a0, $zero, $zero
    jal SetHireMoney
     addu $a0, $s1, $zero
    lw $ra, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine condor 800A427C UpdateFortUnitHealth
# WHAT IT DOES: Writes the health of the chosen unit, its full health and its name to the window's texture.
# HOW: Ten letters: three blanks, the health, a stroke and the full health.
# Entry: nothing; chosen_fort_unit is the unit's slot. Exit: nothing.
.section .text.UpdateFortUnitHealth, "ax", @progbits
.globl UpdateFortUnitHealth
UpdateFortUnitHealth:
    addiu $sp, $sp, -0x28
    lui $v1, %hi(chosen_fort_unit)
    lh $v1, %lo(chosen_fort_unit)($v1)
    ori $v0, $zero, 0xFF
    sw $ra, 0x20($sp)
    sb $v0, 0x10($sp)
    sb $v0, 0x11($sp)
    sb $v0, 0x12($sp)
    lui $at, %hi(fort_digit_count)
    sh $zero, %lo(fort_digit_count)($at)
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800BE8D0)
    addiu $at, $at, %lo(D_800BE8D0)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    nop
    lui $at, %hi(fort_split_number)
    sw $a0, %lo(fort_split_number)($at)
    beq $a0, $zero, .L800A42F4
     ori $a1, $zero, 0x64
    divu $zero, $a0, $a1
    bne $a1, $zero, .L800A42E4
     nop
    break 7
.L800A42E4:
    mflo $v1
    nop
    bne $v1, $zero, .L800A42FC
     mult $v1, $a1
.L800A42F4:
    j .L800A4318
     ori $v1, $zero, 0xFF
.L800A42FC:
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_digit_count)
    sh $v0, %lo(fort_digit_count)($at)
    mflo $v0
    subu $v0, $a0, $v0
    lui $at, %hi(fort_split_number)
    sw $v0, %lo(fort_split_number)($at)
.L800A4318:
    lui $a0, %hi(fort_split_number)
    lw $a0, %lo(fort_split_number)($a0)
    ori $a1, $zero, 0xA
    bne $a0, $zero, .L800A4348
     sb $v1, 0x13($sp)
    lui $v0, %hi(fort_digit_count)
    lh $v0, %lo(fort_digit_count)($v0)
    nop
    beq $v0, $zero, .L800A43AC
     ori $v1, $zero, 0xFF
    j .L800A43AC
     addu $v1, $zero, $zero
.L800A4348:
    divu $zero, $a0, $a1
    bne $a1, $zero, .L800A4358
     nop
    break 7
.L800A4358:
    mflo $v1
    nop
    bne $v1, $zero, .L800A4384
     mult $v1, $a1
    lui $v0, %hi(fort_digit_count)
    lh $v0, %lo(fort_digit_count)($v0)
    nop
    bne $v0, $zero, .L800A43AC
     addu $v1, $zero, $zero
    j .L800A43AC
     ori $v1, $zero, 0xFF
.L800A4384:
    lui $v0, %hi(fort_digit_count)
    lhu $v0, %lo(fort_digit_count)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_digit_count)
    sh $v0, %lo(fort_digit_count)($at)
    mflo $v0
    subu $v0, $a0, $v0
    lui $at, %hi(fort_split_number)
    sw $v0, %lo(fort_split_number)($at)
.L800A43AC:
    sb $v1, 0x14($sp)
    lui $v1, %hi(fort_split_number)
    lw $v1, %lo(fort_split_number)($v1)
    nop
    bne $v1, $zero, .L800A43CC
     ori $v0, $zero, 0x1
.L800A43C4:
    j .L800A4428
     addu $a1, $zero, $zero
.L800A43CC:
    divu $zero, $v1, $v0
    bne $v0, $zero, .L800A43DC
     nop
    break 7
.L800A43DC:
    mflo $a0
    nop
    bne $a0, $zero, .L800A4408
     addu $a1, $a0, $zero
    lui $v0, %hi(fort_digit_count)
    lh $v0, %lo(fort_digit_count)($v0)
    nop
    bne $v0, $zero, .L800A43C4
     nop
    j .L800A4428
     ori $a1, $zero, 0xFF
.L800A4408:
    lui $v0, %hi(fort_digit_count)
    lhu $v0, %lo(fort_digit_count)($v0)
    subu $v1, $v1, $a0
    lui $at, %hi(fort_split_number)
    sw $v1, %lo(fort_split_number)($at)
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_digit_count)
    sh $v0, %lo(fort_digit_count)($at)
.L800A4428:
    lui $v1, %hi(chosen_fort_unit)
    lh $v1, %lo(chosen_fort_unit)($v1)
    ori $v0, $zero, 0xC
    sb $a1, 0x15($sp)
    sb $v0, 0x16($sp)
    lui $at, %hi(fort_digit_count)
    sh $zero, %lo(fort_digit_count)($at)
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800BE8D1)
    addiu $at, $at, %lo(D_800BE8D1)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    nop
    lui $at, %hi(fort_split_number)
    sw $a0, %lo(fort_split_number)($at)
    beq $a0, $zero, .L800A4494
     ori $a1, $zero, 0x64
    divu $zero, $a0, $a1
    bne $a1, $zero, .L800A4484
     nop
    break 7
.L800A4484:
    mflo $v1
    nop
    bne $v1, $zero, .L800A449C
     mult $v1, $a1
.L800A4494:
    j .L800A44B8
     ori $v1, $zero, 0xFF
.L800A449C:
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_digit_count)
    sh $v0, %lo(fort_digit_count)($at)
    mflo $v0
    subu $v0, $a0, $v0
    lui $at, %hi(fort_split_number)
    sw $v0, %lo(fort_split_number)($at)
.L800A44B8:
    lui $a0, %hi(fort_split_number)
    lw $a0, %lo(fort_split_number)($a0)
    ori $a1, $zero, 0xA
    bne $a0, $zero, .L800A44E8
     sb $v1, 0x17($sp)
    lui $v0, %hi(fort_digit_count)
    lh $v0, %lo(fort_digit_count)($v0)
    nop
    beq $v0, $zero, .L800A454C
     ori $v1, $zero, 0xFF
    j .L800A454C
     addu $v1, $zero, $zero
.L800A44E8:
    divu $zero, $a0, $a1
    bne $a1, $zero, .L800A44F8
     nop
    break 7
.L800A44F8:
    mflo $v1
    nop
    bne $v1, $zero, .L800A4524
     mult $v1, $a1
    lui $v0, %hi(fort_digit_count)
    lh $v0, %lo(fort_digit_count)($v0)
    nop
    bne $v0, $zero, .L800A454C
     addu $v1, $zero, $zero
    j .L800A454C
     ori $v1, $zero, 0xFF
.L800A4524:
    lui $v0, %hi(fort_digit_count)
    lhu $v0, %lo(fort_digit_count)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_digit_count)
    sh $v0, %lo(fort_digit_count)($at)
    mflo $v0
    subu $v0, $a0, $v0
    lui $at, %hi(fort_split_number)
    sw $v0, %lo(fort_split_number)($at)
.L800A454C:
    sb $v1, 0x18($sp)
    lui $v1, %hi(fort_split_number)
    lw $v1, %lo(fort_split_number)($v1)
    nop
    bne $v1, $zero, .L800A456C
     ori $v0, $zero, 0x1
    j .L800A45C8
     addu $a1, $zero, $zero
.L800A456C:
    divu $zero, $v1, $v0
    bne $v0, $zero, .L800A457C
     nop
    break 7
.L800A457C:
    mflo $a0
    nop
    bne $a0, $zero, .L800A45A8
     addu $a1, $a0, $zero
    lui $v0, %hi(fort_digit_count)
    lh $v0, %lo(fort_digit_count)($v0)
    nop
    bne $v0, $zero, .L800A45C8
     addu $a1, $zero, $zero
    j .L800A45C8
     ori $a1, $zero, 0xFF
.L800A45A8:
    lui $v0, %hi(fort_digit_count)
    lhu $v0, %lo(fort_digit_count)($v0)
    subu $v1, $v1, $a0
    lui $at, %hi(fort_split_number)
    sw $v1, %lo(fort_split_number)($at)
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_digit_count)
    sh $v0, %lo(fort_digit_count)($at)
.L800A45C8:
    sb $a1, 0x19($sp)
    ori $a3, $zero, 0x1FF
    lui $v0, %hi(D_8012A738)
    addiu $v0, $v0, %lo(D_8012A738)
.L800A45D8:
    sw $zero, 0x0($v0)
    addiu $a3, $a3, -0x1
    bgez $a3, .L800A45D8
     addiu $v0, $v0, -0x4
    addu $a3, $zero, $zero
    ori $t3, $zero, 0xFF
    lui $t2, %hi(fort_text_pixels)
    addiu $t2, $t2, %lo(fort_text_pixels)
    lui $t1, 0x8019
    ori $t1, $t1, 0x8880
    addiu $t0, $sp, 0x10
.L800A4604:
    lbu $v1, 0x0($t0)
    nop
    beq $v1, $t3, .L800A4648
     addu $v0, $a3, $zero
    addu $a2, $zero, $zero
    sll $a1, $v1, 2
    andi $a0, $v0, 0xFF
.L800A4620:
    addu $v1, $a1, $t1
    addiu $a1, $a1, 0x80
    sll $v0, $a0, 2
    addiu $a2, $a2, 0x1
    lw $v1, 0x0($v1)
    addu $v0, $v0, $t2
    sw $v1, 0x0($v0)
    slti $v0, $a2, 0x8
    bne $v0, $zero, .L800A4620
     addiu $a0, $a0, 0x10
.L800A4648:
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0xA
    bne $v0, $zero, .L800A4604
     addiu $t0, $t0, 0x1
    lui $a0, %hi(fort_picture_area)
    addiu $a0, $a0, %lo(fort_picture_area)
    lui $a1, %hi(fort_text_pixels)
    addiu $a1, $a1, %lo(fort_text_pixels)
    ori $v0, $zero, 0x3C0
    sh $v0, 0x0($a0)
    ori $v0, $zero, 0xD0
    lui $at, %hi(D_8012AF3E)
    sh $v0, %lo(D_8012AF3E)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_8012AF40)
    sh $v0, %lo(D_8012AF40)($at)
    ori $v0, $zero, 0x10
    lui $at, %hi(D_8012AF42)
    sh $v0, %lo(D_8012AF42)($at)
    jal LoadImage
     nop
    jal DrawSync
     addu $a0, $zero, $zero
    lui $a1, %hi(chosen_fort_unit)
    lh $a1, %lo(chosen_fort_unit)($a1)
    nop
    sll $v0, $a1, 4
    subu $v0, $v0, $a1
    sll $v0, $v0, 3
    lui $at, %hi(D_800BE8C6)
    addiu $at, $at, %lo(D_800BE8C6)
    addu $at, $at, $v0
    lh $a0, 0x0($at)
    jal SetFortUnitTitle
     nop
    lw $ra, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
