# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800E0D50 GrowBattleWindow
# WHAT IT DOES: Lets a window that opens grow by one step.
# HOW: Adds a fifth of its size each step, for the party's window a 45th of the width and one line. When it is
#      larger than its full size both ways, the window runs. The opening stays in the middle.
# Entry: the window's number. Exit: nothing.
.section .text.GrowBattleWindow, "ax", @progbits
.globl GrowBattleWindow
GrowBattleWindow:
    addu $t0, $a0, $zero
    sll $a0, $a0, 16
    sra $v0, $a0, 16
    bne $v0, $zero, .L800E0DC4
     addiu $sp, $sp, -0x10
    lui $v0, 0xB60B
    lui $a0, %hi(D_800F23E0)
    lhu $a0, %lo(D_800F23E0)($a0)
    ori $v0, $v0, 0x60B7
    sll $a0, $a0, 16
    sra $v1, $a0, 16
    mult $v1, $v0
    lui $v0, %hi(D_800F23EA)
    lhu $v0, %lo(D_800F23EA)($v0)
    sra $a0, $a0, 31
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_800F23EA)
    sh $v0, %lo(D_800F23EA)($at)
    lui $v0, %hi(D_800F23E8)
    lhu $v0, %lo(D_800F23E8)($v0)
    mfhi $t1
    addu $v1, $t1, $v1
    sra $v1, $v1, 5
    subu $v1, $v1, $a0
    addu $v0, $v0, $v1
    lui $at, %hi(D_800F23E8)
    sh $v0, %lo(D_800F23E8)($at)
    j .L800E0E84
     sll $v0, $t0, 16
.L800E0DC4:
    lui $v1, 0x6666
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    lui $at, %hi(D_800F23E0)
    addiu $at, $at, %lo(D_800F23E0)
    addu $at, $at, $a0
    lhu $a1, 0x0($at)
    ori $v1, $v1, 0x6667
    sll $a1, $a1, 16
    sra $v0, $a1, 16
    mult $v0, $v1
    lui $at, %hi(D_800F23E2)
    addiu $at, $at, %lo(D_800F23E2)
    addu $at, $at, $a0
    lhu $a2, 0x0($at)
    mfhi $t2
    sll $a2, $a2, 16
    sra $v0, $a2, 16
    mult $v0, $v1
    sra $a1, $a1, 31
    sra $a2, $a2, 31
    sra $v1, $t2, 1
    lui $at, %hi(D_800F23E8)
    addiu $at, $at, %lo(D_800F23E8)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    subu $v1, $v1, $a1
    addu $v0, $v0, $v1
    lui $at, %hi(D_800F23E8)
    addiu $at, $at, %lo(D_800F23E8)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(D_800F23EA)
    addiu $at, $at, %lo(D_800F23EA)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    mfhi $a3
    sra $v1, $a3, 1
    subu $v1, $v1, $a2
    addu $v0, $v0, $v1
    lui $at, %hi(D_800F23EA)
    addiu $at, $at, %lo(D_800F23EA)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    sll $v0, $t0, 16
.L800E0E84:
    sra $a1, $v0, 16
    sll $v0, $a1, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $a0, $v0, 3
    lui $at, %hi(D_800F23E8)
    addiu $at, $at, %lo(D_800F23E8)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    lui $at, %hi(D_800F23E0)
    addiu $at, $at, %lo(D_800F23E0)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800E0F4C
     sll $v1, $t0, 16
    lui $at, %hi(D_800F23EA)
    addiu $at, $at, %lo(D_800F23EA)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    lui $at, %hi(D_800F23E2)
    addiu $at, $at, %lo(D_800F23E2)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800E0F0C
     ori $v0, $zero, 0x2
    lui $at, %hi(battleWindowStates)
    addiu $at, $at, %lo(battleWindowStates)
    addu $at, $at, $a1
    sb $v0, 0x0($at)
.L800E0F0C:
    lui $at, %hi(D_800F23E0)
    addiu $at, $at, %lo(D_800F23E0)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    lui $at, %hi(D_800F23E8)
    addiu $at, $at, %lo(D_800F23E8)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    addu $a1, $v0, $zero
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800E0F4C
     sll $v1, $t0, 16
    lui $at, %hi(D_800F23E8)
    addiu $at, $at, %lo(D_800F23E8)
    addu $at, $at, $a0
    sh $a1, 0x0($at)
.L800E0F4C:
    sra $v1, $v1, 16
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $a1, $v0, 3
    lui $at, %hi(D_800F23E2)
    addiu $at, $at, %lo(D_800F23E2)
    addu $at, $at, $a1
    lh $v0, 0x0($at)
    lui $at, %hi(D_800F23EA)
    addiu $at, $at, %lo(D_800F23EA)
    addu $at, $at, $a1
    lh $v1, 0x0($at)
    addu $a0, $v0, $zero
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800E0FA4
     nop
    lui $at, %hi(D_800F23EA)
    addiu $at, $at, %lo(D_800F23EA)
    addu $at, $at, $a1
    sh $a0, 0x0($at)
.L800E0FA4:
    lui $at, %hi(D_800F23E0)
    addiu $at, $at, %lo(D_800F23E0)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    nop
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    srl $v0, $v0, 31
    addu $a0, $a0, $v0
    lui $at, %hi(D_800F23E8)
    addiu $at, $at, %lo(D_800F23E8)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    sra $a0, $a0, 1
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    subu $a0, $a0, $v1
    lui $at, %hi(D_800F23E2)
    addiu $at, $at, %lo(D_800F23E2)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_800F23EA)
    addiu $at, $at, %lo(D_800F23EA)
    addu $at, $at, $a1
    lhu $v1, 0x0($at)
    lui $at, %hi(D_800F23E4)
    addiu $at, $at, %lo(D_800F23E4)
    addu $at, $at, $a1
    sh $a0, 0x0($at)
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    srl $v0, $v0, 31
    addu $a0, $a0, $v0
    sra $a0, $a0, 1
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    srl $v1, $v1, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    subu $a0, $a0, $v0
    lui $at, %hi(D_800F23E6)
    addiu $at, $at, %lo(D_800F23E6)
    addu $at, $at, $a1
    sh $a0, 0x0($at)
    addiu $sp, $sp, 0x10
    jr $ra
     nop

# @routine battle 800E106C ShrinkBattleWindow
# WHAT IT DOES: Lets a window that closes shrink by one step.
# HOW: Takes a quarter of its size away each step and keeps the opening in the middle, at least 1 by 1. The
#      window is closed when nothing is left both ways.
# Entry: the window's number. Exit: nothing.
.section .text.ShrinkBattleWindow, "ax", @progbits
.globl ShrinkBattleWindow
ShrinkBattleWindow:
    sll $v0, $a0, 16
    sra $a2, $v0, 16
    sll $v0, $a2, 2
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $a1, $v0, 3
    lui $at, %hi(D_800F23E0)
    addiu $at, $at, %lo(D_800F23E0)
    addu $at, $at, $a1
    lh $v1, 0x0($at)
    nop
    bgez $v1, .L800E10A8
     addu $a3, $a0, $zero
    addiu $v1, $v1, 0x3
.L800E10A8:
    sra $v1, $v1, 2
    lui $at, %hi(D_800F23E8)
    addiu $at, $at, %lo(D_800F23E8)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_800F23E2)
    addiu $at, $at, %lo(D_800F23E2)
    addu $at, $at, $a1
    lh $a0, 0x0($at)
    subu $v0, $v0, $v1
    lui $at, %hi(D_800F23E8)
    addiu $at, $at, %lo(D_800F23E8)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    bgez $a0, .L800E10F0
     sra $v0, $a0, 2
    addiu $a0, $a0, 0x3
    sra $v0, $a0, 2
.L800E10F0:
    lui $at, %hi(D_800F23EA)
    addiu $at, $at, %lo(D_800F23EA)
    addu $at, $at, $a1
    lhu $v1, 0x0($at)
    lui $at, %hi(D_800F23E8)
    addiu $at, $at, %lo(D_800F23E8)
    addu $at, $at, $a1
    lh $a0, 0x0($at)
    subu $v0, $v1, $v0
    lui $at, %hi(D_800F23EA)
    addiu $at, $at, %lo(D_800F23EA)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    bgtz $a0, .L800E1174
     sll $v0, $v0, 16
    bgtz $v0, .L800E1144
     nop
    lui $at, %hi(battleWindowStates)
    addiu $at, $at, %lo(battleWindowStates)
    addu $at, $at, $a2
    sb $zero, 0x0($at)
.L800E1144:
    lui $at, %hi(D_800F23E8)
    addiu $at, $at, %lo(D_800F23E8)
    addu $at, $at, $a1
    lh $v0, 0x0($at)
    nop
    bgtz $v0, .L800E1178
     sll $v0, $a3, 16
    ori $v0, $zero, 0x1
    lui $at, %hi(D_800F23E8)
    addiu $at, $at, %lo(D_800F23E8)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
.L800E1174:
    sll $v0, $a3, 16
.L800E1178:
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    subu $v1, $v1, $v0
    sll $a1, $v1, 3
    lui $at, %hi(D_800F23EA)
    addiu $at, $at, %lo(D_800F23EA)
    addu $at, $at, $a1
    lh $v0, 0x0($at)
    nop
    bgtz $v0, .L800E11BC
     ori $v0, $zero, 0x1
    lui $at, %hi(D_800F23EA)
    addiu $at, $at, %lo(D_800F23EA)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
.L800E11BC:
    lui $at, %hi(D_800F23E0)
    addiu $at, $at, %lo(D_800F23E0)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    nop
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    srl $v0, $v0, 31
    addu $a0, $a0, $v0
    lui $at, %hi(D_800F23E8)
    addiu $at, $at, %lo(D_800F23E8)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    sra $a0, $a0, 1
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    subu $a0, $a0, $v1
    lui $at, %hi(D_800F23E2)
    addiu $at, $at, %lo(D_800F23E2)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_800F23EA)
    addiu $at, $at, %lo(D_800F23EA)
    addu $at, $at, $a1
    lhu $v1, 0x0($at)
    lui $at, %hi(D_800F23E4)
    addiu $at, $at, %lo(D_800F23E4)
    addu $at, $at, $a1
    sh $a0, 0x0($at)
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    srl $v0, $v0, 31
    addu $a0, $a0, $v0
    sra $a0, $a0, 1
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    srl $v1, $v1, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    subu $a0, $a0, $v0
    lui $at, %hi(D_800F23E6)
    addiu $at, $at, %lo(D_800F23E6)
    addu $at, $at, $a1
    sh $a0, 0x0($at)
    jr $ra
     nop

# @routine battle 800E1280 ClearBattleWindows
# WHAT IT DOES: Marks all windows of the battle menu as closed.
# HOW: Sets the 32 states to 0.
# Entry: nothing. Exit: nothing.
.section .text.ClearBattleWindows, "ax", @progbits
.globl ClearBattleWindows
ClearBattleWindows:
    addu $v1, $zero, $zero
.L800E1284:
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    lui $at, %hi(battleWindowStates)
    addiu $at, $at, %lo(battleWindowStates)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    addiu $v0, $v1, 0x1
    addu $v1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x20
    bne $v0, $zero, .L800E1284
     nop
    jr $ra
     nop

# @routine battle 800E12C0 UpdateBattleMenu
# WHAT IT DOES: Runs the windows of the battle menu for one step, and the choice of a target while no window takes
#      the input.
# HOW: Closes all windows when the member of the command window has left the party. Triangle passes the turn to the
#      next unit in line. A window that opens grows, one that is open runs its own routine, one that closes
#      shrinks. The arena's window always runs, the others only while it is closed. While a target is chosen,
#      circle confirms: one of the item is taken away, and its line is emptied when none is left. The first of two
#      choices is put aside and its list comes back; after the second both are given. Cross goes back, and
#      gives back an item that the first of two choices took.
# Entry: nothing. Exit: nothing; battleInputWindow is the window that has the input next, battleButtonUsed is set when a button
#      was used.
.section .text.UpdateBattleMenu, "ax", @progbits
.globl UpdateBattleMenu
UpdateBattleMenu:
    lui $v0, %hi(commandWindowState)
    lbu $v0, %lo(commandWindowState)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $v0, $zero, .L800E135C
     sw $s0, 0x10($sp)
    lui $v0, %hi(commandMember)
    lbu $v0, %lo(commandMember)($v0)
    nop
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800E135C
     nop
    ori $s0, $zero, 0x1
    sll $v0, $s0, 16
.L800E1318:
    sra $a0, $v0, 16
    lui $at, %hi(battleWindowStates)
    addiu $at, $at, %lo(battleWindowStates)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800E1344
     addiu $v0, $s0, 0x1
    jal CloseBattleWindow
     nop
    addiu $v0, $s0, 0x1
.L800E1344:
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x20
    bne $v0, $zero, .L800E1318
     sll $v0, $s0, 16
.L800E135C:
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $v1, %hi(D_800F94C2)
    addiu $v1, $v1, %lo(D_800F94C2)
    addu $s1, $v0, $v1
    lui $v0, %hi(heldButtons)
    lhu $v0, %lo(heldButtons)($v0)
    lui $s3, %hi(battleItems)
    addiu $s3, $s3, %lo(battleItems)
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L800E13AC
     ori $v0, $zero, 0x1
    lui $at, %hi(battleButtonUsed)
    sw $v0, %lo(battleButtonUsed)($at)
    j .L800E13B4
     nop
.L800E13AC:
    lui $at, %hi(battleButtonUsed)
    sw $zero, %lo(battleButtonUsed)($at)
.L800E13B4:
    lui $v0, %hi(battleButtonUsed)
    lw $v0, %lo(battleButtonUsed)($v0)
    nop
    bne $v0, $zero, .L800E14A4
     addu $s0, $zero, $zero
    lui $v0, %hi(commandWindowState)
    lbu $v0, %lo(commandWindowState)($v0)
    ori $v1, $zero, 0x2
    beq $v0, $v1, .L800E13F0
     nop
    lui $v0, %hi(manipulateWindowState)
    lbu $v0, %lo(manipulateWindowState)($v0)
    nop
    bne $v0, $v1, .L800E14A4
     nop
.L800E13F0:
    lui $v0, %hi(caitSlotWindowState)
    lbu $v0, %lo(caitSlotWindowState)($v0)
    nop
    beq $v0, $v1, .L800E14A0
     nop
    lui $v0, %hi(tifaReelWindowState)
    lbu $v0, %lo(tifaReelWindowState)($v0)
    nop
    beq $v0, $v1, .L800E14A0
     nop
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L800E14A4
     addu $s0, $zero, $zero
    jal SoundPlayBothSides
     ori $a0, $zero, 0x1
    jal MoveReadyActorToEnd
     ori $s0, $zero, 0x1
    ori $v0, $zero, 0x1
    lui $at, %hi(battleButtonUsed)
    sw $v0, %lo(battleButtonUsed)($at)
    addiu $v0, $zero, -0x1
    lui $at, %hi(battleInputWindow)
    sh $v0, %lo(battleInputWindow)($at)
    sll $v0, $s0, 16
.L800E145C:
    sra $a0, $v0, 16
    lui $at, %hi(battleWindowStates)
    addiu $at, $at, %lo(battleWindowStates)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800E1488
     addiu $v0, $s0, 0x1
    jal CloseBattleWindow
     nop
    addiu $v0, $s0, 0x1
.L800E1488:
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x20
    bne $v0, $zero, .L800E145C
     sll $v0, $s0, 16
.L800E14A0:
    addu $s0, $zero, $zero
.L800E14A4:
    lui $s4, %hi(D_800A1024)
    addiu $s4, $s4, %lo(D_800A1024)
    lui $s2, %hi(battleWindowRunners)
    addiu $s2, $s2, %lo(battleWindowRunners)
    sll $v0, $s0, 16
.L800E14B8:
    sra $v0, $v0, 16
    lui $at, %hi(battleWindowStates)
    addiu $at, $at, %lo(battleWindowStates)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sltiu $v0, $v1, 0x5
    beq $v0, $zero, .L800E1578
     addiu $v0, $s0, 0x1
    sll $v0, $v1, 2
    addu $v0, $v0, $s4
    lw $v0, 0x0($v0)
    nop
    jr $v0
     nop
.L800E14F4:
    sll $a0, $s0, 16
    jal GrowBattleWindow
     sra $a0, $a0, 16
    j .L800E1578
     addiu $v0, $s0, 0x1
.L800E1508:
    sll $v0, $s0, 16
    sra $v1, $v0, 16
    ori $v0, $zero, 0x1C
    bne $v1, $v0, .L800E1534
     nop
    lw $v0, 0x70($s2)
    nop
    jalr $v0
     nop
    j .L800E1578
     addiu $v0, $s0, 0x1
.L800E1534:
    lui $v0, %hi(arenaWindowState)
    lbu $v0, %lo(arenaWindowState)($v0)
    nop
    bne $v0, $zero, .L800E1578
     addiu $v0, $s0, 0x1
    sll $v0, $v1, 2
    addu $v0, $v0, $s2
    lw $v0, 0x0($v0)
    nop
    jalr $v0
     nop
    j .L800E1578
     addiu $v0, $s0, 0x1
.L800E1568:
    sll $a0, $s0, 16
    jal ShrinkBattleWindow
     sra $a0, $a0, 16
.L800E1574:
    addiu $v0, $s0, 0x1
.L800E1578:
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x20
    bne $v0, $zero, .L800E14B8
     sll $v0, $s0, 16
    lui $v0, %hi(battleInputWindow)
    lh $v0, %lo(battleInputWindow)($v0)
    nop
    bne $v0, $zero, .L800E1A88
     nop
    jal RefreshSelectableTargets
     nop
    jal UpdateTargetChoice
     nop
    lui $v0, %hi(selectableTargets)
    lhu $v0, %lo(selectableTargets)($v0)
    lui $v1, %hi(pointedActor)
    lbu $v1, %lo(pointedActor)($v1)
    lui $at, %hi(targetNotAllowed)
    sh $zero, %lo(targetNotAllowed)($at)
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800E15E4
     ori $v0, $zero, 0x1
    lui $at, %hi(targetNotAllowed)
    sh $v0, %lo(targetNotAllowed)($at)
.L800E15E4:
    lui $v0, %hi(battleItemsChanged)
    lbu $v0, %lo(battleItemsChanged)($v0)
    nop
    beq $v0, $zero, .L800E1650
     ori $v0, $zero, 0xA
    lui $v1, %hi(commandMenuKind)
    lbu $v1, %lo(commandMenuKind)($v1)
    nop
    beq $v1, $v0, .L800E1624
     nop
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L800E1624
     nop
    ori $v0, $zero, 0x5
    bne $v1, $v0, .L800E1650
     nop
.L800E1624:
    lui $v1, %hi(targetReturnWindow)
    lhu $v1, %lo(targetReturnWindow)($v1)
    lui $a0, %hi(targetInfoWindowState)
    lbu $a0, %lo(targetInfoWindowState)($a0)
    ori $v0, $zero, 0x1
    lui $at, %hi(pointerNeedsErase)
    sh $v0, %lo(pointerNeedsErase)($at)
    lui $at, %hi(battleItemsChanged)
    sb $zero, %lo(battleItemsChanged)($at)
    j .L800E1A68
     ori $v0, $zero, 0x1
.L800E1650:
    lui $v0, %hi(battleButtonUsed)
    lw $v0, %lo(battleButtonUsed)($v0)
    nop
    bne $v0, $zero, .L800E1A88
     nop
    lui $v1, %hi(menu_pad_repeated)
    lhu $v1, %lo(menu_pad_repeated)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L800E1974
     andi $v0, $v1, 0x40
    lui $v0, %hi(cinematicEffectActive)
    lbu $v0, %lo(cinematicEffectActive)($v0)
    nop
    bne $v0, $zero, .L800E16A4
     nop
    lui $v0, %hi(targetNotAllowed)
    lh $v0, %lo(targetNotAllowed)($v0)
    nop
    beq $v0, $zero, .L800E16C0
     nop
.L800E16A4:
    jal SoundPlayBothSides
     ori $a0, $zero, 0x3
    ori $v0, $zero, 0x1
    lui $at, %hi(battleButtonUsed)
    sw $v0, %lo(battleButtonUsed)($at)
    j .L800E1A88
     nop
.L800E16C0:
    lui $v1, %hi(doubleChoiceStep)
    lbu $v1, %lo(doubleChoiceStep)($v1)
    nop
    beq $v1, $zero, .L800E18C4
     ori $v0, $zero, 0x2
    bne $v1, $v0, .L800E177C
     ori $v0, $zero, 0xA
    lui $v1, %hi(commandMenuKind)
    lbu $v1, %lo(commandMenuKind)($v1)
    nop
    bne $v1, $v0, .L800E176C
     nop
    lh $v1, 0x2($s1)
    lb $v0, 0xB($s1)
    lb $a0, 0xA($s1)
    sll $v1, $v1, 1
    sll $v0, $v0, 1
    addu $v0, $v0, $a0
    addu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $v0, $v0, $s3
    lbu $v1, 0x2($v0)
    nop
    addiu $v1, $v1, -0x1
    sb $v1, 0x2($v0)
    lh $v1, 0x2($s1)
    lb $v0, 0xB($s1)
    lb $a0, 0xA($s1)
    sll $v1, $v1, 1
    sll $v0, $v0, 1
    addu $v0, $v0, $a0
    addu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $v1, $v0, $s3
    lbu $v0, 0x2($v1)
    nop
    bne $v0, $zero, .L800E176C
     ori $v0, $zero, 0xFFFF
    sh $v0, 0x0($v1)
.L800E176C:
    jal GiveDoubleBattleCommand
     nop
    j .L800E1A88
     nop
.L800E177C:
    lui $v1, %hi(commandMenuKind)
    lbu $v1, %lo(commandMenuKind)($v1)
    nop
    bne $v1, $v0, .L800E1814
     ori $v0, $zero, 0x1
    lh $v1, 0x2($s1)
    lb $v0, 0xB($s1)
    lb $a0, 0xA($s1)
    sll $v1, $v1, 1
    sll $v0, $v0, 1
    addu $v0, $v0, $a0
    addu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $v0, $v0, $s3
    lbu $v1, 0x2($v0)
    nop
    addiu $v1, $v1, -0x1
    sb $v1, 0x2($v0)
    lh $v1, 0x2($s1)
    lb $v0, 0xB($s1)
    lb $a0, 0xA($s1)
    sll $v1, $v1, 1
    sll $v0, $v0, 1
    addu $v0, $v0, $a0
    addu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $v1, $v0, $s3
    lbu $v0, 0x2($v1)
    nop
    bne $v0, $zero, .L800E1814
     ori $v0, $zero, 0x1
    ori $v0, $zero, 0xFFFF
    sh $v0, 0x0($v1)
    ori $v0, $zero, 0x1
.L800E1814:
    lui $at, %hi(pointerNeedsErase)
    sh $v0, %lo(pointerNeedsErase)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(battleButtonUsed)
    sw $v0, %lo(battleButtonUsed)($at)
    lui $v0, %hi(doubleChoiceStep)
    lbu $v0, %lo(doubleChoiceStep)($v0)
    lui $v1, %hi(chosenAction)
    lhu $v1, %lo(chosenAction)($v1)
    lui $a0, %hi(chosenEntry)
    lhu $a0, %lo(chosenEntry)($a0)
    lui $a1, %hi(targetMode)
    lbu $a1, %lo(targetMode)($a1)
    lui $a2, %hi(selectableTargets)
    lhu $a2, %lo(selectableTargets)($a2)
    lui $a3, %hi(chosenTarget)
    lbu $a3, %lo(chosenTarget)($a3)
    lui $t0, %hi(chosenTargetGroup)
    lbu $t0, %lo(chosenTargetGroup)($t0)
    lui $t1, %hi(targetReturnWindow)
    lhu $t1, %lo(targetReturnWindow)($t1)
    lui $t2, %hi(targetInfoWindowState)
    lbu $t2, %lo(targetInfoWindowState)($t2)
    addiu $v0, $v0, 0x1
    lui $at, %hi(doubleChoiceStep)
    sb $v0, %lo(doubleChoiceStep)($at)
    lui $at, %hi(firstChoiceAction)
    sh $v1, %lo(firstChoiceAction)($at)
    lui $at, %hi(firstChoiceEntry)
    sh $a0, %lo(firstChoiceEntry)($at)
    lui $at, %hi(firstChoiceMode)
    sb $a1, %lo(firstChoiceMode)($at)
    lui $at, %hi(firstChoiceMask)
    sh $a2, %lo(firstChoiceMask)($at)
    lui $at, %hi(firstChoiceTarget)
    sb $a3, %lo(firstChoiceTarget)($at)
    lui $at, %hi(firstChoiceGroup)
    sb $t0, %lo(firstChoiceGroup)($at)
    lui $at, %hi(battleInputWindow)
    sh $t1, %lo(battleInputWindow)($at)
    beq $t2, $zero, .L800E1A88
     nop
    j .L800E1A80
     nop
.L800E18C4:
    lui $v1, %hi(commandMenuKind)
    lbu $v1, %lo(commandMenuKind)($v1)
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L800E18E8
     ori $v0, $zero, 0xA
    beq $v1, $v0, .L800E18E8
     ori $v0, $zero, 0x5
    bne $v1, $v0, .L800E1964
     nop
.L800E18E8:
    lh $v1, 0x2($s1)
    lb $v0, 0xB($s1)
    lb $a0, 0xA($s1)
    sll $v1, $v1, 1
    sll $v0, $v0, 1
    addu $v0, $v0, $a0
    addu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $v0, $v0, $s3
    lbu $v1, 0x2($v0)
    nop
    addiu $v1, $v1, -0x1
    sb $v1, 0x2($v0)
    lh $v1, 0x2($s1)
    lb $v0, 0xB($s1)
    lb $a0, 0xA($s1)
    sll $v1, $v1, 1
    sll $v0, $v0, 1
    addu $v0, $v0, $a0
    addu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $v1, $v0, $s3
    lbu $v0, 0x2($v1)
    nop
    bne $v0, $zero, .L800E1964
     ori $v0, $zero, 0xFFFF
    sh $v0, 0x0($v1)
.L800E1964:
    jal GiveBattleCommand
     nop
    j .L800E1A88
     nop
.L800E1974:
    beq $v0, $zero, .L800E1A88
     ori $v0, $zero, 0x2
    lui $v1, %hi(doubleChoiceStep)
    lbu $v1, %lo(doubleChoiceStep)($v1)
    nop
    bne $v1, $v0, .L800E1A40
     ori $v0, $zero, 0xA
    lui $v1, %hi(commandMenuKind)
    lbu $v1, %lo(commandMenuKind)($v1)
    nop
    bne $v1, $v0, .L800E1A40
     nop
    lui $v0, %hi(firstChoiceEntry)
    lhu $v0, %lo(firstChoiceEntry)($v0)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    addu $v1, $v1, $s3
    lbu $v0, 0x2($v1)
    nop
    bne $v0, $zero, .L800E19E0
     nop
    lui $v0, %hi(firstChoiceAction)
    lhu $v0, %lo(firstChoiceAction)($v0)
    nop
    sh $v0, 0x0($v1)
.L800E19E0:
    lui $v1, %hi(firstChoiceEntry)
    lhu $v1, %lo(firstChoiceEntry)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $v0, $v0, $s3
    lbu $v1, 0x2($v0)
    nop
    addiu $v1, $v1, 0x1
    sb $v1, 0x2($v0)
    lui $v1, %hi(firstChoiceEntry)
    lhu $v1, %lo(firstChoiceEntry)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $v1, $v0, $s3
    lbu $v0, 0x2($v1)
    nop
    sltiu $v0, $v0, 0x64
    bne $v0, $zero, .L800E1A40
     ori $v0, $zero, 0x63
    sb $v0, 0x2($v1)
.L800E1A40:
    jal SoundPlayBothSides
     ori $a0, $zero, 0x4
    lui $v1, %hi(targetReturnWindow)
    lhu $v1, %lo(targetReturnWindow)($v1)
    lui $a0, %hi(targetInfoWindowState)
    lbu $a0, %lo(targetInfoWindowState)($a0)
    ori $v0, $zero, 0x1
    lui $at, %hi(pointerNeedsErase)
    sh $v0, %lo(pointerNeedsErase)($at)
    ori $v0, $zero, 0x1
.L800E1A68:
    lui $at, %hi(battleButtonUsed)
    sw $v0, %lo(battleButtonUsed)($at)
    lui $at, %hi(battleInputWindow)
    sh $v1, %lo(battleInputWindow)($at)
    beq $a0, $zero, .L800E1A88
     nop
.L800E1A80:
    jal CloseBattleWindow
     ori $a0, $zero, 0x15
.L800E1A88:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @table battle 800A1024 D_800A1024
.section .rodata.D_800A1024, "a", @progbits
.globl D_800A1024
D_800A1024:
    .word .L800E1574
    .word .L800E14F4
    .word .L800E1508
    .word .L800E1568
    .word .L800E1574

# @routine battle 800E1AAC InitBattleMenu
# WHAT IT DOES: Sets the start values of the battle menu for a new battle.
# HOW: Clears the count of won arena fights and picks the row of the arena's reels from the lower seven bits of the
#      play time. No window has the input, all are closed. Reads from the options whether the cursor is
#      remembered.
# Entry: nothing. Exit: nothing.
.section .text.InitBattleMenu, "ax", @progbits
.globl InitBattleMenu
InitBattleMenu:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(play_seconds)
    addiu $v0, $v0, %lo(play_seconds)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $v1, 0x0($v0)
    ori $v0, $zero, 0x1
    lui $at, %hi(menu_draw_flag)
    sb $v0, %lo(menu_draw_flag)($at)
    lui $at, %hi(arenaFightsWon)
    sb $zero, %lo(arenaFightsWon)($at)
    lui $at, %hi(clearedMenuValueB)
    sb $zero, %lo(clearedMenuValueB)($at)
    andi $v1, $v1, 0x7F
    lui $at, %hi(arenaReelRow)
    sb $v1, %lo(arenaReelRow)($at)
    jal StepShownHpAndMp
     nop
    lui $s0, %hi(D_80163B5E)
    addiu $s0, $s0, %lo(D_80163B5E)
    lhu $v1, 0x0($s0)
    ori $v0, $zero, 0x1
    lui $at, %hi(battleMenuStarting)
    sh $v0, %lo(battleMenuStarting)($at)
    addiu $v0, $zero, -0x1
    lui $at, %hi(battleInputWindow)
    sh $v0, %lo(battleInputWindow)($at)
    lui $at, %hi(limitReadyBefore)
    sb $v1, %lo(limitReadyBefore)($at)
    jal ClearBattleWindows
     nop
    lui $v0, %hi(battleMenuStarting)
    lh $v0, %lo(battleMenuStarting)($v0)
    nop
    beq $v0, $zero, .L800E1B44
     nop
    lui $at, %hi(battleMenuStarting)
    sh $zero, %lo(battleMenuStarting)($at)
.L800E1B44:
    lhu $v1, 0x0($s0)
    lui $v0, %hi(menu_settings)
    lhu $v0, %lo(menu_settings)($v0)
    lui $at, %hi(battle_paused)
    sb $zero, %lo(battle_paused)($at)
    lui $at, %hi(isBattlePaused)
    sb $zero, %lo(isBattlePaused)($at)
    srl $v0, $v0, 4
    andi $v0, $v0, 0x3
    lui $at, %hi(readyMembersShown)
    sh $v1, %lo(readyMembersShown)($at)
    lui $at, %hi(cursorRemembered)
    sw $v0, %lo(cursorRemembered)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
