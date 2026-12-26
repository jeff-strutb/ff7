# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800A64B4 TakeOneBattleItem
# WHAT IT DOES: Takes one item from a line of the bag.
# HOW: Lowers the count. An empty line is freed and locked, and the menu is told to draw the bag again.
# Entry: the line. Exit: the item, or 0xFFFF when the line was empty.
.section .text.TakeOneBattleItem, "ax", @progbits
.globl TakeOneBattleItem
TakeOneBattleItem:
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 1
    lui $at, %hi(D_801675B6)
    addu $at, $at, $v1
    lbu $v0, %lo(D_801675B6)($at)
    nop
    beq $v0, $zero, .L800A6534
     ori $a0, $zero, 0xFFFF
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_801675B6)
    addu $at, $at, $v1
    sb $v0, %lo(D_801675B6)($at)
    lui $at, %hi(D_801675B6)
    addu $at, $at, $v1
    lbu $v0, %lo(D_801675B6)($at)
    lui $at, %hi(battleItems)
    addu $at, $at, $v1
    lhu $a0, %lo(battleItems)($at)
    bne $v0, $zero, .L800A6528
     nop
    ori $v0, $zero, 0xFFFF
    lui $at, %hi(battleItems)
    addu $at, $at, $v1
    sh $v0, %lo(battleItems)($at)
    ori $v0, $zero, 0xA
    lui $at, %hi(D_801675B8)
    addu $at, $at, $v1
    sb $v0, %lo(D_801675B8)($at)
.L800A6528:
    ori $v0, $zero, 0xFF
    lui $at, %hi(battleItemsChanged)
    sb $v0, %lo(battleItemsChanged)($at)
.L800A6534:
    jr $ra
     addu $v0, $a0, $zero

# @routine battle 800A653C EventResetTurnGauge
# WHAT IT DOES: Job: empties a unit's gauge after its turn.
# HOW: For an enemy under control it is the gauge of the one who controls it. The mark of having chosen goes.
# Entry: the unit, not used. Exit: nothing.
.section .text.EventResetTurnGauge, "ax", @progbits
.globl EventResetTurnGauge
EventResetTurnGauge:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal GetControllingMember
     nop
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $a0, %hi(D_800F81BE)
    addiu $a0, $a0, %lo(D_800F81BE)
    lui $at, %hi(D_800F5FB8)
    addu $at, $at, $v1
    sh $zero, %lo(D_800F5FB8)($at)
    ori $v1, $zero, 0x1
    sllv $v1, $v1, $v0
    lhu $v0, 0x0($a0)
    nor $v1, $zero, $v1
    and $v0, $v0, $v1
    lw $ra, 0x10($sp)
    sh $v0, 0x0($a0)
    jr $ra
     addiu $sp, $sp, 0x18

# @routine battle 800A65B0 EventEmptyLimitGauge
# WHAT IT DOES: Job: takes a party member's ready limit away.
# HOW: Its gauge runs at its own speed again, the limit bar is empty and its mark for the menu goes.
# Entry: the unit, not used. Exit: nothing.
.section .text.EventEmptyLimitGauge, "ax", @progbits
.globl EventEmptyLimitGauge
EventEmptyLimitGauge:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    slti $v0, $s0, 0x3
    beq $v0, $zero, .L800A6608
     sw $ra, 0x14($sp)
    jal ClearLimitCommand
     nop
    sll $v0, $s0, 4
    addu $v0, $v0, $s0
    sll $v0, $v0, 6
    lui $a0, %hi(D_80163B5E)
    addiu $a0, $a0, %lo(D_80163B5E)
    lui $at, %hi(D_8009CEB6)
    addu $at, $at, $v0
    sh $zero, %lo(D_8009CEB6)($at)
    ori $v0, $zero, 0x1
    sllv $v0, $v0, $s0
    lhu $v1, 0x0($a0)
    nor $v0, $zero, $v0
    and $v1, $v1, $v0
    sh $v1, 0x0($a0)
.L800A6608:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A661C EventRenewCommandLine
# WHAT IT DOES: Job: closes a unit's menu and puts the unit in line again when its gauge is still full.
# HOW: Takes it out of the line first. Without a full gauge its mark of waiting goes.
# Entry: the unit. Exit: nothing.
.section .text.EventRenewCommandLine, "ax", @progbits
.globl EventRenewCommandLine
EventRenewCommandLine:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    sw $ra, 0x14($sp)
    jal RemoveReadyActor
     addu $s0, $a0, $zero
    lui $a1, %hi(D_800F81A8)
    addiu $a1, $a1, %lo(D_800F81A8)
    lhu $a0, 0x0($a1)
    nop
    srav $v0, $a0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A6690
     sll $v0, $s0, 4
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5FB8)
    addu $at, $at, $v0
    lhu $v1, %lo(D_800F5FB8)($at)
    ori $v0, $zero, 0xFFFF
    bne $v1, $v0, .L800A6680
     ori $v0, $zero, 0x1
    jal AddReadyActor
     addu $a0, $s0, $zero
    j .L800A6690
     nop
.L800A6680:
    sllv $v0, $v0, $s0
    nor $v0, $zero, $v0
    and $v0, $a0, $v0
    sh $v0, 0x0($a1)
.L800A6690:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A66A4 EventDropActor
# WHAT IT DOES: Job: takes a unit out of the battle's turns, as when it falls.
# HOW: Empties its gauge and its limit, takes it out of the line and clears its marks.
# Entry: the unit, not used. Exit: nothing.
.section .text.EventDropActor, "ax", @progbits
.globl EventDropActor
EventDropActor:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    sw $ra, 0x18($sp)
    jal EventResetTurnGauge
     addu $s1, $a1, $zero
    addu $a0, $s0, $zero
    jal EventEmptyLimitGauge
     addu $a1, $s1, $zero
    jal RemoveReadyActor
     addu $a0, $s0, $zero
    lui $a1, %hi(D_800F81A8)
    addiu $a1, $a1, %lo(D_800F81A8)
    ori $v1, $zero, 0x1
    sllv $v1, $v1, $s0
    nor $v1, $zero, $v1
    lhu $v0, 0x0($a1)
    lui $a0, %hi(D_800F81C0)
    lhu $a0, %lo(D_800F81C0)($a0)
    and $v0, $v0, $v1
    and $a0, $a0, $v1
    sh $v0, 0x0($a1)
    lui $at, %hi(D_800F81C0)
    sh $a0, %lo(D_800F81C0)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800A6720 EventAddItemToList
# WHAT IT DOES: Job: sets an item aside that the party has won.
# HOW: Unit 10 stands for the party.
# Entry: not used, the item. Exit: nothing.
.section .text.EventAddItemToList, "ax", @progbits
.globl EventAddItemToList
EventAddItemToList:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    sll $a1, $a1, 16
    ori $a0, $zero, 0xA
    jal ReserveBattleItem
     sra $a1, $a1, 16
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A6748 EventEndActorTurn
# WHAT IT DOES: Job: empties a unit's gauge and closes its menu.
# HOW: As when the unit leaves the turns, but its limit stays.
# Entry: the unit, not used. Exit: nothing.
.section .text.EventEndActorTurn, "ax", @progbits
.globl EventEndActorTurn
EventEndActorTurn:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    sw $ra, 0x14($sp)
    jal EventResetTurnGauge
     addu $s0, $a0, $zero
    jal RemoveReadyActor
     addu $a0, $s0, $zero
    lui $a0, %hi(D_800F81A8)
    addiu $a0, $a0, %lo(D_800F81A8)
    ori $v0, $zero, 0x1
    sllv $v0, $v0, $s0
    lhu $v1, 0x0($a0)
    nor $v0, $zero, $v0
    and $v1, $v1, $v0
    sh $v1, 0x0($a0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A6798 EventSetGaugeWait
# WHAT IT DOES: Job: sets what the battle is busy with, for the modes where time waits.
# HOW: Passes the state on.
# Entry: not used, the state. Exit: nothing.
.section .text.EventSetGaugeWait, "ax", @progbits
.globl EventSetGaugeWait
EventSetGaugeWait:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal GetOrSetGaugeWait
     addu $a0, $a1, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A67B8 EventStartActingAlone
# WHAT IT DOES: Job: lets a party member act by itself, as when it is berserk.
# HOW: Closes its menu and marks it. When it was waiting for its choice its first command is queued.
# Entry: the unit. Exit: nothing.
.section .text.EventStartActingAlone, "ax", @progbits
.globl EventStartActingAlone
EventStartActingAlone:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    sw $ra, 0x14($sp)
    jal RemoveReadyActor
     addu $s0, $a0, $zero
    lui $a1, %hi(D_800F81C0)
    addiu $a1, $a1, %lo(D_800F81C0)
    ori $a0, $zero, 0x1
    sllv $a0, $a0, $s0
    lhu $v0, 0x0($a1)
    lui $v1, %hi(D_800F81A8)
    lhu $v1, %lo(D_800F81A8)($v1)
    or $v0, $v0, $a0
    srav $v1, $v1, $s0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L800A6820
     sh $v0, 0x0($a1)
    jal GetFirstCommand
     addu $a0, $s0, $zero
    sll $a0, $s0, 16
    sra $a0, $a0, 16
    sll $v0, $v0, 16
    sra $a1, $v0, 16
    addu $a2, $zero, $zero
    jal QueuePlayerCommand
     addu $a3, $zero, $zero
.L800A6820:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A6834 EventStopActingAlone
# WHAT IT DOES: Job: lets a party member be chosen for again.
# HOW: Clears its mark.
# Entry: the unit. Exit: nothing.
.section .text.EventStopActingAlone, "ax", @progbits
.globl EventStopActingAlone
EventStopActingAlone:
    lui $v0, %hi(D_800F81C0)
    addiu $v0, $v0, %lo(D_800F81C0)
    ori $v1, $zero, 0x1
    sllv $v1, $v1, $a0
    lhu $a0, 0x0($v0)
    nor $v1, $zero, $v1
    and $a0, $a0, $v1
    jr $ra
     sh $a0, 0x0($v0)

# @routine battle 800A6858 EventSetManipulated
# WHAT IT DOES: Job: puts a unit under another's control, or frees it.
# HOW: Under control it leaves the turns. When it is freed while its menu is open, an action without a
#      command takes its place.
# Entry: the unit, not 0 for control. Exit: nothing.
.section .text.EventSetManipulated, "ax", @progbits
.globl EventSetManipulated
EventSetManipulated:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $a1, $zero, .L800A6894
     sw $ra, 0x14($sp)
    jal EventDropActor
     nop
    lui $v0, %hi(D_800F81C6)
    addiu $v0, $v0, %lo(D_800F81C6)
    ori $v1, $zero, 0x1
    lhu $a0, 0x0($v0)
    sllv $v1, $v1, $s0
    or $a0, $a0, $v1
    j .L800A68E8
     sh $a0, 0x0($v0)
.L800A6894:
    lui $a1, %hi(D_800F81C6)
    addiu $a1, $a1, %lo(D_800F81C6)
    ori $v1, $zero, 0x1
    sllv $v1, $v1, $s0
    nor $v1, $zero, $v1
    lhu $v0, 0x0($a1)
    lui $a0, %hi(D_800F81A8)
    lhu $a0, %lo(D_800F81A8)($a0)
    and $v0, $v0, $v1
    srav $a0, $a0, $s0
    andi $a0, $a0, 0x1
    beq $a0, $zero, .L800A68E8
     sh $v0, 0x0($a1)
    jal RemoveReadyActor
     addu $a0, $s0, $zero
    sll $a0, $s0, 16
    sra $a0, $a0, 16
    addiu $a1, $zero, -0x1
    addu $a2, $zero, $zero
    jal QueuePlayerCommand
     addu $a3, $zero, $zero
.L800A68E8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A68FC EventStealRandomItem
# WHAT IT DOES: Job: takes a random item from the bag.
# HOW: Counts the lines that can be used in battle and walks to a random one of them. The item is told to
#      the party's queue.
# Entry: the unit it is for. Exit: nothing.
.section .text.EventStealRandomItem, "ax", @progbits
.globl EventStealRandomItem
EventStealRandomItem:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    addu $a1, $zero, $zero
    ori $a3, $zero, 0xFFFF
    addu $a0, $zero, $zero
    ori $a2, $zero, 0xFFFF
    addu $v1, $zero, $zero
    sw $ra, 0x14($sp)
.L800A6920:
    lui $at, %hi(battleItems)
    addu $at, $at, $v1
    lhu $v0, %lo(battleItems)($at)
    nop
    beq $v0, $a2, .L800A6958
     nop
    lui $at, %hi(D_801675B8)
    addu $at, $at, $v1
    lbu $v0, %lo(D_801675B8)($at)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800A6958
     nop
    addiu $a1, $a1, 0x1
.L800A6958:
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x140
    bne $v0, $zero, .L800A6920
     addiu $v1, $v1, 0x6
    beq $a1, $zero, .L800A6A28
     addu $a0, $zero, $zero
    ori $a2, $zero, 0xFFFF
    lui $v0, %hi(D_800F81CC)
    lhu $v0, %lo(D_800F81CC)($v0)
    addu $v1, $zero, $zero
    div $zero, $v0, $a1
    bne $a1, $zero, .L800A6990
     nop
    break 7
.L800A6990:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L800A69A8
     lui $at, 0x8000
    bne $v0, $at, .L800A69A8
     nop
    break 6
.L800A69A8:
    mfhi $a1
.L800A69AC:
    lui $at, %hi(battleItems)
    addu $at, $at, $v1
    lhu $v0, %lo(battleItems)($at)
    nop
    beq $v0, $a2, .L800A69FC
     nop
    lui $at, %hi(D_801675B8)
    addu $at, $at, $v1
    lbu $v0, %lo(D_801675B8)($at)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800A69FC
     nop
    addiu $a1, $a1, -0x1
    bgez $a1, .L800A69FC
     nop
    jal TakeOneBattleItem
     nop
    j .L800A6A0C
     addu $a3, $v0, $zero
.L800A69FC:
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x140
    bne $v0, $zero, .L800A69AC
     addiu $v1, $v1, 0x6
.L800A6A0C:
    andi $a3, $a3, 0xFFFF
    ori $v0, $zero, 0xFFFF
    beq $a3, $v0, .L800A6A28
     ori $a0, $zero, 0x1
    addu $a1, $s0, $zero
    jal QueueBattleEvent
     ori $a2, $zero, 0x2
.L800A6A28:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A6A3C EventRefreshMenu
# WHAT IT DOES: Job: has some of a unit's lists made again.
# HOW: Adds the bits.
# Entry: the unit, the bits. Exit: nothing.
.section .text.EventRefreshMenu, "ax", @progbits
.globl EventRefreshMenu
EventRefreshMenu:
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_800F5FC2)
    addu $at, $at, $v1
    lbu $v0, %lo(D_800F5FC2)($at)
    nop
    or $v0, $v0, $a1
    lui $at, %hi(D_800F5FC2)
    addu $at, $at, $v1
    sb $v0, %lo(D_800F5FC2)($at)
    jr $ra
     nop

# @routine battle 800A6A70 EventAddEnemySkill
# WHAT IT DOES: Job: teaches a party member an enemy skill.
# HOW: Writes the line and has the commands and the skills made again.
# Entry: the unit, the spell. Exit: nothing.
.section .text.EventAddEnemySkill, "ax", @progbits
.globl EventAddEnemySkill
EventAddEnemySkill:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    sw $ra, 0x14($sp)
    jal AddEnemySkillToMenu
     addu $s0, $a0, $zero
    sll $v1, $s0, 4
    addu $v1, $v1, $s0
    sll $v1, $v1, 2
    lui $at, %hi(D_800F5FC2)
    addu $at, $at, $v1
    lbu $v0, %lo(D_800F5FC2)($at)
    nop
    ori $v0, $v0, 0x9
    lui $at, %hi(D_800F5FC2)
    addu $at, $at, $v1
    sb $v0, %lo(D_800F5FC2)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A6AC4 EventForgetEnemies
# WHAT IT DOES: Job: clears all marks of the six enemies.
# HOW: Keeps only the bits of the party.
# Entry: nothing. Exit: nothing.
.section .text.EventForgetEnemies, "ax", @progbits
.globl EventForgetEnemies
EventForgetEnemies:
    lui $a0, %hi(D_800F81C0)
    addiu $a0, $a0, %lo(D_800F81C0)
    lhu $v0, 0x0($a0)
    lui $v1, %hi(D_800F81C6)
    lhu $v1, %lo(D_800F81C6)($v1)
    andi $v0, $v0, 0xFC0F
    sh $v0, 0x0($a0)
    lui $v0, %hi(D_800F81A8)
    lhu $v0, %lo(D_800F81A8)($v0)
    andi $v1, $v1, 0xFC0F
    lui $at, %hi(D_800F81C6)
    sh $v1, %lo(D_800F81C6)($at)
    lui $v1, %hi(D_800F81BE)
    lhu $v1, %lo(D_800F81BE)($v1)
    andi $v0, $v0, 0xFC0F
    andi $v1, $v1, 0xFC0F
    lui $at, %hi(D_800F81A8)
    sh $v0, %lo(D_800F81A8)($at)
    lui $at, %hi(D_800F81BE)
    sh $v1, %lo(D_800F81BE)($at)
    jr $ra
     nop

# @routine battle 800A6B1C EventFreeBusyMembers
# WHAT IT DOES: Job: lets the party members that have chosen choose again.
# HOW: The mark of having chosen becomes the mark of waiting, but not for one that acts by itself.
# Entry: nothing. Exit: nothing.
.section .text.EventFreeBusyMembers, "ax", @progbits
.globl EventFreeBusyMembers
EventFreeBusyMembers:
    addu $a1, $zero, $zero
    lui $a3, %hi(D_800F81C0)
    addiu $a3, $a3, %lo(D_800F81C0)
    lhu $t0, 0x0($a3)
    ori $t1, $zero, 0x1
.L800A6B30:
    srav $v0, $t0, $a1
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800A6B70
     nop
    lhu $a2, -0x2($a3)
    nop
    srav $v0, $a2, $a1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A6B70
     sllv $v0, $t1, $a1
    nor $v1, $zero, $v0
    lhu $a0, -0x18($a3)
    and $v1, $a2, $v1
    sh $v1, -0x2($a3)
    or $a0, $a0, $v0
    sh $a0, -0x18($a3)
.L800A6B70:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x3
    bne $v0, $zero, .L800A6B30
     nop
    jr $ra
     nop

# @routine battle 800A6B88 EventRemoveThrownWeapon
# WHAT IT DOES: Job: takes one item of a kind from the bag.
# HOW: Looks for its line. A line that is locked is left as it is.
# Entry: not used, the item. Exit: nothing.
.section .text.EventRemoveThrownWeapon, "ax", @progbits
.globl EventRemoveThrownWeapon
EventRemoveThrownWeapon:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    addu $a0, $zero, $zero
    addu $v1, $zero, $zero
.L800A6B98:
    lui $at, %hi(battleItems)
    addu $at, $at, $v1
    lhu $v0, %lo(battleItems)($at)
    nop
    bne $v0, $a1, .L800A6BDC
     nop
    lui $at, %hi(D_801675B8)
    addu $at, $at, $v1
    lbu $v0, %lo(D_801675B8)($at)
    nop
    andi $v0, $v0, 0x9
    bne $v0, $zero, .L800A6BEC
     nop
    jal TakeOneBattleItem
     nop
    j .L800A6BEC
     nop
.L800A6BDC:
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x140
    bne $v0, $zero, .L800A6B98
     addiu $v1, $v1, 0x6
.L800A6BEC:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A6BFC EventWithoutEffect
# WHAT IT DOES: Job: nothing.
# HOW: An empty routine that fills a place in the table.
# Entry: nothing. Exit: nothing.
.section .text.EventWithoutEffect, "ax", @progbits
.globl EventWithoutEffect
EventWithoutEffect:
    jr $ra
     nop

# @routine battle 800A6C04 EventShowLimitMessage
# WHAT IT DOES: Job: shows a message with a character's name.
# HOW: Puts text 38 together; it stays for 15 frames.
# Entry: the unit. Exit: nothing.
.section .text.EventShowLimitMessage, "ax", @progbits
.globl EventShowLimitMessage
EventShowLimitMessage:
    addiu $sp, $sp, -0x20
    sll $a0, $a0, 4
    sw $ra, 0x18($sp)
    lui $at, %hi(shown_actors)
    addu $at, $at, $a0
    lb $v0, %lo(shown_actors)($at)
    ori $a0, $zero, 0x26
    jal GetBattleText
     sh $v0, 0x10($sp)
    addu $a0, $v0, $zero
    jal MakeBattleMessage
     addiu $a1, $sp, 0x10
    addiu $v0, $v0, 0x100
    lui $at, %hi(D_800F81BA)
    sh $v0, %lo(D_800F81BA)($at)
    ori $v0, $zero, 0xF
    lui $at, %hi(D_800F81BC)
    sh $v0, %lo(D_800F81BC)($at)
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800A6C5C EventKeepStolenItem
# WHAT IT DOES: Job: gives a unit a value its script can read.
# HOW: Tells the rules and writes it down at once.
# Entry: the unit, the value. Exit: nothing.
.section .text.EventKeepStolenItem, "ax", @progbits
.globl EventKeepStolenItem
EventKeepStolenItem:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    ori $a0, $zero, 0x2
    addu $a1, $s0, $zero
    ori $a2, $zero, 0x14
    sw $ra, 0x18($sp)
    jal QueueBattleEvent
     addu $a3, $s1, $zero
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 3
    lui $at, %hi(D_800F882E)
    addu $at, $at, $v0
    sh $s1, %lo(D_800F882E)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800A6CC0 EventStatusRunsOut
# WHAT IT DOES: Job: a status of a unit has run out.
# HOW: A table turns the clock's number into the bit of the status.
# Entry: the unit, the clock. Exit: nothing.
.section .text.EventStatusRunsOut, "ax", @progbits
.globl EventStatusRunsOut
EventStatusRunsOut:
    lui $at, %hi(timedStatusBits)
    addu $at, $at, $a1
    lbu $v0, %lo(timedStatusBits)($at)
    ori $a1, $zero, 0x1
    sllv $a1, $a1, $v0
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $at, %hi(actorValues)
    addu $at, $at, $v0
    lw $v1, %lo(actorValues)($at)
    nor $a1, $zero, $a1
    and $v1, $v1, $a1
    lui $at, %hi(actorValues)
    addu $at, $at, $v0
    sw $v1, %lo(actorValues)($at)
    jr $ra
     nop

# @routine battle 800A6D10 EventDeathSentenceEnds
# WHAT IT DOES: Job: queues spell 54 for a unit, as when its doom has come.
# HOW: Without targets it falls on the unit.
# Entry: the unit. Exit: nothing.
.section .text.EventDeathSentenceEnds, "ax", @progbits
.globl EventDeathSentenceEnds
EventDeathSentenceEnds:
    addiu $sp, $sp, -0x20
    ori $a1, $zero, 0x3
    ori $a2, $zero, 0x2
    ori $a3, $zero, 0x36
    sw $ra, 0x18($sp)
    jal QueueBattleCommand
     sw $zero, 0x10($sp)
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800A6D3C EventTurnToStone
# WHAT IT DOES: Job: a unit that was turning to stone is stone.
# HOW: Changes one status bit into the other.
# Entry: the unit. Exit: nothing.
.section .text.EventTurnToStone, "ax", @progbits
.globl EventTurnToStone
EventTurnToStone:
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $a0, $v0, 3
    lui $at, %hi(actorValues)
    addu $at, $at, $a0
    lw $v1, %lo(actorValues)($at)
    nop
    andi $v0, $v1, 0x2000
    beq $v0, $zero, .L800A6D80
     addiu $v0, $zero, -0x2001
    and $v0, $v1, $v0
    ori $v0, $v0, 0x4000
    lui $at, %hi(actorValues)
    addu $at, $at, $a0
    sw $v0, %lo(actorValues)($at)
.L800A6D80:
    jr $ra
     nop

# @routine battle 800A6D88 EventPoisonHurts
# WHAT IT DOES: Job: the poison of a unit bites.
# HOW: Starts its clock again and queues command 35.
# Entry: the unit. Exit: nothing.
.section .text.EventPoisonHurts, "ax", @progbits
.globl EventPoisonHurts
EventPoisonHurts:
    addiu $sp, $sp, -0x20
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    sw $ra, 0x18($sp)
    lui $at, %hi(actorValues)
    addu $at, $at, $v0
    lw $v0, %lo(actorValues)($at)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L800A6DEC
     sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    ori $v1, $zero, 0xA
    ori $a1, $zero, 0x3
    ori $a2, $zero, 0x23
    addu $a3, $zero, $zero
    lui $at, %hi(D_800F5FCA)
    addu $at, $at, $v0
    sb $v1, %lo(D_800F5FCA)($at)
    jal QueueBattleCommand
     sw $zero, 0x10($sp)
.L800A6DEC:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800A6DFC EventUnusedTimerEnds
# WHAT IT DOES: Job: nothing.
# HOW: An empty routine that fills a place in the table.
# Entry: nothing. Exit: nothing.
.section .text.EventUnusedTimerEnds, "ax", @progbits
.globl EventUnusedTimerEnds
EventUnusedTimerEnds:
    jr $ra
     nop

# @routine battle 800A6E04 EventNothing16
# WHAT IT DOES: Job: nothing.
# HOW: An empty routine that fills a place in the table.
# Entry: nothing. Exit: nothing.
.section .text.EventNothing16, "ax", @progbits
.globl EventNothing16
EventNothing16:
    jr $ra
     nop

# @routine battle 800A6E0C EventLimitBreakUsed
# WHAT IT DOES: Job: empties a party member's limit.
# HOW: Clears it in the rules and tells the menu.
# Entry: the unit. Exit: nothing.
.section .text.EventLimitBreakUsed, "ax", @progbits
.globl EventLimitBreakUsed
EventLimitBreakUsed:
    addiu $sp, $sp, -0x18
    addu $a1, $a0, $zero
    slti $v0, $a1, 0x3
    beq $v0, $zero, .L800A6E5C
     sw $ra, 0x10($sp)
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $a0, $zero, $zero
    ori $a2, $zero, 0x1
    lui $at, %hi(D_800F6266)
    addu $at, $at, $v0
    sh $zero, %lo(D_800F6266)($at)
    lui $at, %hi(D_800F6264)
    addu $at, $at, $v0
    sh $zero, %lo(D_800F6264)($at)
    jal QueueBattleEvent
     addu $a3, $zero, $zero
.L800A6E5C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A6E6C EventEnemySkillLearned
# WHAT IT DOES: Job: passes a value on to the menu as job 13, the learning of an enemy skill.
# HOW: Queues it.
# Entry: the unit, the value. Exit: nothing.
.section .text.EventEnemySkillLearned, "ax", @progbits
.globl EventEnemySkillLearned
EventEnemySkillLearned:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    addu $v0, $a0, $zero
    addu $a3, $a1, $zero
    addu $a0, $zero, $zero
    addu $a1, $v0, $zero
    jal QueueBattleEvent
     ori $a2, $zero, 0xD
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A6E9C EventRemoveMembers
# WHAT IT DOES: Job: takes party members out of the battle for good.
# HOW: For each bit: its place in the party, its record and its clocks are cleared, its queued actions lose
#      their actor, and the items it had set aside go back.
# Entry: not used, a bit for each member. Exit: nothing.
.section .text.EventRemoveMembers, "ax", @progbits
.globl EventRemoveMembers
EventRemoveMembers:
    addiu $sp, $sp, -0x38
    sw $fp, 0x30($sp)
    addu $fp, $a1, $zero
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    sw $s5, 0x24($sp)
    lui $s5, %hi(D_800F87AA)
    addiu $s5, $s5, %lo(D_800F87AA)
    sw $s7, 0x2C($sp)
    ori $s7, $zero, 0xFF
    sw $s6, 0x28($sp)
    addiu $s6, $zero, -0x1
    sw $s4, 0x20($sp)
    lui $s4, %hi(D_800F5FC4)
    addiu $s4, $s4, %lo(D_800F5FC4)
    sw $s3, 0x1C($sp)
    addu $s3, $zero, $zero
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    sw $ra, 0x34($sp)
.L800A6EF4:
    ori $v0, $zero, 0x1
    sllv $v1, $v0, $s0
    and $v0, $fp, $v1
    beq $v0, $zero, .L800A6FE4
     ori $a1, $zero, 0xF
    addiu $a2, $s4, 0xF
    nor $v0, $zero, $v1
    lhu $v1, 0x0($s5)
    lhu $a0, 0xE($s5)
    and $v1, $v1, $v0
    and $a0, $a0, $v0
    sh $v1, 0x0($s5)
    sh $a0, 0xE($s5)
    lui $at, %hi(party_members)
    addu $at, $at, $s0
    sb $s7, %lo(party_members)($at)
    lui $at, %hi(shown_actors)
    addu $at, $at, $s2
    sb $s6, %lo(shown_actors)($at)
    lui $at, %hi(D_800F87E4)
    addu $at, $at, $s1
    sb $s6, %lo(D_800F87E4)($at)
    lui $at, %hi(D_800F87E8)
    addu $at, $at, $s1
    sb $s7, %lo(D_800F87E8)($at)
    lui $at, %hi(actorValues)
    addu $at, $at, $s1
    sw $zero, %lo(actorValues)($at)
    lui $at, %hi(D_800F87E0)
    addu $at, $at, $s1
    sw $zero, %lo(D_800F87E0)($at)
    lui $at, %hi(D_800F5FBA)
    addu $at, $at, $s3
    sh $zero, %lo(D_800F5FBA)($at)
.L800A6F7C:
    sb $zero, 0x0($a2)
    addiu $a1, $a1, -0x1
    bgez $a1, .L800A6F7C
     addiu $a2, $a2, -0x1
    addu $a1, $zero, $zero
    lui $v1, %hi(D_800F6D32)
    addiu $v1, $v1, %lo(D_800F6D32)
.L800A6F98:
    lb $v0, 0x0($v1)
    nop
    bne $v0, $s0, .L800A6FAC
     nop
    sb $s6, 0x0($v1)
.L800A6FAC:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x40
    bne $v0, $zero, .L800A6F98
     addiu $v1, $v1, 0x8
    jal UpdateActorTimeSteps
     addu $a0, $s0, $zero
    sll $a0, $s0, 16
    jal ReturnReservedItems
     sra $a0, $a0, 16
    addu $a0, $zero, $zero
    addu $a1, $s0, $zero
    ori $a2, $zero, 0x2
    jal QueueBattleEvent
     addu $a3, $zero, $zero
.L800A6FE4:
    addiu $s4, $s4, 0x44
    addiu $s3, $s3, 0x44
    addiu $s2, $s2, 0x10
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800A6EF4
     addiu $s1, $s1, 0x68
    lw $ra, 0x34($sp)
    lw $fp, 0x30($sp)
    lw $s7, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine battle 800A7034 EventShowStolenItem
# WHAT IT DOES: Job: shows text 83 with a value in it.
# HOW: Queues the text with the value as its argument.
# Entry: the unit, the value. Exit: nothing.
.section .text.EventShowStolenItem, "ax", @progbits
.globl EventShowStolenItem
EventShowStolenItem:
    addiu $sp, $sp, -0x20
    sh $a1, 0x10($sp)
    ori $a1, $zero, 0x53
    ori $a2, $zero, 0x1
    sw $ra, 0x18($sp)
    jal ShowBattleTextWithValues
     addiu $a3, $sp, 0x10
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800A7060 EventAskMenuRefresh
# WHAT IT DOES: Job: has the menu make lists of a unit again.
# HOW: Passes the bits on as job 12.
# Entry: the unit, the bits. Exit: nothing.
.section .text.EventAskMenuRefresh, "ax", @progbits
.globl EventAskMenuRefresh
EventAskMenuRefresh:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    addu $v0, $a0, $zero
    addu $a3, $a1, $zero
    addu $a0, $zero, $zero
    addu $a1, $v0, $zero
    jal QueueBattleEvent
     ori $a2, $zero, 0xC
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A7090 EventSetTimerFlag64
# WHAT IT DOES: Job: sets bit 6 of a unit's second flags.
# HOW: One store.
# Entry: the unit. Exit: nothing.
.section .text.EventSetTimerFlag64, "ax", @progbits
.globl EventSetTimerFlag64
EventSetTimerFlag64:
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_800F5FDD)
    addu $at, $at, $v1
    lbu $v0, %lo(D_800F5FDD)($at)
    nop
    ori $v0, $v0, 0x40
    lui $at, %hi(D_800F5FDD)
    addu $at, $at, $v1
    sb $v0, %lo(D_800F5FDD)($at)
    jr $ra
     nop

# @routine battle 800A70C4 EventShowArenaHandicap
# WHAT IT DOES: Job: shows the effect of a spell on a unit without casting it.
# HOW: Adds a step with the spell's effect and the unit's status to the show.
# Entry: the unit, the spell. Exit: nothing.
.section .text.EventShowArenaHandicap, "ax", @progbits
.globl EventShowArenaHandicap
EventShowArenaHandicap:
    addiu $sp, $sp, -0x28
    sll $v0, $a1, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    sw $ra, 0x20($sp)
    lui $at, %hi(D_80070739)
    addu $at, $at, $v0
    lbu $a3, %lo(D_80070739)($at)
    ori $v0, $zero, 0x9
    sw $v0, 0x14($sp)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    ori $a1, $zero, 0x34
    sw $zero, 0x10($sp)
    lui $at, %hi(actorValues)
    addu $at, $at, $v0
    lw $v0, %lo(actorValues)($at)
    ori $a2, $zero, 0x2
    jal QueueSingleAnimation
     sw $v0, 0x18($sp)
    lw $ra, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800A7130 EventSetShownMaximum
# WHAT IT DOES: Job: changes the largest HP and MP the menu shows for a party member.
# HOW: Either the values of the battle or the ones that were kept before.
# Entry: the unit, 1 for the battle's. Exit: nothing.
.section .text.EventSetShownMaximum, "ax", @progbits
.globl EventSetShownMaximum
EventSetShownMaximum:
    slti $v0, $a0, 0x3
    beq $v0, $zero, .L800A71D8
     nop
    beq $a1, $zero, .L800A718C
     sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $at, %hi(D_800F880C)
    addu $at, $at, $v0
    lw $a0, %lo(D_800F880C)($at)
    sll $v1, $v1, 6
    lui $at, %hi(D_8009CEAE)
    addu $at, $at, $v1
    sh $a0, %lo(D_8009CEAE)($at)
    lui $at, %hi(D_800F8806)
    addu $at, $at, $v0
    lhu $v0, %lo(D_800F8806)($at)
    j .L800A71CC
     nop
.L800A718C:
    addu $v1, $v1, $a0
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_800F626E)
    addu $at, $at, $v0
    lhu $a0, %lo(D_800F626E)($at)
    sll $v1, $v1, 6
    lui $at, %hi(D_8009CEAE)
    addu $at, $at, $v1
    sh $a0, %lo(D_8009CEAE)($at)
    lui $at, %hi(D_800F626C)
    addu $at, $at, $v0
    lhu $v0, %lo(D_800F626C)($at)
.L800A71CC:
    lui $at, %hi(D_8009CEB2)
    addu $at, $at, $v1
    sh $v0, %lo(D_8009CEB2)($at)
.L800A71D8:
    jr $ra
     nop

# @routine battle 800A71E0 EventNothing25
# WHAT IT DOES: Job: nothing.
# HOW: An empty routine that fills a place in the table.
# Entry: nothing. Exit: nothing.
.section .text.EventNothing25, "ax", @progbits
.globl EventNothing25
EventNothing25:
    jr $ra
     nop

# @routine battle 800A71E8 NextEventPlace
# WHAT IT DOES: Gives the place after another in a queue of jobs.
# HOW: The queue is a ring of 128.
# Entry: the place. Exit: the next.
.section .text.NextEventPlace, "ax", @progbits
.globl NextEventPlace
NextEventPlace:
    addiu $v0, $a0, 0x1
    jr $ra
     andi $v0, $v0, 0x7F

# @routine battle 800A71F4 ClearBattleEvents
# WHAT IT DOES: Empties the three queues of jobs.
# HOW: Frees every place and sets both ends to 0.
# Entry: nothing. Exit: nothing.
.section .text.ClearBattleEvents, "ax", @progbits
.globl ClearBattleEvents
ClearBattleEvents:
    addu $a0, $zero, $zero
    ori $a3, $zero, 0xFF
    lui $a2, %hi(battleEventWrite)
    addiu $a2, $a2, %lo(battleEventWrite)
    lui $a1, %hi(battleEventRead)
    addiu $a1, $a1, %lo(battleEventRead)
.L800A720C:
    ori $v1, $zero, 0x7F
    sll $v0, $a0, 9
    addiu $v0, $v0, 0x1FC
.L800A7218:
    lui $at, %hi(battleEvents)
    addu $at, $at, $v0
    sb $a3, %lo(battleEvents)($at)
    addiu $v1, $v1, -0x1
    bgez $v1, .L800A7218
     addiu $v0, $v0, -0x4
    sw $zero, 0x0($a1)
    sw $zero, 0x0($a2)
    addiu $a2, $a2, 0x4
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x3
    bne $v0, $zero, .L800A720C
     addiu $a1, $a1, 0x4
    jr $ra
     nop

# @routine battle 800A7254 QueueBattleEvent
# WHAT IT DOES: Puts a job into a queue.
# HOW: The unit is written last, because it is what makes the place count. When the queue is full the job
#      is lost.
# Entry: the queue, the unit, the job, a value. Exit: nothing.
.section .text.QueueBattleEvent, "ax", @progbits
.globl QueueBattleEvent
QueueBattleEvent:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(battleEventWrite)
    addiu $v1, $v1, %lo(battleEventWrite)
    sll $v0, $a0, 2
    sw $s0, 0x10($sp)
    addu $s0, $v0, $v1
    sll $a0, $a0, 9
    sw $ra, 0x14($sp)
    lw $t0, 0x0($s0)
    lui $v1, %hi(battleEvents)
    addiu $v1, $v1, %lo(battleEvents)
    sll $v0, $t0, 2
    addu $v0, $v0, $v1
    addu $a0, $a0, $v0
    lbu $v1, 0x0($a0)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800A72B4
     nop
    sh $a3, 0x2($a0)
    sb $a2, 0x1($a0)
    sb $a1, 0x0($a0)
    jal NextEventPlace
     addu $a0, $t0, $zero
    sw $v0, 0x0($s0)
.L800A72B4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A72C8 RunBattleEvents
# WHAT IT DOES: Does the jobs that wait in a queue.
# HOW: Each queue has a table of routines, one for each job. The place is freed after the routine returns.
# Entry: the queue. Exit: nothing.
.section .text.RunBattleEvents, "ax", @progbits
.globl RunBattleEvents
RunBattleEvents:
    addiu $sp, $sp, -0x30
    sw $s2, 0x18($sp)
    sll $s2, $a0, 2
    sll $a1, $a0, 9
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lui $at, %hi(battleEventRead)
    addu $at, $at, $s2
    lw $s1, %lo(battleEventRead)($at)
    lui $v1, %hi(battleEvents)
    addiu $v1, $v1, %lo(battleEvents)
    sll $v0, $s1, 2
    addu $v0, $v0, $v1
    addu $s0, $a1, $v0
    lbu $a0, 0x0($s0)
    ori $v0, $zero, 0xFF
    andi $v1, $a0, 0xFF
    beq $v1, $v0, .L800A7398
     addu $s4, $a1, $zero
    lui $s5, %hi(battleEventRoutines)
    addiu $s5, $s5, %lo(battleEventRoutines)
    ori $s3, $zero, 0xFF
    addu $v1, $s2, $s5
.L800A7334:
    lbu $v0, 0x1($s0)
    lw $v1, 0x0($v1)
    lhu $a1, 0x2($s0)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v0, 0x0($v0)
    nop
    jalr $v0
     nop
    addu $a0, $s1, $zero
    jal NextEventPlace
     sb $s3, 0x0($s0)
    addu $s1, $v0, $zero
    sll $v0, $s1, 2
    lui $v1, %hi(battleEvents)
    addiu $v1, $v1, %lo(battleEvents)
    addu $v0, $v0, $v1
    addu $s0, $s4, $v0
    lui $at, %hi(battleEventRead)
    addu $at, $at, $s2
    sw $s1, %lo(battleEventRead)($at)
    lbu $a0, 0x0($s0)
    nop
    bne $a0, $s3, .L800A7334
     addu $v1, $s2, $s5
.L800A7398:
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
