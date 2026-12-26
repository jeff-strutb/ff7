# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine submar 800A2E7C LoadSeaHeights
# WHAT IT DOES: Sets the height of every cell from the map of the stage.
# HOW: The map holds one digit to a cell. The stage adds a number to each and the sum is kept to 0-16. Then each cell
#      gets the heights of the four beside it.
# Entry: the stage is loaded. Exit: sea_cells.
.section .text.LoadSeaHeights, "ax", @progbits
.globl LoadSeaHeights
LoadSeaHeights:
    lui $a2, %hi(sea_map)
    addiu $a2, $a2, %lo(sea_map)
    lui $a1, %hi(sea_cells)
    addiu $a1, $a1, %lo(sea_cells)
    lui $t0, %hi(sea_bed_line_packets)
    addiu $t0, $t0, %lo(sea_bed_line_packets)
    lui $v0, %hi(D_800B1E60)
    lw $v0, %lo(D_800B1E60)($v0)
    addiu $a0, $a1, 0xA
    addiu $a3, $v0, -0x30
.L800A2EA4:
    lbu $v0, 0x0($a2)
    nop
    addu $v1, $v0, $a3
    bgez $v1, .L800A2EBC
     addiu $a2, $a2, 0x1
    addu $v1, $zero, $zero
.L800A2EBC:
    slti $v0, $v1, 0x11
    bne $v0, $zero, .L800A2ED0
     sll $v0, $v1, 6
    ori $v1, $zero, 0x10
    sll $v0, $v1, 6
.L800A2ED0:
    sh $v0, 0x4($a0)
    sh $v0, 0x0($a1)
    sh $v0, 0x2($a0)
    sh $zero, 0x0($a0)
    addiu $a1, $a1, 0x10
    sltu $v0, $a1, $t0
    bne $v0, $zero, .L800A2EA4
     addiu $a0, $a0, 0x10
    addu $a0, $zero, $zero
    ori $a2, $zero, 0x3F
    ori $a1, $zero, 0x3C0
    lui $v1, %hi(D_800B5F54)
    addiu $v1, $v1, %lo(D_800B5F54)
.L800A2F04:
    bgez $a0, .L800A2F10
     addu $v0, $a0, $zero
    addiu $v0, $a0, 0x3F
.L800A2F10:
    sra $v0, $v0, 6
    sll $v0, $v0, 6
    subu $v0, $a0, $v0
    beq $v0, $a2, .L800A2F30
     nop
    lhu $v0, 0x8($v1)
    j .L800A2F34
     sh $v0, -0x2($v1)
.L800A2F30:
    sh $a1, -0x2($v1)
.L800A2F34:
    andi $v0, $a0, 0x3F
    beq $v0, $zero, .L800A2F4C
     nop
    lhu $v0, -0x18($v1)
    j .L800A2F50
     sh $v0, -0x4($v1)
.L800A2F4C:
    sh $a1, -0x4($v1)
.L800A2F50:
    bgez $a0, .L800A2F5C
     addu $v0, $a0, $zero
    addiu $v0, $a0, 0x3F
.L800A2F5C:
    sra $v0, $v0, 6
    beq $v0, $a2, .L800A2F74
     nop
    lhu $v0, 0x3F8($v1)
    j .L800A2F78
     sh $v0, -0x6($v1)
.L800A2F74:
    sh $a1, -0x6($v1)
.L800A2F78:
    bgez $a0, .L800A2F84
     addu $v0, $a0, $zero
    addiu $v0, $a0, 0x3F
.L800A2F84:
    sra $v0, $v0, 6
    beq $v0, $zero, .L800A2F9C
     nop
    lhu $v0, -0x408($v1)
    j .L800A2FA0
     sh $v0, 0x0($v1)
.L800A2F9C:
    sh $a1, 0x0($v1)
.L800A2FA0:
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x1000
    bne $v0, $zero, .L800A2F04
     addiu $v1, $v1, 0x10
    jr $ra
     nop

# @routine submar 800A2FB8 ScatterSubMines
# WHAT IT DOES: Puts mines into cells chosen by chance.
# HOW: Goes through all cells again and again until the number is reached or no cell without a mine is left. The
#      cells around the player stay free, and those whose ground lies no deeper than the submarine's least depth.
#      How far a mine hangs above the deepest ground there can be is a matter of chance too, but it is never below
#      the ground of its own cell.
# Entry: how many. Exit: the flags and the target heights of the cells.
.section .text.ScatterSubMines, "ax", @progbits
.globl ScatterSubMines
ScatterSubMines:
    lui $v0, %hi(D_800B1E64)
    lw $v0, %lo(D_800B1E64)($v0)
    addiu $sp, $sp, -0x30
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $ra, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s1, 0x14($sp)
    bgez $v0, .L800A2FF0
     sw $s0, 0x10($sp)
    addiu $v0, $v0, 0xFFF
.L800A2FF0:
    lui $v1, %hi(D_800AE960)
    lw $v1, %lo(D_800AE960)($v1)
    sra $s6, $v0, 12
    bgez $v1, .L800A3008
     addu $a1, $v1, $zero
    addiu $a1, $v1, 0x3F
.L800A3008:
    sra $s4, $a1, 6
    addu $s5, $s4, $zero
    sll $v0, $s5, 6
    subu $s4, $v1, $v0
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1F5
    bne $v0, $zero, .L800A3154
     sll $v0, $s2, 16
    j .L800A3150
     ori $s2, $zero, 0x1F4
.L800A3034:
    addu $s0, $zero, $zero
.L800A3038:
    sll $v1, $s0, 4
    lui $v0, %hi(sea_cells)
    addiu $v0, $v0, %lo(sea_cells)
    addu $s1, $v1, $v0
    lhu $v0, 0xA($s1)
    nop
    andi $v0, $v0, 0x2000
    bne $v0, $zero, .L800A3138
     nop
    ori $s3, $zero, 0x1
    bgez $s0, .L800A306C
     addu $v0, $s0, $zero
    addiu $v0, $s0, 0x3F
.L800A306C:
    sra $v0, $v0, 6
    subu $v1, $v0, $s5
    sll $v0, $v0, 6
    subu $v0, $s0, $v0
    addiu $v1, $v1, 0x2
    sltiu $v1, $v1, 0x5
    beq $v1, $zero, .L800A309C
     subu $v0, $v0, $s4
    addiu $v0, $v0, 0x2
    sltiu $v0, $v0, 0x5
    bne $v0, $zero, .L800A3138
     nop
.L800A309C:
    lhu $v0, 0xE($s1)
    nop
    slt $v0, $s6, $v0
    beq $v0, $zero, .L800A3138
     nop
    jal func_80042BE0
     nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x7F
    beq $v0, $zero, .L800A3138
     ori $v0, $zero, 0x2000
    jal func_80042BE0
     sh $v0, 0xA($s1)
    lui $v1, 0x8001
    ori $v1, $v1, 0x3
    sll $v0, $v0, 3
    mult $v0, $v1
    mfhi $a2
    addu $v1, $a2, $v0
    sra $v1, $v1, 14
    sra $v0, $v0, 31
    subu $v1, $v1, $v0
    sll $v1, $v1, 6
    ori $v0, $zero, 0x400
    subu $v1, $v0, $v1
    bgez $v1, .L800A3110
     nop
    addu $v1, $zero, $zero
.L800A3110:
    lhu $a0, 0xE($s1)
    nop
    slt $v0, $a0, $v1
    beq $v0, $zero, .L800A3128
     addiu $v0, $s2, -0x1
    addu $v1, $a0, $zero
.L800A3128:
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    blez $v0, .L800A3148
     sh $v1, 0xC($s1)
.L800A3138:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x1000
    bne $v0, $zero, .L800A3038
     nop
.L800A3148:
    beq $s3, $zero, .L800A315C
     nop
.L800A3150:
    sll $v0, $s2, 16
.L800A3154:
    bgtz $v0, .L800A3034
     addu $s3, $zero, $zero
.L800A315C:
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

# @routine submar 800A3188 UpdateSeaCells
# WHAT IT DOES: Moves the height of every cell a step toward the one it should have.
# HOW: It sinks by 2 and at the end by 1, and rises by a quarter of the way and at the end by 1. The new height is
#      told to the four cells beside it. A cell that was hit counts its frames down; then its target is its usual
#      height again.
# Entry: the cells. Exit: the cells.
.section .text.UpdateSeaCells, "ax", @progbits
.globl UpdateSeaCells
UpdateSeaCells:
    addu $t0, $zero, $zero
    lui $a3, %hi(sea_cells)
    addiu $a3, $a3, %lo(sea_cells)
    addiu $t4, $a3, -0x10
    addiu $t3, $a3, 0x10
    addiu $t2, $a3, -0x400
    addiu $t1, $a3, 0x400
    ori $t5, $zero, 0x3F
    addiu $a2, $a3, 0xA
.L800A31AC:
    lhu $v1, 0x0($a3)
    lhu $a1, 0x0($a2)
    lhu $a0, 0x4($a2)
    andi $v0, $a1, 0x1000
    beq $v0, $zero, .L800A31C8
     nop
    lhu $a0, 0x2($a2)
.L800A31C8:
    nop
    beq $v1, $a0, .L800A325C
     slt $v0, $v1, $a0
    beq $v0, $zero, .L800A31F8
     subu $v0, $a0, $v1
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L800A31F0
     nop
    j .L800A3224
     addiu $v1, $v1, 0x2
.L800A31F0:
    j .L800A3224
     addiu $v1, $v1, 0x1
.L800A31F8:
    subu $a0, $v1, $a0
    slti $v0, $a0, 0x5
    bne $v0, $zero, .L800A3220
     addu $v0, $a0, $zero
    bgez $v0, .L800A3214
     nop
    addiu $v0, $v0, 0x3
.L800A3214:
    sra $v0, $v0, 2
    j .L800A3224
     subu $v1, $v1, $v0
.L800A3220:
    addiu $v1, $v1, -0x1
.L800A3224:
    andi $v0, $t0, 0x3F
    beq $v0, $zero, .L800A3234
     sh $v1, 0x0($a3)
    sh $v1, 0x6($t4)
.L800A3234:
    beq $v0, $t5, .L800A3240
     srl $v0, $t0, 6
    sh $v1, 0x4($t3)
.L800A3240:
    beq $v0, $t5, .L800A324C
     nop
    sh $v1, 0x8($t1)
.L800A324C:
    beq $v0, $zero, .L800A3264
     nop
    j .L800A3264
     sh $v1, 0x2($t2)
.L800A325C:
    andi $v0, $a1, 0xEFFF
    sh $v0, 0x0($a2)
.L800A3264:
    lhu $a0, 0x0($a2)
    nop
    andi $v0, $a0, 0x8000
    beq $v0, $zero, .L800A329C
     andi $v1, $a0, 0xFF
    addiu $v1, $v1, -0x1
    bgez $v1, .L800A3294
     andi $a0, $a0, 0xFF00
    addu $v1, $zero, $zero
    lhu $v0, 0x4($a2)
    addu $a0, $zero, $zero
    sh $v0, 0x2($a2)
.L800A3294:
    or $v0, $a0, $v1
    sh $v0, 0x0($a2)
.L800A329C:
    addiu $a2, $a2, 0x10
    addiu $a3, $a3, 0x10
    addiu $t4, $t4, 0x10
    addiu $t3, $t3, 0x10
    addiu $t1, $t1, 0x10
    addiu $t0, $t0, 0x1
    sltiu $v0, $t0, 0x1000
    bne $v0, $zero, .L800A31AC
     addiu $t2, $t2, 0x10
    jr $ra
     nop
