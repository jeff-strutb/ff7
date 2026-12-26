# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800E256C DrawBattleStatusWindowLow
# WHAT IT DOES: Draws the window with name, barriers, HP, MP, limit and time gauge of the party.
# HOW: The titles always, the members only while none of the lists is open that lie over them, or while square
#      is held. The name blinks for the member that has the turn, and its letters run through the colours at 7777 HP.
#      What is left of the two barriers, HP and the most HP are left out when the command window lies over them.
#      In the Japanese release a member's statuses are named in the place of the most HP, one after the other.
# Entry: nothing. Exit: nothing.
.section .text.DrawBattleStatusWindowLow, "ax", @progbits
.globl DrawBattleStatusWindowLow
DrawBattleStatusWindowLow:
    lui $v0, %hi(battleTimeStopped)
    lhu $v0, %lo(battleTimeStopped)($v0)
    addiu $sp, $sp, -0x50
    sw $s6, 0x40($sp)
    lui $s6, %hi(memberBattleRecords)
    addiu $s6, $s6, %lo(memberBattleRecords)
    sw $ra, 0x4C($sp)
    sw $fp, 0x48($sp)
    sw $s7, 0x44($sp)
    sw $s5, 0x3C($sp)
    sw $s4, 0x38($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    beq $v0, $zero, .L800E25C0
     sw $s0, 0x28($sp)
    ori $a0, $zero, 0x117
    ori $a1, $zero, 0x3
    ori $a2, $zero, 0x60
    j .L800E25D0
     ori $a3, $zero, 0x8
.L800E25C0:
    ori $a0, $zero, 0x117
    ori $a1, $zero, 0x3
    ori $a2, $zero, 0x70
    addu $a3, $zero, $zero
.L800E25D0:
    ori $v0, $zero, 0x18
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x5
    sw $v0, 0x14($sp)
    ori $v0, $zero, 0x1
    sw $v0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    ori $a0, $zero, 0xE
    ori $a1, $zero, 0x3
    ori $a2, $zero, 0x80
    ori $a3, $zero, 0x10
    ori $v0, $zero, 0x1A
    ori $s2, $zero, 0x5
    ori $s0, $zero, 0x1
    sw $v0, 0x10($sp)
    sw $s2, 0x14($sp)
    sw $s0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    ori $a0, $zero, 0x90
    ori $a1, $zero, 0x3
    ori $a2, $zero, 0x50
    addu $a3, $zero, $zero
    ori $s1, $zero, 0x10
    sw $s1, 0x10($sp)
    sw $s2, 0x14($sp)
    sw $s0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    ori $a0, $zero, 0xD2
    ori $a1, $zero, 0x3
    ori $a2, $zero, 0x60
    addu $a3, $zero, $zero
    sw $s1, 0x10($sp)
    sw $s2, 0x14($sp)
    sw $s0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    ori $a0, $zero, 0xF0
    ori $a1, $zero, 0x3
    ori $a2, $zero, 0x38
    addu $a3, $zero, $zero
    ori $v0, $zero, 0x18
    sw $v0, 0x10($sp)
    sw $s2, 0x14($sp)
    sw $s0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    ori $a0, $zero, 0x5D
    ori $a1, $zero, 0x3
    ori $a2, $zero, 0x38
    ori $a3, $zero, 0x8
    ori $v0, $zero, 0x26
    sw $v0, 0x10($sp)
    sw $s2, 0x14($sp)
    sw $s0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    jal GetBattleWindowState
     ori $a0, $zero, 0x5
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    ori $s0, $zero, 0x2
    beq $v0, $s0, .L800E2750
     nop
    jal GetBattleWindowState
     ori $a0, $zero, 0x6
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $s0, .L800E2750
     nop
    jal GetBattleWindowState
     ori $a0, $zero, 0x4
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $s0, .L800E2750
     nop
    jal GetBattleWindowState
     ori $a0, $zero, 0x7
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $s0, .L800E2750
     nop
    jal GetBattleWindowState
     ori $a0, $zero, 0x1B
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $s0, .L800E2750
     nop
    jal GetBattleWindowState
     ori $a0, $zero, 0x1A
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $s0, .L800E2768
     nop
.L800E2750:
    lui $v0, %hi(heldButtons)
    lhu $v0, %lo(heldButtons)($v0)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L800E314C
     nop
.L800E2768:
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x5F
    jal DrawModeAdd
     addu $a3, $zero, $zero
    addu $s4, $zero, $zero
    ori $s7, $zero, 0x1
    lui $fp, %hi(characterRecordNumbers)
    addiu $fp, $fp, %lo(characterRecordNumbers)
    sll $v0, $s4, 16
.L800E2790:
    sra $a1, $v0, 16
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800E3134
     addiu $v0, $s4, 0x1
    lui $a0, 0xFF9C
    ori $a0, $a0, 0xC7FC
    sll $a1, $a1, 2
    lui $t2, %hi(memberStatusShown)
    addiu $t2, $t2, %lo(memberStatusShown)
    addu $a2, $a1, $t2
    lw $v1, 0x0($a2)
    lui $v0, %hi(battleMenuFrame)
    lw $v0, %lo(battleMenuFrame)($v0)
    and $v1, $v1, $a0
    andi $v0, $v0, 0xF
    beq $v0, $zero, .L800E2808
     sw $v1, 0x0($a2)
    lui $t2, %hi(shownStatusNumbers)
    addiu $t2, $t2, %lo(shownStatusNumbers)
    addu $v0, $a1, $t2
    lw $v0, 0x0($v0)
    nop
    sllv $v0, $s7, $v0
    and $v0, $v1, $v0
    bne $v0, $zero, .L800E2870
     sll $v0, $s4, 16
.L800E2808:
    beq $v1, $zero, .L800E286C
     lui $a3, 0x4BDA
    lui $t2, %hi(shownStatusNumbers)
    addiu $t2, $t2, %lo(shownStatusNumbers)
    addu $a1, $a1, $t2
    ori $a3, $a3, 0x12F7
.L800E2820:
    lw $a0, 0x0($a1)
    nop
    addiu $a0, $a0, 0x1
    mult $a0, $a3
    sra $v0, $a0, 31
    mfhi $t2
    sra $v1, $t2, 3
    subu $v1, $v1, $v0
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    subu $a0, $a0, $v0
    sw $a0, 0x0($a1)
    lw $v0, 0x0($a2)
    sllv $a0, $s7, $a0
    and $v0, $v0, $a0
    beq $v0, $zero, .L800E2820
     nop
.L800E286C:
    sll $v0, $s4, 16
.L800E2870:
    sra $s1, $v0, 16
    sll $s3, $s1, 4
    lui $at, %hi(D_80163AC0)
    addiu $at, $at, %lo(D_80163AC0)
    addu $at, $at, $s3
    lhu $v0, 0x0($at)
    addu $a0, $s1, $zero
    xori $v0, $v0, 0x1
    jal DrawMemberGaugesLow
     andi $s5, $v0, 0x1
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x5F
    jal DrawModeAdd
     addu $a3, $zero, $zero
    jal MarkMenuPart
     ori $a0, $zero, 0x8
    addu $v0, $s3, $s1
    sll $v0, $v0, 6
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    ori $v0, $zero, 0x1E61
    bne $v1, $v0, .L800E29CC
     ori $a0, $zero, 0xE
    addu $s0, $zero, $zero
    addu $s2, $s1, $zero
    addu $s1, $s3, $zero
.L800E28E4:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s2
    lbu $v0, 0x0($at)
    nop
    sll $v0, $v0, 2
    addu $v0, $v0, $fp
    lw $v1, 0x0($v0)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    sll $v1, $s0, 16
    sra $t0, $v1, 16
    lui $v1, %hi(D_8009BD98)
    addiu $v1, $v1, %lo(D_8009BD98)
    addu $v0, $v0, $v1
    addu $v0, $v0, $t0
    lbu $a3, 0x0($v0)
    ori $v0, $zero, 0xFF
    beq $a3, $v0, .L800E2978
     addu $a1, $zero, $zero
    lui $a2, %hi(battleMenuFrame)
    lw $a2, %lo(battleMenuFrame)($a2)
    addiu $a1, $s1, 0x8
    sra $a2, $a2, 3
    subu $a2, $a2, $t0
    jal DrawMenuLetterLow
     andi $a2, $a2, 0x7
    addu $a0, $v0, $zero
    addiu $v0, $s0, 0x1
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x6
    bne $v0, $zero, .L800E28E4
     addu $a1, $zero, $zero
.L800E2978:
    ori $a2, $zero, 0x1
    lui $s0, %hi(next_packet)
    addiu $s0, $s0, %lo(next_packet)
    ori $a3, $zero, 0x3E
    lw $a0, 0x0($s0)
    ori $v0, $zero, 0xFF
    sh $v0, 0x24($sp)
    sh $v0, 0x26($sp)
    addiu $v0, $sp, 0x20
    sh $zero, 0x20($sp)
    sh $zero, 0x22($sp)
    jal SetDrawMode
     sw $v0, 0x10($sp)
    lw $a1, 0x0($s0)
    lui $a0, %hi(menu_draw_list)
    lw $a0, %lo(menu_draw_list)($a0)
    addiu $v0, $a1, 0xC
    jal AddPrim
     sw $v0, 0x0($s0)
    j .L800E2AD0
     sll $v0, $s4, 16
.L800E29CC:
    jal GetBattleWindowState
     ori $a0, $zero, 0x1
    sll $v0, $v0, 16
    sra $s2, $v0, 16
    ori $v0, $zero, 0x2
    bne $s2, $v0, .L800E2A70
     sll $v1, $s4, 16
    lui $s0, %hi(commandMember)
    lbu $s0, %lo(commandMember)($s0)
    nop
    bne $s0, $s1, .L800E2A74
     sra $v1, $v1, 16
    jal GetBattleWindowState
     ori $a0, $zero, 0x18
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $s2, .L800E2A6C
     ori $a0, $zero, 0xE
    ori $a1, $s3, 0x8
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    lui $a3, %hi(battleMenuFrame)
    lw $a3, %lo(battleMenuFrame)($a3)
    sll $v0, $v0, 2
    addu $v0, $v0, $fp
    sra $a3, $a3, 3
    andi $a3, $a3, 0x1
    sltiu $a3, $a3, 0x1
    subu $a3, $zero, $a3
    lw $v0, 0x0($v0)
    andi $a3, $a3, 0x7
    sll $a2, $v0, 5
    addu $a2, $a2, $v0
    sll $a2, $a2, 2
    lui $v0, %hi(D_8009BD98)
    addiu $v0, $v0, %lo(D_8009BD98)
    j .L800E2AC4
     addu $a2, $a2, $v0
.L800E2A6C:
    sll $v1, $s4, 16
.L800E2A70:
    sra $v1, $v1, 16
.L800E2A74:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    sll $v1, $v1, 4
    addiu $a1, $v1, 0x8
    sll $v0, $v0, 2
    addu $v0, $v0, $fp
    lw $a0, 0x0($v0)
    lui $v1, %hi(D_8009BD98)
    addiu $v1, $v1, %lo(D_8009BD98)
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $a2, $v0, $v1
    addu $v0, $s5, $zero
    beq $v0, $zero, .L800E2AC0
     ori $a3, $zero, 0x2
    ori $a3, $zero, 0x7
.L800E2AC0:
    ori $a0, $zero, 0xE
.L800E2AC4:
    jal DrawMenuTextLow
     nop
    sll $v0, $s4, 16
.L800E2AD0:
    sra $s0, $v0, 16
    sll $s1, $s0, 4
    addu $v0, $s1, $s0
    sll $v0, $v0, 6
    addu $s2, $v0, $s6
    lhu $a2, 0x18($s2)
    ori $v0, $zero, 0xFFFF
    bne $a2, $v0, .L800E2BA4
     ori $a0, $zero, 0x118
    jal GetBattleWindowState
     ori $a0, $zero, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800E2B60
     nop
    lui $v0, %hi(commandMember)
    lbu $v0, %lo(commandMember)($v0)
    nop
    bne $v0, $s0, .L800E2B64
     ori $a0, $zero, 0x118
    ori $a1, $s1, 0xA
    lhu $a2, 0x18($s2)
    lui $v1, %hi(timePulse)
    lhu $v1, %lo(timePulse)($v1)
    ori $a3, $zero, 0x6
    sw $zero, 0x18($sp)
    srl $a2, $a2, 11
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    srl $v1, $v1, 31
    sw $v0, 0x10($sp)
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    j .L800E2BC8
     sw $v0, 0x14($sp)
.L800E2B60:
    ori $a0, $zero, 0x118
.L800E2B64:
    sll $v1, $s4, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 4
    ori $a1, $v0, 0xA
    ori $a3, $zero, 0x6
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    addu $v0, $v0, $s6
    lhu $a2, 0x18($v0)
    ori $v0, $zero, 0x80
    sw $v0, 0x10($sp)
    sw $v0, 0x14($sp)
    ori $v0, $zero, 0x20
    sw $v0, 0x18($sp)
    j .L800E2BC8
     srl $a2, $a2, 11
.L800E2BA4:
    ori $a1, $s1, 0xA
    srl $a2, $a2, 11
    ori $a3, $zero, 0x6
    ori $v0, $zero, 0x10
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x80
    sw $v0, 0x14($sp)
    ori $v0, $zero, 0x40
    sw $v0, 0x18($sp)
.L800E2BC8:
    jal DrawShadedBarLow
     nop
    ori $a0, $zero, 0x115
    sll $v0, $s4, 16
    sra $s0, $v0, 16
    sll $a1, $s0, 4
    addiu $a1, $a1, 0x9
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    ori $a2, $zero, 0x10
    addu $a3, $zero, $zero
    ori $v0, $zero, 0x28
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0xA
    sw $v0, 0x14($sp)
    sw $s7, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    lui $v0, %hi(D_80163B5E)
    lhu $v0, %lo(D_80163B5E)($v0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800E2CB0
     sll $v0, $s0, 2
    lui $v0, %hi(battleMenuFrame)
    lw $v0, %lo(battleMenuFrame)($v0)
    nop
    sra $v0, $v0, 1
    andi $v0, $v0, 0x7
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    lui $v0, %hi(battleMenuFrame)
    lw $v0, %lo(battleMenuFrame)($v0)
    lui $at, %hi(limitBarColours)
    addiu $at, $at, %lo(limitBarColours)
    addu $at, $at, $v1
    lbu $t1, 0x0($at)
    lui $v1, %hi(battleMenuFrame)
    lw $v1, %lo(battleMenuFrame)($v1)
    sra $v0, $v0, 1
    andi $v0, $v0, 0x7
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sra $v1, $v1, 1
    andi $v1, $v1, 0x7
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $at, %hi(D_800F3895)
    addiu $at, $at, %lo(D_800F3895)
    addu $at, $at, $a0
    lbu $t0, 0x0($at)
    lui $at, %hi(D_800F3896)
    addiu $at, $at, %lo(D_800F3896)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    j .L800E2D24
     ori $a0, $zero, 0xF1
.L800E2CB0:
    lui $t2, %hi(memberStatusShown)
    addiu $t2, $t2, %lo(memberStatusShown)
    addu $v0, $v0, $t2
    lw $v1, 0x0($v0)
    nop
    andi $v0, $v1, 0x10
    beq $v0, $zero, .L800E2CF0
     andi $v0, $v1, 0x20
    lui $t1, %hi(limitBarColours)
    lbu $t1, %lo(limitBarColours)($t1)
    lui $t0, %hi(D_800F3895)
    lbu $t0, %lo(D_800F3895)($t0)
    lui $v1, %hi(D_800F3896)
    lbu $v1, %lo(D_800F3896)($v1)
    j .L800E2D24
     ori $a0, $zero, 0xF1
.L800E2CF0:
    beq $v0, $zero, .L800E2D18
     ori $t1, $zero, 0x80
    lui $t1, %hi(D_800F389A)
    lbu $t1, %lo(D_800F389A)($t1)
    lui $t0, %hi(D_800F389B)
    lbu $t0, %lo(D_800F389B)($t0)
    lui $v1, %hi(D_800F389C)
    lbu $v1, %lo(D_800F389C)($v1)
    j .L800E2D24
     ori $a0, $zero, 0xF1
.L800E2D18:
    ori $t0, $zero, 0x20
    ori $v1, $zero, 0x50
    ori $a0, $zero, 0xF1
.L800E2D24:
    sll $v0, $s4, 16
    sra $v0, $v0, 16
    sll $s1, $v0, 4
    ori $a1, $s1, 0xA
    addu $v0, $s1, $v0
    sll $v0, $v0, 6
    addu $s2, $v0, $s6
    lhu $a2, 0x1A($s2)
    ori $a3, $zero, 0x6
    sw $t1, 0x10($sp)
    sw $t0, 0x14($sp)
    sw $v1, 0x18($sp)
    jal DrawShadedBarLow
     srl $a2, $a2, 11
    ori $a0, $zero, 0xEE
    addiu $s0, $s1, 0x9
    sll $a1, $s0, 16
    sra $a1, $a1, 16
    ori $a2, $zero, 0x10
    addu $a3, $zero, $zero
    ori $v0, $zero, 0x28
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0xA
    sw $v0, 0x14($sp)
    sw $s7, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    jal GetBattleWindowState
     ori $a0, $zero, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800E2DC4
     nop
    lui $v0, %hi(heldButtons)
    lhu $v0, %lo(heldButtons)($v0)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L800E2E48
     nop
.L800E2DC4:
    ori $a0, $zero, 0x62
    addu $a1, $s0, $zero
    ori $a3, $zero, 0x4
    lhu $a2, 0x1C($s2)
    ori $s0, $zero, 0x80
    sw $s0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    jal DrawShadedBarLow
     srl $a2, $a2, 3
    ori $a0, $zero, 0x62
    ori $a1, $s1, 0xE
    ori $a3, $zero, 0x4
    lhu $a2, 0x1E($s2)
    ori $v0, $zero, 0x40
    sw $s0, 0x10($sp)
    sw $v0, 0x14($sp)
    sw $zero, 0x18($sp)
    jal DrawShadedBarLow
     srl $a2, $a2, 3
    ori $a0, $zero, 0x5F
    addiu $a1, $s1, 0x8
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    ori $a2, $zero, 0xA0
    ori $a3, $zero, 0x10
    ori $v0, $zero, 0x26
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0xC
    sw $v0, 0x14($sp)
    sw $s7, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
.L800E2E48:
    lui $v0, %hi(commandMember)
    lbu $v0, %lo(commandMember)($v0)
    nop
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    addu $v1, $v1, $s6
    lbu $v0, 0x21($v1)
    nop
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L800E2EAC
     addu $v0, $s5, $zero
    jal GetBattleWindowState
     ori $a0, $zero, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800E2EAC
     addu $v0, $s5, $zero
    lui $v0, %hi(heldButtons)
    lhu $v0, %lo(heldButtons)($v0)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L800E2F90
     addu $v0, $s5, $zero
.L800E2EAC:
    beq $v0, $zero, .L800E2F14
     sll $v1, $s4, 16
    sra $v1, $v1, 16
    sll $a0, $v1, 4
    addu $v0, $a0, $v1
    sll $v0, $v0, 6
    addu $v0, $v0, $s6
    sll $v1, $v1, 2
    lh $a3, 0x12($v0)
    lui $at, %hi(displayedHp)
    addiu $at, $at, %lo(displayedHp)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    addiu $a1, $a0, 0x8
    bgez $a3, .L800E2EF0
     sra $a2, $v0, 8
    addiu $a3, $a3, 0x3
.L800E2EF0:
    sra $v0, $a3, 2
    slt $v0, $v0, $a2
    bne $v0, $zero, .L800E2F04
     ori $v0, $zero, 0x7
    ori $v0, $zero, 0x6
.L800E2F04:
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x90
    j .L800E2F4C
     ori $a3, $zero, 0x4
.L800E2F14:
    ori $a0, $zero, 0x90
    sll $v0, $s4, 16
    sra $v0, $v0, 16
    sll $a1, $v0, 4
    ori $a1, $a1, 0x8
    ori $a3, $zero, 0x4
    sll $v0, $v0, 2
    lui $at, %hi(displayedHp)
    addiu $at, $at, %lo(displayedHp)
    addu $at, $at, $v0
    lw $a2, 0x0($at)
    ori $v0, $zero, 0x2
    sw $v0, 0x10($sp)
    sra $a2, $a2, 8
.L800E2F4C:
    jal DrawNumberLow
     nop
    ori $a0, $zero, 0xAC
    sll $a1, $s4, 16
    sra $a1, $a1, 12
    addiu $a1, $a1, 0x8
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    ori $a2, $zero, 0xD8
    addu $a3, $zero, $zero
    ori $v0, $zero, 0x4
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x8
    sw $v0, 0x14($sp)
    sw $s7, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
.L800E2F90:
    lui $v0, %hi(commandMember)
    lbu $v0, %lo(commandMember)($v0)
    nop
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    addu $v1, $v1, $s6
    lbu $v0, 0x21($v1)
    nop
    sltiu $v0, $v0, 0x3
    bne $v0, $zero, .L800E2FF4
     sll $v0, $s4, 16
    jal GetBattleWindowState
     ori $a0, $zero, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800E2FF4
     sll $v0, $s4, 16
    lui $v0, %hi(heldButtons)
    lhu $v0, %lo(heldButtons)($v0)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L800E3070
     sll $v0, $s4, 16
.L800E2FF4:
    sra $a0, $v0, 16
    sll $v1, $a0, 2
    lui $t2, %hi(memberStatusShown)
    addiu $t2, $t2, %lo(memberStatusShown)
    addu $v0, $v1, $t2
    lw $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L800E3054
     sll $v0, $a0, 4
    addiu $a1, $v0, 0x8
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    addu $v0, $v0, $s6
    lh $a2, 0x12($v0)
    addu $v0, $s5, $zero
    bne $v0, $zero, .L800E303C
     ori $v0, $zero, 0x7
    ori $v0, $zero, 0x2
.L800E303C:
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0xB0
    jal DrawNumberLow
     ori $a3, $zero, 0x4
    j .L800E3074
     addu $v0, $s5, $zero
.L800E3054:
    lui $t2, %hi(shownStatusNumbers)
    addiu $t2, $t2, %lo(shownStatusNumbers)
    addu $v0, $v1, $t2
    lw $a1, 0x0($v0)
    sll $a0, $a0, 4
    jal DrawStatusName
     ori $a0, $a0, 0x8
.L800E3070:
    addu $v0, $s5, $zero
.L800E3074:
    beq $v0, $zero, .L800E30DC
     sll $v1, $s4, 16
    sra $v1, $v1, 16
    sll $a0, $v1, 4
    addu $v0, $a0, $v1
    sll $v0, $v0, 6
    addu $v0, $v0, $s6
    sll $v1, $v1, 2
    lh $a3, 0x16($v0)
    lui $at, %hi(displayedMp)
    addiu $at, $at, %lo(displayedMp)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    addiu $a1, $a0, 0x8
    bgez $a3, .L800E30B8
     sra $a2, $v0, 8
    addiu $a3, $a3, 0x3
.L800E30B8:
    sra $v0, $a3, 2
    slt $v0, $v0, $a2
    bne $v0, $zero, .L800E30CC
     ori $v0, $zero, 0x7
    ori $v0, $zero, 0x6
.L800E30CC:
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0xD0
    j .L800E3114
     ori $a3, $zero, 0x4
.L800E30DC:
    ori $a0, $zero, 0xD0
    sll $v0, $s4, 16
    sra $v0, $v0, 16
    sll $a1, $v0, 4
    ori $a1, $a1, 0x8
    ori $a3, $zero, 0x4
    sll $v0, $v0, 2
    lui $at, %hi(displayedMp)
    addiu $at, $at, %lo(displayedMp)
    addu $at, $at, $v0
    lw $a2, 0x0($at)
    ori $v0, $zero, 0x2
    sw $v0, 0x10($sp)
    sra $a2, $a2, 8
.L800E3114:
    jal DrawNumberLow
     nop
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3F
    jal DrawModeAdd
     addu $a3, $zero, $zero
    addiu $v0, $s4, 0x1
.L800E3134:
    addu $s4, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L800E2790
     sll $v0, $s4, 16
.L800E314C:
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
