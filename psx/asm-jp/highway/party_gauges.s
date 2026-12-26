# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine highway 800AE98C HurtHighwayParty
# WHAT IT DOES: takes strength from one of the five.
# HOW: number 2 loses nothing more below 30. When one has none left, the same loss goes to another of the four in the
#      truck, the last one after him that still has some.
# Entry: who = 0 the player, 1 to 4 those in the truck, damage = the loss. Exit: chase_strengths.
.section .text.HurtHighwayParty, "ax", @progbits
.globl HurtHighwayParty
HurtHighwayParty:
    lui $v0, %hi(D_8011005A)
    lhu $v0, %lo(D_8011005A)($v0)
    nop
    sltiu $v0, $v0, 0x1E
    beq $v0, $zero, .L800AE9B4
     andi $v1, $a0, 0xFF
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800AE9BC
     sll $v0, $v1, 2
    addu $a1, $zero, $zero
.L800AE9B4:
    andi $v1, $a0, 0xFF
    sll $v0, $v1, 2
.L800AE9BC:
    addu $v0, $v0, $v1
    sll $a2, $v0, 1
    lui $at, %hi(D_80110048)
    addiu $at, $at, %lo(D_80110048)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    ori $v1, $zero, 0x70
    lui $at, %hi(D_8011004C)
    addiu $at, $at, %lo(D_8011004C)
    addu $at, $at, $a2
    sb $v1, 0x0($at)
    lui $at, %hi(D_80110046)
    addiu $at, $at, %lo(D_80110046)
    addu $at, $at, $a2
    lhu $v1, 0x0($at)
    addu $v0, $a1, $v0
    lui $at, %hi(D_80110048)
    addiu $at, $at, %lo(D_80110048)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    sll $v0, $a1, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800AEA38
     subu $v0, $v1, $a1
    lui $at, %hi(D_80110046)
    addiu $at, $at, %lo(D_80110046)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    j .L800AEA4C
     andi $v0, $a0, 0xFF
.L800AEA38:
    lui $at, %hi(D_80110046)
    addiu $at, $at, %lo(D_80110046)
    addu $at, $at, $a2
    sh $zero, 0x0($at)
    andi $v0, $a0, 0xFF
.L800AEA4C:
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    lui $at, %hi(D_80110046)
    addiu $at, $at, %lo(D_80110046)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800AEB80
     addu $t0, $zero, $zero
    addu $a3, $zero, $zero
    andi $v1, $a0, 0xFF
.L800AEA7C:
    andi $v0, $a3, 0xFF
    addu $v1, $v1, $v0
    bgez $v1, .L800AEA90
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x3
.L800AEA90:
    andi $v0, $v0, 0x3FC
    subu $v0, $v1, $v0
    addiu $a2, $v0, 0x1
    andi $v1, $a2, 0xFF
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(D_80110046)
    addiu $at, $at, %lo(D_80110046)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800AEAD0
     addiu $a3, $a3, 0x1
    addu $a0, $a2, $zero
    ori $t0, $zero, 0x1
.L800AEAD0:
    andi $v0, $a3, 0xFF
    sltiu $v0, $v0, 0x4
    bne $v0, $zero, .L800AEA7C
     andi $v1, $a0, 0xFF
    andi $v1, $t0, 0xFF
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800AEB80
     andi $v1, $a0, 0xFF
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $a0, $v0, 1
    lui $at, %hi(D_80110048)
    addiu $at, $at, %lo(D_80110048)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    ori $v1, $zero, 0x70
    lui $at, %hi(D_8011004C)
    addiu $at, $at, %lo(D_8011004C)
    addu $at, $at, $a0
    sb $v1, 0x0($at)
    lui $at, %hi(D_80110046)
    addiu $at, $at, %lo(D_80110046)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    addu $v0, $a1, $v0
    lui $at, %hi(D_80110048)
    addiu $at, $at, %lo(D_80110048)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    sll $v0, $a1, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800AEB70
     subu $v0, $v1, $a1
    lui $at, %hi(D_80110046)
    addiu $at, $at, %lo(D_80110046)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    j .L800AEB80
     nop
.L800AEB70:
    lui $at, %hi(D_80110046)
    addiu $at, $at, %lo(D_80110046)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
.L800AEB80:
    jr $ra
     nop

# @routine highway 800AEB88 DrawStrengthGauges
# WHAT IT DOES: draws the five gauges.
# HOW: now and then a face takes the picture 2 for a frame and then 1 again, but not when the strength is nearly gone.
#      The bar's flash after a blow gets weaker.
# Entry: frame = the frame. Exit: the gauges' packets.
.section .text.DrawStrengthGauges, "ax", @progbits
.globl DrawStrengthGauges
DrawStrengthGauges:
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    addu $s3, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    sw $s1, 0x14($sp)
    lui $s1, %hi(D_8011004D)
    addiu $s1, $s1, %lo(D_8011004D)
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    sw $ra, 0x20($sp)
.L800AEBB4:
    jal func_80042BE0
     nop
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 1
    bne $v0, $a0, .L800AEC34
     ori $v0, $zero, 0x1
    lbu $v1, 0x0($s1)
    nop
    bne $v1, $v0, .L800AEC40
     sltiu $v0, $v1, 0x2
    lui $at, %hi(D_80110046)
    addiu $at, $at, %lo(D_80110046)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    sltiu $v0, $v0, 0xB
    bne $v0, $zero, .L800AEC40
     sltiu $v0, $v1, 0x2
    ori $v0, $zero, 0x3
    lui $at, %hi(D_8011004D)
    addiu $at, $at, %lo(D_8011004D)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
.L800AEC34:
    lbu $v1, 0x0($s1)
    nop
    sltiu $v0, $v1, 0x2
.L800AEC40:
    bne $v0, $zero, .L800AEC5C
     addu $a0, $s3, $zero
    addiu $v0, $v1, -0x1
    lui $at, %hi(D_8011004D)
    addiu $at, $at, %lo(D_8011004D)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
.L800AEC5C:
    lui $at, %hi(D_8011004C)
    addiu $at, $at, %lo(D_8011004C)
    addu $at, $at, $s0
    lbu $a2, 0x0($at)
    lui $at, %hi(D_8011004D)
    addiu $at, $at, %lo(D_8011004D)
    addu $at, $at, $s0
    lbu $a3, 0x0($at)
    jal DrawStrengthGauge
     addu $a1, $s2, $zero
    lui $at, %hi(D_8011004C)
    addiu $at, $at, %lo(D_8011004C)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800AECB4
     addiu $s1, $s1, 0xA
    addiu $v0, $v0, 0xF8
    lui $at, %hi(D_8011004C)
    addiu $at, $at, %lo(D_8011004C)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
.L800AECB4:
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x5
    bne $v0, $zero, .L800AEBB4
     addiu $s0, $s0, 0xA
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine highway 800AECE4 DrawStrengthGauge
# WHAT IT DOES: draws one gauge.
# HOW: three pictures: the bar, up to 63 wide by the strength that is left, green and after a blow red; the face, dark
#      when there is no strength left; the plate behind them.
# Entry: frame = the frame, number = 0 to 4, flash = 0 to 112, how red the bar is, face = the face's picture.
# Exit: three packets.
.section .text.DrawStrengthGauge, "ax", @progbits
.globl DrawStrengthGauge
DrawStrengthGauge:
    addu $t0, $a1, $zero
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    sll $v0, $a1, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 1
    lui $at, %hi(chase_strengths)
    addiu $at, $at, %lo(chase_strengths)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    beq $v1, $zero, .L800AED6C
     addu $t2, $a0, $zero
    lui $at, %hi(D_80110046)
    addiu $at, $at, %lo(D_80110046)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sll $v0, $v0, 6
    div $zero, $v0, $v1
    bne $v1, $zero, .L800AED40
     nop
    break 7
.L800AED40:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800AED58
     lui $at, 0x8000
    bne $v0, $at, .L800AED58
     nop
    break 6
.L800AED58:
    mflo $v0
    nop
    addiu $t1, $v0, -0x1
    bgez $t1, .L800AED74
     ori $v0, $zero, 0x80
.L800AED6C:
    addu $t1, $zero, $zero
    ori $v0, $zero, 0x80
.L800AED74:
    subu $t3, $v0, $a2
    sll $v1, $t0, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(D_80110046)
    addiu $at, $at, %lo(D_80110046)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800AEDB8
     sll $t4, $a2, 1
    ori $t7, $zero, 0x30
    ori $t6, $zero, 0x30
    j .L800AEDC4
     ori $t5, $zero, 0x30
.L800AEDB8:
    ori $t7, $zero, 0x80
    ori $t6, $zero, 0x80
    ori $t5, $zero, 0x80
.L800AEDC4:
    sll $v0, $t0, 16
    sra $v0, $v0, 16
    sll $a1, $v0, 2
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    lw $a0, 0x509C($t2)
    lui $at, %hi(D_80110CDC)
    addiu $at, $at, %lo(D_80110CDC)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x8($a0)
    lui $at, %hi(D_80110CDE)
    addiu $at, $at, %lo(D_80110CDE)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0xA($a0)
    lui $at, %hi(D_80110CDC)
    addiu $at, $at, %lo(D_80110CDC)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    nop
    addu $v0, $v0, $t1
    sh $v0, 0x10($a0)
    lui $at, %hi(D_80110CDE)
    addiu $at, $at, %lo(D_80110CDE)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x12($a0)
    lui $at, %hi(D_80110CDC)
    addiu $at, $at, %lo(D_80110CDC)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x18($a0)
    lui $at, %hi(D_80110CDE)
    addiu $at, $at, %lo(D_80110CDE)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    lui $t0, 0xFF
    addiu $v0, $v0, 0x4
    sh $v0, 0x1A($a0)
    lui $at, %hi(D_80110CDC)
    addiu $at, $at, %lo(D_80110CDC)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    ori $t0, $t0, 0xFFFF
    addu $v0, $v0, $t1
    sh $v0, 0x20($a0)
    lui $at, %hi(D_80110CDE)
    addiu $at, $at, %lo(D_80110CDE)
    addu $at, $at, $a1
    lhu $a2, 0x0($at)
    ori $v0, $zero, 0x38
    sb $v0, 0xD($a0)
    sb $v0, 0x15($a0)
    ori $v0, $zero, 0x3D
    sb $t4, 0x4($a0)
    sb $t3, 0x5($a0)
    sb $zero, 0x6($a0)
    sb $zero, 0xC($a0)
    sb $zero, 0x14($a0)
    sb $zero, 0x1C($a0)
    sb $v0, 0x1D($a0)
    sb $zero, 0x24($a0)
    sb $v0, 0x25($a0)
    lui $v0, %hi(gauge_texture_page)
    lhu $v0, %lo(gauge_texture_page)($v0)
    lui $v1, %hi(gauge_palette)
    lhu $v1, %lo(gauge_palette)($v1)
    lui $t1, 0xFF00
    sh $v1, 0xE($a0)
    lw $v1, 0x0($a0)
    addiu $a2, $a2, 0x4
    sh $a2, 0x22($a0)
    sh $v0, 0x16($a0)
    lw $v0, 0x7C($t2)
    and $v1, $v1, $t1
    and $v0, $v0, $t0
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    lw $v0, 0x7C($t2)
    and $v1, $a0, $t0
    and $v0, $v0, $t1
    or $v0, $v0, $v1
    sw $v0, 0x7C($t2)
    lui $at, %hi(D_80110CEB)
    addiu $at, $at, %lo(D_80110CEB)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    lui $at, %hi(strength_gauges)
    addiu $at, $at, %lo(strength_gauges)
    addu $at, $at, $a1
    lhu $v1, 0x0($at)
    addiu $a0, $a0, 0x28
    addu $v0, $v0, $v1
    sh $v0, 0x8($a0)
    lui $at, %hi(D_80110CDA)
    addiu $at, $at, %lo(D_80110CDA)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0xA($a0)
    lui $at, %hi(D_80110CEB)
    addiu $at, $at, %lo(D_80110CEB)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    lui $at, %hi(strength_gauges)
    addiu $at, $at, %lo(strength_gauges)
    addu $at, $at, $a1
    lhu $a2, 0x0($at)
    lui $at, %hi(D_80110CEA)
    addiu $at, $at, %lo(D_80110CEA)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    addu $v1, $v1, $a2
    addu $v0, $v0, $v1
    sh $v0, 0x10($a0)
    lui $at, %hi(D_80110CDA)
    addiu $at, $at, %lo(D_80110CDA)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x12($a0)
    lui $at, %hi(D_80110CEB)
    addiu $at, $at, %lo(D_80110CEB)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    lui $at, %hi(strength_gauges)
    addiu $at, $at, %lo(strength_gauges)
    addu $at, $at, $a1
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x18($a0)
    lui $at, %hi(D_80110CEA)
    addiu $at, $at, %lo(D_80110CEA)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    lui $at, %hi(D_80110CDA)
    addiu $at, $at, %lo(D_80110CDA)
    addu $at, $at, $a1
    lhu $v1, 0x0($at)
    addiu $v0, $v0, 0x1
    addu $v1, $v1, $v0
    sh $v1, 0x1A($a0)
    lui $at, %hi(D_80110CEB)
    addiu $at, $at, %lo(D_80110CEB)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    lui $at, %hi(strength_gauges)
    addiu $at, $at, %lo(strength_gauges)
    addu $at, $at, $a1
    lhu $a2, 0x0($at)
    lui $at, %hi(D_80110CEA)
    addiu $at, $at, %lo(D_80110CEA)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    addu $v1, $v1, $a2
    addu $v0, $v0, $v1
    sh $v0, 0x20($a0)
    lui $at, %hi(D_80110CEA)
    addiu $at, $at, %lo(D_80110CEA)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    lui $at, %hi(D_80110CDA)
    addiu $at, $at, %lo(D_80110CDA)
    addu $at, $at, $a1
    lhu $v1, 0x0($at)
    lui $a2, %hi(D_80110CE0)
    addiu $a2, $a2, %lo(D_80110CE0)
    sb $t7, 0x4($a0)
    sb $t6, 0x5($a0)
    sb $t5, 0x6($a0)
    addiu $v0, $v0, 0x1
    addu $v1, $v1, $v0
    sh $v1, 0x22($a0)
    andi $v1, $a3, 0xFF
    addu $a3, $a1, $a2
    addu $a3, $a3, $v1
    addiu $a2, $a2, 0x4
    addu $a2, $a1, $a2
    lbu $v0, 0x0($a3)
    addu $a2, $a2, $v1
    sb $v0, 0xC($a0)
    lbu $v0, 0x0($a2)
    nop
    sb $v0, 0xD($a0)
    lbu $v0, 0x0($a3)
    lui $at, %hi(D_80110CEA)
    addiu $at, $at, %lo(D_80110CEA)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sb $v0, 0x14($a0)
    lbu $v0, 0x0($a2)
    nop
    sb $v0, 0x15($a0)
    lbu $v0, 0x0($a3)
    nop
    sb $v0, 0x1C($a0)
    lbu $v0, 0x0($a2)
    lui $at, %hi(D_80110CEA)
    addiu $at, $at, %lo(D_80110CEA)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sb $v0, 0x1D($a0)
    lbu $v0, 0x0($a3)
    lui $at, %hi(D_80110CEA)
    addiu $at, $at, %lo(D_80110CEA)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sb $v0, 0x24($a0)
    lbu $v0, 0x0($a2)
    lui $at, %hi(D_80110CEA)
    addiu $at, $at, %lo(D_80110CEA)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sb $v0, 0x25($a0)
    lui $v1, %hi(gauge_palette)
    lhu $v1, %lo(gauge_palette)($v1)
    lui $v0, %hi(gauge_texture_page)
    lhu $v0, %lo(gauge_texture_page)($v0)
    sh $v1, 0xE($a0)
    lw $v1, 0x0($a0)
    sh $v0, 0x16($a0)
    lw $v0, 0x7C($t2)
    and $v1, $v1, $t1
    and $v0, $v0, $t0
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    lw $v0, 0x7C($t2)
    and $v1, $a0, $t0
    and $v0, $v0, $t1
    or $v0, $v0, $v1
    sw $v0, 0x7C($t2)
    lui $at, %hi(strength_gauges)
    addiu $at, $at, %lo(strength_gauges)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    addiu $a0, $a0, 0x28
    sh $v0, 0x8($a0)
    lui $at, %hi(D_80110CDA)
    addiu $at, $at, %lo(D_80110CDA)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0xA($a0)
    lui $at, %hi(D_80110CE8)
    addiu $at, $at, %lo(D_80110CE8)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    lui $at, %hi(strength_gauges)
    addiu $at, $at, %lo(strength_gauges)
    addu $at, $at, $a1
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x10($a0)
    lui $at, %hi(D_80110CDA)
    addiu $at, $at, %lo(D_80110CDA)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x12($a0)
    lui $at, %hi(strength_gauges)
    addiu $at, $at, %lo(strength_gauges)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x18($a0)
    lui $at, %hi(D_80110CE9)
    addiu $at, $at, %lo(D_80110CE9)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    lui $at, %hi(D_80110CDA)
    addiu $at, $at, %lo(D_80110CDA)
    addu $at, $at, $a1
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x1A($a0)
    lui $at, %hi(D_80110CE8)
    addiu $at, $at, %lo(D_80110CE8)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    lui $at, %hi(strength_gauges)
    addiu $at, $at, %lo(strength_gauges)
    addu $at, $at, $a1
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x20($a0)
    lui $at, %hi(D_80110CE9)
    addiu $at, $at, %lo(D_80110CE9)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    lui $at, %hi(D_80110CDA)
    addiu $at, $at, %lo(D_80110CDA)
    addu $at, $at, $a1
    lhu $a2, 0x0($at)
    ori $v0, $zero, 0x80
    sb $v0, 0x4($a0)
    sb $v0, 0x5($a0)
    sb $v0, 0x6($a0)
    addu $v1, $v1, $a2
    sh $v1, 0x22($a0)
    lui $at, %hi(D_80110CE0)
    addiu $at, $at, %lo(D_80110CE0)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    nop
    sb $v0, 0xC($a0)
    lui $at, %hi(D_80110CE4)
    addiu $at, $at, %lo(D_80110CE4)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    nop
    sb $v0, 0xD($a0)
    lui $at, %hi(D_80110CE0)
    addiu $at, $at, %lo(D_80110CE0)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    lui $at, %hi(D_80110CE8)
    addiu $at, $at, %lo(D_80110CE8)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sb $v0, 0x14($a0)
    lui $at, %hi(D_80110CE4)
    addiu $at, $at, %lo(D_80110CE4)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    nop
    sb $v0, 0x15($a0)
    lui $at, %hi(D_80110CE0)
    addiu $at, $at, %lo(D_80110CE0)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    nop
    sb $v0, 0x1C($a0)
    lui $at, %hi(D_80110CE4)
    addiu $at, $at, %lo(D_80110CE4)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    lui $at, %hi(D_80110CE9)
    addiu $at, $at, %lo(D_80110CE9)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sb $v0, 0x1D($a0)
    lui $at, %hi(D_80110CE0)
    addiu $at, $at, %lo(D_80110CE0)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    lui $at, %hi(D_80110CE8)
    addiu $at, $at, %lo(D_80110CE8)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sb $v0, 0x24($a0)
    lui $at, %hi(D_80110CE4)
    addiu $at, $at, %lo(D_80110CE4)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    lui $at, %hi(D_80110CE9)
    addiu $at, $at, %lo(D_80110CE9)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sb $v0, 0x25($a0)
    lui $v1, %hi(gauge_palette)
    lhu $v1, %lo(gauge_palette)($v1)
    lui $v0, %hi(gauge_texture_page)
    lhu $v0, %lo(gauge_texture_page)($v0)
    sh $v1, 0xE($a0)
    lw $v1, 0x0($a0)
    sh $v0, 0x16($a0)
    lw $v0, 0x7C($t2)
    and $v1, $v1, $t1
    and $v0, $v0, $t0
    or $v1, $v1, $v0
    and $t0, $a0, $t0
    sw $v1, 0x0($a0)
    lw $v0, 0x7C($t2)
    addiu $a0, $a0, 0x28
    sw $a0, 0x509C($t2)
    and $v0, $v0, $t1
    or $v0, $v0, $t0
    jr $ra
     sw $v0, 0x7C($t2)
