# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine ending 800A12F8 ScriptStartStars
# WHAT IT DOES: Script order 28: sets up the stars.
# HOW: 256 stars stand in 16 columns and 16 rows, each at a depth by chance. Their lines are blue where they are
#      nearer and black at the far end.
# Entry: nothing. Exit: 1, the script goes on; the screen is switched on.
.section .text.ScriptStartStars, "ax", @progbits
.globl ScriptStartStars
ScriptStartStars:
    addiu $sp, $sp, -0x30
    ori $a0, $zero, 0x1
    sw $ra, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    jal VSync
     sw $s0, 0x10($sp)
    jal func_80042BF0
     addu $a0, $v0, $zero
    lui $a1, %hi(star_view)
    addiu $a1, $a1, %lo(star_view)
    jal NodeHang
     addu $a0, $zero, $zero
    addu $s2, $zero, $zero
    addiu $s3, $zero, -0x2000
    addiu $s4, $zero, -0x3ED
    lui $v0, %hi(stars)
    addiu $v0, $v0, %lo(stars)
    addiu $s0, $v0, 0x40
    addu $s1, $v0, $zero
    addiu $v0, $zero, -0x400
    lui $at, %hi(D_800A697C)
    sh $zero, %lo(D_800A697C)($at)
    lui $at, %hi(D_800A697E)
    sh $zero, %lo(D_800A697E)($at)
    lui $at, %hi(D_800A6980)
    sh $v0, %lo(D_800A6980)($at)
.L800A1374:
    lui $a0, %hi(star_view)
    addiu $a0, $a0, %lo(star_view)
    jal NodeHang
     addu $a1, $s1, $zero
    jal func_80042BE0
     nop
    sh $s3, 0x0($s0)
    addiu $s3, $s3, 0x400
    srl $v1, $v0, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    addiu $v1, $v1, 0x4000
    slti $v0, $s3, 0x2000
    sh $s4, 0x2($s0)
    bne $v0, $zero, .L800A13BC
     sh $v1, 0x4($s0)
    addiu $s3, $zero, -0x2000
    addiu $s4, $s4, 0x100
.L800A13BC:
    addiu $s0, $s0, 0x4C
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x100
    bne $v0, $zero, .L800A1374
     addiu $s1, $s1, 0x4C
    addu $s3, $zero, $zero
    ori $s5, $zero, 0x10
    lui $s6, %hi(star_lines)
    addiu $s6, $s6, %lo(star_lines)
    addu $s4, $zero, $zero
.L800A13E4:
    addu $s2, $zero, $zero
    addu $s1, $s6, $zero
    addu $s0, $s4, $zero
.L800A13F0:
    ori $v0, $zero, 0xA0
    lui $at, %hi(D_800AB594)
    addiu $at, $at, %lo(D_800AB594)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    ori $v0, $zero, 0xDC
    lui $at, %hi(D_800AB595)
    addiu $at, $at, %lo(D_800AB595)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    ori $v0, $zero, 0xFA
    lui $at, %hi(D_800AB596)
    addiu $at, $at, %lo(D_800AB596)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    addu $v0, $s0, $s6
    lui $at, %hi(D_800AB58C)
    addiu $at, $at, %lo(D_800AB58C)
    addu $at, $at, $s0
    sb $s5, 0x0($at)
    lui $at, %hi(D_800AB58D)
    addiu $at, $at, %lo(D_800AB58D)
    addu $at, $at, $s0
    sb $s5, 0x0($at)
    lui $at, %hi(D_800AB58E)
    addiu $at, $at, %lo(D_800AB58E)
    addu $at, $at, $s0
    sb $s5, 0x0($at)
    sb $zero, 0x6($v0)
    sb $zero, 0x5($v0)
    lui $at, %hi(D_800AB58C)
    addiu $at, $at, %lo(D_800AB58C)
    addu $at, $at, $s0
    sb $zero, 0x0($at)
    jal SetLineG2
     addu $a0, $s4, $s1
    addiu $s1, $s1, 0x14
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x100
    bne $v0, $zero, .L800A13F0
     addiu $s0, $s0, 0x14
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x2
    bne $v0, $zero, .L800A13E4
     addiu $s4, $s4, 0x1400
    jal SetDispMask
     ori $a0, $zero, 0x1
    ori $v0, $zero, 0x1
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

# @routine ending 800A14DC ScriptRunStars
# WHAT IT DOES: Script order 29: moves and draws the stars of one picture.
# HOW: Works out the view, then takes each star nearer; one that is behind the viewer goes back to the far end. The
#      far ones are darker. The lines are sorted by depth in a list of their own. Six buttons change three numbers
#      that nothing reads.
# Entry: nothing. Exit: 0, so that the script stays at this order.
.section .text.ScriptRunStars, "ax", @progbits
.globl ScriptRunStars
ScriptRunStars:
    lui $v0, %hi(star_picture)
    lw $v0, %lo(star_picture)($v0)
    lui $v1, %hi(first_pad_held)
    lw $v1, %lo(first_pad_held)($v1)
    addiu $sp, $sp, -0x58
    sw $ra, 0x50($sp)
    sw $s7, 0x4C($sp)
    sw $s6, 0x48($sp)
    sw $s5, 0x44($sp)
    sw $s4, 0x40($sp)
    sw $s3, 0x3C($sp)
    sw $s2, 0x38($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    xori $v0, $v0, 0x1
    lui $at, %hi(star_picture)
    sw $v0, %lo(star_picture)($at)
    andi $v0, $v1, 0x1000
    beq $v0, $zero, .L800A154C
     andi $v0, $v1, 0x4000
    lui $v0, %hi(star_shift_down)
    lw $v0, %lo(star_shift_down)($v0)
    nop
    addiu $v0, $v0, -0x8
    lui $at, %hi(star_shift_down)
    sw $v0, %lo(star_shift_down)($at)
    j .L800A1600
     nop
.L800A154C:
    beq $v0, $zero, .L800A1574
     andi $v0, $v1, 0x2000
    lui $v0, %hi(star_shift_down)
    lw $v0, %lo(star_shift_down)($v0)
    nop
    addiu $v0, $v0, 0x8
    lui $at, %hi(star_shift_down)
    sw $v0, %lo(star_shift_down)($at)
    j .L800A1600
     nop
.L800A1574:
    beq $v0, $zero, .L800A159C
     andi $v0, $v1, 0x8000
    lui $v0, %hi(star_shift_across)
    lw $v0, %lo(star_shift_across)($v0)
    nop
    addiu $v0, $v0, 0x8
    lui $at, %hi(star_shift_across)
    sw $v0, %lo(star_shift_across)($at)
    j .L800A1600
     nop
.L800A159C:
    beq $v0, $zero, .L800A15C4
     andi $v0, $v1, 0x4
    lui $v0, %hi(star_shift_across)
    lw $v0, %lo(star_shift_across)($v0)
    nop
    addiu $v0, $v0, -0x8
    lui $at, %hi(star_shift_across)
    sw $v0, %lo(star_shift_across)($at)
    j .L800A1600
     nop
.L800A15C4:
    beq $v0, $zero, .L800A15DC
     nop
    lui $v0, %hi(star_shift_depth)
    lw $v0, %lo(star_shift_depth)($v0)
    j .L800A15F8
     addiu $v0, $v0, -0x10
.L800A15DC:
    andi $v0, $v1, 0x8
    beq $v0, $zero, .L800A1600
     nop
    lui $v0, %hi(star_shift_depth)
    lw $v0, %lo(star_shift_depth)($v0)
    nop
    addiu $v0, $v0, 0x10
.L800A15F8:
    lui $at, %hi(star_shift_depth)
    sw $v0, %lo(star_shift_depth)($at)
.L800A1600:
    lui $a0, %hi(D_800A6944)
    addiu $a0, $a0, %lo(D_800A6944)
    lui $a2, %hi(star_view_target)
    addiu $a2, $a2, %lo(star_view_target)
    lui $a3, %hi(star_view_upright)
    addiu $a3, $a3, %lo(star_view_upright)
    addiu $v0, $zero, -0x1000
    lui $at, %hi(D_800ADD9C)
    sh $zero, %lo(D_800ADD9C)($at)
    sh $zero, 0x0($a2)
    lui $at, %hi(D_800ADD9A)
    sh $zero, %lo(D_800ADD9A)($at)
    lui $at, %hi(D_800ADD9C)
    sh $zero, %lo(D_800ADD9C)($at)
    sw $zero, 0x0($a3)
    lui $at, %hi(D_800ADD8C)
    sw $v0, %lo(D_800ADD8C)($at)
    lui $at, %hi(D_800ADD90)
    sw $zero, %lo(D_800ADD90)($at)
    jal ViewFromPlaces
     addiu $a1, $a0, 0x38
    ori $a1, $zero, 0x100
    lui $s6, %hi(stars)
    addiu $s6, $s6, %lo(stars)
    addiu $s7, $s6, 0x8
    lui $s5, %hi(star_line)
    addiu $s5, $s5, %lo(star_line)
    addu $s1, $zero, $zero
    addiu $s2, $s6, 0x44
    addu $s3, $zero, $zero
    lui $v0, %hi(star_picture)
    lw $v0, %lo(star_picture)($v0)
    lui $v1, %hi(star_lists)
    addiu $v1, $v1, %lo(star_lists)
    sll $v0, $v0, 10
    addu $s4, $v0, $v1
    jal ClearOTag
     addu $a0, $s4, $zero
.L800A1698:
    lui $v0, %hi(star_picture)
    lw $v0, %lo(star_picture)($v0)
    nop
    beq $v0, $zero, .L800A16B8
     nop
    lhu $v0, 0x0($s2)
    j .L800A16C4
     addiu $v0, $v0, -0x20
.L800A16B8:
    lhu $v0, 0x0($s2)
    nop
    addiu $v0, $v0, -0x80
.L800A16C4:
    sh $v0, 0x0($s2)
    lh $v0, 0x0($s2)
    nop
    bgez $v0, .L800A16EC
     addu $s0, $s3, $s7
    ori $v0, $zero, 0x4000
    lui $at, %hi(D_800A69CC)
    addiu $at, $at, %lo(D_800A69CC)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
.L800A16EC:
    jal NodeMatrixUprightFirst
     addu $a0, $s3, $s6
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s5, $zero
    addiu $a1, $s5, 0x8
    addiu $a2, $s5, 0x10
    addiu $v0, $sp, 0x20
    sw $v0, 0x14($sp)
    addiu $v0, $sp, 0x24
    sw $v0, 0x18($sp)
    addiu $v0, $sp, 0x28
    sw $v0, 0x1C($sp)
    lui $v0, %hi(star_lines)
    addiu $v0, $v0, %lo(star_lines)
    lui $a3, %hi(star_picture)
    lw $a3, %lo(star_picture)($a3)
    addu $v0, $s1, $v0
    sll $v1, $a3, 2
    addu $v1, $v1, $a3
    sll $v1, $v1, 10
    addu $v1, $v1, $v0
    addiu $a3, $v1, 0x8
    addiu $v1, $v1, 0x10
    jal RotTransPers3
     sw $v1, 0x10($sp)
    addu $a0, $v0, $zero
    lui $at, %hi(D_800A69CC)
    addiu $at, $at, %lo(D_800A69CC)
    addu $at, $at, $s3
    lhu $v1, 0x0($at)
    ori $v0, $zero, 0xA0
    sll $v1, $v1, 16
    sra $v1, $v1, 22
    subu $a1, $v0, $v1
    bgez $a1, .L800A17BC
     sw $v1, 0x20($sp)
    lui $v1, %hi(star_picture)
    lw $v1, %lo(star_picture)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 10
    addu $v0, $s1, $v0
    lui $at, %hi(D_800AB594)
    addiu $at, $at, %lo(D_800AB594)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    j .L800A17E8
     nop
.L800A17BC:
    lui $v1, %hi(star_picture)
    lw $v1, %lo(star_picture)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 10
    addu $v0, $s1, $v0
    lui $at, %hi(D_800AB594)
    addiu $at, $at, %lo(D_800AB594)
    addu $at, $at, $v0
    sb $a1, 0x0($at)
.L800A17E8:
    lw $v1, 0x20($sp)
    ori $v0, $zero, 0xDC
    subu $a1, $v0, $v1
    bgez $a1, .L800A1830
     nop
    lui $v1, %hi(star_picture)
    lw $v1, %lo(star_picture)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 10
    addu $v0, $s1, $v0
    lui $at, %hi(D_800AB595)
    addiu $at, $at, %lo(D_800AB595)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    j .L800A185C
     nop
.L800A1830:
    lui $v1, %hi(star_picture)
    lw $v1, %lo(star_picture)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 10
    addu $v0, $s1, $v0
    lui $at, %hi(D_800AB595)
    addiu $at, $at, %lo(D_800AB595)
    addu $at, $at, $v0
    sb $a1, 0x0($at)
.L800A185C:
    lw $v1, 0x20($sp)
    ori $v0, $zero, 0xFA
    subu $a1, $v0, $v1
    bgez $a1, .L800A18A4
     nop
    lui $v1, %hi(star_picture)
    lw $v1, %lo(star_picture)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 10
    addu $v0, $s1, $v0
    lui $at, %hi(D_800AB596)
    addiu $at, $at, %lo(D_800AB596)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    j .L800A18D4
     srl $a0, $a0, 6
.L800A18A4:
    lui $v1, %hi(star_picture)
    lw $v1, %lo(star_picture)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 10
    addu $v0, $s1, $v0
    lui $at, %hi(D_800AB596)
    addiu $at, $at, %lo(D_800AB596)
    addu $at, $at, $v0
    sb $a1, 0x0($at)
    srl $a0, $a0, 6
.L800A18D4:
    sll $a0, $a0, 2
    addu $a0, $s4, $a0
    lui $v1, %hi(star_lines)
    addiu $v1, $v1, %lo(star_lines)
    addu $v1, $s1, $v1
    addiu $s1, $s1, 0x14
    addiu $s2, $s2, 0x4C
    lui $v0, %hi(star_picture)
    lw $v0, %lo(star_picture)($v0)
    addiu $s3, $s3, 0x4C
    sll $a1, $v0, 2
    addu $a1, $a1, $v0
    sll $a1, $a1, 10
    jal AddPrim
     addu $a1, $a1, $v1
    slti $v0, $s1, 0x1400
    bne $v0, $zero, .L800A1698
     nop
    jal DrawOTag
     addu $a0, $s4, $zero
    addu $v0, $zero, $zero
    lw $ra, 0x50($sp)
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
