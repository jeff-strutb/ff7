# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800E3180 DrawBattleCommandsLow
# WHAT IT DOES: Draws the commands of the member that has the turn.
# HOW: Not while one of the larger lists is open. Four rows to a column. The limit break runs through all
#      colours, letter by letter, and one command blinks between two names. An arrow behind the name says that
#      the command is aimed at all. In the Japanese release the commands are in the small signs, the limit break has
#      always four, and the arrow has a fixed place.
# Entry: nothing. Exit: nothing.
.section .text.DrawBattleCommandsLow, "ax", @progbits
.globl DrawBattleCommandsLow
DrawBattleCommandsLow:
    addiu $sp, $sp, -0x78
    ori $a0, $zero, 0x5
    sw $ra, 0x74($sp)
    sw $fp, 0x70($sp)
    sw $s7, 0x6C($sp)
    sw $s6, 0x68($sp)
    sw $s5, 0x64($sp)
    sw $s4, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s1, 0x54($sp)
    jal GetBattleWindowState
     sw $s0, 0x50($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    ori $s0, $zero, 0x2
    beq $v0, $s0, .L800E34D0
     nop
    jal GetBattleWindowState
     ori $a0, $zero, 0x6
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $s0, .L800E34D0
     nop
    jal GetBattleWindowState
     ori $a0, $zero, 0x4
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $s0, .L800E34D0
     nop
    jal GetBattleWindowState
     ori $a0, $zero, 0x7
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $s0, .L800E34D0
     nop
    jal GetBattleWindowState
     ori $a0, $zero, 0x1B
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $s0, .L800E34D0
     nop
    jal GetBattleWindowState
     ori $a0, $zero, 0x1A
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $s0, .L800E34D0
     nop
    lui $v0, %hi(commandMember)
    lbu $v0, %lo(commandMember)($v0)
    lui $t0, %hi(memberBattleRecords)
    addiu $t0, $t0, %lo(memberBattleRecords)
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    addu $v1, $v1, $t0
    lbu $v0, 0x21($v1)
    nop
    blez $v0, .L800E34D0
     addu $s6, $zero, $zero
    addu $s5, $zero, $zero
    ori $t0, $zero, 0x6
    sw $t0, 0x48($sp)
.L800E327C:
    lui $t0, 0x7
    ori $fp, $zero, 0x7
    sw $zero, 0x20($sp)
    sw $t0, 0x38($sp)
    sw $zero, 0x40($sp)
.L800E3290:
    sll $v1, $s6, 2
    lw $t0, 0x20($sp)
    lui $v0, %hi(commandMember)
    lbu $v0, %lo(commandMember)($v0)
    addu $v1, $v1, $t0
    sw $v1, 0x28($sp)
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    lui $t0, %hi(memberBattleRecords)
    addiu $t0, $t0, %lo(memberBattleRecords)
    addu $v1, $v1, $t0
    lw $t0, 0x28($sp)
    nop
    sll $v0, $t0, 1
    addu $v0, $v0, $t0
    sll $v0, $v0, 1
    addu $v1, $v1, $v0
    lbu $a1, 0x4C($v1)
    ori $v0, $zero, 0xFF
    beq $a1, $v0, .L800E3458
     nop
    lbu $v0, 0x4F($v1)
    nop
    andi $v0, $v0, 0x2
    sltiu $v0, $v0, 0x1
    subu $v0, $zero, $v0
    andi $s0, $v0, 0x7
    ori $v0, $zero, 0x14
    bne $a1, $v0, .L800E3384
     ori $v0, $zero, 0x7
    ori $a0, $zero, 0x5
    ori $a1, $zero, 0x14
    jal GetKernelText
     ori $a2, $zero, 0x8
    addu $s0, $zero, $zero
    addu $s3, $v0, $zero
    ori $s2, $zero, 0x8
    addu $s1, $zero, $zero
    lw $s4, 0x48($sp)
    lw $s7, 0x40($sp)
.L800E3334:
    bne $s6, $zero, .L800E3340
     addu $a0, $s4, $s2
    addu $a0, $s4, $s1
.L800E3340:
    addiu $a1, $s7, 0x7
    lbu $a2, 0x0($s3)
    addiu $s3, $s3, 0x1
    addiu $s2, $s2, 0x8
    lui $a3, %hi(battleMenuFrame)
    lw $a3, %lo(battleMenuFrame)($a3)
    addiu $s1, $s1, 0x8
    sra $a3, $a3, 1
    subu $a3, $a3, $s0
    jal DrawMenuSignLow
     andi $a3, $a3, 0x7
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x4
    beq $v0, $zero, .L800E33CC
     nop
    j .L800E3334
     nop
.L800E3384:
    bne $a1, $v0, .L800E33A8
     ori $a0, $zero, 0x5
    lui $v0, %hi(battleMenuFrame)
    lw $v0, %lo(battleMenuFrame)($v0)
    nop
    andi $v0, $v0, 0x40
    bne $v0, $zero, .L800E33A8
     ori $a1, $zero, 0x7
    ori $a1, $zero, 0x8
.L800E33A8:
    jal GetKernelText
     ori $a2, $zero, 0x8
    beq $s6, $zero, .L800E33BC
     addiu $a0, $s5, 0x6
    addiu $a0, $s5, 0xE
.L800E33BC:
    addu $a1, $fp, $zero
    addu $a2, $v0, $zero
    jal DrawMenuSignsLow
     addu $a3, $s0, $zero
.L800E33CC:
    lui $v0, %hi(commandMember)
    lbu $v0, %lo(commandMember)($v0)
    lui $t0, %hi(memberBattleRecords)
    addiu $t0, $t0, %lo(memberBattleRecords)
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    addu $v1, $v1, $t0
    lw $t0, 0x28($sp)
    nop
    sll $v0, $t0, 1
    addu $v0, $v0, $t0
    sll $v0, $v0, 1
    addu $v1, $v1, $v0
    lbu $v0, 0x4F($v1)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L800E3458
     nop
    bne $s6, $zero, .L800E3424
     addiu $v0, $s5, 0x2E
    addiu $v0, $s5, 0x26
.L800E3424:
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    ori $a2, $zero, 0x80
    ori $a3, $zero, 0x8
    lw $t0, 0x38($sp)
    ori $v0, $zero, 0x8
    sw $v0, 0x10($sp)
    sw $v0, 0x14($sp)
    ori $v0, $zero, 0x2
    sw $v0, 0x18($sp)
    sw $zero, 0x1C($sp)
    jal DrawMenuSpriteLow
     sra $a1, $t0, 16
.L800E3458:
    lw $t0, 0x38($sp)
    lui $v0, 0xC
    addu $t0, $t0, $v0
    sw $t0, 0x38($sp)
    lw $t0, 0x40($sp)
    nop
    addiu $t0, $t0, 0xC
    sw $t0, 0x40($sp)
    lw $t0, 0x20($sp)
    addiu $fp, $fp, 0xC
    addiu $t0, $t0, 0x1
    slti $v0, $t0, 0x4
    bne $v0, $zero, .L800E3290
     sw $t0, 0x20($sp)
    lw $t0, 0x48($sp)
    lui $v0, %hi(commandMember)
    lbu $v0, %lo(commandMember)($v0)
    addiu $t0, $t0, 0x2C
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    sw $t0, 0x48($sp)
    lui $t0, %hi(memberBattleRecords)
    addiu $t0, $t0, %lo(memberBattleRecords)
    addu $v1, $v1, $t0
    lbu $v0, 0x21($v1)
    addiu $s6, $s6, 0x1
    slt $v0, $s6, $v0
    bne $v0, $zero, .L800E327C
     addiu $s5, $s5, 0x2C
.L800E34D0:
    lw $ra, 0x74($sp)
    lw $fp, 0x70($sp)
    lw $s7, 0x6C($sp)
    lw $s6, 0x68($sp)
    lw $s5, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine battle 800E3504 DrawBattleItemsLow
# WHAT IT DOES: Draws the item list.
# HOW: Three rows, four while the list moves on. An item that is not for use, or not for throwing when that is
#      asked, stands in grey. First the pictures and numbers, then the names, so that each kind needs its page
#      only once. A bar stands beside a list that is longer than the window. In the Japanese release the items stand in
#      two columns.
# Entry: commandMenuKind says what the items are for. Exit: nothing.
.section .text.DrawBattleItemsLow, "ax", @progbits
.globl DrawBattleItemsLow
DrawBattleItemsLow:
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    lui $a1, %hi(battleItemRows)
    lbu $a1, %lo(battleItemRows)($a1)
    addiu $sp, $sp, -0x80
    sw $ra, 0x7C($sp)
    sw $fp, 0x78($sp)
    sw $s7, 0x74($sp)
    sw $s6, 0x70($sp)
    sw $s5, 0x6C($sp)
    sw $s4, 0x68($sp)
    sw $s3, 0x64($sp)
    sw $s2, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $v1, %hi(D_800F94C2)
    addiu $v1, $v1, %lo(D_800F94C2)
    addu $s0, $v0, $v1
    sltiu $v0, $a1, 0x4
    bne $v0, $zero, .L800E35A0
     ori $t0, $zero, 0x3
    addiu $a0, $sp, 0x18
    ori $v1, $zero, 0x3
    sh $v1, 0x18($sp)
    sh $a1, 0x1A($sp)
    lhu $a1, 0x2($s0)
    ori $v0, $zero, 0x133
    sh $v0, 0x1E($sp)
    ori $v0, $zero, 0xA
    sh $v0, 0x22($sp)
    ori $v0, $zero, 0x32
    sh $v1, 0x20($sp)
    sh $v0, 0x24($sp)
    jal DrawScrollBarLow
     sh $a1, 0x1C($sp)
    ori $t0, $zero, 0x3
.L800E35A0:
    sh $t0, 0x28($sp)
    lb $v0, 0xF($s0)
    lh $v1, 0x2($s0)
    sll $t0, $v0, 2
    sh $t0, 0x38($sp)
    sll $t0, $v1, 1
    sll $a1, $v0, 2
    beq $a1, $zero, .L800E35CC
     sh $t0, 0x30($sp)
    ori $t0, $zero, 0x4
    sh $t0, 0x28($sp)
.L800E35CC:
    lhu $t0, 0x28($sp)
    nop
    beq $t0, $zero, .L800E373C
     addu $s7, $zero, $zero
    sll $v0, $v1, 17
    sra $v0, $v0, 16
    sw $v0, 0x40($sp)
    sw $a1, 0x50($sp)
.L800E35EC:
    addu $s2, $zero, $zero
    sll $v0, $s7, 16
    sra $v0, $v0, 16
    sll $t0, $v0, 1
    sll $fp, $v0, 4
    addiu $v0, $fp, 0x8
    ori $s5, $zero, 0x86
    ori $s4, $zero, 0x80
    sw $t0, 0x48($sp)
    lw $t0, 0x50($sp)
    ori $s3, $zero, 0x16
    addu $s6, $t0, $v0
.L800E361C:
    lw $t0, 0x40($sp)
    nop
    addu $v0, $s2, $t0
    lw $t0, 0x48($sp)
    lui $v1, %hi(commandMenuKind)
    lbu $v1, %lo(commandMenuKind)($v1)
    addu $a0, $v0, $t0
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L800E3650
     sll $v0, $a0, 1
    ori $v0, $zero, 0xA
    bne $v1, $v0, .L800E3670
     sll $v0, $a0, 1
.L800E3650:
    addu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $t0, %hi(battleItems)
    addiu $t0, $t0, %lo(battleItems)
    addu $v0, $v0, $t0
    lbu $v0, 0x4($v0)
    j .L800E3690
     andi $v0, $v0, 0x2
.L800E3670:
    addu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $t0, %hi(battleItems)
    addiu $t0, $t0, %lo(battleItems)
    addu $v0, $v0, $t0
    lbu $v0, 0x4($v0)
    nop
    andi $v0, $v0, 0x8
.L800E3690:
    sltiu $v0, $v0, 0x1
    subu $v0, $zero, $v0
    andi $s0, $v0, 0x7
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $t0, %hi(battleItems)
    addiu $t0, $t0, %lo(battleItems)
    addu $s1, $v0, $t0
    lhu $a2, 0x0($s1)
    ori $v0, $zero, 0xFFFF
    beq $a2, $v0, .L800E3704
     addu $a0, $s3, $zero
    addiu $a1, $fp, 0x4
    lw $t0, 0x50($sp)
    addu $a3, $zero, $zero
    jal DrawBattleItemIconLow
     addu $a1, $t0, $a1
    addu $a0, $s4, $zero
    addu $a1, $s6, $zero
    ori $a2, $zero, 0xD5
    jal DrawMenuSignLow
     addu $a3, $s0, $zero
    addu $a0, $s5, $zero
    addu $a1, $s6, $zero
    lbu $a2, 0x2($s1)
    ori $a3, $zero, 0x2
    jal DrawNumberLow
     sw $s0, 0x10($sp)
.L800E3704:
    addiu $s5, $s5, 0x9A
    addiu $s4, $s4, 0x9A
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x2
    bne $v0, $zero, .L800E361C
     addiu $s3, $s3, 0x9A
    addiu $v0, $s7, 0x1
    addu $s7, $v0, $zero
    sll $v0, $v0, 16
    lhu $t0, 0x28($sp)
    sra $v0, $v0, 16
    slt $v0, $v0, $t0
    bne $v0, $zero, .L800E35EC
     nop
.L800E373C:
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3F
    jal DrawModeAdd
     addu $a3, $zero, $zero
    jal MarkMenuPart
     ori $a0, $zero, 0x8
    lhu $t0, 0x28($sp)
    nop
    beq $t0, $zero, .L800E3888
     addu $s7, $zero, $zero
    lhu $t0, 0x30($sp)
    nop
    sll $v0, $t0, 16
    lhu $t0, 0x38($sp)
    sra $s6, $v0, 16
    sll $v0, $t0, 16
    sra $s5, $v0, 16
.L800E3784:
    addu $s2, $zero, $zero
    sll $v0, $s7, 16
    sra $v0, $v0, 16
    sll $s4, $v0, 1
    sll $v0, $v0, 4
    addiu $s3, $v0, 0x6
    ori $s1, $zero, 0x28
.L800E37A0:
    addu $v0, $s2, $s6
    addu $a0, $v0, $s4
    lui $v1, %hi(commandMenuKind)
    lbu $v1, %lo(commandMenuKind)($v1)
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L800E37C8
     sll $v0, $a0, 1
    ori $v0, $zero, 0xA
    bne $v1, $v0, .L800E37E8
     sll $v0, $a0, 1
.L800E37C8:
    addu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $t0, %hi(battleItems)
    addiu $t0, $t0, %lo(battleItems)
    addu $v0, $v0, $t0
    lbu $v0, 0x4($v0)
    j .L800E3808
     andi $v0, $v0, 0x2
.L800E37E8:
    addu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $t0, %hi(battleItems)
    addiu $t0, $t0, %lo(battleItems)
    addu $v0, $v0, $t0
    lbu $v0, 0x4($v0)
    nop
    andi $v0, $v0, 0x8
.L800E3808:
    sltiu $v0, $v0, 0x1
    subu $v0, $zero, $v0
    andi $s0, $v0, 0x7
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $t0, %hi(battleItems)
    addiu $t0, $t0, %lo(battleItems)
    addu $v0, $v0, $t0
    lhu $a1, 0x0($v0)
    ori $v0, $zero, 0xFFFF
    beq $a1, $v0, .L800E3858
     ori $a0, $zero, 0x4
    jal GetKernelText
     ori $a2, $zero, 0x8
    addu $a0, $s1, $zero
    addu $a1, $s5, $s3
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     addu $a3, $s0, $zero
.L800E3858:
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x2
    bne $v0, $zero, .L800E37A0
     addiu $s1, $s1, 0x9A
    addiu $v0, $s7, 0x1
    addu $s7, $v0, $zero
    sll $v0, $v0, 16
    lhu $t0, 0x28($sp)
    sra $v0, $v0, 16
    slt $v0, $v0, $t0
    bne $v0, $zero, .L800E3784
     nop
.L800E3888:
    jal LimitDrawingToBattleWindow
     ori $a0, $zero, 0x5
    lw $ra, 0x7C($sp)
    lw $fp, 0x78($sp)
    lw $s7, 0x74($sp)
    lw $s6, 0x70($sp)
    lw $s5, 0x6C($sp)
    lw $s4, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop

# @routine battle 800E38C4 DrawBattleLimitsLow
# WHAT IT DOES: Draws the limit breaks of a member in their window.
# HOW: The names, the title with the limit level, and a red shade behind them.
# Entry: limitMember is the member, limitBreakCount how many limits there are. Exit: nothing.
.section .text.DrawBattleLimitsLow, "ax", @progbits
.globl DrawBattleLimitsLow
DrawBattleLimitsLow:
    lui $a1, %hi(limitMember)
    lbu $a1, %lo(limitMember)($a1)
    addiu $sp, $sp, -0x38
    sw $ra, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800E3B94
     ori $a0, $zero, 0x8
    sll $v0, $a1, 4
    addu $v0, $v0, $a1
    sll $v0, $v0, 6
    lui $v1, %hi(member_limits)
    addiu $v1, $v1, %lo(member_limits)
    jal MarkMenuPart
     addu $s2, $v0, $v1
    lui $v0, %hi(limitBreakCount)
    lh $v0, %lo(limitBreakCount)($v0)
    nop
    blez $v0, .L800E3988
     addu $s1, $zero, $zero
.L800E392C:
    ori $a0, $zero, 0x3
    sll $s0, $s1, 16
    sra $s0, $s0, 16
    addu $v0, $s2, $s0
    lbu $a1, 0x0($v0)
    jal GetKernelText
     ori $a2, $zero, 0x8
    ori $a0, $zero, 0x8
    sll $a1, $s0, 4
    subu $a1, $a1, $s0
    addiu $a1, $a1, 0xA
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    addiu $v0, $s1, 0x1
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    lui $v1, %hi(limitBreakCount)
    lh $v1, %lo(limitBreakCount)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800E392C
     nop
.L800E3988:
    ori $a0, $zero, 0x5
    ori $a1, $zero, 0x4
    ori $a2, $zero, 0x38
    addu $a3, $zero, $zero
    ori $v0, $zero, 0x18
    ori $s1, $zero, 0x6
    ori $s0, $zero, 0x1
    sw $v0, 0x10($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x4
    ori $a2, $zero, 0xC8
    ori $a3, $zero, 0x18
    ori $v0, $zero, 0x1A
    sw $v0, 0x10($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    lui $v0, %hi(limitMember)
    lbu $v0, %lo(limitMember)($v0)
    nop
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    ori $a0, $zero, 0x3C
    sll $v0, $v0, 2
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    ori $a1, $zero, 0x2
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BD96)
    addiu $at, $at, %lo(D_8009BD96)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    ori $a3, $zero, 0x10
    lui $at, %hi(limitLevelPictures)
    addiu $at, $at, %lo(limitLevelPictures)
    addu $at, $at, $v0
    lbu $a2, 0x0($at)
    ori $v0, $zero, 0x8
    sw $v0, 0x10($sp)
    sw $v0, 0x14($sp)
    sw $s0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    lui $a0, %hi(battle_frame_side)
    lw $a0, %lo(battle_frame_side)($a0)
    lui $s0, %hi(limitGlowBoxes)
    addiu $s0, $s0, %lo(limitGlowBoxes)
    sll $a0, $a0, 4
    jal SetTile
     addu $a0, $a0, $s0
    lui $a0, %hi(battle_frame_side)
    lw $a0, %lo(battle_frame_side)($a0)
    ori $a1, $zero, 0x1
    sll $a0, $a0, 4
    jal SetSemiTrans
     addu $a0, $a0, $s0
    ori $a1, $zero, 0x3
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    lui $v1, %hi(battle_frame_side)
    lw $v1, %lo(battle_frame_side)($v1)
    lui $a0, %hi(battle_frame_side)
    lw $a0, %lo(battle_frame_side)($a0)
    sll $v0, $v0, 4
    addu $v0, $v0, $s0
    sll $v1, $v1, 4
    addu $v1, $v1, $s0
    sll $a0, $a0, 4
    addu $a0, $a0, $s0
    sh $a1, 0x8($v0)
    sh $a1, 0xA($v1)
    lui $a1, %hi(battle_frame_side)
    lw $a1, %lo(battle_frame_side)($a1)
    ori $v0, $zero, 0x65
    sh $v0, 0xC($a0)
    lui $v0, %hi(limitBreakCount)
    lh $v0, %lo(limitBreakCount)($v0)
    lui $v1, %hi(battle_frame_side)
    lw $v1, %lo(battle_frame_side)($v1)
    sll $a1, $a1, 4
    addu $a1, $a1, $s0
    sll $v1, $v1, 4
    lui $at, %hi(limitGlowHeights)
    addiu $at, $at, %lo(limitGlowHeights)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    addu $v1, $v1, $s0
    addiu $v0, $v0, -0x6
    sh $v0, 0xE($a1)
    ori $v0, $zero, 0x90
    sb $v0, 0x4($v1)
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    nop
    sll $v0, $v0, 4
    addu $v0, $v0, $s0
    sb $zero, 0x5($v0)
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    nop
    sll $v0, $v0, 4
    addu $v0, $v0, $s0
    sb $zero, 0x6($v0)
    lui $a1, %hi(battle_frame_side)
    lw $a1, %lo(battle_frame_side)($a1)
    lui $a0, %hi(menu_draw_list)
    lw $a0, %lo(menu_draw_list)($a0)
    sll $a1, $a1, 4
    jal AddPrim
     addu $a1, $a1, $s0
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3F
    addiu $a3, $sp, 0x20
    ori $v0, $zero, 0x100
    sh $zero, 0x20($sp)
    sh $zero, 0x22($sp)
    sh $v0, 0x24($sp)
    jal DrawModeAdd
     sh $v0, 0x26($sp)
.L800E3B94:
    lw $ra, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine battle 800E3BB0 DrawBattleMpCostLow
# WHAT IT DOES: Draws what the line under the cursor costs, beside a list of spells.
# HOW: The MP it takes and the MP the member has. Below, how often it can still be aimed at all and how often it
#      can be cast four times; a sign stands for a number without end. Enemy skills have neither. The words before the
#      numbers are the names of two commands. The Japanese release has small pictures there, and for how often a summon can
#      be aimed at all the name of command 0.
# Entry: the place, the list: 0 magic, 1 summons, 2 enemy skills. Exit: nothing.
.section .text.DrawBattleMpCostLow, "ax", @progbits
.globl DrawBattleMpCostLow
DrawBattleMpCostLow:
    addiu $sp, $sp, -0x40
    sw $s3, 0x2C($sp)
    addu $s3, $a0, $zero
    sw $s4, 0x30($sp)
    addu $s4, $a1, $zero
    sw $s1, 0x24($sp)
    addu $s1, $a2, $zero
    sw $s2, 0x28($sp)
    addiu $s2, $s3, 0x3
    sll $a0, $s2, 16
    sra $a0, $a0, 16
    sll $a1, $s4, 16
    sra $a1, $a1, 16
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x10
    ori $v0, $zero, 0x28
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x10
    sw $s0, 0x20($sp)
    ori $s0, $zero, 0x1
    sw $ra, 0x3C($sp)
    sw $s6, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $v0, 0x14($sp)
    sw $s0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    beq $s1, $s0, .L800E3D30
     slti $v0, $s1, 0x2
    beq $v0, $zero, .L800E3C3C
     nop
    beq $s1, $zero, .L800E3C50
     sll $v0, $s5, 3
    j .L800E3E5C
     nop
.L800E3C3C:
    ori $v0, $zero, 0x2
    beq $s1, $v0, .L800E3DEC
     sll $v0, $s5, 3
    j .L800E3E5C
     nop
.L800E3C50:
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    lui $a2, %hi(D_8009CFA4)
    addiu $a2, $a2, %lo(D_8009CFA4)
    sll $a0, $v1, 4
    addu $a0, $a0, $v1
    sll $a0, $a0, 6
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    addu $s6, $a0, $a2
    lui $at, %hi(D_800F94DF)
    addiu $at, $at, %lo(D_800F94DF)
    addu $at, $at, $v0
    lb $a1, 0x0($at)
    lui $at, %hi(D_800F94DE)
    addiu $at, $at, %lo(D_800F94DE)
    addu $at, $at, $v0
    lb $a0, 0x0($at)
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    lui $at, %hi(D_800F94D6)
    addiu $at, $at, %lo(D_800F94D6)
    addu $at, $at, $v0
    lh $a1, 0x0($at)
    addu $a0, $a0, $v1
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    addu $s5, $a0, $v0
    sll $v0, $s5, 3
    addu $a0, $v0, $s6
    lbu $v1, 0x0($a0)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800E4038
     nop
    lbu $v0, 0x2($a0)
    nop
    beq $v0, $zero, .L800E3E58
     addiu $a0, $s3, 0xB
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    addiu $a1, $s4, 0x2A
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    ori $a2, $zero, 0x78
    ori $a3, $zero, 0x10
    ori $v0, $zero, 0x8
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0xA
    sw $v0, 0x14($sp)
    ori $v0, $zero, 0x7
    sw $v0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    j .L800E3E5C
     sll $v0, $s5, 3
.L800E3D30:
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    lui $a2, %hi(D_8009D164)
    addiu $a2, $a2, %lo(D_8009D164)
    sll $a1, $v1, 4
    addu $a1, $a1, $v1
    sll $a1, $a1, 6
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    addu $s6, $a1, $a2
    lui $at, %hi(D_800F94F1)
    addiu $at, $at, %lo(D_800F94F1)
    addu $at, $at, $v0
    lb $a0, 0x0($at)
    lui $at, %hi(D_800F94F0)
    addiu $at, $at, %lo(D_800F94F0)
    addu $at, $at, $v0
    lb $v1, 0x0($at)
    lui $at, %hi(D_800F94E8)
    addiu $at, $at, %lo(D_800F94E8)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    sll $a0, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v0, 1
    addu $s5, $v1, $v0
    sll $v0, $s5, 3
    addu $a0, $v0, $s6
    lbu $v1, 0x0($a0)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800E4038
     nop
    lbu $v0, 0x2($a0)
    nop
    beq $v0, $zero, .L800E3E58
     ori $a0, $zero, 0x5
    addu $a1, $zero, $zero
    jal GetKernelText
     ori $a2, $zero, 0x8
    addu $a0, $s2, $zero
    addiu $a1, $s4, 0x2A
    addu $a2, $v0, $zero
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x7
    j .L800E3E5C
     sll $v0, $s5, 3
.L800E3DEC:
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    lui $a2, %hi(D_8009D1E4)
    addiu $a2, $a2, %lo(D_8009D1E4)
    sll $a1, $v1, 4
    addu $a1, $a1, $v1
    sll $a1, $a1, 6
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    addu $s6, $a1, $a2
    lui $at, %hi(D_800F9503)
    addiu $at, $at, %lo(D_800F9503)
    addu $at, $at, $v0
    lb $a0, 0x0($at)
    lui $at, %hi(D_800F9502)
    addiu $at, $at, %lo(D_800F9502)
    addu $at, $at, $v0
    lb $v1, 0x0($at)
    lui $at, %hi(D_800F94FA)
    addiu $at, $at, %lo(D_800F94FA)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    sll $a0, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v0, 1
    addu $s5, $v1, $v0
.L800E3E58:
    sll $v0, $s5, 3
.L800E3E5C:
    addu $a2, $v0, $s6
    lbu $v0, 0x0($a2)
    ori $v1, $zero, 0xFF
    beq $v0, $v1, .L800E4038
     ori $v0, $zero, 0x2
    beq $s1, $v0, .L800E4018
     addu $a0, $s3, $zero
    lbu $a2, 0x4($a2)
    nop
    beq $a2, $zero, .L800E3F5C
     nop
    beq $a2, $v1, .L800E3EB0
     addiu $a0, $s3, 0x13
    addiu $a1, $s4, 0x1E
    ori $a3, $zero, 0x2
    ori $v0, $zero, 0x7
    sw $v0, 0x10($sp)
    jal DrawNumberLow
     sw $zero, 0x14($sp)
    j .L800E3EF0
     addiu $a0, $s3, 0x23
.L800E3EB0:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    addiu $a1, $s4, 0x1E
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    ori $a2, $zero, 0x90
    ori $a3, $zero, 0x60
    ori $v0, $zero, 0x10
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x8
    sw $v0, 0x14($sp)
    ori $v0, $zero, 0x6
    sw $v0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    addiu $a0, $s3, 0x23
.L800E3EF0:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    addiu $s0, $s4, 0x1E
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    addu $a1, $s0, $zero
    ori $a2, $zero, 0x78
    ori $a3, $zero, 0x8
    ori $s1, $zero, 0x8
    ori $s2, $zero, 0x7
    sw $s1, 0x10($sp)
    sw $s1, 0x14($sp)
    sw $s2, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    addiu $a0, $s3, 0xB
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    addu $a1, $s0, $zero
    ori $a2, $zero, 0x70
    ori $a3, $zero, 0x10
    ori $v0, $zero, 0xA
    sw $s1, 0x10($sp)
    sw $v0, 0x14($sp)
    sw $s2, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
.L800E3F5C:
    sll $v0, $s5, 3
    addu $v0, $v0, $s6
    lbu $a2, 0x2($v0)
    nop
    beq $a2, $zero, .L800E4014
     ori $v0, $zero, 0xFF
    beq $a2, $v0, .L800E3F9C
     addiu $a0, $s3, 0x13
    addiu $a1, $s4, 0x2A
    ori $a3, $zero, 0x2
    ori $v0, $zero, 0x7
    sw $v0, 0x10($sp)
    jal DrawNumberLow
     sw $zero, 0x14($sp)
    j .L800E3FDC
     addiu $a0, $s3, 0x23
.L800E3F9C:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    addiu $a1, $s4, 0x2A
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    ori $a2, $zero, 0x90
    ori $a3, $zero, 0x60
    ori $v0, $zero, 0x10
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x8
    sw $v0, 0x14($sp)
    ori $v0, $zero, 0x6
    sw $v0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    addiu $a0, $s3, 0x23
.L800E3FDC:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    addiu $a1, $s4, 0x2A
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    ori $a2, $zero, 0x78
    ori $a3, $zero, 0x8
    ori $v0, $zero, 0x8
    sw $v0, 0x10($sp)
    sw $v0, 0x14($sp)
    ori $v0, $zero, 0x7
    sw $v0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
.L800E4014:
    addu $a0, $s3, $zero
.L800E4018:
    addiu $a1, $s4, 0x12
    ori $a3, $zero, 0x3
    sll $v0, $s5, 3
    addu $v0, $v0, $s6
    lbu $a2, 0x1($v0)
    ori $v0, $zero, 0x7
    jal DrawNumberLow
     sw $v0, 0x10($sp)
.L800E4038:
    addiu $a0, $s3, 0x19
    addiu $s0, $s4, 0x12
    addu $a1, $s0, $zero
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    ori $a3, $zero, 0x3
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_8009CEB0)
    addiu $at, $at, %lo(D_8009CEB0)
    addu $at, $at, $v0
    lh $a2, 0x0($at)
    ori $v0, $zero, 0x7
    jal DrawNumberLow
     sw $v0, 0x10($sp)
    addiu $a0, $s3, 0x15
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $s0, $s0, 16
    sra $a1, $s0, 16
    ori $a2, $zero, 0xD8
    addu $a3, $zero, $zero
    ori $v0, $zero, 0x4
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x8
    sw $v0, 0x14($sp)
    ori $v0, $zero, 0x1
    sw $v0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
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

# @routine battle 800E40E0 DrawBattleMagicLow
# WHAT IT DOES: Draws the magic list of the member that has the turn.
# HOW: Three columns, three rows, four while the list moves on. A spell that cannot be cast stands in grey; an
#      arrow says that it can be aimed at all. The cost beside it.
# Entry: nothing. Exit: nothing.
.section .text.DrawBattleMagicLow, "ax", @progbits
.globl DrawBattleMagicLow
DrawBattleMagicLow:
    addiu $sp, $sp, -0x70
    addiu $a0, $sp, 0x20
    sw $fp, 0x68($sp)
    ori $fp, $zero, 0x3
    ori $a2, $zero, 0x3
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    ori $v0, $zero, 0x12
    sh $v0, 0x22($sp)
    lui $v0, %hi(D_800F94D4)
    addiu $v0, $v0, %lo(D_800F94D4)
    sw $ra, 0x6C($sp)
    sw $s7, 0x64($sp)
    sw $s6, 0x60($sp)
    sw $s5, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sh $a2, 0x20($sp)
    sll $s0, $v1, 3
    addu $s0, $s0, $v1
    sll $s0, $s0, 6
    addu $s0, $s0, $v0
    lhu $a1, 0x2($s0)
    ori $v0, $zero, 0xEE
    sh $v0, 0x26($sp)
    ori $v0, $zero, 0xA
    sh $v0, 0x2A($sp)
    ori $v0, $zero, 0x32
    sh $v0, 0x2C($sp)
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $v1, %hi(D_8009CFA4)
    addiu $v1, $v1, %lo(D_8009CFA4)
    addu $v0, $v0, $v1
    sh $a2, 0x28($sp)
    sw $v0, 0x40($sp)
    jal DrawScrollBarLow
     sh $a1, 0x24($sp)
    ori $a0, $zero, 0x4
    lb $s1, 0xF($s0)
    lh $v1, 0x2($s0)
    sll $t0, $s1, 2
    sll $v0, $v1, 1
    addu $s0, $v0, $v1
    jal MarkMenuPart
     sh $t0, 0x30($sp)
    sll $a1, $s1, 2
    beq $a1, $zero, .L800E41B8
     sh $s0, 0x38($sp)
    ori $fp, $zero, 0x4
.L800E41B8:
    beq $fp, $zero, .L800E4340
     addu $s3, $zero, $zero
    sll $v0, $s0, 16
    sra $s7, $v0, 16
    addu $s6, $a1, $zero
.L800E41CC:
    addu $s1, $zero, $zero
    sll $v0, $s3, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $s5, $v1, $v0
    sll $v0, $v0, 4
    addiu $s4, $v0, 0x6
    ori $s2, $zero, 0x18
.L800E41EC:
    addu $v0, $s1, $s7
    addu $v0, $s5, $v0
    lw $t0, 0x40($sp)
    sll $v0, $v0, 3
    addu $s0, $v0, $t0
    lbu $a1, 0x0($s0)
    ori $v0, $zero, 0xFF
    beq $a1, $v0, .L800E423C
     addu $a0, $zero, $zero
    jal GetKernelText
     ori $a2, $zero, 0x8
    addu $a0, $s2, $zero
    addu $a1, $s6, $s4
    lbu $a3, 0x6($s0)
    addu $a2, $v0, $zero
    andi $a3, $a3, 0x2
    sltiu $a3, $a3, 0x1
    subu $a3, $zero, $a3
    jal DrawMenuTextLow
     andi $a3, $a3, 0x7
.L800E423C:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L800E41EC
     addiu $s2, $s2, 0x4E
    addiu $v0, $s3, 0x1
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $fp
    bne $v0, $zero, .L800E41CC
     nop
    beq $fp, $zero, .L800E4340
     addu $s3, $zero, $zero
    lhu $t0, 0x38($sp)
    nop
    sll $v0, $t0, 16
    sra $s5, $v0, 16
.L800E4280:
    addu $s1, $zero, $zero
    sll $v0, $s3, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $s4, $v1, $v0
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x8
    lhu $t0, 0x30($sp)
    lui $s0, 0x44
    addu $v0, $t0, $v0
    sll $s2, $v0, 16
    addu $v0, $s1, $s5
.L800E42B0:
    addu $v0, $s4, $v0
    lw $t0, 0x40($sp)
    sll $v0, $v0, 3
    addu $a0, $v0, $t0
    lbu $v1, 0x0($a0)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800E4310
     lui $v0, 0x4E
    lbu $v0, 0x6($a0)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L800E430C
     sra $a0, $s0, 16
    sra $a1, $s2, 16
    ori $a2, $zero, 0x80
    ori $a3, $zero, 0x8
    ori $v0, $zero, 0x8
    sw $v0, 0x10($sp)
    sw $v0, 0x14($sp)
    ori $v0, $zero, 0x2
    sw $v0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
.L800E430C:
    lui $v0, 0x4E
.L800E4310:
    addu $s0, $s0, $v0
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L800E42B0
     addu $v0, $s1, $s5
    addiu $v0, $s3, 0x1
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $fp
    bne $v0, $zero, .L800E4280
     nop
.L800E4340:
    ori $a0, $zero, 0x108
    addu $a1, $zero, $zero
    jal DrawBattleMpCostLow
     addu $a2, $zero, $zero
    jal LimitDrawingToBattleWindow
     ori $a0, $zero, 0x6
    lw $ra, 0x6C($sp)
    lw $fp, 0x68($sp)
    lw $s7, 0x64($sp)
    lw $s6, 0x60($sp)
    lw $s5, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine battle 800E438C DrawBattleSummonsLow
# WHAT IT DOES: Draws the summon list of the member that has the turn.
# HOW: As the magic, in one column, in the Japanese release in two.
# Entry: nothing. Exit: nothing.
.section .text.DrawBattleSummonsLow, "ax", @progbits
.globl DrawBattleSummonsLow
DrawBattleSummonsLow:
    addiu $sp, $sp, -0x50
    addiu $a0, $sp, 0x10
    ori $t0, $zero, 0x3
    ori $a2, $zero, 0x3
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    ori $v0, $zero, 0x8
    sh $v0, 0x12($sp)
    lui $v0, %hi(D_800F94E6)
    addiu $v0, $v0, %lo(D_800F94E6)
    sw $ra, 0x4C($sp)
    sw $fp, 0x48($sp)
    sw $s7, 0x44($sp)
    sw $s6, 0x40($sp)
    sw $s5, 0x3C($sp)
    sw $s4, 0x38($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    sh $t0, 0x20($sp)
    sh $a2, 0x10($sp)
    sll $s0, $v1, 3
    addu $s0, $s0, $v1
    sll $s0, $s0, 6
    addu $s0, $s0, $v0
    lhu $a1, 0x2($s0)
    ori $v0, $zero, 0xEE
    sh $v0, 0x16($sp)
    ori $v0, $zero, 0xA
    sh $v0, 0x1A($sp)
    ori $v0, $zero, 0x32
    sh $v0, 0x1C($sp)
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $v1, %hi(D_8009D164)
    addiu $v1, $v1, %lo(D_8009D164)
    addu $fp, $v0, $v1
    sh $a2, 0x18($sp)
    jal DrawScrollBarLow
     sh $a1, 0x14($sp)
    lb $s1, 0xF($s0)
    lh $s0, 0x2($s0)
    jal MarkMenuPart
     ori $a0, $zero, 0x9
    sll $a1, $s1, 2
    beq $a1, $zero, .L800E4454
     ori $t0, $zero, 0x4
    sh $t0, 0x20($sp)
.L800E4454:
    lhu $t0, 0x20($sp)
    nop
    beq $t0, $zero, .L800E4508
     addu $s5, $zero, $zero
    sll $v0, $s0, 17
    sra $s7, $v0, 16
    addu $s6, $a1, $zero
.L800E4470:
    addu $s1, $zero, $zero
    sll $v0, $s5, 16
    sra $s3, $v0, 16
    sll $v0, $s3, 4
    addiu $s4, $v0, 0x6
    ori $s2, $zero, 0x18
.L800E4488:
    sll $v0, $s3, 1
    addu $v1, $s1, $s7
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $s0, $v0, $fp
    lbu $a1, 0x0($s0)
    ori $v0, $zero, 0xFF
    beq $a1, $v0, .L800E44D8
     ori $a0, $zero, 0x1
    jal GetKernelText
     ori $a2, $zero, 0x8
    addu $a0, $s2, $zero
    addu $a1, $s6, $s4
    lbu $a3, 0x6($s0)
    addu $a2, $v0, $zero
    andi $a3, $a3, 0x2
    sltiu $a3, $a3, 0x1
    subu $a3, $zero, $a3
    jal DrawMenuTextLow
     andi $a3, $a3, 0x7
.L800E44D8:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x2
    bne $v0, $zero, .L800E4488
     addiu $s2, $s2, 0x78
    addiu $v0, $s5, 0x1
    addu $s5, $v0, $zero
    sll $v0, $v0, 16
    lhu $t0, 0x20($sp)
    sra $v0, $v0, 16
    slt $v0, $v0, $t0
    bne $v0, $zero, .L800E4470
     nop
.L800E4508:
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3E
    jal DrawModeAdd
     addu $a3, $zero, $zero
    ori $a0, $zero, 0x108
    addu $a1, $zero, $zero
    jal DrawBattleMpCostLow
     ori $a2, $zero, 0x1
    jal LimitDrawingToBattleWindow
     ori $a0, $zero, 0x7
    lw $ra, 0x4C($sp)
    lw $fp, 0x48($sp)
    lw $s7, 0x44($sp)
    lw $s6, 0x40($sp)
    lw $s5, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine battle 800E4568 DrawBattleEnemySkillsLow
# WHAT IT DOES: Draws the enemy skill list of the member that has the turn.
# HOW: As the magic, in two columns.
# Entry: nothing. Exit: nothing.
.section .text.DrawBattleEnemySkillsLow, "ax", @progbits
.globl DrawBattleEnemySkillsLow
DrawBattleEnemySkillsLow:
    addiu $sp, $sp, -0x50
    addiu $a0, $sp, 0x10
    ori $a2, $zero, 0x3
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    ori $v0, $zero, 0xC
    sh $v0, 0x12($sp)
    lui $v0, %hi(D_800F94F8)
    addiu $v0, $v0, %lo(D_800F94F8)
    sw $ra, 0x4C($sp)
    sw $fp, 0x48($sp)
    sw $s7, 0x44($sp)
    sw $s6, 0x40($sp)
    sw $s5, 0x3C($sp)
    sw $s4, 0x38($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    sh $a2, 0x10($sp)
    sll $s0, $v1, 3
    addu $s0, $s0, $v1
    sll $s0, $s0, 6
    addu $s0, $s0, $v0
    lhu $a1, 0x2($s0)
    ori $v0, $zero, 0xEE
    sh $v0, 0x16($sp)
    ori $v0, $zero, 0xA
    sh $v0, 0x1A($sp)
    ori $v0, $zero, 0x32
    sh $v0, 0x1C($sp)
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $v1, %hi(D_8009D1E4)
    addiu $v1, $v1, %lo(D_8009D1E4)
    addu $v0, $v0, $v1
    sh $a2, 0x18($sp)
    sw $v0, 0x20($sp)
    jal DrawScrollBarLow
     sh $a1, 0x14($sp)
    lb $v0, 0xF($s0)
    nop
    sll $a1, $v0, 2
    lh $v0, 0x2($s0)
    beq $a1, $zero, .L800E4628
     ori $s6, $zero, 0x3
    ori $s6, $zero, 0x4
.L800E4628:
    beq $s6, $zero, .L800E46D4
     addu $s5, $zero, $zero
    sll $v0, $v0, 17
    sra $fp, $v0, 16
    addu $s7, $a1, $zero
.L800E463C:
    addu $s1, $zero, $zero
    sll $v0, $s5, 16
    sra $s3, $v0, 16
    sll $v0, $s3, 4
    addiu $s4, $v0, 0x6
    ori $s2, $zero, 0x18
.L800E4654:
    sll $v0, $s3, 1
    addu $v1, $s1, $fp
    addu $v0, $v0, $v1
    lw $t0, 0x20($sp)
    sll $v0, $v0, 3
    addu $s0, $v0, $t0
    lbu $a1, 0x0($s0)
    ori $v0, $zero, 0xFF
    beq $a1, $v0, .L800E46A8
     ori $a0, $zero, 0x2
    jal GetKernelText
     ori $a2, $zero, 0x8
    addu $a0, $s2, $zero
    addu $a1, $s7, $s4
    lbu $a3, 0x6($s0)
    addu $a2, $v0, $zero
    andi $a3, $a3, 0x2
    sltiu $a3, $a3, 0x1
    subu $a3, $zero, $a3
    jal DrawMenuTextLow
     andi $a3, $a3, 0x7
.L800E46A8:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x2
    bne $v0, $zero, .L800E4654
     addiu $s2, $s2, 0x78
    addiu $v0, $s5, 0x1
    addu $s5, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $s6
    bne $v0, $zero, .L800E463C
     nop
.L800E46D4:
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3E
    jal DrawModeAdd
     addu $a3, $zero, $zero
    ori $a0, $zero, 0x108
    addu $a1, $zero, $zero
    jal DrawBattleMpCostLow
     ori $a2, $zero, 0x2
    jal LimitDrawingToBattleWindow
     ori $a0, $zero, 0x4
    lw $ra, 0x4C($sp)
    lw $fp, 0x48($sp)
    lw $s7, 0x44($sp)
    lw $s6, 0x40($sp)
    lw $s5, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine battle 800E4734 DrawBattleCoinWindowLow
# WHAT IT DOES: Draws the window in which gil to throw is counted.
# HOW: What is thrown, what is left and what the party has. Behind them a sheet with a pattern that slides with
#      the pictures.
# Entry: gilToThrow is the amount. Exit: nothing.
.section .text.DrawBattleCoinWindowLow, "ax", @progbits
.globl DrawBattleCoinWindowLow
DrawBattleCoinWindowLow:
    addiu $sp, $sp, -0x30
    ori $a0, $zero, 0xA
    ori $a1, $zero, 0x6
    lui $a2, %hi(coinWindowTitle)
    addiu $a2, $a2, %lo(coinWindowTitle)
    ori $a3, $zero, 0x7
    sw $ra, 0x28($sp)
    sw $s1, 0x24($sp)
    jal DrawMenuTextLow
     sw $s0, 0x20($sp)
    ori $a0, $zero, 0x52
    ori $a1, $zero, 0x15
    ori $a3, $zero, 0xA
    lui $a2, %hi(gilToThrow)
    lw $a2, %lo(gilToThrow)($a2)
    ori $s0, $zero, 0x7
    jal DrawNumberLow
     sw $s0, 0x10($sp)
    ori $a0, $zero, 0x52
    ori $a1, $zero, 0x21
    lui $s1, %hi(party_gil)
    addiu $s1, $s1, %lo(party_gil)
    lw $v0, 0x0($s1)
    lui $a2, %hi(gilToThrow)
    lw $a2, %lo(gilToThrow)($a2)
    ori $a3, $zero, 0xA
    sw $s0, 0x10($sp)
    jal DrawNumberLow
     subu $a2, $v0, $a2
    ori $a0, $zero, 0x52
    ori $a1, $zero, 0x2D
    lw $a2, 0x0($s1)
    ori $a3, $zero, 0xA
    jal DrawNumberLow
     sw $s0, 0x10($sp)
    ori $a0, $zero, 0x20
    ori $a1, $zero, 0x15
    lui $a2, %hi(coinThrownText)
    addiu $a2, $a2, %lo(coinThrownText)
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    ori $a0, $zero, 0x20
    ori $a1, $zero, 0x21
    lui $a2, %hi(coinLeftText)
    addiu $a2, $a2, %lo(coinLeftText)
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    ori $a0, $zero, 0x20
    ori $a1, $zero, 0x2D
    lui $a2, %hi(coinOwnedText)
    addiu $a2, $a2, %lo(coinOwnedText)
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3F
    addiu $a3, $sp, 0x18
    ori $v0, $zero, 0x100
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    sh $v0, 0x1C($sp)
    jal DrawModeAdd
     sh $v0, 0x1E($sp)
    lui $s0, %hi(next_packet)
    addiu $s0, $s0, %lo(next_packet)
    lw $a0, 0x0($s0)
    jal SetSprt
     nop
    lw $a0, 0x0($s0)
    jal SetShadeTex
     ori $a1, $zero, 0x1
    ori $a1, $zero, 0x3
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $a0, $zero, 0x110
    sh $a1, 0x8($v0)
    lui $v0, %hi(battleMenuFrame)
    lw $v0, %lo(battleMenuFrame)($v0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    sll $v0, $v0, 1
    andi $v0, $v0, 0x3F
    addiu $v0, $v0, 0x3
    sh $a1, 0xA($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $a1, $zero, 0x1E0
    sb $v0, 0xC($v1)
    ori $v0, $zero, 0x3
    lui $v1, %hi(battleMenuFrame)
    lw $v1, %lo(battleMenuFrame)($v1)
    lui $a2, %hi(next_packet)
    lw $a2, %lo(next_packet)($a2)
    andi $v1, $v1, 0x1F
    subu $v0, $v0, $v1
    sb $v0, 0xD($a2)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x9E
    sh $v0, 0x10($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x34
    jal GetClut
     sh $v0, 0x12($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    nop
    sh $v0, 0xE($v1)
    lw $a1, 0x0($s0)
    lui $a0, %hi(menu_draw_list)
    lw $a0, %lo(menu_draw_list)($a0)
    addiu $v0, $a1, 0x14
    jal AddPrim
     sw $v0, 0x0($s0)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1F
    addiu $a3, $sp, 0x18
    ori $v0, $zero, 0xC0
    ori $v1, $zero, 0x20
    sh $v0, 0x18($sp)
    ori $v0, $zero, 0x40
    sh $v1, 0x1A($sp)
    sh $v0, 0x1C($sp)
    jal DrawModeAdd
     sh $v1, 0x1E($sp)
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine battle 800E4948 DrawTargetInfoWindowLow
# WHAT IT DOES: Draws the window that shows HP, MP or statuses of the party while a target is chosen.
# HOW: The names, those of the fallen in red. HP and MP in yellow when no more than a quarter is left, with a
#      thin gauge below; of the statuses always one, the next after 16 pictures.
# Entry: targetInfoKind is 0 for HP, 1 for MP, 2 for statuses. Exit: shownStatusNumbers, the status that is shown.
.section .text.DrawTargetInfoWindowLow, "ax", @progbits
.globl DrawTargetInfoWindowLow
DrawTargetInfoWindowLow:
    addiu $sp, $sp, -0x60
    sw $s6, 0x50($sp)
    lui $s6, %hi(memberBattleRecords)
    addiu $s6, $s6, %lo(memberBattleRecords)
    ori $a0, $zero, 0x6
    sw $ra, 0x5C($sp)
    sw $fp, 0x58($sp)
    sw $s7, 0x54($sp)
    sw $s5, 0x4C($sp)
    sw $s4, 0x48($sp)
    sw $s3, 0x44($sp)
    sw $s2, 0x40($sp)
    sw $s1, 0x3C($sp)
    jal MarkMenuPart
     sw $s0, 0x38($sp)
    addu $s3, $zero, $zero
    lui $s0, %hi(characterRecordNumbers)
    addiu $s0, $s0, %lo(characterRecordNumbers)
    sll $v0, $s3, 16
.L800E4994:
    sra $a1, $v0, 16
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800E4A10
     addiu $v0, $s3, 0x1
    sll $a1, $a1, 4
    ori $a3, $zero, 0x2
    sll $v0, $v1, 2
    addu $v0, $v0, $s0
    lui $at, %hi(D_80163AC0)
    addiu $at, $at, %lo(D_80163AC0)
    addu $at, $at, $a1
    lhu $a0, 0x0($at)
    addiu $a1, $a1, 0x8
    lw $v1, 0x0($v0)
    xori $a0, $a0, 0x1
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_8009BD98)
    addiu $v1, $v1, %lo(D_8009BD98)
    andi $a0, $a0, 0x1
    beq $a0, $zero, .L800E4A04
     addu $a2, $v0, $v1
    ori $a3, $zero, 0x7
.L800E4A04:
    jal DrawMenuTextLow
     ori $a0, $zero, 0x8
    addiu $v0, $s3, 0x1
.L800E4A10:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L800E4994
     sll $v0, $s3, 16
    addu $s3, $zero, $zero
    ori $s4, $zero, 0x1
    ori $s7, $zero, 0x2
    ori $fp, $zero, 0x7
    sll $v0, $s3, 16
.L800E4A3C:
    sra $a2, $v0, 16
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $a2
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800E4F0C
     addiu $v0, $s3, 0x1
    sllv $v0, $s4, $a2
    lui $v1, %hi(D_80163B56)
    lhu $v1, %lo(D_80163B56)($v1)
    lui $a0, %hi(targetInfoKind)
    lh $a0, %lo(targetInfoKind)($a0)
    and $v1, $v1, $v0
    beq $a0, $s4, .L800E4C40
     addu $s5, $v1, $zero
    slti $v0, $a0, 0x2
    beq $v0, $zero, .L800E4A98
     nop
    beq $a0, $zero, .L800E4AA8
     addiu $v0, $s3, 0x1
    j .L800E4F0C
     nop
.L800E4A98:
    beq $a0, $s7, .L800E4DEC
     lui $a0, 0xFF9C
    j .L800E4F0C
     addiu $v0, $s3, 0x1
.L800E4AA8:
    beq $v1, $zero, .L800E4B0C
     sll $v1, $a2, 4
    addu $v0, $v1, $a2
    sll $v0, $v0, 6
    addu $v0, $v0, $s6
    lh $a0, 0x12($v0)
    sll $v0, $a2, 2
    lui $at, %hi(displayedHp)
    addiu $at, $at, %lo(displayedHp)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $v1, 0xA
    bgez $a0, .L800E4AE4
     sra $a2, $v0, 8
    addiu $a0, $a0, 0x3
.L800E4AE4:
    sra $v0, $a0, 2
    slt $v0, $v0, $a2
    beq $v0, $zero, .L800E4AFC
     ori $v0, $zero, 0x6
    j .L800E4B00
     sw $fp, 0x10($sp)
.L800E4AFC:
    sw $v0, 0x10($sp)
.L800E4B00:
    ori $a0, $zero, 0x5B
    j .L800E4B38
     ori $a3, $zero, 0x4
.L800E4B0C:
    ori $a0, $zero, 0x5B
    sll $a1, $a2, 4
    ori $a1, $a1, 0xA
    sll $v0, $a2, 2
    lui $at, %hi(displayedHp)
    addiu $at, $at, %lo(displayedHp)
    addu $at, $at, $v0
    lw $a2, 0x0($at)
    ori $a3, $zero, 0x4
    sw $s7, 0x10($sp)
    sra $a2, $a2, 8
.L800E4B38:
    jal DrawNumberLow
     sll $s1, $s3, 16
    ori $a0, $zero, 0x77
    sra $s1, $s1, 16
    sll $s0, $s1, 4
    addiu $s2, $s0, 0xA
    sll $a1, $s2, 16
    sra $a1, $a1, 16
    ori $a2, $zero, 0xD8
    addu $a3, $zero, $zero
    ori $v0, $zero, 0x4
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x8
    sw $v0, 0x14($sp)
    sw $s4, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    addu $s0, $s0, $s1
    sll $s0, $s0, 6
    addu $s0, $s0, $s6
    lh $a2, 0x12($s0)
    beq $s5, $zero, .L800E4B9C
     addu $a1, $s2, $zero
    j .L800E4BA0
     sw $fp, 0x10($sp)
.L800E4B9C:
    sw $s7, 0x10($sp)
.L800E4BA0:
    ori $a0, $zero, 0x7B
    jal DrawNumberLow
     ori $a3, $zero, 0x4
    ori $v0, $zero, 0x5B
    sll $a1, $s3, 16
    sra $a1, $a1, 16
    sll $v1, $a1, 4
    sh $v0, 0x20($sp)
    addiu $v0, $v1, 0x12
    sh $v0, 0x22($sp)
    ori $v0, $zero, 0x3C
    sll $a0, $a1, 2
    addu $v1, $v1, $a1
    sh $v0, 0x24($sp)
    sh $s4, 0x26($sp)
    lui $at, %hi(hpGaugeLower)
    addiu $at, $at, %lo(hpGaugeLower)
    addu $at, $at, $a0
    lw $v0, 0x0($at)
    sll $v1, $v1, 6
    sra $v0, $v0, 8
    sh $v0, 0x28($sp)
    lui $at, %hi(hpGaugeUpper)
    addiu $at, $at, %lo(hpGaugeUpper)
    addu $at, $at, $a0
    lw $v0, 0x0($at)
    addu $v1, $v1, $s6
    sra $v0, $v0, 8
    sh $v0, 0x2E($sp)
    lhu $v0, 0x12($v1)
    addiu $a0, $sp, 0x20
    sh $v0, 0x2A($sp)
    lui $at, %hi(hpGaugeChange)
    addiu $at, $at, %lo(hpGaugeChange)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x80
    sb $v0, 0x31($sp)
    j .L800E4DD4
     ori $v0, $zero, 0xFF
.L800E4C40:
    beq $v1, $zero, .L800E4CA4
     sll $v1, $a2, 4
    addu $v0, $v1, $a2
    sll $v0, $v0, 6
    addu $v0, $v0, $s6
    lh $a0, 0x16($v0)
    sll $v0, $a2, 2
    lui $at, %hi(displayedMp)
    addiu $at, $at, %lo(displayedMp)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $v1, 0xA
    bgez $a0, .L800E4C7C
     sra $a2, $v0, 8
    addiu $a0, $a0, 0x3
.L800E4C7C:
    sra $v0, $a0, 2
    slt $v0, $v0, $a2
    beq $v0, $zero, .L800E4C94
     ori $v0, $zero, 0x6
    j .L800E4C98
     sw $fp, 0x10($sp)
.L800E4C94:
    sw $v0, 0x10($sp)
.L800E4C98:
    ori $a0, $zero, 0x5B
    j .L800E4CD0
     ori $a3, $zero, 0x4
.L800E4CA4:
    ori $a0, $zero, 0x5B
    sll $a1, $a2, 4
    ori $a1, $a1, 0xA
    sll $v0, $a2, 2
    lui $at, %hi(displayedMp)
    addiu $at, $at, %lo(displayedMp)
    addu $at, $at, $v0
    lw $a2, 0x0($at)
    ori $a3, $zero, 0x4
    sw $s7, 0x10($sp)
    sra $a2, $a2, 8
.L800E4CD0:
    jal DrawNumberLow
     sll $s1, $s3, 16
    ori $a0, $zero, 0x77
    sra $s1, $s1, 16
    sll $s0, $s1, 4
    addiu $s2, $s0, 0xA
    sll $a1, $s2, 16
    sra $a1, $a1, 16
    ori $a2, $zero, 0xD8
    addu $a3, $zero, $zero
    ori $v0, $zero, 0x4
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x8
    sw $v0, 0x14($sp)
    sw $s4, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    addu $s0, $s0, $s1
    sll $s0, $s0, 6
    addu $s0, $s0, $s6
    lh $a2, 0x16($s0)
    beq $s5, $zero, .L800E4D34
     addu $a1, $s2, $zero
    j .L800E4D38
     sw $fp, 0x10($sp)
.L800E4D34:
    sw $s7, 0x10($sp)
.L800E4D38:
    ori $a0, $zero, 0x7B
    jal DrawNumberLow
     ori $a3, $zero, 0x4
    ori $v0, $zero, 0x5B
    sll $a1, $s3, 16
    sra $a1, $a1, 16
    sll $v1, $a1, 4
    sh $v0, 0x20($sp)
    addiu $v0, $v1, 0x12
    sh $v0, 0x22($sp)
    ori $v0, $zero, 0x3C
    sll $a0, $a1, 2
    addu $v1, $v1, $a1
    sh $v0, 0x24($sp)
    sh $s4, 0x26($sp)
    lui $at, %hi(mpGaugeLower)
    addiu $at, $at, %lo(mpGaugeLower)
    addu $at, $at, $a0
    lw $v0, 0x0($at)
    sll $v1, $v1, 6
    sra $v0, $v0, 8
    sh $v0, 0x28($sp)
    lui $at, %hi(mpGaugeUpper)
    addiu $at, $at, %lo(mpGaugeUpper)
    addu $at, $at, $a0
    lw $v0, 0x0($at)
    addu $v1, $v1, $s6
    sra $v0, $v0, 8
    sh $v0, 0x2E($sp)
    lhu $v0, 0x16($v1)
    addiu $a0, $sp, 0x20
    sh $v0, 0x2A($sp)
    lui $at, %hi(mpGaugeChange)
    addiu $at, $at, %lo(mpGaugeChange)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    sb $v0, 0x31($sp)
    ori $v0, $zero, 0x80
.L800E4DD4:
    sb $zero, 0x30($sp)
    sb $v0, 0x32($sp)
    jal DrawGaugeLow
     sh $v1, 0x2C($sp)
    j .L800E4F0C
     addiu $v0, $s3, 0x1
.L800E4DEC:
    ori $a0, $a0, 0xC7FC
    sll $a1, $a2, 2
    lui $t0, %hi(memberStatusShown)
    addiu $t0, $t0, %lo(memberStatusShown)
    addu $a2, $a1, $t0
    lw $v1, 0x0($a2)
    lui $v0, %hi(battleMenuFrame)
    lw $v0, %lo(battleMenuFrame)($v0)
    and $v1, $v1, $a0
    andi $v0, $v0, 0xF
    beq $v0, $zero, .L800E4E40
     sw $v1, 0x0($a2)
    lui $t0, %hi(shownStatusNumbers)
    addiu $t0, $t0, %lo(shownStatusNumbers)
    addu $v0, $a1, $t0
    lw $v0, 0x0($v0)
    nop
    sllv $v0, $s4, $v0
    and $v0, $v1, $v0
    bne $v0, $zero, .L800E4EA8
     sll $v0, $s3, 16
.L800E4E40:
    beq $v1, $zero, .L800E4F0C
     addiu $v0, $s3, 0x1
    lui $t0, %hi(shownStatusNumbers)
    addiu $t0, $t0, %lo(shownStatusNumbers)
    addu $a1, $a1, $t0
    lui $a3, 0x4BDA
    ori $a3, $a3, 0x12F7
.L800E4E5C:
    lw $a0, 0x0($a1)
    nop
    addiu $a0, $a0, 0x1
    mult $a0, $a3
    sra $v0, $a0, 31
    mfhi $t0
    sra $v1, $t0, 3
    subu $v1, $v1, $v0
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    subu $a0, $a0, $v0
    sw $a0, 0x0($a1)
    lw $v0, 0x0($a2)
    sllv $a0, $s4, $a0
    and $v0, $v0, $a0
    beq $v0, $zero, .L800E4E5C
     sll $v0, $s3, 16
.L800E4EA8:
    sra $a1, $v0, 16
    sll $v1, $a1, 2
    lui $t0, %hi(memberStatusShown)
    addiu $t0, $t0, %lo(memberStatusShown)
    addu $v0, $v1, $t0
    lw $v0, 0x0($v0)
    nop
    beq $v0, $zero, .L800E4F0C
     addiu $v0, $s3, 0x1
    ori $a0, $zero, 0x50
    sll $a1, $a1, 4
    ori $a1, $a1, 0x8
    lui $t0, %hi(shownStatusNumbers)
    addiu $t0, $t0, %lo(shownStatusNumbers)
    addu $v0, $v1, $t0
    lw $v0, 0x0($v0)
    ori $a3, $zero, 0x3
    sll $a2, $v0, 1
    addu $a2, $a2, $v0
    sll $a2, $a2, 2
    lui $v0, %hi(battleStatusNames)
    addiu $v0, $v0, %lo(battleStatusNames)
    jal DrawMenuTextLow
     addu $a2, $a2, $v0
    addiu $v0, $s3, 0x1
.L800E4F0C:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L800E4A3C
     sll $v0, $s3, 16
    ori $a0, $zero, 0x6
    ori $a1, $zero, 0x3
    ori $a2, $zero, 0x80
    ori $a3, $zero, 0x10
    ori $v0, $zero, 0x1A
    ori $s1, $zero, 0x5
    ori $s0, $zero, 0x1
    sw $v0, 0x10($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    lui $v1, %hi(targetInfoKind)
    lh $v1, %lo(targetInfoKind)($v1)
    nop
    beq $v1, $s0, .L800E4FA8
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800E4F80
     nop
    beq $v1, $zero, .L800E4F94
     ori $a0, $zero, 0x5F
    j .L800E4FE4
     nop
.L800E4F80:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800E4FC0
     ori $a0, $zero, 0x50
    j .L800E4FE4
     nop
.L800E4F94:
    ori $a1, $zero, 0x3
    ori $a2, $zero, 0x50
    addu $a3, $zero, $zero
    j .L800E4FD0
     ori $v0, $zero, 0x10
.L800E4FA8:
    ori $a0, $zero, 0x5F
    ori $a1, $zero, 0x3
    ori $a2, $zero, 0x60
    addu $a3, $zero, $zero
    j .L800E4FD0
     ori $v0, $zero, 0x10
.L800E4FC0:
    ori $a1, $zero, 0x3
    ori $a2, $zero, 0x80
    ori $a3, $zero, 0x18
    ori $v0, $zero, 0x20
.L800E4FD0:
    sw $v0, 0x10($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
.L800E4FE4:
    lw $ra, 0x5C($sp)
    lw $fp, 0x58($sp)
    lw $s7, 0x54($sp)
    lw $s6, 0x50($sp)
    lw $s5, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine battle 800E5018 DrawManipulateCommandsLow
# WHAT IT DOES: Draws the commands of a manipulated enemy.
# HOW: Three rows, four while the list moves on.
# Entry: manipulatedEnemy is the enemy. Exit: nothing.
.section .text.DrawManipulateCommandsLow, "ax", @progbits
.globl DrawManipulateCommandsLow
DrawManipulateCommandsLow:
    lui $v1, %hi(manipulatedEnemy)
    lbu $v1, %lo(manipulatedEnemy)($v1)
    addiu $sp, $sp, -0x40
    sw $s0, 0x20($sp)
    lui $s0, %hi(D_800F96ED)
    lb $s0, %lo(D_800F96ED)($s0)
    ori $a0, $zero, 0x9
    sw $ra, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    lui $v1, %hi(enemyCommandLists)
    addiu $v1, $v1, %lo(enemyCommandLists)
    jal MarkMenuPart
     addu $s4, $v0, $v1
    lui $s5, %hi(D_800F96DE)
    addiu $s5, $s5, %lo(D_800F96DE)
    sll $a1, $s0, 2
    beq $a1, $zero, .L800E5080
     ori $v0, $zero, 0x3
    ori $v0, $zero, 0x4
.L800E5080:
    beq $v0, $zero, .L800E50F8
     addu $s1, $zero, $zero
    addu $s3, $a1, $zero
    addu $s2, $v0, $zero
.L800E5090:
    ori $a0, $zero, 0x9
    sll $s0, $s1, 16
    lh $v1, 0x2($s5)
    sra $s0, $s0, 16
    addu $v1, $v1, $s0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $v0, $v0, $s4
    lbu $a1, 0x0($v0)
    jal GetKernelText
     ori $a2, $zero, 0x8
    ori $a0, $zero, 0x8
    sll $s0, $s0, 4
    addiu $s0, $s0, 0x6
    addu $a1, $s3, $s0
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    addiu $v0, $s1, 0x1
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $s2
    bne $v0, $zero, .L800E5090
     nop
.L800E50F8:
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3E
    jal DrawModeAdd
     addu $a3, $zero, $zero
    jal LimitDrawingToBattleWindow
     ori $a0, $zero, 0x13
    lw $ra, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop
