# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800AE954 UpdateActorTimeSteps
# WHAT IT DOES: Sets how fast a unit's gauge and timers run.
# HOW: A stopped or dead unit stands still. The normal step is twice the slow one, haste doubles it again. The
#      gauge also follows the speed, for a party member with 50 more, against the party's own. Sleep, stone
#      and paralysis stop the gauge alone. SPECIAL_STATUS counts as stop or paralysis, by its mode.
# Entry: the unit. Exit: nothing.
.section .text.UpdateActorTimeSteps, "ax", @progbits
.globl UpdateActorTimeSteps
UpdateActorTimeSteps:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 3
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s1, 0x14($sp)
    lui $at, %hi(actorValues)
    addu $at, $at, $v0
    lw $s1, %lo(actorValues)($at)
    nop
    bgez $s1, .L800AE9E8
     addu $s3, $zero, $zero
    lui $v1, %hi(D_800F7DC6)
    lhu $v1, %lo(D_800F7DC6)($v1)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800AE9E0
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800AE9CC
     nop
    beq $v1, $zero, .L800AE9D8
     andi $v0, $s1, 0x401
    j .L800AE9EC
     nop
.L800AE9CC:
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L800AE9EC
     andi $v0, $s1, 0x401
.L800AE9D8:
    j .L800AE9E8
     ori $s1, $s1, 0x400
.L800AE9E0:
    lui $v0, 0x200
    or $s1, $s1, $v0
.L800AE9E8:
    andi $v0, $s1, 0x401
.L800AE9EC:
    bne $v0, $zero, .L800AEA24
     slti $v0, $s0, 0x3
    lui $s2, %hi(D_800F7DA6)
    lhu $s2, %lo(D_800F7DA6)($s2)
    andi $v0, $s1, 0x200
    bne $v0, $zero, .L800AEA20
     ori $s3, $zero, 0x22
    sll $s2, $s2, 1
    andi $v0, $s1, 0x100
    beq $v0, $zero, .L800AEA20
     ori $s3, $zero, 0x44
    sll $s2, $s2, 1
    ori $s3, $zero, 0x88
.L800AEA20:
    slti $v0, $s0, 0x3
.L800AEA24:
    beq $v0, $zero, .L800AEA5C
     sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 3
    addu $a0, $s0, $zero
    lui $at, %hi(D_800F83F4)
    addu $at, $at, $v0
    lbu $a1, %lo(D_800F83F4)($at)
    jal ApplyStatBonus
     ori $a2, $zero, 0x5
    j .L800AEA78
     addiu $v0, $v0, 0x32
.L800AEA5C:
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 3
    lui $at, %hi(D_800F83F4)
    addu $at, $at, $v0
    lbu $v0, %lo(D_800F83F4)($at)
.L800AEA78:
    nop
    mult $s2, $v0
    mflo $v1
    lui $v0, %hi(D_800F7DA8)
    lhu $v0, %lo(D_800F7DA8)($v0)
    nop
    div $zero, $v1, $v0
    bne $v0, $zero, .L800AEAA0
     nop
    break 7
.L800AEAA0:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800AEAB8
     lui $at, 0x8000
    bne $v1, $at, .L800AEAB8
     nop
    break 6
.L800AEAB8:
    mflo $v1
    lui $v0, 0x200
    ori $v0, $v0, 0x4004
    and $v0, $s1, $v0
    beq $v0, $zero, .L800AEAD4
     sll $v0, $s0, 4
    addu $v1, $zero, $zero
.L800AEAD4:
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $at, %hi(battleWork)
    addu $at, $at, $v0
    sh $s2, %lo(battleWork)($at)
    lui $at, %hi(D_800F5BBA)
    addu $at, $at, $v0
    sh $v1, %lo(D_800F5BBA)($at)
    lui $at, %hi(D_800F5BC2)
    addu $at, $at, $v0
    sh $s3, %lo(D_800F5BC2)($at)
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800AEB20 StartStatusTimer
# WHAT IT DOES: Starts the timer of a status.
# HOW: A table has the time for each timer. A status without one is left alone.
# Entry: the unit, the status, not used. Exit: nothing.
.section .text.StartStatusTimer, "ax", @progbits
.globl StartStatusTimer
StartStatusTimer:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    jal FindStatusTimer
     addu $a0, $a1, $zero
    addu $a0, $v0, $zero
    bltz $a0, .L800AEB6C
     sll $v0, $s0, 4
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $v1, %hi(D_800F5BC8)
    addiu $v1, $v1, %lo(D_800F5BC8)
    addu $v0, $v0, $v1
    lui $at, %hi(statusTimerLengths)
    addu $at, $at, $a0
    lbu $v1, %lo(statusTimerLengths)($at)
    addu $v0, $v0, $a0
    sb $v1, 0x0($v0)
.L800AEB6C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800AEB80 StopStatusTimer
# WHAT IT DOES: Stops the timer of a status.
# HOW: Sets it to 0. For some of the timers the unit's look is brought up to date.
# Entry: the unit, the status, not used. Exit: nothing.
.section .text.StopStatusTimer, "ax", @progbits
.globl StopStatusTimer
StopStatusTimer:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    jal FindStatusTimer
     addu $a0, $a1, $zero
    addu $a0, $v0, $zero
    bltz $a0, .L800AEBDC
     sll $v0, $s0, 4
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $v1, %hi(D_800F5BC8)
    addiu $v1, $v1, %lo(D_800F5BC8)
    addu $v0, $v0, $v1
    addu $v0, $v0, $a0
    sb $zero, 0x0($v0)
    ori $v0, $zero, 0xD8B
    srav $v0, $v0, $a0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800AEBDC
     nop
    jal QueueStatusRefresh
     addu $a0, $s0, $zero
.L800AEBDC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800AEC10 OnActorDeath
# WHAT IT DOES: Status job: a unit has died.
# HOW: It loses its limit gauge, its changed form, its timers, bonuses and waiting actions, and lets go of the
#      enemy it controls. Stolen gil and a stolen item come back, unless the unit was only removed. For an
#      enemy the controlled unit is read past the end of the party's three records.
# Entry: the unit, the status, whether it came. Exit: nothing.
.section .text.OnActorDeath, "ax", @progbits
.globl OnActorDeath
OnActorDeath:
    addiu $sp, $sp, -0x40
    sw $s1, 0x2C($sp)
    addu $s1, $a0, $zero
    sw $s3, 0x34($sp)
    addu $s3, $a1, $zero
    sw $s4, 0x38($sp)
    addu $s4, $a2, $zero
    slti $v0, $s1, 0x3
    sw $ra, 0x3C($sp)
    sw $s2, 0x30($sp)
    bne $v0, $zero, .L800AEC7C
     sw $s0, 0x28($sp)
    sll $v0, $s1, 1
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    sll $v0, $v0, 3
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $v0
    lw $v1, %lo(D_800F83E4)($at)
    addiu $a0, $zero, -0x19
    and $v1, $v1, $a0
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $v0
    sw $v1, %lo(D_800F83E4)($at)
    j .L800AED48
     sll $v0, $s1, 1
.L800AEC7C:
    sll $v0, $s1, 1
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    addu $s0, $v0, $s1
    sll $s2, $s0, 2
    sll $v0, $s1, 4
    addu $v0, $v0, $s1
    sll $t0, $v0, 2
    lui $at, %hi(D_800F5E68)
    addu $at, $at, $s2
    sh $zero, %lo(D_800F5E68)($at)
    lui $at, %hi(D_800F5BE1)
    addu $at, $at, $t0
    lbu $v1, %lo(D_800F5BE1)($at)
    nop
    andi $v0, $v1, 0x8
    beq $v0, $zero, .L800AED14
     addu $a0, $s1, $zero
    ori $a1, $zero, 0x3
    addu $a2, $zero, $zero
    addu $a3, $zero, $zero
    andi $v0, $v1, 0xF7
    lui $at, %hi(D_800F5BE1)
    addu $at, $at, $t0
    sb $v0, %lo(D_800F5BE1)($at)
    sll $t0, $s0, 3
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $t0
    lw $v0, %lo(D_800F83E4)($at)
    addiu $v1, $zero, -0x11
    and $v0, $v0, $v1
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $t0
    sw $v0, %lo(D_800F83E4)($at)
    sw $zero, 0x10($sp)
    sw $zero, 0x14($sp)
    jal QueueSingleAnimation
     sw $zero, 0x18($sp)
.L800AED14:
    ori $a0, $zero, 0x2
    addu $a1, $s1, $zero
    ori $a2, $zero, 0x18
    lui $at, %hi(D_800F5E72)
    addu $at, $at, $s2
    lhu $v1, %lo(D_800F5E72)($at)
    sll $v0, $s0, 3
    lui $at, %hi(D_800F8410)
    addu $at, $at, $v0
    sw $v1, %lo(D_800F8410)($at)
    jal QueueBattleEvent
     addu $a3, $zero, $zero
    sll $v0, $s1, 1
.L800AED48:
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    addu $a3, $v0, $s1
    sll $v0, $a3, 2
    lui $at, %hi(D_800F5E66)
    addu $at, $at, $v0
    lbu $a0, %lo(D_800F5E66)($at)
    nop
    slti $v0, $a0, 0x4
    bne $v0, $zero, .L800AEDA8
     lui $v0, 0xFFBF
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    lui $at, %hi(actorValues)
    addu $at, $at, $v1
    lw $a0, %lo(actorValues)($at)
    ori $v0, $v0, 0xFFFF
    and $a0, $a0, $v0
    lui $at, %hi(actorValues)
    addu $at, $at, $v1
    sw $a0, %lo(actorValues)($at)
.L800AEDA8:
    addu $a0, $s1, $zero
    addu $a1, $s3, $zero
    sll $v0, $a3, 3
    lui $at, %hi(D_800F840C)
    addu $at, $at, $v0
    sw $zero, %lo(D_800F840C)($at)
    jal OnSpeedStatusChange
     addu $a2, $s4, $zero
    sll $s0, $s1, 4
    addu $s0, $s0, $s1
    sll $s0, $s0, 2
    sll $v1, $s1, 3
    ori $v0, $zero, 0xFF
    lui $at, %hi(D_800F5BBE)
    addu $at, $at, $s0
    sh $zero, %lo(D_800F5BBE)($at)
    lui $at, %hi(D_800F6B34)
    addu $at, $at, $v1
    sb $v0, %lo(D_800F6B34)($at)
    jal ReturnReservedItems
     addu $a0, $s1, $zero
    ori $a0, $zero, 0xF
    lui $v0, %hi(D_800F5BD7)
    addiu $v0, $v0, %lo(D_800F5BD7)
    addu $s0, $s0, $v0
.L800AEE0C:
    sb $zero, 0x0($s0)
    addiu $a0, $a0, -0x1
    bgez $a0, .L800AEE0C
     addiu $s0, $s0, -0x1
    ori $a0, $zero, 0x7
    sll $v0, $s1, 4
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $v1, %hi(D_800F5BDF)
    addiu $v1, $v1, %lo(D_800F5BDF)
    addu $v0, $v0, $v1
.L800AEE38:
    sb $zero, 0x0($v0)
    addiu $a0, $a0, -0x1
    bgez $a0, .L800AEE38
     addiu $v0, $v0, -0x1
    lui $v0, %hi(D_800F7DCC)
    lhu $v0, %lo(D_800F7DCC)($v0)
    nop
    srav $v0, $v0, $s1
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800AEF1C
     sll $v0, $s1, 1
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    sll $s0, $v0, 3
    lui $at, %hi(D_800F8430)
    addu $at, $at, $s0
    lhu $t0, %lo(D_800F8430)($at)
    nop
    andi $t1, $t0, 0xFFFF
    beq $t1, $zero, .L800AEEC4
     ori $a0, $zero, 0xA
    ori $a1, $zero, 0x54
    ori $a2, $zero, 0x1
    lui $v1, %hi(party_gil)
    addiu $v1, $v1, %lo(party_gil)
    lui $at, %hi(D_800F8430)
    addu $at, $at, $s0
    sh $zero, %lo(D_800F8430)($at)
    lw $v0, 0x0($v1)
    addiu $a3, $sp, 0x20
    sh $t0, 0x20($sp)
    addu $v0, $v0, $t1
    jal ShowBattleTextWithValues
     sw $v0, 0x0($v1)
.L800AEEC4:
    lui $at, %hi(D_800F8432)
    addu $at, $at, $s0
    lhu $t0, %lo(D_800F8432)($at)
    ori $v0, $zero, 0xFFFF
    andi $a3, $t0, 0xFFFF
    beq $a3, $v0, .L800AEF1C
     ori $v0, $zero, 0xFFFF
    addu $a0, $zero, $zero
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    lui $at, %hi(D_800F8432)
    addu $at, $at, $s0
    sh $v0, %lo(D_800F8432)($at)
    lw $a1, 0x0($v1)
    ori $a2, $zero, 0x3
    jal QueueBattleEvent
     sh $t0, 0x22($sp)
    ori $a0, $zero, 0xA
    ori $a1, $zero, 0x52
    ori $a2, $zero, 0x1
    jal ShowBattleTextWithValues
     addiu $a3, $sp, 0x22
.L800AEF1C:
    addu $a0, $zero, $zero
    addu $a1, $s1, $zero
    ori $a2, $zero, 0x2
    jal QueueBattleEvent
     addu $a3, $zero, $zero
    jal QueueStatusRefresh
     addu $a0, $s1, $zero
    addu $a0, $s1, $zero
    jal CancelActorActions
     ori $a1, $zero, 0x1
    lw $ra, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine battle 800AEF68 OnActorRevival
# WHAT IT DOES: Status job: a unit has come back to life.
# HOW: Without HP it gets all of them. Its marks are set again, a death sentence starts its time anew, and
#      berserk is told to the menu.
# Entry: the unit, the status, whether it came. Exit: nothing.
.section .text.OnActorRevival, "ax", @progbits
.globl OnActorRevival
OnActorRevival:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sll $v0, $s1, 1
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    sw $s0, 0x10($sp)
    sll $s0, $v0, 3
    sw $ra, 0x18($sp)
    lui $at, %hi(D_800F840C)
    addu $at, $at, $s0
    lw $v0, %lo(D_800F840C)($at)
    nop
    bne $v0, $zero, .L800AEFC4
     slti $v0, $s1, 0x3
    lui $at, %hi(D_800F8410)
    addu $at, $at, $s0
    lw $v0, %lo(D_800F8410)($at)
    lui $at, %hi(D_800F840C)
    addu $at, $at, $s0
    sw $v0, %lo(D_800F840C)($at)
    slti $v0, $s1, 0x3
.L800AEFC4:
    bne $v0, $zero, .L800AEFEC
     nop
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $s0
    lw $v0, %lo(D_800F83E4)($at)
    nop
    ori $v0, $v0, 0x18
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $s0
    sw $v0, %lo(D_800F83E4)($at)
.L800AEFEC:
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $s0
    lw $v0, %lo(D_800F83E4)($at)
    addiu $v1, $zero, -0x2001
    and $v0, $v0, $v1
    sll $v1, $s1, 4
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $s0
    sw $v0, %lo(D_800F83E4)($at)
    addu $v0, $v1, $s1
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5BE3)
    addu $at, $at, $v0
    lbu $v0, %lo(D_800F5BE3)($at)
    lui $at, %hi(D_801636BC)
    addu $at, $at, $v1
    sb $v0, %lo(D_801636BC)($at)
    jal OnSpeedStatusChange
     addu $a0, $s1, $zero
    lui $at, %hi(actorValues)
    addu $at, $at, $s0
    lw $v0, %lo(actorValues)($at)
    lui $v1, 0x20
    and $v0, $v0, $v1
    beq $v0, $zero, .L800AF060
     addu $a0, $s1, $zero
    ori $a1, $zero, 0x15
    jal StartStatusTimer
     ori $a2, $zero, 0x1
.L800AF060:
    lui $at, %hi(actorValues)
    addu $at, $at, $s0
    lw $v0, %lo(actorValues)($at)
    lui $v1, 0x80
    and $v0, $v0, $v1
    beq $v0, $zero, .L800AF08C
     addu $a0, $zero, $zero
    addu $a1, $s1, $zero
    ori $a2, $zero, 0x8
    jal QueueBattleEvent
     addu $a3, $zero, $zero
.L800AF08C:
    lui $v0, %hi(D_800F7DE0)
    addiu $v0, $v0, %lo(D_800F7DE0)
    ori $v1, $zero, 0x1
    sllv $v1, $v1, $s1
    lhu $a0, 0x0($v0)
    nor $v1, $zero, $v1
    and $a0, $a0, $v1
    sh $a0, 0x0($v0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800AF0C4 LetActorActAgain
# WHAT IT DOES: Status job: a unit may act again.
# HOW: When nothing else holds it back the menu is told, and an action it had to put off is queued.
# Entry: the unit, two values not used. Exit: nothing.
.section .text.LetActorActAgain, "ax", @progbits
.globl LetActorActAgain
LetActorActAgain:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $v0, 0x280
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sll $v1, $v1, 2
    addu $v1, $v1, $s0
    sw $s1, 0x14($sp)
    sll $s1, $v1, 3
    sw $ra, 0x18($sp)
    lui $at, %hi(actorValues)
    addu $at, $at, $s1
    lw $v1, %lo(actorValues)($at)
    ori $v0, $v0, 0x4444
    and $v1, $v1, $v0
    bne $v1, $zero, .L800AF124
     lui $v1, 0x200
    addu $a0, $zero, $zero
    addu $a1, $s0, $zero
    ori $a2, $zero, 0x6
    jal QueueBattleEvent
     addu $a3, $zero, $zero
    lui $v1, 0x200
.L800AF124:
    lui $at, %hi(actorValues)
    addu $at, $at, $s1
    lw $v0, %lo(actorValues)($at)
    ori $v1, $v1, 0x4404
    and $v0, $v0, $v1
    bne $v0, $zero, .L800AF190
     nop
    lui $a0, %hi(D_800F7DC2)
    addiu $a0, $a0, %lo(D_800F7DC2)
    lhu $v0, 0x0($a0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800AF190
     sll $s0, $s0, 3
    lui $at, %hi(D_800F6B34)
    addu $at, $at, $s0
    lbu $v1, %lo(D_800F6B34)($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800AF190
     addiu $a0, $a0, -0x128E
    jal QueueBattleAction
     addu $a0, $s0, $a0
    ori $v0, $zero, 0xFF
    lui $at, %hi(D_800F6B34)
    addu $at, $at, $s0
    sb $v0, %lo(D_800F6B34)($at)
.L800AF190:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800AF1A8 OnControlLoss
# WHAT IT DOES: Status job: a unit acts by itself now.
# HOW: Queues job 8 for the menu.
# Entry: the unit. Exit: nothing.
.section .text.OnControlLoss, "ax", @progbits
.globl OnControlLoss
OnControlLoss:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    addu $a1, $a0, $zero
    addu $a0, $zero, $zero
    ori $a2, $zero, 0x8
    jal QueueBattleEvent
     addu $a3, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800AF1D4 OnControlReturn
# WHAT IT DOES: Status job: a unit no longer acts by itself.
# HOW: Only when neither berserk nor confusion is left. The menu is told, and the unit may act again.
# Entry: the unit, the status, whether it came. Exit: nothing.
.section .text.OnControlReturn, "ax", @progbits
.globl OnControlReturn
OnControlReturn:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s2, 0x18($sp)
    lui $v0, 0x80
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sll $v1, $v1, 2
    addu $v1, $v1, $s0
    sll $v1, $v1, 3
    sw $ra, 0x1C($sp)
    lui $at, %hi(actorValues)
    addu $at, $at, $v1
    lw $v1, %lo(actorValues)($at)
    ori $v0, $v0, 0x40
    and $v1, $v1, $v0
    bne $v1, $zero, .L800AF248
     addu $s2, $a2, $zero
    addu $a0, $zero, $zero
    addu $a1, $s0, $zero
    ori $a2, $zero, 0x9
    jal QueueBattleEvent
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    jal LetActorActAgain
     addu $a2, $s2, $zero
.L800AF248:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800AF264 OnActorHalted
# WHAT IT DOES: Status job: a status came that stops the unit.
# HOW: Sets speed and timer, tells the menu and frees the unit from control. Stone, status 14, also ends sleep,
#      poison, confusion, regeneration and the slow loss of HP.
# Entry: the unit, the status, whether it came. Exit: nothing.
.section .text.OnActorHalted, "ax", @progbits
.globl OnActorHalted
OnActorHalted:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    sw $s1, 0x14($sp)
    sw $ra, 0x1C($sp)
    jal OnSpeedStatusChange
     addu $s1, $a2, $zero
    addu $a0, $s0, $zero
    addu $a1, $s2, $zero
    jal StartStatusTimer
     addu $a2, $s1, $zero
    addu $a0, $zero, $zero
    addu $a1, $s0, $zero
    ori $a2, $zero, 0x4
    jal QueueBattleEvent
     addu $a3, $zero, $zero
    lui $v1, 0xFFBF
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    sll $a0, $v0, 3
    lui $at, %hi(actorValues)
    addu $at, $at, $a0
    lw $v0, %lo(actorValues)($at)
    ori $v1, $v1, 0xFFFF
    and $v1, $v0, $v1
    ori $v0, $zero, 0xE
    lui $at, %hi(actorValues)
    addu $at, $at, $a0
    sw $v1, %lo(actorValues)($at)
    bne $s2, $v0, .L800AF304
     lui $v0, 0xF7FF
    ori $v0, $v0, 0x7FB3
    and $v0, $v1, $v0
    lui $at, %hi(actorValues)
    addu $at, $at, $a0
    sw $v0, %lo(actorValues)($at)
.L800AF304:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800AF320 OnActorReleased
# WHAT IT DOES: Status job: a status that stopped the unit has gone.
# HOW: Sets the speed, stops the timer and lets the unit act again.
# Entry: the unit, the status, whether it came. Exit: nothing.
.section .text.OnActorReleased, "ax", @progbits
.globl OnActorReleased
OnActorReleased:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s2, 0x18($sp)
    sw $ra, 0x1C($sp)
    jal OnSpeedStatusChange
     addu $s2, $a2, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    jal StopStatusTimer
     addu $a2, $s2, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    jal LetActorActAgain
     addu $a2, $s2, $zero
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800AF380 OnMagicStatusChange
# WHAT IT DOES: Status job for silence and frog: what the unit can choose from has changed.
# HOW: Queues job 21 with value 15 for the rules.
# Entry: the unit. Exit: nothing.
.section .text.OnMagicStatusChange, "ax", @progbits
.globl OnMagicStatusChange
OnMagicStatusChange:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    addu $a1, $a0, $zero
    ori $a0, $zero, 0x2
    ori $a2, $zero, 0x15
    jal QueueBattleEvent
     ori $a3, $zero, 0xF
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800AF3AC UpdateHpDrift
# WHAT IT DOES: Status job: sets how the HP of a unit change with time.
# HOW: A 32nd of the most HP is won by regeneration and lost by the opposite status. The status' timer starts
#      or stops.
# Entry: the unit, the status, whether it came. Exit: nothing.
.section .text.UpdateHpDrift, "ax", @progbits
.globl UpdateHpDrift
UpdateHpDrift:
    addiu $sp, $sp, -0x18
    addu $t0, $zero, $zero
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    sw $ra, 0x10($sp)
    lui $at, %hi(D_800F8410)
    addu $at, $at, $v0
    lw $v1, %lo(D_800F8410)($at)
    lui $at, %hi(actorValues)
    addu $at, $at, $v0
    lw $a3, %lo(actorValues)($at)
    nop
    bgez $a3, .L800AF40C
     srl $t1, $v1, 5
    lui $v1, %hi(D_800F7DC6)
    lhu $v1, %lo(D_800F7DC6)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800AF410
     andi $v0, $a3, 0x8000
    lui $v0, 0x800
    or $a3, $a3, $v0
.L800AF40C:
    andi $v0, $a3, 0x8000
.L800AF410:
    beq $v0, $zero, .L800AF41C
     lui $v0, 0x800
    addu $t0, $t0, $t1
.L800AF41C:
    and $v0, $a3, $v0
    beq $v0, $zero, .L800AF42C
     sll $v0, $a0, 4
    subu $t0, $t0, $t1
.L800AF42C:
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5BBE)
    addu $at, $at, $v0
    sh $t0, %lo(D_800F5BBE)($at)
    beq $a2, $zero, .L800AF458
     nop
    jal StartStatusTimer
     nop
    j .L800AF460
     nop
.L800AF458:
    jal StopStatusTimer
     addu $a2, $zero, $zero
.L800AF460:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800AF470 OnReflectGained
# WHAT IT DOES: Status job: Reflect came and turns back three attacks before its last.
# HOW: Sets the count.
# Entry: the unit. Exit: nothing.
.section .text.OnReflectGained, "ax", @progbits
.globl OnReflectGained
OnReflectGained:
    sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    ori $v1, $zero, 0x3
    lui $at, %hi(D_800F5BE0)
    addu $at, $at, $v0
    sb $v1, %lo(D_800F5BE0)($at)
    jr $ra
     nop

# @routine battle 800AF494 OnSpecialStatusChange
# WHAT IT DOES: Status job for SPECIAL_STATUS: does what its mode stands for.
# HOW: Mode 1 drains HP and stops the unit, modes 0 and 3 only stop it. In mode 3 the unit stands in
#      animation 19 as long as it lasts.
# Entry: the unit, the status, whether it came. Exit: nothing.
.section .text.OnSpecialStatusChange, "ax", @progbits
.globl OnSpecialStatusChange
OnSpecialStatusChange:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a2, $zero
    lui $v1, %hi(D_800F7DC6)
    lhu $v1, %lo(D_800F7DC6)($v1)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800AF4F4
     sw $ra, 0x1C($sp)
    slti $v0, $v1, 0x2
    beq $v0, $zero, .L800AF4E0
     nop
    beq $v1, $zero, .L800AF504
     nop
    j .L800AF52C
     nop
.L800AF4E0:
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L800AF504
     nop
    j .L800AF52C
     nop
.L800AF4F4:
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    jal UpdateHpDrift
     addu $a2, $s2, $zero
.L800AF504:
    beq $s2, $zero, .L800AF520
     addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    jal OnActorHalted
     addu $a2, $s2, $zero
    j .L800AF52C
     nop
.L800AF520:
    addu $a1, $s0, $zero
    jal OnActorReleased
     addu $a2, $zero, $zero
.L800AF52C:
    lui $v1, %hi(D_800F7DC6)
    lhu $v1, %lo(D_800F7DC6)($v1)
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L800AF578
     sll $v0, $s1, 1
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    beq $s2, $zero, .L800AF56C
     sll $v1, $v0, 3
    ori $v0, $zero, 0x13
    lui $at, %hi(D_800F83F6)
    addu $at, $at, $v1
    sb $v0, %lo(D_800F83F6)($at)
    j .L800AF578
     nop
.L800AF56C:
    lui $at, %hi(D_800F83F6)
    addu $at, $at, $v1
    sb $zero, %lo(D_800F83F6)($at)
.L800AF578:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800AF594 OnManipulateChange
# WHAT IT DOES: Status job: a unit came under control or is free again.
# HOW: Under control it loses its turn. Free, the party member that controlled it is let go and may act.
# Entry: the unit, the status, whether it came. Exit: nothing.
.section .text.OnManipulateChange, "ax", @progbits
.globl OnManipulateChange
OnManipulateChange:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a2, $zero
    addu $a0, $zero, $zero
    addu $a1, $s2, $zero
    ori $a2, $zero, 0xA
    addu $a3, $s0, $zero
    sw $ra, 0x1C($sp)
    jal QueueBattleEvent
     sw $s1, 0x14($sp)
    beq $s0, $zero, .L800AF5DC
     addu $s1, $zero, $zero
    jal ClearReadyActor
     addu $a0, $s2, $zero
    j .L800AF620
     nop
.L800AF5DC:
    lui $s0, %hi(D_800F5E66)
    addiu $s0, $s0, %lo(D_800F5E66)
.L800AF5E4:
    lbu $v0, 0x0($s0)
    nop
    bne $v0, $s2, .L800AF608
     addu $a0, $zero, $zero
    sb $zero, 0x0($s0)
    addu $a1, $s1, $zero
    ori $a2, $zero, 0x6
    jal QueueBattleEvent
     addu $a3, $zero, $zero
.L800AF608:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L800AF5E4
     addiu $s0, $s0, 0x34
    jal QueueStatusRefresh
     addu $a0, $s2, $zero
.L800AF620:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800AF65C HandleStatusChanges
# WHAT IT DOES: Carries out what follows from every status that came or went since the last look.
# HOW: A dead unit first loses all statuses but a few and those it is immune to. Two tables name the job for a
#      status that comes and for one that goes. A job runs once for a unit, but for numbers 13 and 14, which
#      run for each status.
# Entry: nothing. Exit: 1 when the jobs changed statuses again.
.section .text.HandleStatusChanges, "ax", @progbits
.globl HandleStatusChanges
HandleStatusChanges:
    addiu $sp, $sp, -0x40
    sw $s2, 0x20($sp)
    addu $s2, $zero, $zero
    lui $a2, 0x8000
    ori $a2, $a2, 0x1801
    lui $a0, %hi(actorValues)
    addiu $a0, $a0, %lo(actorValues)
    addu $a1, $zero, $zero
    sw $ra, 0x3C($sp)
    sw $fp, 0x38($sp)
    sw $s7, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sw $zero, 0x10($sp)
.L800AF6A4:
    lw $v1, 0x0($a0)
    nop
    andi $v0, $v1, 0x1
    beq $v0, $zero, .L800AF6D4
     nop
    lui $at, %hi(D_800F5BEC)
    addu $at, $at, $a1
    lw $v0, %lo(D_800F5BEC)($at)
    nop
    or $v0, $v0, $a2
    and $v0, $v1, $v0
    sw $v0, 0x0($a0)
.L800AF6D4:
    addiu $a0, $a0, 0x68
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0xA
    bne $v0, $zero, .L800AF6A4
     addiu $a1, $a1, 0x44
    addu $s2, $zero, $zero
    lui $s6, %hi(actorValues)
    addiu $s6, $s6, %lo(actorValues)
    addiu $s5, $s6, 0x44
    addu $fp, $zero, $zero
.L800AF6FC:
    lw $s4, 0x0($s6)
    lw $a0, 0x0($s5)
    sw $s4, 0x0($s5)
    lui $at, %hi(D_800F83E8)
    addu $at, $at, $fp
    lb $v1, %lo(D_800F83E8)($at)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L800AF7E4
     addu $s3, $zero, $zero
    beq $a0, $s4, .L800AF7C8
     nop
    ori $s1, $zero, 0x1
    xor $s7, $a0, $s4
    addu $s0, $zero, $zero
.L800AF734:
    and $v0, $s1, $s7
    beq $v0, $zero, .L800AF7B8
     and $a2, $s1, $s4
    sltu $a2, $zero, $a2
    beq $a2, $zero, .L800AF760
     nop
    lui $at, %hi(statusStartJobs)
    addu $at, $at, $s0
    lbu $v0, %lo(statusStartJobs)($at)
    j .L800AF774
     andi $a0, $v0, 0xFF
.L800AF760:
    lui $at, %hi(statusEndJobs)
    addu $at, $at, $s0
    lbu $v0, %lo(statusEndJobs)($at)
    nop
    andi $a0, $v0, 0xFF
.L800AF774:
    ori $v0, $zero, 0xFF
    beq $a0, $v0, .L800AF7B8
     ori $v0, $zero, 0x1
    sllv $v0, $v0, $a0
    addiu $v1, $zero, -0x6001
    and $v1, $v0, $v1
    and $v0, $s3, $v1
    bne $v0, $zero, .L800AF7B8
     sll $v0, $a0, 2
    or $s3, $s3, $v1
    lui $a3, %hi(statusChangeRoutines)
    addiu $a3, $a3, %lo(statusChangeRoutines)
    addu $v0, $v0, $a3
    lw $v0, 0x0($v0)
    addu $a0, $s2, $zero
    jalr $v0
     addu $a1, $s0, $zero
.L800AF7B8:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x20
    bne $v0, $zero, .L800AF734
     sll $s1, $s1, 1
.L800AF7C8:
    lw $v1, 0x0($s5)
    lw $v0, 0x0($s6)
    nop
    beq $v1, $v0, .L800AF7E4
     nop
    ori $a3, $zero, 0x1
    sw $a3, 0x10($sp)
.L800AF7E4:
    addiu $s6, $s6, 0x68
    addiu $s5, $s5, 0x68
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0xA
    bne $v0, $zero, .L800AF6FC
     addiu $fp, $fp, 0x68
    lw $v0, 0x10($sp)
    lw $ra, 0x3C($sp)
    lw $fp, 0x38($sp)
    lw $s7, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine battle 800AF834 FindStatusTimer
# WHAT IT DOES: Finds the timer that belongs to a status.
# HOW: Looks through all sixteen; the last one that fits counts.
# Entry: the status. Exit: the timer, -1 when it has none.
.section .text.FindStatusTimer, "ax", @progbits
.globl FindStatusTimer
FindStatusTimer:
    addiu $a2, $zero, -0x1
    addu $a1, $zero, $zero
    addu $v1, $zero, $zero
.L800AF840:
    lui $at, %hi(timedStatusBits)
    addu $at, $at, $v1
    lbu $v0, %lo(timedStatusBits)($at)
    nop
    bne $v0, $a0, .L800AF85C
     nop
    addu $a2, $v1, $zero
.L800AF85C:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x10
    bne $v0, $zero, .L800AF840
     addiu $v1, $v1, 0x1
    jr $ra
     addu $v0, $a2, $zero

# @routine battle 800AF874 GetStatusImmunity
# WHAT IT DOES: Gives the statuses a unit is safe from.
# HOW: Its own ones, more in another form, and what its good statuses keep away. Haste and slow go together,
#      and so do death and a death sentence. An attack that revives may still end a party member's death.
# Entry: the unit, whether its good statuses count, whether the attack revives. Exit: the statuses; none for
#      an attack without HAS_ELEMENTS.
.section .text.GetStatusImmunity, "ax", @progbits
.globl GetStatusImmunity
GetStatusImmunity:
    sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5BE1)
    addu $at, $at, $v0
    lbu $v1, %lo(D_800F5BE1)($at)
    lui $at, %hi(D_800F5BEC)
    addu $at, $at, $v0
    lw $a3, %lo(D_800F5BEC)($at)
    andi $v1, $v1, 0x8
    beq $v1, $zero, .L800AF8AC
     lui $v0, 0x80
    ori $v0, $v0, 0x840
    or $a3, $a3, $v0
.L800AF8AC:
    beq $a1, $zero, .L800AF8FC
     sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $at, %hi(actorValues)
    addu $at, $at, $v0
    lw $v1, %lo(actorValues)($at)
    lui $v0, 0x2000
    and $v0, $v1, $v0
    beq $v0, $zero, .L800AF8E8
     lui $v0, 0x5FFF
    ori $v0, $v0, 0xFFFF
    or $a3, $a3, $v0
.L800AF8E8:
    lui $v0, 0x1000
    and $v0, $v1, $v0
    beq $v0, $zero, .L800AF900
     sll $v0, $a0, 1
    ori $a3, $a3, 0x1
.L800AF8FC:
    sll $v0, $a0, 1
.L800AF900:
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $at, %hi(actorValues)
    addu $at, $at, $v0
    lw $v0, %lo(actorValues)($at)
    lui $v1, 0x100
    and $v0, $v0, $v1
    beq $v0, $zero, .L800AF934
     lui $v0, 0x7FFF
    ori $v0, $v0, 0xFFFF
    or $a3, $a3, $v0
.L800AF934:
    andi $v0, $a3, 0x300
    beq $v0, $zero, .L800AF944
     slti $v0, $a0, 0x3
    ori $a3, $a3, 0x300
.L800AF944:
    beq $v0, $zero, .L800AF958
     nop
    beq $a2, $zero, .L800AF958
     addiu $v0, $zero, -0x2
    and $a3, $a3, $v0
.L800AF958:
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $v0
    lw $v0, %lo(D_800F83E4)($at)
    nop
    andi $v0, $v0, 0x1000
    beq $v0, $zero, .L800AF990
     andi $v0, $a3, 0x1
    ori $a3, $a3, 0x1
    andi $v0, $a3, 0x1
.L800AF990:
    beq $v0, $zero, .L800AF99C
     lui $v0, 0x20
    or $a3, $a3, $v0
.L800AF99C:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v0, 0x6C($v0)
    nop
    andi $v0, $v0, 0x80
    bne $v0, $zero, .L800AF9C0
     nop
    addu $a3, $zero, $zero
.L800AF9C0:
    jr $ra
     addu $v0, $a3, $zero
