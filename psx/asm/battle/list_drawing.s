# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800E2C6C DrawBattleCommandsLow
# WHAT IT DOES: Draws the commands of the member that has the turn.
# HOW: Not while one of the larger lists is open. Four rows to a column. The limit break runs through all
#      colours, letter by letter, and one command blinks between two names. An arrow behind the name says that
#      the command is aimed at all. In the Japanese release the commands are in the small signs, the limit break has
#      always four, and the arrow has a fixed place.
# Entry: nothing. Exit: nothing.
.section .text.DrawBattleCommandsLow, "ax", @progbits
.globl DrawBattleCommandsLow
DrawBattleCommandsLow:
    addiu $sp, $sp, -0x70
    ori $a0, $zero, 0x5
    sw $ra, 0x6C($sp)
    sw $fp, 0x68($sp)
    sw $s7, 0x64($sp)
    sw $s6, 0x60($sp)
    sw $s5, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    jal GetBattleWindowState
     sw $s0, 0x48($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    ori $s0, $zero, 0x2
    beq $v0, $s0, .L800E3054
     nop
    jal GetBattleWindowState
     ori $a0, $zero, 0x6
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $s0, .L800E3054
     nop
    jal GetBattleWindowState
     ori $a0, $zero, 0x4
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $s0, .L800E3054
     nop
    jal GetBattleWindowState
     ori $a0, $zero, 0x7
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $s0, .L800E3054
     nop
    jal GetBattleWindowState
     ori $a0, $zero, 0x1B
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $s0, .L800E3054
     nop
    jal GetBattleWindowState
     ori $a0, $zero, 0x1A
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $s0, .L800E3054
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
    blez $v0, .L800E3054
     addu $s4, $zero, $zero
    ori $t1, $zero, 0x6
    sw $t1, 0x40($sp)
    addu $s5, $zero, $zero
.L800E2D68:
    addu $fp, $zero, $zero
    lui $t0, 0x7
    ori $s6, $zero, 0x5
    sw $t0, 0x30($sp)
    sw $zero, 0x38($sp)
.L800E2D7C:
    addiu $s0, $s5, 0x6
    beq $s4, $zero, .L800E2D8C
     addu $s2, $s0, $zero
    addiu $s2, $s5, 0xE
.L800E2D8C:
    sll $v1, $s4, 2
    addu $s7, $v1, $fp
    lui $v0, %hi(commandMember)
    lbu $v0, %lo(commandMember)($v0)
    lui $t1, %hi(memberBattleRecords)
    addiu $t1, $t1, %lo(memberBattleRecords)
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    addu $v1, $v1, $t1
    sll $v0, $s7, 1
    addu $v0, $v0, $s7
    sll $s3, $v0, 1
    addu $v1, $v1, $s3
    lbu $a1, 0x4C($v1)
    ori $t0, $zero, 0xFF
    beq $a1, $t0, .L800E2FEC
     lui $v0, 0xC
    lbu $v0, 0x4F($v1)
    nop
    andi $v0, $v0, 0x2
    sltiu $v0, $v0, 0x1
    subu $v0, $zero, $v0
    andi $s1, $v0, 0x7
    ori $v0, $zero, 0x14
    bne $a1, $v0, .L800E2E74
     ori $v0, $zero, 0x7
    ori $a0, $zero, 0x5
    ori $a1, $zero, 0x14
    jal GetKernelText
     ori $a2, $zero, 0x8
    addu $s0, $zero, $zero
    lw $s3, 0x38($sp)
    addu $s1, $v0, $zero
.L800E2E14:
    lbu $a3, 0x0($s1)
    ori $t1, $zero, 0xFF
    beq $a3, $t1, .L800E2E58
     addu $a0, $s2, $zero
    addiu $a1, $s3, 0x5
    lui $a2, %hi(battleMenuFrame)
    lw $a2, %lo(battleMenuFrame)($a2)
    addiu $s1, $s1, 0x1
    sra $a2, $a2, 1
    subu $a2, $a2, $s0
    jal DrawMenuLetterLow
     andi $a2, $a2, 0x7
    addu $s2, $v0, $zero
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x20
    bne $v0, $zero, .L800E2E14
     nop
.L800E2E58:
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3E
    jal DrawModeAdd
     addu $a3, $zero, $zero
    j .L800E2F28
     nop
.L800E2E74:
    bne $a1, $v0, .L800E2EC4
     ori $a0, $zero, 0x5
    lui $v0, %hi(battleMenuFrame)
    lw $v0, %lo(battleMenuFrame)($v0)
    nop
    andi $v0, $v0, 0x40
    bne $v0, $zero, .L800E2E98
     ori $a1, $zero, 0x7
    ori $a1, $zero, 0x8
.L800E2E98:
    jal GetKernelText
     ori $a2, $zero, 0x8
    beq $s4, $zero, .L800E2EAC
     addu $a0, $s0, $zero
    addiu $a0, $s5, 0xE
.L800E2EAC:
    addu $a1, $s6, $zero
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     addu $a3, $s1, $zero
    j .L800E2F28
     nop
.L800E2EC4:
    jal GetKernelText
     ori $a2, $zero, 0x8
    beq $s4, $zero, .L800E2ED8
     addu $a0, $s0, $zero
    addiu $a0, $s5, 0xE
.L800E2ED8:
    addu $a1, $s6, $zero
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     addu $a3, $s1, $zero
    ori $a0, $zero, 0x5
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    lui $t0, %hi(memberBattleRecords)
    addiu $t0, $t0, %lo(memberBattleRecords)
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    addu $v0, $v0, $t0
    addu $v0, $v0, $s3
    lbu $a1, 0x4C($v0)
    jal GetKernelText
     ori $a2, $zero, 0x8
    jal GetTextWidthLow
     addu $a0, $v0, $zero
    sw $v0, 0x20($sp)
.L800E2F28:
    lui $v0, %hi(commandMember)
    lbu $v0, %lo(commandMember)($v0)
    lui $t1, %hi(memberBattleRecords)
    addiu $t1, $t1, %lo(memberBattleRecords)
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    addu $v1, $v1, $t1
    sll $v0, $s7, 1
    addu $v0, $v0, $s7
    sll $v0, $v0, 1
    addu $v1, $v1, $v0
    lbu $v0, 0x4F($v1)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L800E2FE8
     nop
    beq $s4, $zero, .L800E2F8C
     nop
    lw $t0, 0x20($sp)
    lw $t1, 0x40($sp)
    nop
    addu $v0, $t0, $t1
    j .L800E2FA0
     addiu $v0, $v0, 0x6
.L800E2F8C:
    lw $t0, 0x40($sp)
    lw $t1, 0x20($sp)
    nop
    addu $v0, $t0, $t1
    addiu $v0, $v0, -0x2
.L800E2FA0:
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    ori $a2, $zero, 0x80
    ori $a3, $zero, 0x8
    lw $t0, 0x30($sp)
    ori $v0, $zero, 0x8
    sw $v0, 0x10($sp)
    sw $v0, 0x14($sp)
    ori $v0, $zero, 0x2
    sw $v0, 0x18($sp)
    sw $zero, 0x1C($sp)
    jal DrawMenuSpriteLow
     sra $a1, $t0, 16
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3F
    jal DrawModeAdd
     addu $a3, $zero, $zero
.L800E2FE8:
    lui $v0, 0xC
.L800E2FEC:
    addiu $s6, $s6, 0xC
    addiu $fp, $fp, 0x1
    lw $t1, 0x30($sp)
    lw $t0, 0x38($sp)
    addu $t1, $t1, $v0
    addiu $t0, $t0, 0xC
    slti $v0, $fp, 0x4
    sw $t1, 0x30($sp)
    bne $v0, $zero, .L800E2D7C
     sw $t0, 0x38($sp)
    lui $t0, %hi(memberBattleRecords)
    addiu $t0, $t0, %lo(memberBattleRecords)
    lw $t1, 0x40($sp)
    lui $v0, %hi(commandMember)
    lbu $v0, %lo(commandMember)($v0)
    addiu $t1, $t1, 0x2C
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    addu $v1, $v1, $t0
    sw $t1, 0x40($sp)
    lbu $v0, 0x21($v1)
    addiu $s4, $s4, 0x1
    slt $v0, $s4, $v0
    bne $v0, $zero, .L800E2D68
     addiu $s5, $s5, 0x2C
.L800E3054:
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

# @routine battle 800E3088 DrawBattleItemsLow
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
    addiu $sp, $sp, -0x58
    sw $s6, 0x48($sp)
    lui $s6, %hi(battleItems)
    addiu $s6, $s6, %lo(battleItems)
    sw $ra, 0x54($sp)
    sw $fp, 0x50($sp)
    sw $s7, 0x4C($sp)
    sw $s5, 0x44($sp)
    sw $s4, 0x40($sp)
    sw $s3, 0x3C($sp)
    sw $s2, 0x38($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $v1, %hi(D_800F90C6)
    addiu $v1, $v1, %lo(D_800F90C6)
    addu $s0, $v0, $v1
    sltiu $v0, $a1, 0x4
    bne $v0, $zero, .L800E3128
     addiu $a0, $sp, 0x18
    ori $v1, $zero, 0x3
    sll $v0, $a1, 1
    sh $v1, 0x18($sp)
    sh $v0, 0x1A($sp)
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
.L800E3128:
    lb $v0, 0xF($s0)
    nop
    sll $t0, $v0, 2
    sll $a1, $v0, 2
    sh $t0, 0x28($sp)
    lhu $fp, 0x2($s0)
    beq $a1, $zero, .L800E314C
     ori $s5, $zero, 0x3
    ori $s5, $zero, 0x4
.L800E314C:
    beq $s5, $zero, .L800E3254
     addu $s2, $zero, $zero
    sll $v0, $fp, 16
    sra $s7, $v0, 16
    addu $s4, $a1, $zero
    sll $v0, $s2, 16
.L800E3164:
    sra $v0, $v0, 16
    addu $a0, $s7, $v0
    lui $v1, %hi(commandMenuKind)
    lbu $v1, %lo(commandMenuKind)($v1)
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L800E318C
     sll $v0, $a0, 1
    ori $v0, $zero, 0xA
    bne $v1, $v0, .L800E31A4
     sll $v0, $a0, 1
.L800E318C:
    addu $v0, $v0, $a0
    sll $v0, $v0, 1
    addu $v0, $v0, $s6
    lbu $v0, 0x4($v0)
    j .L800E31BC
     andi $v0, $v0, 0x2
.L800E31A4:
    addu $v0, $v0, $a0
    sll $v0, $v0, 1
    addu $v0, $v0, $s6
    lbu $v0, 0x4($v0)
    nop
    andi $v0, $v0, 0x8
.L800E31BC:
    sltiu $v0, $v0, 0x1
    subu $v0, $zero, $v0
    andi $s1, $v0, 0x7
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 1
    addu $s3, $v0, $s6
    lhu $a2, 0x0($s3)
    ori $v0, $zero, 0xFFFF
    beq $a2, $v0, .L800E323C
     addiu $v0, $s2, 0x1
    ori $a0, $zero, 0x2F
    sll $s0, $s2, 16
    sra $s0, $s0, 12
    addiu $a1, $s0, 0x4
    addu $a1, $s4, $a1
    jal DrawBattleItemIconLow
     addu $a3, $zero, $zero
    ori $a0, $zero, 0xB7
    addiu $s0, $s0, 0x8
    addu $s0, $s4, $s0
    addu $a1, $s0, $zero
    ori $a2, $zero, 0xD5
    jal DrawMenuSignLow
     addu $a3, $s1, $zero
    ori $a0, $zero, 0xBD
    addu $a1, $s0, $zero
    lbu $a2, 0x2($s3)
    ori $a3, $zero, 0x2
    jal DrawNumberLow
     sw $s1, 0x10($sp)
    addiu $v0, $s2, 0x1
.L800E323C:
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $s5
    bne $v0, $zero, .L800E3164
     sll $v0, $s2, 16
.L800E3254:
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3F
    jal DrawModeAdd
     addu $a3, $zero, $zero
    jal MarkMenuPart
     ori $a0, $zero, 0x8
    addu $v1, $s5, $zero
    beq $v1, $zero, .L800E3364
     addu $s2, $zero, $zero
    sll $v0, $fp, 16
    sra $s4, $v0, 16
    lhu $t0, 0x28($sp)
    addu $s0, $v1, $zero
    sll $v0, $t0, 16
    sra $s3, $v0, 16
    sll $v0, $s2, 16
.L800E3298:
    sra $v0, $v0, 16
    addu $a0, $s4, $v0
    lui $v1, %hi(commandMenuKind)
    lbu $v1, %lo(commandMenuKind)($v1)
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L800E32C0
     sll $v0, $a0, 1
    ori $v0, $zero, 0xA
    bne $v1, $v0, .L800E32D8
     sll $v0, $a0, 1
.L800E32C0:
    addu $v0, $v0, $a0
    sll $v0, $v0, 1
    addu $v0, $v0, $s6
    lbu $v0, 0x4($v0)
    j .L800E32F0
     andi $v0, $v0, 0x2
.L800E32D8:
    addu $v0, $v0, $a0
    sll $v0, $v0, 1
    addu $v0, $v0, $s6
    lbu $v0, 0x4($v0)
    nop
    andi $v0, $v0, 0x8
.L800E32F0:
    sltiu $v0, $v0, 0x1
    subu $v0, $zero, $v0
    andi $s1, $v0, 0x7
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 1
    addu $v0, $v0, $s6
    lhu $a1, 0x0($v0)
    ori $v0, $zero, 0xFFFF
    beq $a1, $v0, .L800E334C
     addiu $v0, $s2, 0x1
    ori $a0, $zero, 0x4
    jal GetKernelText
     ori $a2, $zero, 0x8
    ori $a0, $zero, 0x41
    sll $a1, $s2, 16
    sra $a1, $a1, 12
    addiu $a1, $a1, 0x6
    addu $a1, $s3, $a1
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     addu $a3, $s1, $zero
    addiu $v0, $s2, 0x1
.L800E334C:
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $s0
    bne $v0, $zero, .L800E3298
     sll $v0, $s2, 16
.L800E3364:
    jal LimitDrawingToBattleWindow
     ori $a0, $zero, 0x5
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

# @routine battle 800E33A0 DrawBattleLimitsLow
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
    beq $v1, $v0, .L800E3670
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
    blez $v0, .L800E3464
     addu $s1, $zero, $zero
.L800E3408:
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
    bne $v0, $zero, .L800E3408
     nop
.L800E3464:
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
    lui $at, %hi(D_8009C746)
    addiu $at, $at, %lo(D_8009C746)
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
    ori $v0, $zero, 0x82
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
.L800E3670:
    lw $ra, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine battle 800E368C DrawBattleMpCostLow
# WHAT IT DOES: Draws what the line under the cursor costs, beside a list of spells.
# HOW: The MP it takes and the MP the member has. Below, how often it can still be aimed at all and how often it
#      can be cast four times; a sign stands for a number without end. Enemy skills have neither. The words before the
#      numbers are the names of two commands. The Japanese release has small pictures there, and for how often a summon can
#      be aimed at all the name of command 0.
# Entry: the place, the list: 0 magic, 1 summons, 2 enemy skills. Exit: nothing.
.section .text.DrawBattleMpCostLow, "ax", @progbits
.globl DrawBattleMpCostLow
DrawBattleMpCostLow:
    addiu $sp, $sp, -0x48
    sw $s1, 0x2C($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x30($sp)
    addu $s2, $a1, $zero
    sw $s3, 0x34($sp)
    addu $s3, $a2, $zero
    addiu $a0, $s1, 0x3
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $a1, $s2, 16
    sra $a1, $a1, 16
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x10
    ori $v0, $zero, 0x28
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x10
    sw $s0, 0x28($sp)
    ori $s0, $zero, 0x1
    sw $ra, 0x44($sp)
    sw $s6, 0x40($sp)
    sw $s5, 0x3C($sp)
    sw $s4, 0x38($sp)
    sw $v0, 0x14($sp)
    sw $s0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    beq $s3, $s0, .L800E3804
     slti $v0, $s3, 0x2
    beq $v0, $zero, .L800E3718
     nop
    beq $s3, $zero, .L800E372C
     sll $v0, $s4, 3
    j .L800E38D8
     nop
.L800E3718:
    ori $v0, $zero, 0x2
    beq $s3, $v0, .L800E3868
     sll $v0, $s4, 3
    j .L800E38D8
     nop
.L800E372C:
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    lui $a2, %hi(D_8009D954)
    addiu $a2, $a2, %lo(D_8009D954)
    sll $a0, $v1, 4
    addu $a0, $a0, $v1
    sll $a0, $a0, 6
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    addu $s5, $a0, $a2
    lui $at, %hi(D_800F90E3)
    addiu $at, $at, %lo(D_800F90E3)
    addu $at, $at, $v0
    lb $a1, 0x0($at)
    lui $at, %hi(D_800F90E2)
    addiu $at, $at, %lo(D_800F90E2)
    addu $at, $at, $v0
    lb $a0, 0x0($at)
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    lui $at, %hi(D_800F90DA)
    addiu $at, $at, %lo(D_800F90DA)
    addu $at, $at, $v0
    lh $a1, 0x0($at)
    addu $a0, $a0, $v1
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    addu $s4, $a0, $v0
    sll $v0, $s4, 3
    addu $a0, $v0, $s5
    lbu $v1, 0x0($a0)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800E3ABC
     nop
    lbu $v0, 0x2($a0)
    nop
    beq $v0, $zero, .L800E38D4
     addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3F
    jal DrawModeAdd
     addu $a3, $zero, $zero
    ori $a0, $zero, 0x5
    ori $a1, $zero, 0xE
    jal GetKernelText
     ori $a2, $zero, 0x8
    addiu $a0, $s1, -0x5
    addiu $a1, $s2, 0x27
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    j .L800E38D8
     sll $v0, $s4, 3
.L800E3804:
    lui $a0, %hi(commandMember)
    lbu $a0, %lo(commandMember)($a0)
    lui $v1, %hi(D_8009DB14)
    addiu $v1, $v1, %lo(D_8009DB14)
    sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    addu $s5, $v0, $v1
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    lui $at, %hi(D_800F90F4)
    addiu $at, $at, %lo(D_800F90F4)
    addu $at, $at, $v0
    lb $v1, 0x0($at)
    lui $at, %hi(D_800F90F5)
    addiu $at, $at, %lo(D_800F90F5)
    addu $at, $at, $v0
    lb $a0, 0x0($at)
    lui $at, %hi(D_800F90EC)
    addiu $at, $at, %lo(D_800F90EC)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    j .L800E38D0
     addu $v1, $v1, $a0
.L800E3868:
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    lui $a2, %hi(D_8009DB94)
    addiu $a2, $a2, %lo(D_8009DB94)
    sll $a1, $v1, 4
    addu $a1, $a1, $v1
    sll $a1, $a1, 6
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    addu $s5, $a1, $a2
    lui $at, %hi(D_800F9107)
    addiu $at, $at, %lo(D_800F9107)
    addu $at, $at, $v0
    lb $a0, 0x0($at)
    lui $at, %hi(D_800F9106)
    addiu $at, $at, %lo(D_800F9106)
    addu $at, $at, $v0
    lb $v1, 0x0($at)
    lui $at, %hi(D_800F90FE)
    addiu $at, $at, %lo(D_800F90FE)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    sll $a0, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v0, 1
.L800E38D0:
    addu $s4, $v1, $v0
.L800E38D4:
    sll $v0, $s4, 3
.L800E38D8:
    addu $s0, $v0, $s5
    lbu $v0, 0x0($s0)
    ori $s6, $zero, 0xFF
    beq $v0, $s6, .L800E3ABC
     ori $v0, $zero, 0x2
    beq $s3, $v0, .L800E3A9C
     addu $a0, $s1, $zero
    lbu $v0, 0x4($s0)
    nop
    beq $v0, $zero, .L800E39E0
     addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3F
    jal DrawModeAdd
     addu $a3, $zero, $zero
    ori $a0, $zero, 0x5
    ori $a1, $zero, 0xF
    jal GetKernelText
     ori $a2, $zero, 0x8
    addiu $a0, $s1, -0x5
    addiu $a1, $s2, 0x1C
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    lbu $a2, 0x4($s0)
    nop
    beq $a2, $s6, .L800E3968
     addiu $a0, $s1, 0x13
    addiu $a1, $s2, 0x1E
    ori $a3, $zero, 0x2
    ori $v0, $zero, 0x7
    sw $v0, 0x10($sp)
    jal DrawNumberLow
     sw $zero, 0x14($sp)
    j .L800E39A8
     addiu $a0, $s1, 0x23
.L800E3968:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    addiu $a1, $s2, 0x1E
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
    addiu $a0, $s1, 0x23
.L800E39A8:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    addiu $a1, $s2, 0x1E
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
.L800E39E0:
    sll $v0, $s4, 3
    addu $v0, $v0, $s5
    lbu $a2, 0x2($v0)
    nop
    beq $a2, $zero, .L800E3A98
     ori $v0, $zero, 0xFF
    beq $a2, $v0, .L800E3A20
     addiu $a0, $s1, 0x13
    addiu $a1, $s2, 0x2A
    ori $a3, $zero, 0x2
    ori $v0, $zero, 0x7
    sw $v0, 0x10($sp)
    jal DrawNumberLow
     sw $zero, 0x14($sp)
    j .L800E3A60
     addiu $a0, $s1, 0x23
.L800E3A20:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    addiu $a1, $s2, 0x2A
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
    addiu $a0, $s1, 0x23
.L800E3A60:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    addiu $a1, $s2, 0x2A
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
.L800E3A98:
    addu $a0, $s1, $zero
.L800E3A9C:
    addiu $a1, $s2, 0x12
    ori $a3, $zero, 0x3
    sll $v0, $s4, 3
    addu $v0, $v0, $s5
    lbu $a2, 0x1($v0)
    ori $v0, $zero, 0x7
    jal DrawNumberLow
     sw $v0, 0x10($sp)
.L800E3ABC:
    addiu $a0, $s1, 0x19
    addiu $s0, $s2, 0x12
    addu $a1, $s0, $zero
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    ori $a3, $zero, 0x3
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_8009D860)
    addiu $at, $at, %lo(D_8009D860)
    addu $at, $at, $v0
    lh $a2, 0x0($at)
    ori $v0, $zero, 0x7
    jal DrawNumberLow
     sw $v0, 0x10($sp)
    addiu $a0, $s1, 0x15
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
    lw $ra, 0x44($sp)
    lw $s6, 0x40($sp)
    lw $s5, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine battle 800E3B64 DrawBattleMagicLow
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
    lui $v0, %hi(D_800F90D8)
    addiu $v0, $v0, %lo(D_800F90D8)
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
    lui $v1, %hi(D_8009D954)
    addiu $v1, $v1, %lo(D_8009D954)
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
    beq $a1, $zero, .L800E3C3C
     sh $s0, 0x38($sp)
    ori $fp, $zero, 0x4
.L800E3C3C:
    beq $fp, $zero, .L800E3DC4
     addu $s3, $zero, $zero
    sll $v0, $s0, 16
    sra $s7, $v0, 16
    addu $s6, $a1, $zero
.L800E3C50:
    addu $s1, $zero, $zero
    sll $v0, $s3, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $s5, $v1, $v0
    sll $v0, $v0, 4
    addiu $s4, $v0, 0x6
    ori $s2, $zero, 0x15
.L800E3C70:
    addu $v0, $s1, $s7
    addu $v0, $s5, $v0
    lw $t0, 0x40($sp)
    sll $v0, $v0, 3
    addu $s0, $v0, $t0
    lbu $a1, 0x0($s0)
    ori $v0, $zero, 0xFF
    beq $a1, $v0, .L800E3CC0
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
.L800E3CC0:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L800E3C70
     addiu $s2, $s2, 0x4E
    addiu $v0, $s3, 0x1
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $fp
    bne $v0, $zero, .L800E3C50
     nop
    beq $fp, $zero, .L800E3DC4
     addu $s3, $zero, $zero
    lhu $t0, 0x38($sp)
    nop
    sll $v0, $t0, 16
    sra $s5, $v0, 16
.L800E3D04:
    addu $s1, $zero, $zero
    sll $v0, $s3, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $s4, $v1, $v0
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x8
    lhu $t0, 0x30($sp)
    lui $s0, 0x49
    addu $v0, $t0, $v0
    sll $s2, $v0, 16
    addu $v0, $s1, $s5
.L800E3D34:
    addu $v0, $s4, $v0
    lw $t0, 0x40($sp)
    sll $v0, $v0, 3
    addu $a0, $v0, $t0
    lbu $v1, 0x0($a0)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800E3D94
     lui $v0, 0x4E
    lbu $v0, 0x6($a0)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L800E3D90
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
.L800E3D90:
    lui $v0, 0x4E
.L800E3D94:
    addu $s0, $s0, $v0
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L800E3D34
     addu $v0, $s1, $s5
    addiu $v0, $s3, 0x1
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $fp
    bne $v0, $zero, .L800E3D04
     nop
.L800E3DC4:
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

# @routine battle 800E3E10 DrawBattleSummonsLow
# WHAT IT DOES: Draws the summon list of the member that has the turn.
# HOW: As the magic, in one column, in the Japanese release in two.
# Entry: nothing. Exit: nothing.
.section .text.DrawBattleSummonsLow, "ax", @progbits
.globl DrawBattleSummonsLow
DrawBattleSummonsLow:
    addiu $sp, $sp, -0x40
    addiu $a0, $sp, 0x10
    ori $a2, $zero, 0x3
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    ori $v0, $zero, 0x10
    sh $v0, 0x12($sp)
    lui $v0, %hi(D_800F90EA)
    addiu $v0, $v0, %lo(D_800F90EA)
    sw $ra, 0x3C($sp)
    sw $s6, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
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
    lui $v1, %hi(D_8009DB14)
    addiu $v1, $v1, %lo(D_8009DB14)
    addu $s6, $v0, $v1
    sh $a2, 0x18($sp)
    jal DrawScrollBarLow
     sh $a1, 0x14($sp)
    lb $s1, 0xF($s0)
    lhu $s0, 0x2($s0)
    jal MarkMenuPart
     ori $a0, $zero, 0x9
    sll $a1, $s1, 2
    beq $a1, $zero, .L800E3EC8
     ori $v0, $zero, 0x3
    ori $v0, $zero, 0x4
.L800E3EC8:
    addu $v1, $v0, $zero
    beq $v1, $zero, .L800E3F5C
     addu $s2, $zero, $zero
    sll $v0, $s0, 16
    sra $s5, $v0, 16
    addu $s4, $a1, $zero
    addu $s3, $v1, $zero
    sll $v0, $s2, 16
.L800E3EE8:
    sra $s0, $v0, 16
    addu $v0, $s5, $s0
    sll $v0, $v0, 3
    addu $s1, $v0, $s6
    lbu $a1, 0x0($s1)
    ori $v0, $zero, 0xFF
    beq $a1, $v0, .L800E3F44
     addiu $v0, $s2, 0x1
    ori $a0, $zero, 0x1
    jal GetKernelText
     ori $a2, $zero, 0x8
    ori $a0, $zero, 0x38
    sll $a1, $s0, 4
    addiu $a1, $a1, 0x6
    addu $a1, $s4, $a1
    lbu $a3, 0x6($s1)
    addu $a2, $v0, $zero
    andi $a3, $a3, 0x2
    sltiu $a3, $a3, 0x1
    subu $a3, $zero, $a3
    jal DrawMenuTextLow
     andi $a3, $a3, 0x7
    addiu $v0, $s2, 0x1
.L800E3F44:
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $s3
    bne $v0, $zero, .L800E3EE8
     sll $v0, $s2, 16
.L800E3F5C:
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

# @routine battle 800E3FB4 DrawBattleEnemySkillsLow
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
    lui $v0, %hi(D_800F90FC)
    addiu $v0, $v0, %lo(D_800F90FC)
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
    lui $v1, %hi(D_8009DB94)
    addiu $v1, $v1, %lo(D_8009DB94)
    addu $v0, $v0, $v1
    sh $a2, 0x18($sp)
    sw $v0, 0x20($sp)
    jal DrawScrollBarLow
     sh $a1, 0x14($sp)
    lb $v0, 0xF($s0)
    nop
    sll $a1, $v0, 2
    lh $v0, 0x2($s0)
    beq $a1, $zero, .L800E4074
     ori $s6, $zero, 0x3
    ori $s6, $zero, 0x4
.L800E4074:
    beq $s6, $zero, .L800E4120
     addu $s5, $zero, $zero
    sll $v0, $v0, 17
    sra $fp, $v0, 16
    addu $s7, $a1, $zero
.L800E4088:
    addu $s1, $zero, $zero
    sll $v0, $s5, 16
    sra $s3, $v0, 16
    sll $v0, $s3, 4
    addiu $s4, $v0, 0x6
    ori $s2, $zero, 0x18
.L800E40A0:
    sll $v0, $s3, 1
    addu $v1, $s1, $fp
    addu $v0, $v0, $v1
    lw $t0, 0x20($sp)
    sll $v0, $v0, 3
    addu $s0, $v0, $t0
    lbu $a1, 0x0($s0)
    ori $v0, $zero, 0xFF
    beq $a1, $v0, .L800E40F4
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
.L800E40F4:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x2
    bne $v0, $zero, .L800E40A0
     addiu $s2, $s2, 0x78
    addiu $v0, $s5, 0x1
    addu $s5, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $s6
    bne $v0, $zero, .L800E4088
     nop
.L800E4120:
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

# @routine battle 800E4180 DrawBattleCoinWindowLow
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
    ori $a0, $zero, 0x20
    ori $a1, $zero, 0x13
    lui $a2, %hi(coinThrownText)
    addiu $a2, $a2, %lo(coinThrownText)
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    ori $a0, $zero, 0x20
    ori $a1, $zero, 0x1F
    lui $a2, %hi(coinLeftText)
    addiu $a2, $a2, %lo(coinLeftText)
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    ori $a0, $zero, 0x20
    ori $a1, $zero, 0x2B
    lui $a2, %hi(coinOwnedText)
    addiu $a2, $a2, %lo(coinOwnedText)
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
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

# @routine battle 800E4394 DrawTargetInfoWindowLow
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
.L800E43E0:
    sra $a1, $v0, 16
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800E445C
     addiu $v0, $s3, 0x1
    sll $a1, $a1, 4
    ori $a3, $zero, 0x2
    sll $v0, $v1, 2
    addu $v0, $v0, $s0
    lui $at, %hi(D_801636C4)
    addiu $at, $at, %lo(D_801636C4)
    addu $at, $at, $a1
    lhu $a0, 0x0($at)
    addiu $a1, $a1, 0x8
    lw $v1, 0x0($v0)
    xori $a0, $a0, 0x1
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_8009C748)
    addiu $v1, $v1, %lo(D_8009C748)
    andi $a0, $a0, 0x1
    beq $a0, $zero, .L800E4450
     addu $a2, $v0, $v1
    ori $a3, $zero, 0x7
.L800E4450:
    jal DrawMenuTextLow
     ori $a0, $zero, 0x8
    addiu $v0, $s3, 0x1
.L800E445C:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L800E43E0
     sll $v0, $s3, 16
    addu $s3, $zero, $zero
    ori $s4, $zero, 0x1
    ori $s7, $zero, 0x2
    ori $fp, $zero, 0x7
    sll $v0, $s3, 16
.L800E4488:
    sra $a2, $v0, 16
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $a2
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800E4958
     addiu $v0, $s3, 0x1
    sllv $v0, $s4, $a2
    lui $v1, %hi(D_8016375A)
    lhu $v1, %lo(D_8016375A)($v1)
    lui $a0, %hi(targetInfoKind)
    lh $a0, %lo(targetInfoKind)($a0)
    and $v1, $v1, $v0
    beq $a0, $s4, .L800E468C
     addu $s5, $v1, $zero
    slti $v0, $a0, 0x2
    beq $v0, $zero, .L800E44E4
     nop
    beq $a0, $zero, .L800E44F4
     addiu $v0, $s3, 0x1
    j .L800E4958
     nop
.L800E44E4:
    beq $a0, $s7, .L800E4838
     lui $a0, 0xFF9C
    j .L800E4958
     addiu $v0, $s3, 0x1
.L800E44F4:
    beq $v1, $zero, .L800E4558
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
    bgez $a0, .L800E4530
     sra $a2, $v0, 8
    addiu $a0, $a0, 0x3
.L800E4530:
    sra $v0, $a0, 2
    slt $v0, $v0, $a2
    beq $v0, $zero, .L800E4548
     ori $v0, $zero, 0x6
    j .L800E454C
     sw $fp, 0x10($sp)
.L800E4548:
    sw $v0, 0x10($sp)
.L800E454C:
    ori $a0, $zero, 0x7B
    j .L800E4584
     ori $a3, $zero, 0x4
.L800E4558:
    ori $a0, $zero, 0x7B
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
.L800E4584:
    jal DrawNumberLow
     sll $s1, $s3, 16
    ori $a0, $zero, 0x97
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
    beq $s5, $zero, .L800E45E8
     addu $a1, $s2, $zero
    j .L800E45EC
     sw $fp, 0x10($sp)
.L800E45E8:
    sw $s7, 0x10($sp)
.L800E45EC:
    ori $a0, $zero, 0x9B
    jal DrawNumberLow
     ori $a3, $zero, 0x4
    ori $v0, $zero, 0x7B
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
    j .L800E4820
     ori $v0, $zero, 0xFF
.L800E468C:
    beq $v1, $zero, .L800E46F0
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
    bgez $a0, .L800E46C8
     sra $a2, $v0, 8
    addiu $a0, $a0, 0x3
.L800E46C8:
    sra $v0, $a0, 2
    slt $v0, $v0, $a2
    beq $v0, $zero, .L800E46E0
     ori $v0, $zero, 0x6
    j .L800E46E4
     sw $fp, 0x10($sp)
.L800E46E0:
    sw $v0, 0x10($sp)
.L800E46E4:
    ori $a0, $zero, 0x7B
    j .L800E471C
     ori $a3, $zero, 0x4
.L800E46F0:
    ori $a0, $zero, 0x7B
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
.L800E471C:
    jal DrawNumberLow
     sll $s1, $s3, 16
    ori $a0, $zero, 0x97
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
    beq $s5, $zero, .L800E4780
     addu $a1, $s2, $zero
    j .L800E4784
     sw $fp, 0x10($sp)
.L800E4780:
    sw $s7, 0x10($sp)
.L800E4784:
    ori $a0, $zero, 0x9B
    jal DrawNumberLow
     ori $a3, $zero, 0x4
    ori $v0, $zero, 0x7B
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
.L800E4820:
    sb $zero, 0x30($sp)
    sb $v0, 0x32($sp)
    jal DrawGaugeLow
     sh $v1, 0x2C($sp)
    j .L800E4958
     addiu $v0, $s3, 0x1
.L800E4838:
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
    beq $v0, $zero, .L800E488C
     sw $v1, 0x0($a2)
    lui $t0, %hi(shownStatusNumbers)
    addiu $t0, $t0, %lo(shownStatusNumbers)
    addu $v0, $a1, $t0
    lw $v0, 0x0($v0)
    nop
    sllv $v0, $s4, $v0
    and $v0, $v1, $v0
    bne $v0, $zero, .L800E48F4
     sll $v0, $s3, 16
.L800E488C:
    beq $v1, $zero, .L800E4958
     addiu $v0, $s3, 0x1
    lui $t0, %hi(shownStatusNumbers)
    addiu $t0, $t0, %lo(shownStatusNumbers)
    addu $a1, $a1, $t0
    lui $a3, 0x4BDA
    ori $a3, $a3, 0x12F7
.L800E48A8:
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
    beq $v0, $zero, .L800E48A8
     sll $v0, $s3, 16
.L800E48F4:
    sra $a1, $v0, 16
    sll $v1, $a1, 2
    lui $t0, %hi(memberStatusShown)
    addiu $t0, $t0, %lo(memberStatusShown)
    addu $v0, $v1, $t0
    lw $v0, 0x0($v0)
    nop
    beq $v0, $zero, .L800E4958
     addiu $v0, $s3, 0x1
    ori $a0, $zero, 0x66
    sll $a1, $a1, 4
    ori $a1, $a1, 0x8
    lui $t0, %hi(shownStatusNumbers)
    addiu $t0, $t0, %lo(shownStatusNumbers)
    addu $v0, $v1, $t0
    lw $v0, 0x0($v0)
    ori $a3, $zero, 0x3
    sll $a2, $v0, 2
    addu $a2, $a2, $v0
    sll $a2, $a2, 1
    lui $v0, %hi(battleStatusNames)
    addiu $v0, $v0, %lo(battleStatusNames)
    jal DrawMenuTextLow
     addu $a2, $a2, $v0
    addiu $v0, $s3, 0x1
.L800E4958:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L800E4488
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
    beq $v1, $s0, .L800E49F4
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800E49CC
     nop
    beq $v1, $zero, .L800E49E0
     ori $a0, $zero, 0x7F
    j .L800E4A30
     nop
.L800E49CC:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800E4A0C
     ori $a0, $zero, 0x62
    j .L800E4A30
     nop
.L800E49E0:
    ori $a1, $zero, 0x3
    ori $a2, $zero, 0x50
    addu $a3, $zero, $zero
    j .L800E4A1C
     ori $v0, $zero, 0x10
.L800E49F4:
    ori $a0, $zero, 0x7F
    ori $a1, $zero, 0x3
    ori $a2, $zero, 0x60
    addu $a3, $zero, $zero
    j .L800E4A1C
     ori $v0, $zero, 0x10
.L800E4A0C:
    ori $a1, $zero, 0x3
    ori $a2, $zero, 0x80
    ori $a3, $zero, 0x18
    ori $v0, $zero, 0x20
.L800E4A1C:
    sw $v0, 0x10($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
.L800E4A30:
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

# @routine battle 800E4A64 DrawManipulateCommandsLow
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
    lui $s0, %hi(D_800F92F1)
    lb $s0, %lo(D_800F92F1)($s0)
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
    lui $s5, %hi(D_800F92E2)
    addiu $s5, $s5, %lo(D_800F92E2)
    sll $a1, $s0, 2
    beq $a1, $zero, .L800E4ACC
     ori $v0, $zero, 0x3
    ori $v0, $zero, 0x4
.L800E4ACC:
    beq $v0, $zero, .L800E4B44
     addu $s1, $zero, $zero
    addu $s3, $a1, $zero
    addu $s2, $v0, $zero
.L800E4ADC:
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
    bne $v0, $zero, .L800E4ADC
     nop
.L800E4B44:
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
