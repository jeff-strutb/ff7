# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800A37F8 GetOrSetGaugeWait
# WHAT IT DOES: Sets or reads what the player is doing in the menus, for the modes where time waits.
# HOW: Setting it also starts the count of frames it has lasted.
# Entry: the new state, or a negative number to read it. Exit: the state when read, else 0.
.section .text.GetOrSetGaugeWait, "ax", @progbits
.globl GetOrSetGaugeWait
GetOrSetGaugeWait:
    bgez $a0, .L800A3810
     addu $v0, $zero, $zero
    lui $v0, %hi(battleMenuState)
    lw $v0, %lo(battleMenuState)($v0)
    j .L800A3820
     nop
.L800A3810:
    lui $at, %hi(battleMenuState)
    sw $a0, %lo(battleMenuState)($at)
    lui $at, %hi(battleMenuStateTime)
    sw $zero, %lo(battleMenuStateTime)($at)
.L800A3820:
    jr $ra
     nop

# @routine battle 800A3828 AreTurnGaugesStopped
# WHAT IT DOES: Says whether the gauges stand still in this frame.
# HOW: They do in the full waiting mode while certain windows are open, while a show or a script holds the
#      battle, and when a menu has been open too long with a unit waiting.
# Entry: nothing. Exit: not 0 when they stand still.
.section .text.AreTurnGaugesStopped, "ax", @progbits
.globl AreTurnGaugesStopped
AreTurnGaugesStopped:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    lui $v1, %hi(battleMenuState)
    lw $v1, %lo(battleMenuState)($v1)
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L800A3868
     sw $ra, 0x14($sp)
    lui $v1, %hi(D_800F7DA6)
    lhu $v1, %lo(D_800F7DA6)($v1)
    lui $v0, %hi(battleMenuStateTime)
    lw $v0, %lo(battleMenuStateTime)($v0)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(battleMenuStateTime)
    sw $v0, %lo(battleMenuStateTime)($at)
.L800A3868:
    lui $v1, %hi(D_800F7DAA)
    lhu $v1, %lo(D_800F7DAA)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800A38B0
     nop
    lui $v1, %hi(battleInputWindow)
    lh $v1, %lo(battleInputWindow)($v1)
    nop
    sltiu $v0, $v1, 0x1C
    beq $v0, $zero, .L800A38B0
     sll $v0, $v1, 2
    lui $at, %hi(D_800A01B0)
    addu $at, $at, $v0
    lw $v0, %lo(D_800A01B0)($at)
    nop
    jr $v0
     nop
.L800A38AC:
    ori $s0, $zero, 0x1
.L800A38B0:
    jal IsBattlePictureBusy
     nop
    or $s0, $s0, $v0
    lui $v1, %hi(D_800F83D0)
    lhu $v1, %lo(D_800F83D0)($v1)
    lui $v0, %hi(battleMenuStateTime)
    lw $v0, %lo(battleMenuStateTime)($v0)
    andi $v1, $v1, 0x3
    sltu $v1, $zero, $v1
    slti $v0, $v0, 0x4001
    bne $v0, $zero, .L800A38E4
     or $s0, $s0, $v1
    ori $s0, $zero, 0x1
.L800A38E4:
    addu $v0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table battle 800A01B0 D_800A01B0
.section .rodata.D_800A01B0, "a", @progbits
.globl D_800A01B0
D_800A01B0:
    .word .L800A38AC
    .word .L800A38B0
    .word .L800A38B0
    .word .L800A38B0
    .word .L800A38AC
    .word .L800A38AC
    .word .L800A38AC
    .word .L800A38AC
    .word .L800A38AC
    .word .L800A38B0
    .word .L800A38B0
    .word .L800A38B0
    .word .L800A38B0
    .word .L800A38B0
    .word .L800A38B0
    .word .L800A38B0
    .word .L800A38B0
    .word .L800A38B0
    .word .L800A38B0
    .word .L800A38B0
    .word .L800A38B0
    .word .L800A38B0
    .word .L800A38B0
    .word .L800A38B0
    .word .L800A38AC
    .word .L800A38B0
    .word .L800A38AC
    .word .L800A38AC

# @routine battle 800A38FC UpdateAtbGauges
# WHAT IT DOES: Moves the battle's clocks on by one frame.
# HOW: While both shoulder buttons are held the party's chance to run is counted. Every unit that may act
#      gets its step added to its gauge, four times as much with a full limit. A full gauge queues the turn
#      of an enemy or of a unit that acts by itself, or puts a party member in line for the menu. Then the
#      limit gauges follow their values by four a frame, and the bag takes in what was given back.
# Entry: nothing. Exit: nothing.
.section .text.UpdateAtbGauges, "ax", @progbits
.globl UpdateAtbGauges
UpdateAtbGauges:
    addiu $sp, $sp, -0x30
    sw $s0, 0x10($sp)
    lui $s0, %hi(heldButtons)
    lhu $s0, %lo(heldButtons)($s0)
    addu $a0, $zero, $zero
    sw $ra, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    jal RunBattleEvents
     sw $s1, 0x14($sp)
    lui $v0, %hi(battleTimeStopped)
    lhu $v0, %lo(battleTimeStopped)($v0)
    nop
    ori $v0, $v0, 0x1
    lui $at, %hi(battleTimeStopped)
    sh $v0, %lo(battleTimeStopped)($at)
    jal AreTurnGaugesStopped
     nop
    bne $v0, $zero, .L800A3BE8
     nop
    lui $v0, %hi(battleTimeStopped)
    lhu $v0, %lo(battleTimeStopped)($v0)
    lui $v1, %hi(D_800F7DB2)
    lhu $v1, %lo(D_800F7DB2)($v1)
    andi $v0, $v0, 0xFFFE
    lui $at, %hi(battleTimeStopped)
    sh $v0, %lo(battleTimeStopped)($at)
    beq $v1, $zero, .L800A3A74
     nop
    lui $v0, %hi(D_800F7DB6)
    lhu $v0, %lo(D_800F7DB6)($v0)
    nop
    bne $v1, $v0, .L800A3A74
     andi $v1, $s0, 0xC
    ori $v0, $zero, 0xC
    bne $v1, $v0, .L800A39B4
     nop
    lui $v0, %hi(D_800F7DAE)
    lhu $v0, %lo(D_800F7DAE)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_800F7DAE)
    sh $v0, %lo(D_800F7DAE)($at)
.L800A39B4:
    lui $v0, %hi(D_800F7DB0)
    lhu $v0, %lo(D_800F7DB0)($v0)
    lui $a0, %hi(D_800F7DB4)
    lhu $a0, %lo(D_800F7DB4)($a0)
    lui $v1, %hi(D_800F7DA6)
    lhu $v1, %lo(D_800F7DA6)($v1)
    addiu $a1, $v0, 0x1
    addu $a0, $a0, $v1
    andi $v0, $a0, 0xFFFF
    sltiu $v0, $v0, 0x2001
    lui $at, %hi(D_800F7DB0)
    sh $a1, %lo(D_800F7DB0)($at)
    lui $at, %hi(D_800F7DB4)
    sh $a0, %lo(D_800F7DB4)($at)
    bne $v0, $zero, .L800A3A74
     addiu $v0, $a0, -0x2000
    lui $at, %hi(D_800F7DB4)
    sh $v0, %lo(D_800F7DB4)($at)
    lui $v0, %hi(D_800F7DAE)
    lhu $v0, %lo(D_800F7DAE)($v0)
    andi $v1, $a1, 0xFFFF
    sll $v0, $v0, 1
    slt $v1, $v1, $v0
    beq $v1, $zero, .L800A3A64
     nop
    lui $v0, %hi(D_800F7DD0)
    lhu $v0, %lo(D_800F7DD0)($v0)
    nop
    sltiu $v0, $v0, 0x4000
    bne $v0, $zero, .L800A3A4C
     ori $v0, $zero, 0x1
    lui $v1, %hi(D_800F7DC8)
    lhu $v1, %lo(D_800F7DC8)($v1)
    nop
    beq $v1, $v0, .L800A3A4C
     ori $v0, $zero, 0x3
    bne $v1, $v0, .L800A3A64
     nop
.L800A3A4C:
    lui $v1, %hi(D_800F7DB2)
    addiu $v1, $v1, %lo(D_800F7DB2)
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x0($v1)
.L800A3A64:
    lui $at, %hi(D_800F7DB0)
    sh $zero, %lo(D_800F7DB0)($at)
    lui $at, %hi(D_800F7DAE)
    sh $zero, %lo(D_800F7DAE)($at)
.L800A3A74:
    jal AddBattleTime
     addu $s1, $zero, $zero
    ori $s6, $zero, 0xFFFF
    addu $s2, $zero, $zero
    addu $s5, $zero, $zero
    lui $s4, %hi(battleWork)
    addiu $s4, $s4, %lo(battleWork)
    addu $s0, $s4, $zero
.L800A3A94:
    lui $v0, %hi(D_8016375A)
    lhu $v0, %lo(D_8016375A)($v0)
    lui $v1, %hi(D_80163768)
    lhu $v1, %lo(D_80163768)($v1)
    ori $v0, $v0, 0x3F0
    ori $v1, $v1, 0x7
    and $v0, $v0, $v1
    srav $v0, $v0, $s1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A3BCC
     nop
    lhu $v1, 0x4($s0)
    lhu $a0, 0x2($s0)
    beq $v1, $s6, .L800A3BCC
     addu $s3, $s0, $zero
    lhu $v0, 0x8($s0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A3AE8
     nop
    sll $a0, $a0, 2
.L800A3AE8:
    lhu $v0, 0x2212($s4)
    nop
    srav $v0, $v0, $s1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A3B04
     nop
    addu $a0, $zero, $zero
.L800A3B04:
    addu $v1, $v1, $a0
    slt $v0, $s6, $v1
    beq $v0, $zero, .L800A3B18
     nop
    ori $v1, $zero, 0xFFFF
.L800A3B18:
    bne $v1, $s6, .L800A3BCC
     sh $v1, 0x4($s0)
    slti $v0, $s1, 0x3
    beq $v0, $zero, .L800A3B48
     sra $a0, $s2, 16
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $s5
    lw $v0, %lo(D_800F83E4)($at)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L800A3B50
     nop
.L800A3B48:
    j .L800A3B7C
     addiu $a1, $zero, -0x1
.L800A3B50:
    lhu $v0, 0x220C($s4)
    nop
    srav $v0, $v0, $s1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A3B90
     nop
    jal GetFirstCommand
     addu $a0, $s1, $zero
    sra $a0, $s2, 16
    sll $v0, $v0, 16
    sra $a1, $v0, 16
.L800A3B7C:
    addu $a2, $zero, $zero
    jal QueuePlayerCommand
     addu $a3, $zero, $zero
    j .L800A3BAC
     nop
.L800A3B90:
    jal AddReadyActor
     addu $a0, $s1, $zero
    ori $v0, $zero, 0x1
    lhu $v1, 0x21F4($s4)
    sllv $v0, $v0, $s1
    or $v1, $v1, $v0
    sh $v1, 0x21F4($s4)
.L800A3BAC:
    lhu $v0, 0x8($s3)
    lui $v1, %hi(battleMenuState)
    lw $v1, %lo(battleMenuState)($v1)
    andi $v0, $v0, 0xFFFE
    ori $v1, $v1, 0x2
    sh $v0, 0x8($s3)
    lui $at, %hi(battleMenuState)
    sw $v1, %lo(battleMenuState)($at)
.L800A3BCC:
    lui $v0, 0x1
    addu $s2, $s2, $v0
    addiu $s5, $s5, 0x68
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0xA
    bne $v0, $zero, .L800A3A94
     addiu $s0, $s0, 0x44
.L800A3BE8:
    jal UpdateMemberGauges
     addu $s1, $zero, $zero
    lui $s5, %hi(D_800F83D0)
    addiu $s5, $s5, %lo(D_800F83D0)
    addu $s4, $zero, $zero
    addu $s3, $zero, $zero
.L800A3C00:
    lui $v0, %hi(memberBattleRecords)
    addiu $v0, $v0, %lo(memberBattleRecords)
    addu $s2, $s3, $v0
    lui $at, %hi(D_800F5E6A)
    addu $at, $at, $s4
    lhu $a0, %lo(D_800F5E6A)($at)
    lhu $v1, 0x1A($s2)
    lhu $v0, 0x0($s5)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L800A3C84
     srl $s0, $v1, 8
    lui $a0, %hi(countdownFrames)
    lw $a0, %lo(countdownFrames)($a0)
    lhu $v1, 0x4($s5)
    sll $v0, $a0, 8
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A3C54
     nop
    break 7
.L800A3C54:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A3C6C
     lui $at, 0x8000
    bne $v0, $at, .L800A3C6C
     nop
    break 6
.L800A3C6C:
    mflo $a0
    nop
    slti $v0, $a0, 0x100
    bne $v0, $zero, .L800A3C88
     slt $v0, $s0, $a0
    ori $a0, $zero, 0xFF
.L800A3C84:
    slt $v0, $s0, $a0
.L800A3C88:
    beq $v0, $zero, .L800A3CCC
     addiu $s0, $s0, 0x4
    slt $v0, $a0, $s0
    beq $v0, $zero, .L800A3CA0
     ori $v0, $zero, 0xFF
    addu $s0, $a0, $zero
.L800A3CA0:
    bne $s0, $v0, .L800A3CC8
     sll $v0, $s0, 8
    jal ReadyLimitCommand
     addu $a0, $s1, $zero
    ori $a0, $zero, 0x1
    addu $a1, $s1, $zero
    ori $a2, $zero, 0x1
    jal QueueBattleEvent
     addu $a3, $zero, $zero
    sll $v0, $s0, 8
.L800A3CC8:
    sh $v0, 0x1A($s2)
.L800A3CCC:
    addiu $s4, $s4, 0x34
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L800A3C00
     addiu $s3, $s3, 0x440
    addu $s1, $zero, $zero
    addu $a0, $zero, $zero
    addu $v1, $zero, $zero
.L800A3CEC:
    lui $at, %hi(D_800F5BBC)
    addu $at, $at, $a0
    lhu $v0, %lo(D_800F5BBC)($at)
    addiu $a0, $a0, 0x44
    addiu $s1, $s1, 0x1
    lui $at, %hi(D_8009D864)
    addu $at, $at, $v1
    sh $v0, %lo(D_8009D864)($at)
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L800A3CEC
     addiu $v1, $v1, 0x440
    jal PutBackReturnedItems
     nop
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

# @routine battle 800A3D4C QueueBattleAction
# WHAT IT DOES: Puts an action in the queue.
# HOW: The first free entry takes it with the next number of its priority. For a turn of a unit the mark
#      of defending is cleared, and set again when the action is to defend.
# Entry: the action; its number is filled in. Exit: nothing.
.section .text.QueueBattleAction, "ax", @progbits
.globl QueueBattleAction
QueueBattleAction:
    addu $t0, $a0, $zero
    lbu $a2, 0x0($t0)
    ori $a0, $zero, 0xFF
    addiu $t2, $zero, -0x21
    lui $t1, %hi(D_800F6934)
    addiu $t1, $t1, %lo(D_800F6934)
    addu $a3, $t1, $zero
    addu $v1, $zero, $zero
.L800A3D6C:
    lui $at, %hi(D_800F6934)
    addu $at, $at, $v1
    lbu $v0, %lo(D_800F6934)($at)
    nop
    bne $v0, $a0, .L800A3E84
     addiu $v1, $v1, 0x8
    lui $at, %hi(D_800F6B9B)
    addu $at, $at, $a2
    lbu $v0, %lo(D_800F6B9B)($at)
    nop
    sb $v0, 0x1($t0)
    lwl $v0, 0x3($t0)
    lwr $v0, 0x0($t0)
    lwl $v1, 0x7($t0)
    lwr $v1, 0x4($t0)
    swl $v0, 0x3($a3)
    swr $v0, 0x0($a3)
    swl $v1, 0x7($a3)
    swr $v1, 0x4($a3)
    lui $at, %hi(D_800F6B9B)
    addu $at, $at, $a2
    lbu $v0, %lo(D_800F6B9B)($at)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_800F6B9B)
    addu $at, $at, $a2
    sb $v0, %lo(D_800F6B9B)($at)
    sh $a2, 0x14AA($t1)
    lbu $v0, 0x0($t0)
    nop
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L800A3E90
     nop
    lb $v1, 0x2($t0)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $v0
    lw $v1, %lo(D_800F83E4)($at)
    nop
    and $v1, $v1, $t2
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $v0
    sw $v1, %lo(D_800F83E4)($at)
    lbu $v0, 0x3($t0)
    ori $v1, $zero, 0x13
    andi $v0, $v0, 0x3F
    bne $v0, $v1, .L800A3E90
     nop
    lb $v0, 0x2($t0)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $v1
    lw $v0, %lo(D_800F83E4)($at)
    nop
    ori $v0, $v0, 0x20
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $v1
    sw $v0, %lo(D_800F83E4)($at)
    j .L800A3E90
     nop
.L800A3E84:
    slti $v0, $v1, 0x200
    bne $v0, $zero, .L800A3D6C
     addiu $a3, $a3, 0x8
.L800A3E90:
    jr $ra
     nop

# @routine battle 800A3E98 QueueBattleCommand
# WHAT IT DOES: Puts an action in the queue, given by its parts.
# HOW: Builds the record and queues it.
# Entry: the unit, the priority, the command, its parameter, the targets. Exit: nothing.
.section .text.QueueBattleCommand, "ax", @progbits
.globl QueueBattleCommand
QueueBattleCommand:
    addiu $sp, $sp, -0x20
    lw $v0, 0x30($sp)
    sb $a0, 0x12($sp)
    addiu $a0, $sp, 0x10
    sw $ra, 0x18($sp)
    sb $a1, 0x10($sp)
    sb $a2, 0x13($sp)
    sh $a3, 0x14($sp)
    jal QueueBattleAction
     sh $v0, 0x16($sp)
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800A3ED0 UpdateBattleTurnState
# WHAT IT DOES: Brings the rules and the picture together before each frame is drawn.
# HOW: A loading error shows a message and nothing else. Otherwise: what the menus asked for is done; when
#      running succeeds the end flag is set and the party turns; messages count down; the player's actions
#      go to the queue. The party's standing animations follow from death, low HP, status and the running
#      buttons. The two counters over a unit's head are worked out from their clocks.
# Entry: nothing. Exit: nothing.
.section .text.UpdateBattleTurnState, "ax", @progbits
.globl UpdateBattleTurnState
UpdateBattleTurnState:
    lui $v0, %hi(countdownFrames)
    lw $v0, %lo(countdownFrames)($v0)
    lui $v1, %hi(heldButtons)
    lhu $v1, %lo(heldButtons)($v1)
    lui $a2, %hi(battle_error)
    lw $a2, %lo(battle_error)($a2)
    addiu $sp, $sp, -0x30
    sw $s2, 0x20($sp)
    addu $s2, $zero, $zero
    sw $ra, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    addiu $v0, $v0, 0x1
    andi $v1, $v1, 0xC
    xori $v1, $v1, 0xC
    lui $at, %hi(countdownFrames)
    sw $v0, %lo(countdownFrames)($at)
    slti $v0, $a2, 0x100
    bne $v0, $zero, .L800A3FB4
     sltiu $s3, $v1, 0x1
    lui $v0, %hi(battle_error_text_time)
    lw $v0, %lo(battle_error_text_time)($v0)
    nop
    addu $a1, $v0, $zero
    addiu $v0, $a1, 0x1
    lui $at, %hi(battle_error_text_time)
    sw $v0, %lo(battle_error_text_time)($at)
    bgez $a1, .L800A3F50
     lui $v0, 0x5555
    addiu $a1, $a1, 0x1F
.L800A3F50:
    ori $v0, $v0, 0x5556
    sra $a0, $a1, 5
    mult $a0, $v0
    lui $v1, %hi(currentBattleFormation)
    lw $v1, %lo(currentBattleFormation)($v1)
    andi $v0, $a2, 0xFF
    sh $v0, 0x12($sp)
    sh $v1, 0x10($sp)
    sra $v1, $a1, 31
    mfhi $t3
    subu $v1, $t3, $v1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    jal GetBattleText
     addiu $a0, $a0, 0x6E
    addu $a0, $v0, $zero
    jal MakeBattleMessage
     addiu $a1, $sp, 0x10
    addiu $v0, $v0, 0x100
    sll $v0, $v0, 16
    jal ShowBattleMessage
     sra $a0, $v0, 16
    j .L800A432C
     nop
.L800A3FB4:
    jal BattleRandomWord
     addu $s1, $zero, $zero
    lui $at, %hi(D_800F7DD0)
    sh $v0, %lo(D_800F7DD0)($at)
    jal RunBattleEvents
     ori $a0, $zero, 0x1
    ori $a2, $zero, 0x1
    addu $a0, $zero, $zero
    lui $a1, %hi(D_800F83BC)
    lhu $a1, %lo(D_800F83BC)($a1)
.L800A3FDC:
    sllv $v1, $a2, $s1
    and $v0, $a1, $v1
    beq $v0, $zero, .L800A4008
     nop
    lui $at, %hi(D_800F5BBA)
    addu $at, $at, $a0
    lhu $v0, %lo(D_800F5BBA)($at)
    nop
    bne $v0, $zero, .L800A4008
     nop
    or $s2, $s2, $v1
.L800A4008:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L800A3FDC
     addiu $a0, $a0, 0x44
    lui $a1, %hi(D_800F83C6)
    addiu $a1, $a1, %lo(D_800F83C6)
    lhu $a0, 0x0($a1)
    nop
    bne $a0, $zero, .L800A40E4
     nop
    beq $s3, $zero, .L800A40E4
     nop
    lui $v0, %hi(D_8016376A)
    lhu $v0, %lo(D_8016376A)($v0)
    nop
    andi $v0, $v0, 0x8
    bne $v0, $zero, .L800A40DC
     nop
    lui $v0, %hi(D_800F83BC)
    lhu $v0, %lo(D_800F83BC)($v0)
    nop
    beq $s2, $v0, .L800A40DC
     nop
    lui $v0, %hi(D_80163780)
    lhu $v0, %lo(D_80163780)($v0)
    nop
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L800A40DC
     nop
    lui $v0, %hi(D_800F7DB6)
    lhu $v0, %lo(D_800F7DB6)($v0)
    lui $v1, %hi(D_800F7DB2)
    lhu $v1, %lo(D_800F7DB2)($v1)
    nop
    beq $v0, $v1, .L800A40C4
     nop
    bne $v1, $zero, .L800A40C4
     ori $v0, $a0, 0x4
    sh $v0, 0x0($a1)
    ori $v1, $zero, 0xD
    ori $v0, $zero, 0xD0
.L800A40AC:
    lui $at, %hi(D_800F83F6)
    addu $at, $at, $v0
    sb $v1, %lo(D_800F83F6)($at)
    addiu $v0, $v0, -0x68
    bgez $v0, .L800A40AC
     nop
.L800A40C4:
    lui $v0, %hi(D_800F7DB2)
    lhu $v0, %lo(D_800F7DB2)($v0)
    lui $at, %hi(D_800F7DB6)
    sh $v0, %lo(D_800F7DB6)($at)
    j .L800A40E4
     nop
.L800A40DC:
    jal ShowBattleMessage
     ori $a0, $zero, 0x36
.L800A40E4:
    lui $s0, %hi(D_800F7DC0)
    addiu $s0, $s0, %lo(D_800F7DC0)
    lhu $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L800A411C
     nop
    lui $a0, %hi(D_800F7DBE)
    lh $a0, %lo(D_800F7DBE)($a0)
    jal ShowBattleMessage
     nop
    lhu $v0, 0x0($s0)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x0($s0)
.L800A411C:
    lui $v1, %hi(playerCommandRead)
    lw $v1, %lo(playerCommandRead)($v1)
    lui $v0, %hi(playerCommandWrite)
    lw $v0, %lo(playerCommandWrite)($v0)
    nop
    beq $v1, $v0, .L800A4180
     addu $s1, $zero, $zero
    lui $s0, %hi(playerCommands)
    addiu $s0, $s0, %lo(playerCommands)
.L800A4140:
    lui $a0, %hi(playerCommandRead)
    lw $a0, %lo(playerCommandRead)($a0)
    nop
    sll $a0, $a0, 3
    jal QueueBattleAction
     addu $a0, $a0, $s0
    lui $v0, %hi(playerCommandRead)
    lw $v0, %lo(playerCommandRead)($v0)
    lui $v1, %hi(playerCommandWrite)
    lw $v1, %lo(playerCommandWrite)($v1)
    addiu $v0, $v0, 0x1
    andi $v0, $v0, 0xF
    lui $at, %hi(playerCommandRead)
    sw $v0, %lo(playerCommandRead)($at)
    bne $v0, $v1, .L800A4140
     addu $s1, $zero, $zero
.L800A4180:
    lui $t2, 0xE20
    ori $t2, $t2, 0x8C
    lui $t1, %hi(actorValues)
    addiu $t1, $t1, %lo(actorValues)
    addu $a3, $t1, $zero
    lui $a2, %hi(memberBattleRecords)
    addiu $a2, $a2, %lo(memberBattleRecords)
    addu $t0, $zero, $zero
.L800A41A0:
    lh $v0, 0x10($a2)
    lbu $a0, 0x16($a3)
    sll $v1, $v0, 2
    lh $v0, 0x12($a2)
    lui $at, %hi(D_801636C4)
    addu $at, $at, $t0
    lw $a1, %lo(D_801636C4)($at)
    slt $v1, $v1, $v0
    andi $v0, $a1, 0x1
    beq $v0, $zero, .L800A41D4
     nop
    j .L800A4218
     ori $a0, $zero, 0x2
.L800A41D4:
    lhu $v0, -0x1A($t1)
    nop
    bne $v0, $zero, .L800A4218
     nop
    bne $a0, $zero, .L800A4218
     nop
    bne $v1, $zero, .L800A41FC
     and $v0, $a1, $t2
    beq $v0, $zero, .L800A4200
     nop
.L800A41FC:
    ori $a0, $zero, 0x1
.L800A4200:
    beq $s3, $zero, .L800A4218
     srav $v0, $s2, $s1
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800A4218
     nop
    ori $a0, $zero, 0xD
.L800A4218:
    sb $a0, 0x10($a3)
    addiu $a3, $a3, 0x68
    addiu $a2, $a2, 0x440
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L800A41A0
     addiu $t0, $t0, 0x10
    addu $s1, $zero, $zero
    addu $s2, $zero, $zero
    addu $s4, $zero, $zero
.L800A4240:
    lui $v0, %hi(battleWork)
    addiu $v0, $v0, %lo(battleWork)
    addu $s3, $s4, $v0
    lui $at, %hi(D_801636C4)
    addu $at, $at, $s2
    lw $v0, %lo(D_801636C4)($at)
    lui $v1, 0x20
    and $v0, $v0, $v1
    beq $v0, $zero, .L800A4290
     ori $s0, $zero, 0xFF
    lbu $s0, 0x12($s3)
    ori $v0, $zero, 0xFF
    beq $s0, $v0, .L800A4284
     nop
    jal GetCountdownTimePassed
     addu $a0, $s1, $zero
    subu $s0, $s0, $v0
.L800A4284:
    bgez $s0, .L800A4290
     nop
    addu $s0, $zero, $zero
.L800A4290:
    lui $at, %hi(D_801636C4)
    addu $at, $at, $s2
    lw $v0, %lo(D_801636C4)($at)
    lui $at, %hi(D_801636BA)
    addu $at, $at, $s2
    sb $s0, %lo(D_801636BA)($at)
    andi $v0, $v0, 0x2000
    beq $v0, $zero, .L800A42D4
     ori $s0, $zero, 0xFF
    jal GetCountdownTimePassed
     addu $a0, $s1, $zero
    lbu $v1, 0x13($s3)
    nop
    subu $s0, $v1, $v0
    bgez $s0, .L800A42D4
     nop
    addu $s0, $zero, $zero
.L800A42D4:
    lui $at, %hi(D_801636BB)
    addu $at, $at, $s2
    sb $s0, %lo(D_801636BB)($at)
    addiu $s2, $s2, 0x10
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0xA
    bne $v0, $zero, .L800A4240
     addiu $s4, $s4, 0x44
    addu $s1, $zero, $zero
    addu $a0, $zero, $zero
    addu $v1, $zero, $zero
.L800A4300:
    lui $at, %hi(D_800F83F0)
    addu $at, $at, $a0
    lbu $v0, %lo(D_800F83F0)($at)
    addiu $a0, $a0, 0x68
    addiu $s1, $s1, 0x1
    lui $at, %hi(D_801636B9)
    addu $at, $at, $v1
    sb $v0, %lo(D_801636B9)($at)
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L800A4300
     addiu $v1, $v1, 0x10
.L800A432C:
    lw $ra, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine battle 800A4350 QueuePlayerCommand
# WHAT IT DOES: Hands a unit's chosen action over from the menus to the rules.
# HOW: The actions wait in a ring of 16; when it is full the action is lost. A limit goes one priority
#      earlier. An item is set aside so that no one else can use it. The unit leaves the line for the menu.
# Entry: the unit, the command, its parameter, the targets. Exit: nothing.
.section .text.QueuePlayerCommand, "ax", @progbits
.globl QueuePlayerCommand
QueuePlayerCommand:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(playerCommandWrite)
    lw $a0, %lo(playerCommandWrite)($a0)
    lui $v1, %hi(playerCommandRead)
    lw $v1, %lo(playerCommandRead)($v1)
    addu $t0, $a1, $zero
    addiu $v0, $a0, 0x1
    andi $v0, $v0, 0xF
    beq $v1, $v0, .L800A446C
     sw $ra, 0x14($sp)
    sll $v1, $a0, 3
    lui $v0, %hi(playerCommands)
    addiu $v0, $v0, %lo(playerCommands)
    addu $a0, $v1, $v0
    sll $v0, $a1, 16
    sra $v0, $v0, 16
    ori $v1, $zero, 0x14
    bne $v0, $v1, .L800A43A8
     ori $v0, $zero, 0x6
    ori $v0, $zero, 0x5
.L800A43A8:
    sb $v0, 0x0($a0)
    sll $v0, $t0, 16
    sra $v1, $v0, 16
    ori $v0, $zero, 0x8
    sb $s0, 0x2($a0)
    sb $t0, 0x3($a0)
    sh $a2, 0x4($a0)
    beq $v1, $v0, .L800A43F4
     sh $a3, 0x6($a0)
    slti $v0, $v1, 0x9
    beq $v0, $zero, .L800A43E8
     ori $v0, $zero, 0x4
    beq $v1, $v0, .L800A43F8
     sll $a0, $s0, 16
    j .L800A440C
     sll $s0, $s0, 16
.L800A43E8:
    ori $v0, $zero, 0x17
    bne $v1, $v0, .L800A4408
     nop
.L800A43F4:
    sll $a0, $s0, 16
.L800A43F8:
    sra $a0, $a0, 16
    sll $a1, $a2, 16
    jal ReserveBattleItem
     sra $a1, $a1, 16
.L800A4408:
    sll $s0, $s0, 16
.L800A440C:
    sra $s0, $s0, 16
    jal GetControllingMember
     addu $a0, $s0, $zero
    jal RemoveReadyActor
     addu $a0, $v0, $zero
    lui $a1, %hi(D_800F7DAC)
    addiu $a1, $a1, %lo(D_800F7DAC)
    ori $a0, $zero, 0x1
    sllv $a0, $a0, $s0
    lhu $v0, 0x0($a1)
    nor $v1, $zero, $a0
    and $v0, $v0, $v1
    sh $v0, 0x0($a1)
    lui $v0, %hi(D_800F7DC2)
    lhu $v0, %lo(D_800F7DC2)($v0)
    lui $v1, %hi(playerCommandWrite)
    lw $v1, %lo(playerCommandWrite)($v1)
    or $v0, $v0, $a0
    addiu $v1, $v1, 0x1
    andi $v1, $v1, 0xF
    lui $at, %hi(D_800F7DC2)
    sh $v0, %lo(D_800F7DC2)($at)
    lui $at, %hi(playerCommandWrite)
    sw $v1, %lo(playerCommandWrite)($at)
.L800A446C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A4480 CopyHpMpToDisplay
# WHAT IT DOES: Brings the HP and MP the menu shows up to date.
# HOW: Copies them for all ten units.
# Entry: nothing. Exit: nothing.
.section .text.CopyHpMpToDisplay, "ax", @progbits
.globl CopyHpMpToDisplay
CopyHpMpToDisplay:
    addu $a1, $zero, $zero
    addu $a0, $zero, $zero
    addu $v1, $zero, $zero
.L800A448C:
    lui $at, %hi(D_800F840C)
    addu $at, $at, $a0
    lw $v0, %lo(D_800F840C)($at)
    addiu $a1, $a1, 0x1
    lui $at, %hi(D_800F5BF4)
    addu $at, $at, $v1
    sh $v0, %lo(D_800F5BF4)($at)
    lui $at, %hi(D_800F8408)
    addu $at, $at, $a0
    lhu $v0, %lo(D_800F8408)($at)
    addiu $a0, $a0, 0x68
    lui $at, %hi(D_800F5BF6)
    addu $at, $at, $v1
    sh $v0, %lo(D_800F5BF6)($at)
    slti $v0, $a1, 0xA
    bne $v0, $zero, .L800A448C
     addiu $v1, $v1, 0x44
    jr $ra
     nop

# @routine battle 800A44D8 GetControllingMember
# WHAT IT DOES: Finds the party member behind an enemy that is under control.
# HOW: Looks for the member that controls it. All other units stand for themselves.
# Entry: the unit. Exit: the party member, or the unit given.
.section .text.GetControllingMember, "ax", @progbits
.globl GetControllingMember
GetControllingMember:
    slti $v0, $a0, 0x4
    bne $v0, $zero, .L800A4538
     nop
    lui $v0, %hi(D_800F7DCA)
    lhu $v0, %lo(D_800F7DCA)($v0)
    nop
    srav $v0, $v0, $a0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A4538
     nop
    addu $v1, $zero, $zero
    addu $a1, $zero, $zero
.L800A4508:
    lui $at, %hi(D_800F5E66)
    addu $at, $at, $a1
    lbu $v0, %lo(D_800F5E66)($at)
    nop
    bne $v0, $a0, .L800A4528
     nop
    j .L800A4538
     addu $a0, $v1, $zero
.L800A4528:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L800A4508
     addiu $a1, $a1, 0x34
.L800A4538:
    jr $ra
     addu $v0, $a0, $zero

# @routine battle 800A4540 UpdateTargetMasks
# WHAT IT DOES: Works out who is there, who can act, who is down and which enemies hide behind others.
# HOW: Four masks come from the flags and the status of the ten units. An enemy is covered while another
#      in a nearer row shares a bit of its cover mask. The nearest row that is left counts as the front;
#      enemies behind it get a mark. In the kind of battle that comes in waves the number of the wave is
#      looked up.
# Entry: nothing. Exit: nothing; sets the masks of battleSetup.
.section .text.UpdateTargetMasks, "ax", @progbits
.globl UpdateTargetMasks
UpdateTargetMasks:
    addiu $sp, $sp, -0x10
    addu $t3, $zero, $zero
    sw $s2, 0x8($sp)
    addu $s2, $zero, $zero
    sw $s1, 0x4($sp)
    addu $s1, $zero, $zero
    addu $t1, $zero, $zero
    addu $t4, $zero, $zero
    addu $a1, $zero, $zero
    ori $t6, $zero, 0x1
    lui $t5, 0x8000
    lui $t2, %hi(D_800F7DC6)
    addiu $t2, $t2, %lo(D_800F7DC6)
    ori $t0, $zero, 0x3
    addu $a3, $zero, $zero
    sw $s0, 0x0($sp)
.L800A4580:
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $a3
    lw $a2, %lo(D_800F83E4)($at)
    lui $at, %hi(actorValues)
    addu $at, $at, $a3
    lw $v1, %lo(actorValues)($at)
    andi $v0, $a2, 0x8
    beq $v0, $zero, .L800A45A8
     sllv $a0, $t6, $a1
    or $t3, $t3, $a0
.L800A45A8:
    andi $v0, $a2, 0x10
    beq $v0, $zero, .L800A45B8
     andi $v0, $v1, 0x4000
    or $s1, $s1, $a0
.L800A45B8:
    beq $v0, $zero, .L800A45C4
     andi $v0, $v1, 0x1
    or $t1, $t1, $a0
.L800A45C4:
    beq $v0, $zero, .L800A45D0
     and $v0, $v1, $t5
    or $t4, $t4, $a0
.L800A45D0:
    beq $v0, $zero, .L800A45F4
     nop
    lhu $v0, 0x0($t2)
    nop
    beq $v0, $zero, .L800A45F0
     nop
    bne $v0, $t0, .L800A45F4
     nop
.L800A45F0:
    or $t4, $t4, $a0
.L800A45F4:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0xA
    bne $v0, $zero, .L800A4580
     addiu $a3, $a3, 0x68
    ori $t9, $zero, 0xFFFF
    andi $s0, $t3, 0xFFFF
    lui $t0, %hi(D_800F8584)
    addiu $t0, $t0, %lo(D_800F8584)
    ori $t7, $zero, 0x1A0
    ori $t6, $zero, 0x4
    addu $t5, $zero, $zero
    lui $at, %hi(D_800F7DCE)
    sh $t1, %lo(D_800F7DCE)($at)
    lui $at, %hi(targetable_actors)
    sh $t3, %lo(targetable_actors)($at)
    lui $at, %hi(D_80163768)
    sh $s1, %lo(D_80163768)($at)
    lui $at, %hi(dead_actors)
    sh $t4, %lo(dead_actors)($at)
.L800A4640:
    ori $v0, $zero, 0x1
    sllv $v0, $v0, $t6
    addu $t8, $v0, $zero
    and $v0, $t3, $v0
    andi $v0, $v0, 0xFFFF
    beq $v0, $zero, .L800A471C
     addu $a3, $zero, $zero
    addu $a0, $zero, $zero
    addu $a2, $zero, $zero
    ori $a1, $zero, 0x1A0
    addiu $v1, $zero, -0x841
    lui $at, %hi(D_800F842E)
    addu $at, $at, $t7
    lbu $t2, %lo(D_800F842E)($at)
    lw $v0, 0x0($t0)
    andi $t1, $t2, 0xFFFF
    and $v0, $v0, $v1
    sw $v0, 0x0($t0)
.L800A4688:
    addiu $v0, $a0, 0x4
    srav $v0, $s0, $v0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A46CC
     nop
    lui $at, %hi(D_800F842E)
    addu $at, $at, $a1
    lbu $v0, %lo(D_800F842E)($at)
    nop
    sltu $v0, $v0, $t1
    beq $v0, $zero, .L800A46CC
     nop
    lui $at, %hi(D_80163662)
    addu $at, $at, $a2
    lhu $v0, %lo(D_80163662)($at)
    nop
    or $a3, $a3, $v0
.L800A46CC:
    addiu $a2, $a2, 0x10
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x6
    bne $v0, $zero, .L800A4688
     addiu $a1, $a1, 0x68
    lui $at, %hi(D_80163662)
    addu $at, $at, $t5
    lhu $v0, %lo(D_80163662)($at)
    nop
    and $v0, $v0, $a3
    beq $v0, $zero, .L800A470C
     andi $v1, $t2, 0xFFFF
    lw $v0, 0x0($t0)
    or $s2, $s2, $t8
    ori $v0, $v0, 0x800
    sw $v0, 0x0($t0)
.L800A470C:
    slt $v0, $v1, $t9
    beq $v0, $zero, .L800A471C
     nop
    addu $t9, $v1, $zero
.L800A471C:
    addiu $t0, $t0, 0x68
    addiu $t7, $t7, 0x68
    addiu $t6, $t6, 0x1
    lui $v0, %hi(D_800F87F4)
    addiu $v0, $v0, %lo(D_800F87F4)
    slt $v0, $t0, $v0
    bne $v0, $zero, .L800A4640
     addiu $t5, $t5, 0x10
    addu $a1, $zero, $zero
    andi $a0, $t3, 0xFFFF
    ori $v1, $zero, 0x1A0
.L800A4748:
    addiu $v0, $a1, 0x4
    srav $v0, $a0, $v0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A4794
     nop
    lui $at, %hi(D_800F842E)
    addu $at, $at, $v1
    lbu $v0, %lo(D_800F842E)($at)
    nop
    beq $v0, $t9, .L800A4794
     nop
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $v1
    lw $v0, %lo(D_800F83E4)($at)
    nop
    ori $v0, $v0, 0x40
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $v1
    sw $v0, %lo(D_800F83E4)($at)
.L800A4794:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x6
    bne $v0, $zero, .L800A4748
     addiu $v1, $v1, 0x68
    lui $a2, %hi(D_8016375C)
    addiu $a2, $a2, %lo(D_8016375C)
    xor $v0, $t3, $s2
    nor $v1, $zero, $t4
    andi $v1, $v1, 0xF
    sh $v0, 0x0($a2)
    or $v0, $s1, $t3
    andi $v0, $v0, 0x3F0
    lui $a0, %hi(D_800F83AE)
    lhu $a0, %lo(D_800F83AE)($a0)
    or $v1, $v1, $v0
    and $a0, $a0, $v1
    lui $v1, %hi(D_800F7DC8)
    lhu $v1, %lo(D_800F7DC8)($v1)
    ori $v0, $zero, 0x4
    lui $at, %hi(D_8016375E)
    sh $t3, %lo(D_8016375E)($at)
    lui $at, %hi(D_8016375A)
    sh $a0, %lo(D_8016375A)($at)
    bne $v1, $v0, .L800A482C
     andi $a0, $a0, 0x3F0
    addu $a1, $zero, $zero
    addiu $a2, $a2, 0x12
    addu $v1, $a2, $zero
.L800A4804:
    lhu $v0, 0x0($v1)
    nop
    and $v0, $a0, $v0
    beq $v0, $zero, .L800A4828
     nop
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x2
    bne $v0, $zero, .L800A4804
     addiu $v1, $v1, 0x4
.L800A4828:
    sh $a1, 0x12($a2)
.L800A482C:
    lw $s2, 0x8($sp)
    lw $s1, 0x4($sp)
    lw $s0, 0x0($sp)
    addiu $sp, $sp, 0x10
    jr $ra
     nop

# @routine battle 800A4A80 IsBattlePictureBusy
# WHAT IT DOES: Says whether the drawing part holds the battle's time.
# HOW: It does not in two states of the picture, when no text and no effect is running.
# Entry: nothing. Exit: 1 or 0.
.section .text.IsBattlePictureBusy, "ax", @progbits
.globl IsBattlePictureBusy
IsBattlePictureBusy:
    lui $v0, %hi(battleShowState)
    lbu $v0, %lo(battleShowState)($v0)
    nop
    addiu $v0, $v0, -0x4
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L800A4AC4
     ori $v1, $zero, 0x1
    lui $v0, %hi(battleMessageFlags)
    lhu $v0, %lo(battleMessageFlags)($v0)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800A4AC4
     nop
    lui $v0, %hi(cinematicEffectActive)
    lbu $v0, %lo(cinematicEffectActive)($v0)
    nop
    sltu $v1, $zero, $v0
.L800A4AC4:
    jr $ra
     addu $v0, $v1, $zero
