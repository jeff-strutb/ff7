# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine mgicmenu 801D0164 OpenMagicMenu
# WHAT IT DOES: Opens the magic menu.
# HOW: Sets up the five cursors. Then it goes through the spells of the party and forgets the All of
#      those that cannot be turned from one target to several.
# Entry: menu_member the member. Exit: nothing.
.section .text.OpenMagicMenu, "ax", @progbits
.globl OpenMagicMenu
OpenMagicMenu:
    addiu $sp, $sp, -0x50
    sw $s3, 0x44($sp)
    lui $s3, %hi(magic_menu_cursors)
    addiu $s3, $s3, %lo(magic_menu_cursors)
    addu $a0, $s3, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    sw $s1, 0x3C($sp)
    ori $s1, $zero, 0x3
    sw $s0, 0x38($sp)
    ori $s0, $zero, 0x1
    sw $ra, 0x48($sp)
    sw $s2, 0x40($sp)
    sw $s1, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $s1, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $zero, 0x2C($sp)
    sw $s0, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    addiu $a0, $s3, 0x12
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    sw $s1, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $s1, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $zero, 0x2C($sp)
    sw $s0, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    addiu $a0, $s3, 0x24
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x3
    ori $s2, $zero, 0x7
    ori $v0, $zero, 0x12
    ori $s0, $zero, 0x2
    sw $s2, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $v0, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $s0, 0x2C($sp)
    sw $zero, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    addiu $a0, $s3, 0x36
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x2
    ori $v0, $zero, 0x8
    sw $s2, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $v0, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $s0, 0x2C($sp)
    sw $zero, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    addiu $a0, $s3, 0x48
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x2
    ori $v0, $zero, 0xC
    sw $s2, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $v0, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $s0, 0x2C($sp)
    sw $zero, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    addu $a2, $zero, $zero
    ori $t0, $zero, 0xFF
    ori $a3, $zero, 0xC
    lui $v0, %hi(menu_member)
    lw $v0, %lo(menu_member)($v0)
    lui $a1, %hi(D_8009CFA4)
    addiu $a1, $a1, %lo(D_8009CFA4)
    lui $at, %hi(magic_menu_step)
    sw $zero, %lo(magic_menu_step)($at)
    lui $at, %hi(magic_menu_member)
    sw $v0, %lo(magic_menu_member)($at)
.L801D02F8:
    addu $a0, $zero, $zero
    addu $v1, $a1, $zero
.L801D0300:
    lbu $v0, 0x0($v1)
    nop
    beq $v0, $t0, .L801D0338
     nop
    lbu $v0, 0x2($v1)
    nop
    beq $v0, $zero, .L801D0338
     nop
    lbu $v0, 0x5($v1)
    nop
    andi $v0, $v0, 0xC
    beq $v0, $a3, .L801D0338
     nop
    sb $zero, 0x2($v1)
.L801D0338:
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x38
    bne $v0, $zero, .L801D0300
     addiu $v1, $v1, 0x8
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0x3
    bne $v0, $zero, .L801D02F8
     addiu $a1, $a1, 0x440
    lw $ra, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine mgicmenu 801D03F0 MagicMenuDrawMember
# WHAT IT DOES: Draws the member whose spells are shown.
# HOW: His values and his portrait at the top left.
# Entry: magic_menu_member the member. Exit: nothing.
.section .text.MagicMenuDrawMember, "ax", @progbits
.globl MagicMenuDrawMember
MagicMenuDrawMember:
    addiu $sp, $sp, -0x38
    ori $a0, $zero, 0x3E
    lui $a2, %hi(magic_menu_member)
    lw $a2, %lo(magic_menu_member)($a2)
    sw $ra, 0x30($sp)
    jal DrawMemberSummaryLow
     ori $a1, $zero, 0x1C
    ori $a0, $zero, 0xA
    ori $a1, $zero, 0x17
    ori $a2, $zero, 0x30
    ori $a3, $zero, 0x30
    lui $v1, %hi(magic_menu_member)
    lw $v1, %lo(magic_menu_member)($v1)
    ori $v0, $zero, 0x30
    sw $zero, 0x10($sp)
    sw $v0, 0x18($sp)
    sw $v0, 0x1C($sp)
    sw $zero, 0x24($sp)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x38
    addiu $v1, $v1, 0xD
    sw $v0, 0x14($sp)
    jal DrawPartyPortraitLow
     sw $v1, 0x20($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addiu $a3, $sp, 0x28
    ori $v0, $zero, 0x100
    sh $zero, 0x28($sp)
    sh $zero, 0x2A($sp)
    sh $v0, 0x2C($sp)
    jal DrawModeAdd
     sh $v0, 0x2E($sp)
    lw $ra, 0x30($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine mgicmenu 801D0490 RunMagicMenu
# WHAT IT DOES: One picture of the magic menu: draws all of it and does what the buttons ask.
# HOW: magic_menu_step says which part has the cursor. The lists are drawn inside a smaller part of the
#      picture, so that they can move by less than a line. Only healing and life magic can be used
#      here; those spells are white, the others grey. With All a spell goes to everybody for less
#      points each. L1 and R1 go to the other members. Both releases do the same; only the places and
#      the letters of the abilities differ.
# Entry: the number of the picture. Exit: nothing, though a value is declared.
.section .text.RunMagicMenu, "ax", @progbits
.globl RunMagicMenu
RunMagicMenu:
    lui $v0, %hi(magic_menu_step)
    lw $v0, %lo(magic_menu_step)($v0)
    addiu $sp, $sp, -0xB8
    sw $ra, 0xB4($sp)
    sw $fp, 0xB0($sp)
    sw $s7, 0xAC($sp)
    sw $s6, 0xA8($sp)
    sw $s5, 0xA4($sp)
    sw $s4, 0xA0($sp)
    sw $s3, 0x9C($sp)
    sw $s2, 0x98($sp)
    sw $s1, 0x94($sp)
    sw $s0, 0x90($sp)
    beq $v0, $zero, .L801D0518
     sw $a0, 0x38($sp)
    lui $s0, %hi(D_801D2A10)
    addiu $s0, $s0, %lo(D_801D2A10)
    ori $a3, $zero, 0x7
    lh $a0, 0x0($s0)
    lui $a1, %hi(D_801D2A12)
    lh $a1, %lo(D_801D2A12)($a1)
    lui $v0, %hi(D_801D2A23)
    lb $v0, %lo(D_801D2A23)($v0)
    addiu $a0, $a0, 0x10
    addiu $a1, $a1, 0x6
    sll $a2, $v0, 2
    addu $a2, $a2, $v0
    sll $a2, $a2, 2
    lui $v0, %hi(magic_menu_texts)
    addiu $v0, $v0, %lo(magic_menu_texts)
    jal DrawMenuTextLow
     addu $a2, $a2, $v0
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
.L801D0518:
    lui $a0, %hi(menu_picture)
    lw $a0, %lo(menu_picture)($a0)
    jal DrawMenuTitleLow
     nop
    lui $v1, %hi(magic_menu_step)
    lw $v1, %lo(magic_menu_step)($v1)
    nop
    sltiu $v0, $v1, 0x5
    beq $v0, $zero, .L801D1700
     sll $v0, $v1, 2
    lui $at, %hi(D_801D0000)
    addiu $at, $at, %lo(D_801D0000)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D055C:
    lui $s0, %hi(D_801D2A00)
    addiu $s0, $s0, %lo(D_801D2A00)
    lh $a0, 0x0($s0)
    lui $v0, %hi(D_801D2A23)
    lb $v0, %lo(D_801D2A23)($v0)
    lh $a1, 0x2($s0)
    addiu $a0, $a0, -0xA
    sll $v0, $v0, 4
    addu $a1, $a1, $v0
    jal DrawWindowHand
     addiu $a1, $a1, 0x9
    lui $s1, %hi(magic_menu_texts)
    addiu $s1, $s1, %lo(magic_menu_texts)
    addu $a2, $s1, $zero
    ori $a3, $zero, 0x7
    lh $a0, 0x0($s0)
    lh $a1, 0x2($s0)
    addiu $a0, $a0, 0x10
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x6
    lui $s2, %hi(D_8009C923)
    addiu $s2, $s2, %lo(D_8009C923)
    lbu $v0, 0x0($s2)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801D05E0
     addiu $a2, $s1, 0x14
    ori $a3, $zero, 0x7
    lh $a0, 0x0($s0)
    lh $a1, 0x2($s0)
    addiu $a0, $a0, 0x10
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x16
.L801D05E0:
    lbu $v0, 0x0($s2)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L801D060C
     addiu $a2, $s1, 0x28
    ori $a3, $zero, 0x7
    lh $a0, 0x0($s0)
    lh $a1, 0x2($s0)
    addiu $a0, $a0, 0x10
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x26
.L801D060C:
    j .L801D16F8
     addu $a0, $s0, $zero
.L801D0614:
    lui $v1, %hi(magic_menu_member)
    lw $v1, %lo(magic_menu_member)($v1)
    lui $a2, %hi(D_801D2A47)
    lb $a2, %lo(D_801D2A47)($a2)
    lui $a1, %hi(D_801D2A46)
    lb $a1, %lo(D_801D2A46)($a1)
    lui $a0, %hi(D_801D2A3E)
    lh $a0, %lo(D_801D2A3E)($a0)
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $v1, %hi(D_8009CFA4)
    addiu $v1, $v1, %lo(D_8009CFA4)
    addu $v0, $v0, $v1
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    addu $v1, $a1, $v1
    sw $v0, 0x40($sp)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    addu $s7, $v1, $v0
    lui $v1, %hi(magic_menu_step)
    lw $v1, %lo(magic_menu_step)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801D08A4
     nop
    lui $v0, %hi(magic_menu_to_all)
    lw $v0, %lo(magic_menu_to_all)($v0)
    nop
    beq $v0, $zero, .L801D06C4
     ori $s2, $zero, 0x64
    lui $v0, 0x5555
    lw $t0, 0x38($sp)
    ori $v0, $v0, 0x5556
    mult $t0, $v0
    ori $a0, $zero, 0x64
    sra $v1, $t0, 31
    mfhi $t0
    subu $v1, $t0, $v1
    sll $v0, $v1, 1
    lw $t0, 0x38($sp)
    addu $v0, $v0, $v1
    j .L801D06D0
     subu $v0, $t0, $v0
.L801D06C4:
    lui $v0, %hi(D_801D2A35)
    lb $v0, %lo(D_801D2A35)($v0)
    ori $a0, $zero, 0x64
.L801D06D0:
    sll $a1, $v0, 3
    subu $a1, $a1, $v0
    sll $a1, $a1, 3
    jal DrawWindowHand
     addiu $a1, $a1, 0x4E
    addu $s1, $zero, $zero
    ori $fp, $zero, 0x30
    ori $s6, $zero, 0x100
    ori $s0, $zero, 0xD
    ori $s5, $zero, 0x38
    ori $s4, $zero, 0x5
    ori $s3, $zero, 0xA
.L801D0700:
    lui $at, %hi(D_8009C21F)
    addiu $at, $at, %lo(D_8009C21F)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L801D0780
     addiu $a0, $s2, 0x50
    ori $t0, $zero, 0x32
    addu $a1, $t0, $s3
    jal DrawMemberSummaryLow
     addu $a2, $s1, $zero
    addiu $a0, $s2, 0x16
    ori $t0, $zero, 0x32
    addu $a1, $t0, $s4
    ori $a2, $zero, 0x30
    ori $a3, $zero, 0x30
    sw $zero, 0x10($sp)
    sw $s5, 0x14($sp)
    sw $fp, 0x18($sp)
    sw $fp, 0x1C($sp)
    sw $s0, 0x20($sp)
    jal DrawPartyPortraitLow
     sw $zero, 0x24($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addiu $a3, $sp, 0x30
    sh $zero, 0x30($sp)
    sh $zero, 0x32($sp)
    sh $s6, 0x34($sp)
    jal DrawModeAdd
     sh $s6, 0x36($sp)
.L801D0780:
    addiu $s0, $s0, 0x1
    addiu $s5, $s5, 0x30
    addiu $s4, $s4, 0x38
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L801D0700
     addiu $s3, $s3, 0x38
    addu $a0, $zero, $zero
    lw $t0, 0x40($sp)
    sll $s0, $s7, 3
    addu $s0, $s0, $t0
    lbu $a1, 0x0($s0)
    jal GetKernelText
     ori $a2, $zero, 0x8
    jal GetTextWidthLow
     addu $a0, $v0, $zero
    addu $a0, $zero, $zero
    ori $a2, $zero, 0x8
    lbu $a1, 0x0($s0)
    jal GetKernelText
     addu $s0, $v0, $zero
    srl $v1, $s0, 31
    addu $s0, $s0, $v1
    sra $s0, $s0, 1
    addiu $s0, $s0, -0x88
    subu $a0, $s2, $s0
    ori $t0, $zero, 0x32
    addiu $a1, $t0, -0xE
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    addiu $a0, $sp, 0x28
    addiu $a1, $s2, 0x5B
    ori $t0, $zero, 0x32
    addiu $a2, $t0, -0x14
    ori $a3, $zero, 0x5B
    ori $v0, $zero, 0x18
    jal SetMenuRect
     sw $v0, 0x10($sp)
    jal DrawMenuWindowLow
     addiu $a0, $sp, 0x28
    addiu $a0, $sp, 0x28
    addu $a1, $s2, $zero
    ori $a2, $zero, 0x32
    ori $a3, $zero, 0xAA
    ori $v0, $zero, 0xAB
    jal SetMenuRect
     sw $v0, 0x10($sp)
    jal DrawMenuWindowLow
     addiu $a0, $sp, 0x28
    lw $t0, 0x38($sp)
    nop
    andi $v0, $t0, 0x2
    beq $v0, $zero, .L801D08E0
     nop
    lui $v0, %hi(D_801D2A46)
    lb $v0, %lo(D_801D2A46)($v0)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    lui $v0, %hi(D_801D29F8)
    lh $v0, %lo(D_801D29F8)($v0)
    addiu $a0, $a0, 0x14
    addu $a0, $v0, $a0
    lui $v0, %hi(D_801D2A47)
    lb $v0, %lo(D_801D2A47)($v0)
    lui $a1, %hi(D_801D29FA)
    lh $a1, %lo(D_801D29FA)($a1)
    j .L801D08D4
     sll $v0, $v0, 4
.L801D08A4:
    sll $a0, $a1, 1
    addu $a0, $a0, $a1
    sll $a0, $a0, 2
    addu $a0, $a0, $a1
    sll $a0, $a0, 3
    addiu $a0, $a0, 0x14
    lui $v0, %hi(D_801D29F8)
    lh $v0, %lo(D_801D29F8)($v0)
    lui $a1, %hi(D_801D29FA)
    lh $a1, %lo(D_801D29FA)($a1)
    addu $a0, $v0, $a0
    sll $v0, $a2, 4
.L801D08D4:
    addu $a1, $a1, $v0
    jal DrawWindowHand
     addiu $a1, $a1, 0xB
.L801D08E0:
    lw $t0, 0x40($sp)
    sll $v0, $s7, 3
    addu $s0, $v0, $t0
    lbu $a1, 0x0($s0)
    ori $s1, $zero, 0xFF
    beq $a1, $s1, .L801D0920
     addu $a0, $zero, $zero
    jal GetKernelText
     addu $a2, $zero, $zero
    ori $a0, $zero, 0x10
    addu $a2, $v0, $zero
    lui $a1, %hi(D_801D29F2)
    lh $a1, %lo(D_801D29F2)($a1)
    ori $a3, $zero, 0x7
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x6
.L801D0920:
    lui $a2, %hi(D_801D290C)
    addiu $a2, $a2, %lo(D_801D290C)
    ori $a3, $zero, 0x5
    lui $s2, %hi(magic_menu_windows)
    addiu $s2, $s2, %lo(magic_menu_windows)
    lh $a0, 0x0($s2)
    lui $a1, %hi(D_801D29EA)
    lh $a1, %lo(D_801D29EA)($a1)
    addiu $a0, $a0, 0x8E
    jal DrawMenuSignsLow
     addiu $a1, $a1, 0xC
    lbu $v0, 0x0($s0)
    nop
    beq $v0, $s1, .L801D0B48
     addu $s3, $zero, $zero
    addu $s1, $zero, $zero
    addu $s4, $s0, $zero
    ori $s6, $zero, 0x7
    addu $s5, $s2, $zero
    addu $fp, $zero, $zero
.L801D0970:
    beq $s1, $zero, .L801D098C
     nop
    ori $v0, $zero, 0x1
    beq $s1, $v0, .L801D0998
     nop
    j .L801D09A4
     nop
.L801D098C:
    lbu $v0, 0x2($s4)
    j .L801D09D0
     sltu $v0, $zero, $v0
.L801D0998:
    lbu $v0, 0x4($s4)
    j .L801D09D0
     sltu $v0, $zero, $v0
.L801D09A4:
    bne $s1, $s6, .L801D09C0
     addiu $v1, $s1, -0x2
    lbu $v0, 0x7($s4)
    nop
    srl $v0, $v0, 5
    j .L801D09D0
     sltu $v0, $zero, $v0
.L801D09C0:
    lbu $v0, 0x7($s4)
    nop
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
.L801D09D0:
    subu $v0, $zero, $v0
    andi $s0, $v0, 0x7
    beq $s0, $zero, .L801D0B08
     nop
    lh $a1, 0x0($s5)
    bgez $s3, .L801D09F0
     addu $v1, $s3, $zero
    addiu $v1, $s3, 0x3
.L801D09F0:
    sra $v1, $v1, 2
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $s0, $v0, 3
    addiu $a0, $s0, 0x9A
    addu $a0, $a1, $a0
    lui $a2, %hi(D_801D2920)
    addiu $a2, $a2, %lo(D_801D2920)
    addu $a2, $fp, $a2
    ori $a3, $zero, 0x7
    lh $a1, 0x2($s5)
    andi $v1, $s3, 0x3
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addiu $s2, $v0, 0x1A
    jal DrawMenuSignsLow
     addu $a1, $a1, $s2
    bne $s1, $zero, .L801D0A5C
     ori $v0, $zero, 0x1
    ori $a3, $zero, 0x3
    lbu $a2, 0x2($s4)
    sw $s6, 0x10($sp)
    lh $a0, 0x0($s5)
    lh $a1, 0x2($s5)
    j .L801D0A7C
     addiu $v0, $s0, 0xB4
.L801D0A5C:
    bne $s1, $v0, .L801D0AD8
     ori $a3, $zero, 0x3
    lbu $a2, 0x4($s4)
    addiu $v0, $s0, 0xB4
    sw $s6, 0x10($sp)
    lh $a0, 0x0($s5)
    lui $a1, %hi(D_801D29EA)
    lh $a1, %lo(D_801D29EA)($a1)
.L801D0A7C:
    addu $a0, $a0, $v0
    jal DrawNumberLow
     addu $a1, $a1, $s2
    ori $a2, $zero, 0x78
    ori $a3, $zero, 0x8
    ori $v0, $zero, 0x8
    sw $v0, 0x10($sp)
    sw $v0, 0x14($sp)
    addiu $v0, $s0, 0xCA
    sw $s6, 0x18($sp)
    sw $zero, 0x1C($sp)
    lhu $a0, 0x0($s5)
    lui $a1, %hi(D_801D29EA)
    lhu $a1, %lo(D_801D29EA)($a1)
    addu $a0, $a0, $v0
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    addu $a1, $a1, $s2
    sll $a1, $a1, 16
    jal DrawMenuSpriteLow
     sra $a1, $a1, 16
    j .L801D0B08
     addiu $s3, $s3, 0x1
.L801D0AD8:
    bne $s1, $s6, .L801D0B04
     addiu $v0, $s0, 0xB4
    lbu $a2, 0x7($s4)
    sw $s1, 0x10($sp)
    lh $a0, 0x0($s5)
    lui $a1, %hi(D_801D29EA)
    lh $a1, %lo(D_801D29EA)($a1)
    addu $a0, $a0, $v0
    addu $a1, $a1, $s2
    jal DrawNumberLow
     srl $a2, $a2, 5
.L801D0B04:
    addiu $s3, $s3, 0x1
.L801D0B08:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x8
    bne $v0, $zero, .L801D0970
     addiu $fp, $fp, 0x14
    bne $s3, $zero, .L801D0B4C
     addu $a2, $zero, $zero
    lui $a2, %hi(D_801D29C0)
    addiu $a2, $a2, %lo(D_801D29C0)
    ori $a3, $zero, 0x7
    lui $a0, %hi(magic_menu_windows)
    lh $a0, %lo(magic_menu_windows)($a0)
    lui $a1, %hi(D_801D29EA)
    lh $a1, %lo(D_801D29EA)($a1)
    addiu $a0, $a0, 0x9A
    jal DrawMenuSignsLow
     addiu $a1, $a1, 0x1A
.L801D0B48:
    addu $a2, $zero, $zero
.L801D0B4C:
    ori $a3, $zero, 0x10
    ori $v0, $zero, 0x28
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x10
    lui $s0, %hi(D_801D2A08)
    addiu $s0, $s0, %lo(D_801D2A08)
    sw $v0, 0x14($sp)
    lhu $a0, 0x0($s0)
    lui $a1, %hi(D_801D2A0A)
    lhu $a1, %lo(D_801D2A0A)($a1)
    ori $v0, $zero, 0x1
    sw $v0, 0x18($sp)
    sw $zero, 0x1C($sp)
    addiu $a0, $a0, 0x10
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    addiu $a1, $a1, 0x6
    sll $a1, $a1, 16
    jal DrawMenuSpriteLow
     sra $a1, $a1, 16
    lw $t0, 0x40($sp)
    sll $v0, $s7, 3
    addu $a0, $v0, $t0
    lbu $v1, 0x0($a0)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L801D0BDC
     ori $a3, $zero, 0x3
    lbu $a2, 0x1($a0)
    ori $v0, $zero, 0x7
    sw $v0, 0x10($sp)
    lh $a0, 0x0($s0)
    lui $a1, %hi(D_801D2A0A)
    lh $a1, %lo(D_801D2A0A)($a1)
    addiu $a0, $a0, 0x18
    jal DrawNumberZerosLow
     addiu $a1, $a1, 0x24
.L801D0BDC:
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addiu $s0, $sp, 0x30
    addu $a3, $s0, $zero
    ori $v0, $zero, 0xFF
    sh $zero, 0x30($sp)
    sh $zero, 0x32($sp)
    sh $v0, 0x34($sp)
    jal DrawModeAdd
     sh $v0, 0x36($sp)
    lui $a0, %hi(magic_menu_scroll_bar)
    addiu $a0, $a0, %lo(magic_menu_scroll_bar)
    ori $v0, $zero, 0x7
    sh $v0, 0x0($a0)
    ori $v0, $zero, 0x12
    lui $at, %hi(D_801D2A8E)
    sh $v0, %lo(D_801D2A8E)($at)
    ori $v0, $zero, 0x160
    lui $s1, %hi(D_801D2A3E)
    addiu $s1, $s1, %lo(D_801D2A3E)
    lui $at, %hi(D_801D2A92)
    sh $v0, %lo(D_801D2A92)($at)
    lhu $v1, 0x0($s1)
    ori $v0, $zero, 0xA
    lui $at, %hi(D_801D2A96)
    sh $v0, %lo(D_801D2A96)($at)
    lui $v0, %hi(D_801D29FA)
    lhu $v0, %lo(D_801D29FA)($v0)
    lui $at, %hi(D_801D2A90)
    sh $v1, %lo(D_801D2A90)($at)
    lui $v1, %hi(D_801D29FE)
    lhu $v1, %lo(D_801D29FE)($v1)
    addiu $v0, $v0, 0x4
    lui $at, %hi(D_801D2A94)
    sh $v0, %lo(D_801D2A94)($at)
    addiu $v1, $v1, -0x7
    lui $at, %hi(D_801D2A98)
    sh $v1, %lo(D_801D2A98)($at)
    jal DrawScrollBarLow
     ori $s5, $zero, 0x7
    addu $a1, $s0, $zero
    lui $v1, %hi(menu_picture)
    lw $v1, %lo(menu_picture)($v1)
    ori $v0, $zero, 0x5
    sh $v0, 0x32($sp)
    ori $v0, $zero, 0x16C
    sh $v0, 0x34($sp)
    ori $v0, $zero, 0xDB
    sh $v0, 0x36($sp)
    lui $v0, %hi(menu_draw_envs)
    addiu $v0, $v0, %lo(menu_draw_envs)
    sh $zero, 0x30($sp)
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    jal DrawAreaAdd
     addu $a0, $a0, $v0
    lui $v0, %hi(D_801D2A44)
    lh $v0, %lo(D_801D2A44)($v0)
    nop
    beq $v0, $zero, .L801D0CE4
     nop
    ori $s5, $zero, 0x8
.L801D0CE4:
    beq $s5, $zero, .L801D1694
     addu $s2, $zero, $zero
    ori $s7, $zero, 0x8
    addu $s6, $zero, $zero
.L801D0CF4:
    addu $s1, $zero, $zero
    addu $s4, $s6, $zero
    addu $fp, $s7, $zero
    ori $s3, $zero, 0x30
.L801D0D04:
    lui $v0, %hi(D_801D2A3E)
    lh $v0, %lo(D_801D2A3E)($v0)
    lw $t0, 0x40($sp)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    addu $v1, $v1, $s1
    addu $v1, $s4, $v1
    sll $v1, $v1, 3
    addu $v1, $v1, $t0
    lbu $v1, 0x0($v1)
    nop
    slti $v0, $v1, 0x9
    beq $v0, $zero, .L801D0D5C
     slti $v0, $v1, 0x7
    beq $v0, $zero, .L801D0D68
     slti $v0, $v1, 0x3
    beq $v0, $zero, .L801D0D6C
     addu $s0, $zero, $zero
    bltz $v1, .L801D0D6C
     nop
    j .L801D0D6C
     ori $s0, $zero, 0x7
.L801D0D5C:
    ori $v0, $zero, 0x33
    bne $v1, $v0, .L801D0D6C
     addu $s0, $zero, $zero
.L801D0D68:
    ori $s0, $zero, 0x7
.L801D0D6C:
    lui $v0, %hi(D_801D2A3E)
    lh $v0, %lo(D_801D2A3E)($v0)
    lw $t0, 0x40($sp)
    sll $v1, $v0, 1
    addu $a1, $v1, $v0
    addu $v0, $a1, $s1
    addu $v0, $s4, $v0
    sll $v0, $v0, 3
    addu $v0, $v0, $t0
    lbu $v1, 0x0($v0)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L801D0DE8
     addu $a0, $zero, $zero
    addu $v0, $s4, $s1
    addu $v0, $a1, $v0
    sll $v0, $v0, 3
    addu $v0, $v0, $t0
    lbu $a1, 0x0($v0)
    jal GetKernelText
     ori $a2, $zero, 0x8
    addu $a0, $s3, $zero
    addu $a2, $v0, $zero
    addu $a3, $s0, $zero
    lui $v0, %hi(D_801D29FA)
    lh $v0, %lo(D_801D29FA)($v0)
    lui $a1, %hi(D_801D2A4B)
    lb $a1, %lo(D_801D2A4B)($a1)
    addu $v0, $v0, $fp
    sll $a1, $a1, 2
    jal DrawMenuTextLow
     addu $a1, $v0, $a1
.L801D0DE8:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L801D0D04
     addiu $s3, $s3, 0x68
    addiu $s7, $s7, 0x10
    addiu $s2, $s2, 0x1
    slt $v0, $s2, $s5
    bne $v0, $zero, .L801D0CF4
     addiu $s6, $s6, 0x3
    j .L801D1698
     addiu $a1, $sp, 0x30
.L801D0E14:
    lui $s0, %hi(D_801D2A58)
    addiu $s0, $s0, %lo(D_801D2A58)
    lb $v0, 0x0($s0)
    lui $s2, %hi(D_801D29F8)
    addiu $s2, $s2, %lo(D_801D29F8)
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    subu $a0, $a0, $v0
    lh $v0, 0x0($s2)
    sll $a0, $a0, 4
    addu $a0, $v0, $a0
    lui $v0, %hi(D_801D2A59)
    lb $v0, %lo(D_801D2A59)($v0)
    lui $a1, %hi(D_801D29FA)
    lh $a1, %lo(D_801D29FA)($a1)
    sll $v0, $v0, 4
    addu $a1, $a1, $v0
    jal DrawWindowHand
     addiu $a1, $a1, 0xB
    lui $v1, %hi(magic_menu_member)
    lw $v1, %lo(magic_menu_member)($v1)
    lui $a0, %hi(D_801D2A59)
    lb $a0, %lo(D_801D2A59)($a0)
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $v1, %hi(D_8009D164)
    addiu $v1, $v1, %lo(D_8009D164)
    addu $v0, $v0, $v1
    sll $a0, $a0, 1
    sw $v0, 0x40($sp)
    lb $v1, 0x0($s0)
    lui $v0, %hi(D_801D2A50)
    lh $v0, %lo(D_801D2A50)($v0)
    lw $t0, 0x40($sp)
    addu $v1, $v1, $a0
    sll $v0, $v0, 1
    addu $s7, $v1, $v0
    sll $v0, $s7, 3
    addu $s0, $v0, $t0
    lbu $v0, 0x0($s0)
    ori $s1, $zero, 0xFF
    beq $v0, $s1, .L801D0EF0
     ori $a0, $zero, 0x1
    addu $a1, $s7, $zero
    jal GetKernelText
     addu $a2, $zero, $zero
    ori $a0, $zero, 0x10
    addu $a2, $v0, $zero
    lui $a1, %hi(D_801D29F2)
    lh $a1, %lo(D_801D29F2)($a1)
    ori $a3, $zero, 0x7
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x6
.L801D0EF0:
    lui $a2, %hi(D_801D290C)
    addiu $a2, $a2, %lo(D_801D290C)
    ori $a3, $zero, 0x5
    lui $a0, %hi(magic_menu_windows)
    lh $a0, %lo(magic_menu_windows)($a0)
    lui $a1, %hi(D_801D29EA)
    lh $a1, %lo(D_801D29EA)($a1)
    addiu $a0, $a0, 0x8E
    jal DrawMenuSignsLow
     addiu $a1, $a1, 0xC
    lbu $v0, 0x0($s0)
    nop
    beq $v0, $s1, .L801D10F4
     addu $s3, $zero, $zero
    addu $s1, $zero, $zero
    addu $s4, $s0, $zero
    ori $fp, $zero, 0x7
    addiu $s5, $s2, -0x10
    addu $s6, $zero, $zero
.L801D0F3C:
    beq $s1, $zero, .L801D0F54
     ori $v0, $zero, 0x1
    beq $s1, $v0, .L801D0F5C
     nop
    j .L801D0F68
     nop
.L801D0F54:
    j .L801D0F9C
     addu $s0, $zero, $zero
.L801D0F5C:
    lbu $v0, 0x4($s4)
    j .L801D0F94
     sltu $v0, $zero, $v0
.L801D0F68:
    bne $s1, $fp, .L801D0F84
     addiu $v1, $s1, -0x2
    lbu $v0, 0x7($s4)
    nop
    srl $v0, $v0, 5
    j .L801D0F94
     sltu $v0, $zero, $v0
.L801D0F84:
    lbu $v0, 0x7($s4)
    nop
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
.L801D0F94:
    subu $v0, $zero, $v0
    andi $s0, $v0, 0x7
.L801D0F9C:
    beq $s0, $zero, .L801D10B4
     nop
    beq $s1, $zero, .L801D10B4
     nop
    lh $a1, 0x0($s5)
    bgez $s3, .L801D0FBC
     addu $v1, $s3, $zero
    addiu $v1, $s3, 0x3
.L801D0FBC:
    sra $v1, $v1, 2
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $s2, $v0, 3
    addiu $a0, $s2, 0x9A
    addu $a0, $a1, $a0
    lui $a2, %hi(D_801D2920)
    addiu $a2, $a2, %lo(D_801D2920)
    addu $a2, $s6, $a2
    ori $a3, $zero, 0x7
    lh $a1, 0x2($s5)
    andi $v1, $s3, 0x3
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addiu $s0, $v0, 0x1A
    jal DrawMenuSignsLow
     addu $a1, $a1, $s0
    ori $v0, $zero, 0x1
    bne $s1, $v0, .L801D1084
     ori $a3, $zero, 0x3
    lbu $a2, 0x4($s4)
    addiu $v0, $s2, 0xB4
    sw $fp, 0x10($sp)
    lh $a0, 0x0($s5)
    lui $a1, %hi(D_801D29EA)
    lh $a1, %lo(D_801D29EA)($a1)
    addu $a0, $a0, $v0
    jal DrawNumberLow
     addu $a1, $a1, $s0
    ori $a2, $zero, 0x78
    ori $a3, $zero, 0x8
    ori $v0, $zero, 0x8
    sw $v0, 0x10($sp)
    sw $v0, 0x14($sp)
    addiu $v0, $s2, 0xCA
    sw $fp, 0x18($sp)
    sw $zero, 0x1C($sp)
    lhu $a0, 0x0($s5)
    lui $a1, %hi(D_801D29EA)
    lhu $a1, %lo(D_801D29EA)($a1)
    addu $a0, $a0, $v0
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    addu $a1, $a1, $s0
    sll $a1, $a1, 16
    jal DrawMenuSpriteLow
     sra $a1, $a1, 16
    j .L801D10B4
     addiu $s3, $s3, 0x1
.L801D1084:
    bne $s1, $fp, .L801D10B0
     addiu $v0, $s2, 0xB4
    lbu $a2, 0x7($s4)
    sw $s1, 0x10($sp)
    lh $a0, 0x0($s5)
    lui $a1, %hi(D_801D29EA)
    lh $a1, %lo(D_801D29EA)($a1)
    addu $a0, $a0, $v0
    addu $a1, $a1, $s0
    jal DrawNumberLow
     srl $a2, $a2, 5
.L801D10B0:
    addiu $s3, $s3, 0x1
.L801D10B4:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x8
    bne $v0, $zero, .L801D0F3C
     addiu $s6, $s6, 0x14
    bne $s3, $zero, .L801D10F8
     addu $a2, $zero, $zero
    lui $a2, %hi(D_801D29C0)
    addiu $a2, $a2, %lo(D_801D29C0)
    ori $a3, $zero, 0x7
    lui $a0, %hi(magic_menu_windows)
    lh $a0, %lo(magic_menu_windows)($a0)
    lui $a1, %hi(D_801D29EA)
    lh $a1, %lo(D_801D29EA)($a1)
    addiu $a0, $a0, 0x9A
    jal DrawMenuSignsLow
     addiu $a1, $a1, 0x1A
.L801D10F4:
    addu $a2, $zero, $zero
.L801D10F8:
    ori $a3, $zero, 0x10
    ori $v0, $zero, 0x28
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x10
    lui $s0, %hi(D_801D2A08)
    addiu $s0, $s0, %lo(D_801D2A08)
    sw $v0, 0x14($sp)
    lhu $a0, 0x0($s0)
    lui $a1, %hi(D_801D2A0A)
    lhu $a1, %lo(D_801D2A0A)($a1)
    ori $v0, $zero, 0x1
    sw $v0, 0x18($sp)
    sw $zero, 0x1C($sp)
    addiu $a0, $a0, 0x10
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    addiu $a1, $a1, 0x6
    sll $a1, $a1, 16
    jal DrawMenuSpriteLow
     sra $a1, $a1, 16
    lw $t0, 0x40($sp)
    sll $v0, $s7, 3
    addu $a0, $v0, $t0
    lbu $v1, 0x0($a0)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L801D1188
     ori $a3, $zero, 0x3
    lbu $a2, 0x1($a0)
    ori $v0, $zero, 0x7
    sw $v0, 0x10($sp)
    lh $a0, 0x0($s0)
    lui $a1, %hi(D_801D2A0A)
    lh $a1, %lo(D_801D2A0A)($a1)
    addiu $a0, $a0, 0x18
    jal DrawNumberZerosLow
     addiu $a1, $a1, 0x24
.L801D1188:
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addiu $s0, $sp, 0x30
    addu $a3, $s0, $zero
    ori $v0, $zero, 0xFF
    sh $zero, 0x30($sp)
    sh $zero, 0x32($sp)
    sh $v0, 0x34($sp)
    jal DrawModeAdd
     sh $v0, 0x36($sp)
    lui $a0, %hi(magic_menu_scroll_bar)
    addiu $a0, $a0, %lo(magic_menu_scroll_bar)
    ori $v0, $zero, 0x7
    sh $v0, 0x0($a0)
    ori $v0, $zero, 0x8
    lui $at, %hi(D_801D2A8E)
    sh $v0, %lo(D_801D2A8E)($at)
    ori $v0, $zero, 0x160
    lui $s1, %hi(D_801D2A50)
    addiu $s1, $s1, %lo(D_801D2A50)
    lui $at, %hi(D_801D2A92)
    sh $v0, %lo(D_801D2A92)($at)
    lhu $v1, 0x0($s1)
    ori $v0, $zero, 0xA
    lui $at, %hi(D_801D2A96)
    sh $v0, %lo(D_801D2A96)($at)
    lui $v0, %hi(D_801D29FA)
    lhu $v0, %lo(D_801D29FA)($v0)
    lui $at, %hi(D_801D2A90)
    sh $v1, %lo(D_801D2A90)($at)
    lui $v1, %hi(D_801D29FE)
    lhu $v1, %lo(D_801D29FE)($v1)
    addiu $v0, $v0, 0x4
    lui $at, %hi(D_801D2A94)
    sh $v0, %lo(D_801D2A94)($at)
    addiu $v1, $v1, -0x7
    lui $at, %hi(D_801D2A98)
    sh $v1, %lo(D_801D2A98)($at)
    jal DrawScrollBarLow
     ori $s5, $zero, 0x7
    addu $a1, $s0, $zero
    lui $v1, %hi(menu_picture)
    lw $v1, %lo(menu_picture)($v1)
    ori $v0, $zero, 0x5
    sh $v0, 0x32($sp)
    ori $v0, $zero, 0x16C
    sh $v0, 0x34($sp)
    ori $v0, $zero, 0xDB
    sh $v0, 0x36($sp)
    lui $v0, %hi(menu_draw_envs)
    addiu $v0, $v0, %lo(menu_draw_envs)
    sh $zero, 0x30($sp)
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    jal DrawAreaAdd
     addu $a0, $a0, $v0
    lui $v0, %hi(D_801D2A56)
    lh $v0, %lo(D_801D2A56)($v0)
    nop
    beq $v0, $zero, .L801D1290
     nop
    ori $s5, $zero, 0x8
.L801D1290:
    beq $s5, $zero, .L801D1694
     addu $s2, $zero, $zero
    addu $s6, $s1, $zero
    ori $s3, $zero, 0x8
.L801D12A0:
    addu $s1, $zero, $zero
    addu $s4, $s3, $zero
    ori $s0, $zero, 0x1C
.L801D12AC:
    sll $v1, $s2, 1
    addu $v1, $v1, $s1
    lh $v0, 0x0($s6)
    lw $t0, 0x40($sp)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $t0
    lbu $a1, 0x0($v0)
    ori $v0, $zero, 0xFF
    beq $a1, $v0, .L801D130C
     ori $a0, $zero, 0x1
    jal GetKernelText
     ori $a2, $zero, 0x8
    addu $a0, $s0, $zero
    addu $a2, $v0, $zero
    ori $a3, $zero, 0x7
    lui $v0, %hi(D_801D29FA)
    lh $v0, %lo(D_801D29FA)($v0)
    lb $a1, 0xD($s6)
    addu $v0, $v0, $s4
    sll $a1, $a1, 2
    jal DrawMenuTextLow
     addu $a1, $v0, $a1
.L801D130C:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x2
    bne $v0, $zero, .L801D12AC
     addiu $s0, $s0, 0xB0
    addiu $s2, $s2, 0x1
    slt $v0, $s2, $s5
    bne $v0, $zero, .L801D12A0
     addiu $s3, $s3, 0x10
    j .L801D1698
     addiu $a1, $sp, 0x30
.L801D1334:
    lui $s3, %hi(D_801D2A6A)
    addiu $s3, $s3, %lo(D_801D2A6A)
    lb $v0, 0x0($s3)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    subu $a0, $a0, $v0
    lui $v0, %hi(D_801D29F8)
    lh $v0, %lo(D_801D29F8)($v0)
    sll $a0, $a0, 4
    addu $a0, $v0, $a0
    lui $v0, %hi(D_801D2A6B)
    lb $v0, %lo(D_801D2A6B)($v0)
    lui $a1, %hi(D_801D29FA)
    lh $a1, %lo(D_801D29FA)($a1)
    sll $v0, $v0, 4
    addu $a1, $a1, $v0
    jal DrawWindowHand
     addiu $a1, $a1, 0xB
    lui $v1, %hi(magic_menu_member)
    lw $v1, %lo(magic_menu_member)($v1)
    lui $a0, %hi(D_801D2A6B)
    lb $a0, %lo(D_801D2A6B)($a0)
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $v1, %hi(D_8009D1E4)
    addiu $v1, $v1, %lo(D_8009D1E4)
    addu $v0, $v0, $v1
    sll $a0, $a0, 1
    sw $v0, 0x40($sp)
    lb $v1, 0x0($s3)
    lui $v0, %hi(D_801D2A62)
    lh $v0, %lo(D_801D2A62)($v0)
    lw $t0, 0x40($sp)
    addu $v1, $v1, $a0
    sll $v0, $v0, 1
    addu $s7, $v1, $v0
    sll $v0, $s7, 3
    addu $s0, $v0, $t0
    lbu $v0, 0x0($s0)
    ori $s2, $zero, 0xFF
    beq $v0, $s2, .L801D1410
     ori $a0, $zero, 0x2
    addu $a1, $s7, $zero
    jal GetKernelText
     addu $a2, $zero, $zero
    ori $a0, $zero, 0x10
    addu $a2, $v0, $zero
    lui $a1, %hi(D_801D29F2)
    lh $a1, %lo(D_801D29F2)($a1)
    ori $a3, $zero, 0x7
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x6
.L801D1410:
    lui $s1, %hi(D_801D290C)
    addiu $s1, $s1, %lo(D_801D290C)
    addu $a2, $s1, $zero
    ori $a3, $zero, 0x5
    lui $a0, %hi(magic_menu_windows)
    lh $a0, %lo(magic_menu_windows)($a0)
    lui $a1, %hi(D_801D29EA)
    lh $a1, %lo(D_801D29EA)($a1)
    addiu $a0, $a0, 0x8E
    jal DrawMenuSignsLow
     addiu $a1, $a1, 0xC
    lbu $v0, 0x0($s0)
    nop
    beq $v0, $s2, .L801D146C
     addiu $a2, $s1, 0xB4
    ori $a3, $zero, 0x7
    lui $a0, %hi(magic_menu_windows)
    lh $a0, %lo(magic_menu_windows)($a0)
    lui $a1, %hi(D_801D29EA)
    lh $a1, %lo(D_801D29EA)($a1)
    addiu $a0, $a0, 0x9A
    jal DrawMenuSignsLow
     addiu $a1, $a1, 0x1A
.L801D146C:
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x10
    lui $a0, %hi(D_801D2A08)
    lhu $a0, %lo(D_801D2A08)($a0)
    lui $a1, %hi(D_801D2A0A)
    lhu $a1, %lo(D_801D2A0A)($a1)
    ori $v0, $zero, 0x28
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x10
    sw $v0, 0x14($sp)
    ori $v0, $zero, 0x1
    sw $v0, 0x18($sp)
    sw $zero, 0x1C($sp)
    addiu $a0, $a0, 0x10
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    addiu $a1, $a1, 0x6
    sll $a1, $a1, 16
    jal DrawMenuSpriteLow
     sra $a1, $a1, 16
    lbu $v0, 0x0($s0)
    nop
    beq $v0, $s2, .L801D14F4
     ori $a3, $zero, 0x3
    lbu $a2, 0x1($s0)
    lui $a0, %hi(D_801D2A08)
    lh $a0, %lo(D_801D2A08)($a0)
    lui $a1, %hi(D_801D2A0A)
    lh $a1, %lo(D_801D2A0A)($a1)
    ori $v0, $zero, 0x7
    sw $v0, 0x10($sp)
    addiu $a0, $a0, 0x18
    jal DrawNumberZerosLow
     addiu $a1, $a1, 0x24
.L801D14F4:
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addiu $s0, $sp, 0x30
    addu $a3, $s0, $zero
    ori $v0, $zero, 0xFF
    sh $zero, 0x30($sp)
    sh $zero, 0x32($sp)
    sh $v0, 0x34($sp)
    jal DrawModeAdd
     sh $v0, 0x36($sp)
    lui $a0, %hi(magic_menu_scroll_bar)
    addiu $a0, $a0, %lo(magic_menu_scroll_bar)
    ori $v0, $zero, 0x7
    sh $v0, 0x0($a0)
    lui $v1, %hi(D_801D2A62)
    lhu $v1, %lo(D_801D2A62)($v1)
    ori $v0, $zero, 0xC
    lui $at, %hi(D_801D2A8E)
    sh $v0, %lo(D_801D2A8E)($at)
    ori $v0, $zero, 0x160
    lui $at, %hi(D_801D2A92)
    sh $v0, %lo(D_801D2A92)($at)
    ori $v0, $zero, 0xA
    lui $at, %hi(D_801D2A96)
    sh $v0, %lo(D_801D2A96)($at)
    lui $v0, %hi(D_801D29FA)
    lhu $v0, %lo(D_801D29FA)($v0)
    lui $at, %hi(D_801D2A90)
    sh $v1, %lo(D_801D2A90)($at)
    lui $v1, %hi(D_801D29FE)
    lhu $v1, %lo(D_801D29FE)($v1)
    addiu $v0, $v0, 0x4
    lui $at, %hi(D_801D2A94)
    sh $v0, %lo(D_801D2A94)($at)
    addiu $v1, $v1, -0x7
    lui $at, %hi(D_801D2A98)
    sh $v1, %lo(D_801D2A98)($at)
    jal DrawScrollBarLow
     ori $s5, $zero, 0x7
    addu $a1, $s0, $zero
    lui $v1, %hi(menu_picture)
    lw $v1, %lo(menu_picture)($v1)
    ori $v0, $zero, 0x5
    sh $v0, 0x32($sp)
    ori $v0, $zero, 0x16C
    sh $v0, 0x34($sp)
    ori $v0, $zero, 0xDB
    sh $v0, 0x36($sp)
    lui $v0, %hi(menu_draw_envs)
    addiu $v0, $v0, %lo(menu_draw_envs)
    sh $zero, 0x30($sp)
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    jal DrawAreaAdd
     addu $a0, $a0, $v0
    lui $v0, %hi(D_801D2A68)
    lh $v0, %lo(D_801D2A68)($v0)
    nop
    beq $v0, $zero, .L801D15F8
     nop
    ori $s5, $zero, 0x8
.L801D15F8:
    beq $s5, $zero, .L801D1694
     addu $s2, $zero, $zero
    addiu $s6, $s3, -0x8
    ori $s3, $zero, 0x8
.L801D1608:
    addu $s1, $zero, $zero
    addu $s4, $s3, $zero
    ori $s0, $zero, 0x1C
.L801D1614:
    sll $v1, $s2, 1
    addu $v1, $v1, $s1
    lh $v0, 0x0($s6)
    lw $t0, 0x40($sp)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $t0
    lbu $a1, 0x0($v0)
    ori $v0, $zero, 0xFF
    beq $a1, $v0, .L801D1674
     ori $a0, $zero, 0x2
    jal GetKernelText
     ori $a2, $zero, 0x8
    addu $a0, $s0, $zero
    addu $a2, $v0, $zero
    ori $a3, $zero, 0x7
    lui $v0, %hi(D_801D29FA)
    lh $v0, %lo(D_801D29FA)($v0)
    lb $a1, 0xD($s6)
    addu $v0, $v0, $s4
    sll $a1, $a1, 2
    jal DrawMenuTextLow
     addu $a1, $v0, $a1
.L801D1674:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x2
    bne $v0, $zero, .L801D1614
     addiu $s0, $s0, 0xB0
    addiu $s2, $s2, 0x1
    slt $v0, $s2, $s5
    bne $v0, $zero, .L801D1608
     addiu $s3, $s3, 0x10
.L801D1694:
    addiu $a1, $sp, 0x30
.L801D1698:
    ori $v0, $zero, 0x16C
    sh $v0, 0x34($sp)
    lui $v0, %hi(menu_draw_envs)
    addiu $v0, $v0, %lo(menu_draw_envs)
    lui $v1, %hi(menu_picture)
    lw $v1, %lo(menu_picture)($v1)
    lui $s0, %hi(D_801D29FA)
    addiu $s0, $s0, %lo(D_801D29FA)
    sh $zero, 0x30($sp)
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    lhu $v0, 0x0($s0)
    lui $v1, %hi(D_801D29FE)
    lhu $v1, %lo(D_801D29FE)($v1)
    addiu $v0, $v0, 0x4
    addiu $v1, $v1, -0x7
    sh $v0, 0x32($sp)
    jal DrawAreaAdd
     sh $v1, 0x36($sp)
    addiu $a0, $s0, 0xE
.L801D16F8:
    jal DrawMenuWindowLow
     nop
.L801D1700:
    jal MagicMenuDrawMember
     addu $s1, $zero, $zero
    lui $s0, %hi(magic_menu_windows)
    addiu $s0, $s0, %lo(magic_menu_windows)
.L801D1710:
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L801D1710
     addiu $s0, $s0, 0x8
    lui $v0, %hi(magic_menu_step)
    lw $v0, %lo(magic_menu_step)($v0)
    nop
    sll $a0, $v0, 3
    addu $a0, $a0, $v0
    sll $a0, $a0, 1
    lui $v0, %hi(magic_menu_cursors)
    addiu $v0, $v0, %lo(magic_menu_cursors)
    jal MenuCursorMove
     addu $a0, $a0, $v0
    jal GetMenuTransition
     nop
    bne $v0, $zero, .L801D2890
     nop
    lui $v1, %hi(magic_menu_step)
    lw $v1, %lo(magic_menu_step)($v1)
    nop
    sltiu $v0, $v1, 0x5
    beq $v0, $zero, .L801D2890
     nop
    sll $v0, $v1, 2
    lui $at, %hi(D_801D0018)
    addiu $at, $at, %lo(D_801D0018)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D1798:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801D1854
     ori $v0, $zero, 0x1
    lui $v1, %hi(D_801D2A23)
    lb $v1, %lo(D_801D2A23)($v1)
    nop
    beq $v1, $v0, .L801D17D4
     ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D1804
     nop
    j .L801D1834
     nop
.L801D17D4:
    lui $v0, %hi(D_8009C923)
    lbu $v0, %lo(D_8009C923)($v0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801D17FC
     ori $v0, $zero, 0x3
    lui $at, %hi(magic_menu_step)
    sw $v0, %lo(magic_menu_step)($at)
    j .L801D2888
     ori $a0, $zero, 0x1
.L801D17FC:
    j .L801D2888
     ori $a0, $zero, 0x3
.L801D1804:
    lui $v0, %hi(D_8009C923)
    lbu $v0, %lo(D_8009C923)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L801D182C
     ori $v0, $zero, 0x4
    lui $at, %hi(magic_menu_step)
    sw $v0, %lo(magic_menu_step)($at)
    j .L801D2888
     ori $a0, $zero, 0x1
.L801D182C:
    j .L801D2888
     ori $a0, $zero, 0x3
.L801D1834:
    lui $v0, %hi(D_801D2A23)
    lb $v0, %lo(D_801D2A23)($v0)
    nop
    addiu $v0, $v0, 0x2
    lui $at, %hi(magic_menu_step)
    sw $v0, %lo(magic_menu_step)($at)
    j .L801D2888
     ori $a0, $zero, 0x1
.L801D1854:
    lui $v1, %hi(menu_pad_repeated)
    lhu $v1, %lo(menu_pad_repeated)($v1)
    nop
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L801D1890
     andi $v0, $v1, 0x4
    jal PlayMagicMenuSound
     ori $a0, $zero, 0x4
    ori $a0, $zero, 0x5
    jal StartMenuTransition
     addu $a1, $zero, $zero
    jal SetMenuScreen
     addu $a0, $zero, $zero
    j .L801D2890
     nop
.L801D1890:
    beq $v0, $zero, .L801D1900
     andi $v0, $v1, 0x8
    jal PlayMagicMenuSound
     ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    lui $a0, %hi(party_members)
    addiu $a0, $a0, %lo(party_members)
    ori $v1, $zero, 0xFF
.L801D18B0:
    lui $v0, %hi(magic_menu_member)
    lw $v0, %lo(magic_menu_member)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(magic_menu_member)
    sw $v0, %lo(magic_menu_member)($at)
    bgez $v0, .L801D18D8
     nop
    lui $at, %hi(magic_menu_member)
    sw $a1, %lo(magic_menu_member)($at)
.L801D18D8:
    lui $v0, %hi(magic_menu_member)
    lw $v0, %lo(magic_menu_member)($v0)
    nop
    addu $v0, $v0, $a0
    lbu $v0, 0x0($v0)
    nop
    beq $v0, $v1, .L801D18B0
     nop
    j .L801D2890
     nop
.L801D1900:
    beq $v0, $zero, .L801D2890
     nop
    jal PlayMagicMenuSound
     ori $a0, $zero, 0x1
    lui $a0, %hi(party_members)
    addiu $a0, $a0, %lo(party_members)
    ori $v1, $zero, 0xFF
.L801D191C:
    lui $v0, %hi(magic_menu_member)
    lw $v0, %lo(magic_menu_member)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(magic_menu_member)
    sw $v0, %lo(magic_menu_member)($at)
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L801D1948
     nop
    lui $at, %hi(magic_menu_member)
    sw $zero, %lo(magic_menu_member)($at)
.L801D1948:
    lui $v0, %hi(magic_menu_member)
    lw $v0, %lo(magic_menu_member)($v0)
    nop
    addu $v0, $v0, $a0
    lbu $v0, 0x0($v0)
    nop
    beq $v0, $v1, .L801D191C
     nop
    j .L801D2890
     nop
.L801D1970:
    lui $v1, %hi(D_801D2A47)
    lb $v1, %lo(D_801D2A47)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $v1, %hi(D_801D2A46)
    lb $v1, %lo(D_801D2A46)($v1)
    lui $a0, %hi(D_801D2A3E)
    lh $a0, %lo(D_801D2A3E)($a0)
    addu $v1, $v1, $v0
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    addu $s7, $v1, $v0
    lui $a0, %hi(magic_menu_member)
    lw $a0, %lo(magic_menu_member)($a0)
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $a1, $v0, 6
    lui $v0, %hi(D_8009CFA4)
    addiu $v0, $v0, %lo(D_8009CFA4)
    addu $v0, $a1, $v0
    sw $v0, 0x40($sp)
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D26E0
     sll $v0, $s7, 3
    lw $t0, 0x40($sp)
    nop
    addu $a0, $v0, $t0
    lui $at, %hi(D_8009CEB0)
    addiu $at, $at, %lo(D_8009CEB0)
    addu $at, $at, $a1
    lh $v0, 0x0($at)
    lbu $v1, 0x1($a0)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801D26C8
     nop
    lui $v0, %hi(magic_menu_to_all)
    lw $v0, %lo(magic_menu_to_all)($v0)
    nop
    bne $v0, $zero, .L801D1FA8
     nop
    lui $v0, %hi(D_801D2A35)
    lb $v0, %lo(D_801D2A35)($v0)
    nop
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L801D1A50
     nop
    j .L801D2888
     ori $a0, $zero, 0x3
.L801D1A50:
    lbu $v1, 0x0($a0)
    nop
    sltiu $v0, $v1, 0x34
    beq $v0, $zero, .L801D2890
     nop
    sll $v0, $v1, 2
    lui $at, %hi(D_801D0030)
    addiu $at, $at, %lo(D_801D0030)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D1A84:
    lui $s1, %hi(D_801D2A35)
    addiu $s1, $s1, %lo(D_801D2A35)
    lb $a0, 0x0($s1)
    jal MemberHasFullHp
     nop
    bne $v0, $zero, .L801D2888
     ori $a0, $zero, 0x3
    lb $v0, 0x0($s1)
    nop
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801D2888
     ori $v0, $zero, 0xA
    lui $a0, %hi(magic_menu_member)
    lw $a0, %lo(magic_menu_member)($a0)
    lui $s0, %hi(party_members)
    addiu $s0, $s0, %lo(party_members)
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    beq $v1, $v0, .L801D1B14
     sll $v0, $s7, 3
    lw $t0, 0x40($sp)
    nop
    addu $v0, $v0, $t0
    lbu $a1, 0x1($v0)
    jal TakeMemberMp
     nop
.L801D1B14:
    lui $v1, %hi(magic_menu_member)
    lw $v1, %lo(magic_menu_member)($v1)
    nop
    sll $a0, $v1, 4
    addu $v0, $v1, $s0
    lbu $v0, 0x0($v0)
    addu $a0, $a0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    sll $a0, $a0, 6
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009CEA8)
    addiu $at, $at, %lo(D_8009CEA8)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    lui $at, %hi(D_8009BD89)
    addiu $at, $at, %lo(D_8009BD89)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    lb $a0, 0x0($s1)
    addu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $s2, $v0, 1
    jal HealMemberHp
     addiu $a1, $s2, 0x6E
    j .L801D2888
     ori $a0, $zero, 0x107
.L801D1B98:
    lui $s1, %hi(D_801D2A35)
    addiu $s1, $s1, %lo(D_801D2A35)
    lb $a0, 0x0($s1)
    jal MemberHasFullHp
     nop
    bne $v0, $zero, .L801D2888
     ori $a0, $zero, 0x3
    lb $v0, 0x0($s1)
    nop
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801D2888
     ori $v0, $zero, 0xA
    lui $a0, %hi(magic_menu_member)
    lw $a0, %lo(magic_menu_member)($a0)
    lui $s0, %hi(party_members)
    addiu $s0, $s0, %lo(party_members)
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    beq $v1, $v0, .L801D1C28
     sll $v0, $s7, 3
    lw $t0, 0x40($sp)
    nop
    addu $v0, $v0, $t0
    lbu $a1, 0x1($v0)
    jal TakeMemberMp
     nop
.L801D1C28:
    lui $v1, %hi(magic_menu_member)
    lw $v1, %lo(magic_menu_member)($v1)
    nop
    sll $a0, $v1, 4
    addu $v0, $v1, $s0
    lbu $v0, 0x0($v0)
    addu $a0, $a0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    sll $a0, $a0, 6
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009CEA8)
    addiu $at, $at, %lo(D_8009CEA8)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    lui $at, %hi(D_8009BD89)
    addiu $at, $at, %lo(D_8009BD89)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    lb $a0, 0x0($s1)
    addu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $s2, $v0, 1
    jal HealMemberHp
     addiu $a1, $s2, 0x294
    j .L801D2888
     ori $a0, $zero, 0x107
.L801D1CAC:
    lui $s1, %hi(D_801D2A35)
    addiu $s1, $s1, %lo(D_801D2A35)
    lb $a0, 0x0($s1)
    jal MemberHasFullHp
     nop
    bne $v0, $zero, .L801D2888
     ori $a0, $zero, 0x3
    lb $v0, 0x0($s1)
    nop
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801D2888
     ori $v0, $zero, 0xA
    lui $a0, %hi(magic_menu_member)
    lw $a0, %lo(magic_menu_member)($a0)
    lui $s0, %hi(party_members)
    addiu $s0, $s0, %lo(party_members)
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    beq $v1, $v0, .L801D1D3C
     sll $v0, $s7, 3
    lw $t0, 0x40($sp)
    nop
    addu $v0, $v0, $t0
    lbu $a1, 0x1($v0)
    jal TakeMemberMp
     nop
.L801D1D3C:
    lui $v1, %hi(magic_menu_member)
    lw $v1, %lo(magic_menu_member)($v1)
    nop
    sll $a0, $v1, 4
    addu $v0, $v1, $s0
    lbu $v0, 0x0($v0)
    addu $a0, $a0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    sll $a0, $a0, 6
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009CEA8)
    addiu $at, $at, %lo(D_8009CEA8)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    lui $at, %hi(D_8009BD89)
    addiu $at, $at, %lo(D_8009BD89)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    lb $a0, 0x0($s1)
    addu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $s2, $v0, 1
    jal HealMemberHp
     addiu $a1, $s2, 0x6E0
    j .L801D2888
     ori $a0, $zero, 0x107
.L801D1DC0:
    lui $s0, %hi(D_801D2A35)
    addiu $s0, $s0, %lo(D_801D2A35)
    lb $a0, 0x0($s0)
    jal MemberHasFullHp
     nop
    bne $v0, $zero, .L801D2890
     nop
    lb $v0, 0x0($s0)
    nop
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801D2890
     nop
    lui $a0, %hi(magic_menu_member)
    lw $a0, %lo(magic_menu_member)($a0)
    nop
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xA
    beq $v1, $v0, .L801D1E4C
     sll $v0, $s7, 3
    lw $t0, 0x40($sp)
    nop
    addu $v0, $v0, $t0
    lbu $a1, 0x1($v0)
    jal TakeMemberMp
     nop
.L801D1E4C:
    lb $a0, 0x0($s0)
    jal HealMemberHp
     ori $a1, $zero, 0x2710
    j .L801D2888
     ori $a0, $zero, 0x107
.L801D1E60:
    lui $s0, %hi(D_801D2A35)
    addiu $s0, $s0, %lo(D_801D2A35)
    lb $v0, 0x0($s0)
    nop
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L801D2888
     ori $a0, $zero, 0x3
    lui $a0, %hi(magic_menu_member)
    lw $a0, %lo(magic_menu_member)($a0)
    nop
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xA
    beq $v1, $v0, .L801D1ED8
     sll $v0, $s7, 3
    lw $t0, 0x40($sp)
    nop
    addu $v0, $v0, $t0
    lbu $a1, 0x1($v0)
    jal TakeMemberMp
     nop
.L801D1ED8:
    lb $a0, 0x0($s0)
    nop
    sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    lui $at, %hi(D_8009CEAE)
    addiu $at, $at, %lo(D_8009CEAE)
    addu $at, $at, $v0
    lh $a1, 0x0($at)
    nop
    bgez $a1, .L801D1F0C
     nop
    addiu $a1, $a1, 0x3
.L801D1F0C:
    jal HealMemberHp
     sra $a1, $a1, 2
    j .L801D2888
     ori $a0, $zero, 0x107
.L801D1F1C:
    lui $s0, %hi(D_801D2A35)
    addiu $s0, $s0, %lo(D_801D2A35)
    lb $v0, 0x0($s0)
    nop
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L801D2888
     ori $a0, $zero, 0x3
    lui $a0, %hi(magic_menu_member)
    lw $a0, %lo(magic_menu_member)($a0)
    nop
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xA
    beq $v1, $v0, .L801D1F94
     sll $v0, $s7, 3
    lw $t0, 0x40($sp)
    nop
    addu $v0, $v0, $t0
    lbu $a1, 0x1($v0)
    jal TakeMemberMp
     nop
.L801D1F94:
    lb $a0, 0x0($s0)
    jal HealMemberHp
     ori $a1, $zero, 0x2710
    j .L801D2888
     ori $a0, $zero, 0x107
.L801D1FA8:
    lbu $v1, 0x0($a0)
    nop
    sltiu $v0, $v1, 0x9
    beq $v0, $zero, .L801D2890
     nop
    sll $v0, $v1, 2
    lui $at, %hi(D_801D0100)
    addiu $at, $at, %lo(D_801D0100)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D1FDC:
    addu $s1, $zero, $zero
    addu $s0, $zero, $zero
    ori $s2, $zero, 0xFF
.L801D1FE8:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $s2, .L801D2018
     nop
    jal MemberHasFullHp
     addu $a0, $s1, $zero
    bne $v0, $zero, .L801D2018
     nop
    ori $s0, $zero, 0x1
.L801D2018:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L801D1FE8
     nop
    beq $s0, $zero, .L801D215C
     ori $v0, $zero, 0xA
    lui $a0, %hi(magic_menu_member)
    lw $a0, %lo(magic_menu_member)($a0)
    lui $s0, %hi(party_members)
    addiu $s0, $s0, %lo(party_members)
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    beq $v1, $v0, .L801D2074
     sll $v0, $s7, 3
    lw $t0, 0x40($sp)
    nop
    addu $v0, $v0, $t0
    lbu $a1, 0x1($v0)
    jal TakeMemberMp
     nop
.L801D2074:
    lui $v1, %hi(magic_menu_member)
    lw $v1, %lo(magic_menu_member)($v1)
    lui $a1, 0x5555
    sll $a0, $v1, 4
    addu $v0, $v1, $s0
    lbu $v0, 0x0($v0)
    addu $a0, $a0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    sll $a0, $a0, 6
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009CEA8)
    addiu $at, $at, %lo(D_8009CEA8)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    lui $at, %hi(D_8009BD89)
    addiu $at, $at, %lo(D_8009BD89)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    ori $a1, $a1, 0x5556
    addu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addiu $v0, $v0, 0xDC
    mult $v0, $a1
    addu $s1, $zero, $zero
    ori $s4, $zero, 0xFF
    addu $s0, $zero, $zero
    sra $s3, $v0, 31
    mfhi $s2
.L801D2104:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $s4, .L801D2144
     nop
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801D2144
     addu $a0, $s1, $zero
    jal HealMemberHp
     subu $a1, $s2, $s3
.L801D2144:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L801D2104
     addiu $s0, $s0, 0x440
    j .L801D2888
     ori $a0, $zero, 0x107
.L801D215C:
    j .L801D2888
     ori $a0, $zero, 0x3
.L801D2164:
    addu $s1, $zero, $zero
    addu $s0, $zero, $zero
    ori $s2, $zero, 0xFF
.L801D2170:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $s2, .L801D21A0
     nop
    jal MemberHasFullHp
     addu $a0, $s1, $zero
    bne $v0, $zero, .L801D21A0
     nop
    ori $s0, $zero, 0x1
.L801D21A0:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L801D2170
     nop
    beq $s0, $zero, .L801D22E4
     ori $v0, $zero, 0xA
    lui $a0, %hi(magic_menu_member)
    lw $a0, %lo(magic_menu_member)($a0)
    lui $s0, %hi(party_members)
    addiu $s0, $s0, %lo(party_members)
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    beq $v1, $v0, .L801D21FC
     sll $v0, $s7, 3
    lw $t0, 0x40($sp)
    nop
    addu $v0, $v0, $t0
    lbu $a1, 0x1($v0)
    jal TakeMemberMp
     nop
.L801D21FC:
    lui $v1, %hi(magic_menu_member)
    lw $v1, %lo(magic_menu_member)($v1)
    lui $a1, 0x5555
    sll $a0, $v1, 4
    addu $v0, $v1, $s0
    lbu $v0, 0x0($v0)
    addu $a0, $a0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    sll $a0, $a0, 6
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009CEA8)
    addiu $at, $at, %lo(D_8009CEA8)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    lui $at, %hi(D_8009BD89)
    addiu $at, $at, %lo(D_8009BD89)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    ori $a1, $a1, 0x5556
    addu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addiu $v0, $v0, 0x528
    mult $v0, $a1
    addu $s1, $zero, $zero
    ori $s4, $zero, 0xFF
    addu $s0, $zero, $zero
    sra $s3, $v0, 31
    mfhi $s2
.L801D228C:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $s4, .L801D22CC
     nop
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801D22CC
     addu $a0, $s1, $zero
    jal HealMemberHp
     subu $a1, $s2, $s3
.L801D22CC:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L801D228C
     addiu $s0, $s0, 0x440
    j .L801D2888
     ori $a0, $zero, 0x107
.L801D22E4:
    j .L801D2888
     ori $a0, $zero, 0x3
.L801D22EC:
    addu $s1, $zero, $zero
    addu $s0, $zero, $zero
    ori $s2, $zero, 0xFF
.L801D22F8:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $s2, .L801D2328
     nop
    jal MemberHasFullHp
     addu $a0, $s1, $zero
    bne $v0, $zero, .L801D2328
     nop
    ori $s0, $zero, 0x1
.L801D2328:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L801D22F8
     nop
    beq $s0, $zero, .L801D246C
     ori $v0, $zero, 0xA
    lui $a0, %hi(magic_menu_member)
    lw $a0, %lo(magic_menu_member)($a0)
    lui $s0, %hi(party_members)
    addiu $s0, $s0, %lo(party_members)
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    beq $v1, $v0, .L801D2384
     sll $v0, $s7, 3
    lw $t0, 0x40($sp)
    nop
    addu $v0, $v0, $t0
    lbu $a1, 0x1($v0)
    jal TakeMemberMp
     nop
.L801D2384:
    lui $v1, %hi(magic_menu_member)
    lw $v1, %lo(magic_menu_member)($v1)
    lui $a1, 0x5555
    sll $a0, $v1, 4
    addu $v0, $v1, $s0
    lbu $v0, 0x0($v0)
    addu $a0, $a0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    sll $a0, $a0, 6
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009CEA8)
    addiu $at, $at, %lo(D_8009CEA8)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    lui $at, %hi(D_8009BD89)
    addiu $at, $at, %lo(D_8009BD89)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    ori $a1, $a1, 0x5556
    addu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addiu $v0, $v0, 0xDC0
    mult $v0, $a1
    addu $s1, $zero, $zero
    ori $s4, $zero, 0xFF
    addu $s0, $zero, $zero
    sra $s3, $v0, 31
    mfhi $s2
.L801D2414:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $s4, .L801D2454
     nop
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801D2454
     addu $a0, $s1, $zero
    jal HealMemberHp
     subu $a1, $s2, $s3
.L801D2454:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L801D2414
     addiu $s0, $s0, 0x440
    j .L801D2888
     ori $a0, $zero, 0x107
.L801D246C:
    j .L801D2888
     ori $a0, $zero, 0x3
.L801D2474:
    addu $s1, $zero, $zero
    addu $s0, $zero, $zero
    ori $a0, $zero, 0xFF
    addu $v1, $zero, $zero
.L801D2484:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $a0, .L801D24C0
     nop
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L801D24C0
     nop
    ori $s0, $zero, 0x1
.L801D24C0:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L801D2484
     addiu $v1, $v1, 0x440
    beq $s0, $zero, .L801D25B0
     ori $v0, $zero, 0xA
    lui $a0, %hi(magic_menu_member)
    lw $a0, %lo(magic_menu_member)($a0)
    nop
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    beq $v1, $v0, .L801D2518
     sll $v0, $s7, 3
    lw $t0, 0x40($sp)
    nop
    addu $v0, $v0, $t0
    lbu $a1, 0x1($v0)
    jal TakeMemberMp
     nop
.L801D2518:
    addu $s1, $zero, $zero
    addu $s0, $zero, $zero
.L801D2520:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L801D2598
     nop
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L801D2598
     nop
    lui $v1, %hi(D_801D2A35)
    lb $v1, %lo(D_801D2A35)($v1)
    nop
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_8009CEAE)
    addiu $at, $at, %lo(D_8009CEAE)
    addu $at, $at, $v0
    lh $a1, 0x0($at)
    nop
    bgez $a1, .L801D2590
     addu $a0, $s1, $zero
    addiu $a1, $a1, 0x7
.L801D2590:
    jal HealMemberHp
     sra $a1, $a1, 3
.L801D2598:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L801D2520
     addiu $s0, $s0, 0x440
    j .L801D2888
     ori $a0, $zero, 0x107
.L801D25B0:
    j .L801D2888
     ori $a0, $zero, 0x3
.L801D25B8:
    addu $s1, $zero, $zero
    addu $s0, $zero, $zero
    ori $a0, $zero, 0xFF
    addu $v1, $zero, $zero
.L801D25C8:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $a0, .L801D2604
     nop
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L801D2604
     nop
    ori $s0, $zero, 0x1
.L801D2604:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L801D25C8
     addiu $v1, $v1, 0x440
    beq $s0, $zero, .L801D26C0
     ori $v0, $zero, 0xA
    lui $a0, %hi(magic_menu_member)
    lw $a0, %lo(magic_menu_member)($a0)
    nop
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    beq $v1, $v0, .L801D265C
     sll $v0, $s7, 3
    lw $t0, 0x40($sp)
    nop
    addu $v0, $v0, $t0
    lbu $a1, 0x1($v0)
    jal TakeMemberMp
     nop
.L801D265C:
    addu $s1, $zero, $zero
    ori $s2, $zero, 0xFF
    addu $s0, $zero, $zero
.L801D2668:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $s2, .L801D26A8
     nop
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L801D26A8
     addu $a0, $s1, $zero
    jal HealMemberHp
     ori $a1, $zero, 0x1388
.L801D26A8:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L801D2668
     addiu $s0, $s0, 0x440
    j .L801D2888
     ori $a0, $zero, 0x107
.L801D26C0:
    j .L801D2888
     ori $a0, $zero, 0x3
.L801D26C8:
    lui $a0, %hi(D_801D29D4)
    addiu $a0, $a0, %lo(D_801D29D4)
    jal OpenMenuMessage
     ori $a1, $zero, 0x7
    j .L801D2888
     ori $a0, $zero, 0x3
.L801D26E0:
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L801D2708
     sll $v0, $s7, 3
    jal PlayMagicMenuSound
     ori $a0, $zero, 0x4
    ori $v0, $zero, 0x2
    lui $at, %hi(magic_menu_step)
    sw $v0, %lo(magic_menu_step)($at)
    j .L801D2890
     nop
.L801D2708:
    lw $t0, 0x40($sp)
    nop
    addu $v0, $v0, $t0
    lbu $v0, 0x2($v0)
    nop
    beq $v0, $zero, .L801D2890
     nop
    andi $v0, $v1, 0xA00C
    beq $v0, $zero, .L801D2890
     nop
    jal PlayMagicMenuSound
     ori $a0, $zero, 0x1
    lui $v0, %hi(magic_menu_to_all)
    lw $v0, %lo(magic_menu_to_all)($v0)
    nop
    xori $v0, $v0, 0x1
    lui $at, %hi(magic_menu_to_all)
    sw $v0, %lo(magic_menu_to_all)($at)
    j .L801D2890
     nop
.L801D2758:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801D2868
     nop
    lui $v1, %hi(D_801D2A47)
    lb $v1, %lo(D_801D2A47)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $v1, %hi(D_801D2A46)
    lb $v1, %lo(D_801D2A46)($v1)
    lui $a0, %hi(D_801D2A3E)
    lh $a0, %lo(D_801D2A3E)($a0)
    addu $v1, $v1, $v0
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    lui $a0, %hi(magic_menu_member)
    lw $a0, %lo(magic_menu_member)($a0)
    addu $s7, $v1, $v0
    sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $a0, $v0, 6
    lui $v0, %hi(D_8009CFA4)
    addiu $v0, $v0, %lo(D_8009CFA4)
    addu $v0, $a0, $v0
    sw $v0, 0x40($sp)
    lw $t0, 0x40($sp)
    sll $v0, $s7, 3
    addu $v0, $v0, $t0
    lbu $v1, 0x0($v0)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L801D2860
     nop
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801D2860
     slti $v0, $v1, 0x9
    beq $v0, $zero, .L801D2828
     slti $v0, $v1, 0x7
    beq $v0, $zero, .L801D2834
     slti $v0, $v1, 0x3
    beq $v0, $zero, .L801D2858
     nop
    bltz $v1, .L801D2888
     ori $a0, $zero, 0x3
    j .L801D2834
     nop
.L801D2828:
    ori $v0, $zero, 0x33
    bne $v1, $v0, .L801D2888
     ori $a0, $zero, 0x3
.L801D2834:
    lui $at, %hi(magic_menu_to_all)
    sw $zero, %lo(magic_menu_to_all)($at)
    jal PlayMagicMenuSound
     ori $a0, $zero, 0x1
    ori $v0, $zero, 0x1
    lui $at, %hi(magic_menu_step)
    sw $v0, %lo(magic_menu_step)($at)
    j .L801D2890
     nop
.L801D2858:
    j .L801D2888
     ori $a0, $zero, 0x3
.L801D2860:
    j .L801D2888
     ori $a0, $zero, 0x3
.L801D2868:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L801D2890
     ori $a0, $zero, 0x4
    lui $at, %hi(magic_menu_step)
    sw $zero, %lo(magic_menu_step)($at)
.L801D2888:
    jal PlayMagicMenuSound
     nop
.L801D2890:
    lw $ra, 0xB4($sp)
    lw $fp, 0xB0($sp)
    lw $s7, 0xAC($sp)
    lw $s6, 0xA8($sp)
    lw $s5, 0xA4($sp)
    lw $s4, 0xA0($sp)
    lw $s3, 0x9C($sp)
    lw $s2, 0x98($sp)
    lw $s1, 0x94($sp)
    lw $s0, 0x90($sp)
    addiu $sp, $sp, 0xB8
    jr $ra
     nop

# @table mgicmenu 801D0000 D_801D0000
.section .rodata.D_801D0000, "a", @progbits
.globl D_801D0000
D_801D0000:
    .word .L801D055C
    .word .L801D0614
    .word .L801D0614
    .word .L801D0E14
    .word .L801D1334

# @table mgicmenu 801D0018 D_801D0018
.section .rodata.D_801D0018, "a", @progbits
.globl D_801D0018
D_801D0018:
    .word .L801D1798
    .word .L801D1970
    .word .L801D2758
    .word .L801D2868
    .word .L801D2868

# @table mgicmenu 801D0030 D_801D0030
.section .rodata.D_801D0030, "a", @progbits
.globl D_801D0030
D_801D0030:
    .word .L801D1A84
    .word .L801D1B98
    .word .L801D1CAC
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D1E60
    .word .L801D1F1C
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D1DC0

# @table mgicmenu 801D0100 D_801D0100
.section .rodata.D_801D0100, "a", @progbits
.globl D_801D0100
D_801D0100:
    .word .L801D1FDC
    .word .L801D2164
    .word .L801D22EC
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2890
    .word .L801D2474
    .word .L801D25B8

# @routine mgicmenu 801D28C4 MagicMenuClose
# WHAT IT DOES: Nothing. The menu has a routine for its end, and there is nothing to do.
# HOW: It returns.
# Entry: nothing. Exit: nothing.
.section .text.MagicMenuClose, "ax", @progbits
.globl MagicMenuClose
MagicMenuClose:
    jr $ra
     nop
