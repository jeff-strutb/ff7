# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800AFE98 GetCountdownTimePassed
# WHAT IT DOES: Gives the time that has gathered for a unit's countdowns.
# HOW: In whole ticks of 4096.
# Entry: the unit. Exit: the ticks.
.section .text.GetCountdownTimePassed, "ax", @progbits
.globl GetCountdownTimePassed
GetCountdownTimePassed:
    lui $a1, %hi(gatheredCountdownTime)
    addiu $a1, $a1, %lo(gatheredCountdownTime)
    lui $v1, %hi(battleTimeSet)
    lw $v1, %lo(battleTimeSet)($v1)
    sll $a0, $a0, 2
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    addu $a0, $a0, $v0
    lw $v0, 0x0($a0)
    jr $ra
     sra $v0, $v0, 12

# @routine battle 800AFECC ApplyBattleTimePassed
# WHAT IT DOES: Applies the time gone by to every unit: HP that come or go, and the timers of the statuses.
# HOW: Changes the two sets over and uses up the full one, keeping what is less than a tick. Timer 0 follows
#      the battle's time, timers 2 and 3 the countdown time, the others the unit's own. One that runs out is a
#      job for the rules. A unit that loses its last HP this way dies.
# Entry: nothing. Exit: nothing.
.section .text.ApplyBattleTimePassed, "ax", @progbits
.globl ApplyBattleTimePassed
ApplyBattleTimePassed:
    addiu $sp, $sp, -0x58
    sw $s3, 0x3C($sp)
    addu $s3, $zero, $zero
    lui $t1, %hi(D_800F5FC4)
    addiu $t1, $t1, %lo(D_800F5FC4)
    sw $s7, 0x4C($sp)
    lui $s7, %hi(D_800F8808)
    addiu $s7, $s7, %lo(D_800F8808)
    sw $s4, 0x40($sp)
    addu $s4, $zero, $zero
    lui $v0, %hi(battleTimeSet)
    lw $v0, %lo(battleTimeSet)($v0)
    lui $v1, %hi(gatheredCountdownTime)
    addiu $v1, $v1, %lo(gatheredCountdownTime)
    sw $ra, 0x54($sp)
    sw $fp, 0x50($sp)
    sw $s6, 0x48($sp)
    sw $s5, 0x44($sp)
    sw $s2, 0x38($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    sw $t1, 0x20($sp)
    sw $zero, 0x28($sp)
    sll $a0, $v0, 2
    addu $v0, $a0, $v0
    sll $v0, $v0, 3
    addu $s6, $v0, $v1
    lui $v1, %hi(gatheredActorTime)
    addiu $v1, $v1, %lo(gatheredActorTime)
    addu $s5, $v0, $v1
    lui $v0, %hi(gatheredBattleTime)
    addiu $v0, $v0, %lo(gatheredBattleTime)
    addu $a0, $a0, $v0
    lui $v0, %hi(battleTimeSet)
    lw $v0, %lo(battleTimeSet)($v0)
    lw $v1, 0x0($a0)
    xori $v0, $v0, 0x1
    sra $t1, $v1, 13
    andi $v1, $v1, 0x1FFF
    lui $at, %hi(battleTimeSet)
    sw $v0, %lo(battleTimeSet)($at)
    sw $t1, 0x10($sp)
    sw $v1, 0x0($a0)
.L800AFF78:
    sll $a1, $s3, 2
    lui $v1, %hi(actorTimeRest)
    addiu $v1, $v1, %lo(actorTimeRest)
    addu $v1, $a1, $v1
    lw $a2, 0x0($s5)
    lw $a3, 0x0($v1)
    lw $t1, 0x28($sp)
    lw $t0, 0x0($s6)
    addu $a3, $a3, $a2
    lui $at, %hi(D_800F5FBA)
    addu $at, $at, $t1
    lh $a0, %lo(D_800F5FBA)($at)
    andi $v0, $a3, 0x1FFF
    sw $v0, 0x0($v1)
    mult $a2, $a0
    lui $v1, %hi(countdownTimeRest)
    addiu $v1, $v1, %lo(countdownTimeRest)
    addu $v1, $a1, $v1
    lw $a0, 0x0($v1)
    sra $a3, $a3, 13
    addu $a0, $a0, $t0
    andi $v0, $a0, 0xFFF
    sw $v0, 0x0($v1)
    lui $v0, %hi(hpDriftRest)
    addiu $v0, $v0, %lo(hpDriftRest)
    addu $a1, $a1, $v0
    sra $fp, $a0, 12
    lw $v1, 0x0($a1)
    mflo $t1
    addu $v1, $v1, $t1
    andi $v0, $v1, 0x7FFF
    sw $v0, 0x0($a1)
    sw $zero, 0x0($s5)
    sw $zero, 0x0($s6)
    sw $a3, 0x18($sp)
    lui $at, %hi(actorValues)
    addu $at, $at, $s4
    lw $a1, %lo(actorValues)($at)
    nop
    andi $v0, $a1, 0x1
    bne $v0, $zero, .L800B007C
     sra $v1, $v1, 15
    lw $v0, 0x0($s7)
    lui $at, %hi(D_800F880C)
    addu $at, $at, $s4
    lw $a0, %lo(D_800F880C)($at)
    addu $v1, $v0, $v1
    bgez $v1, .L800B006C
     slt $v0, $a0, $v1
    ori $v0, $a1, 0x1
    lui $at, %hi(actorValues)
    addu $at, $at, $s4
    sw $v0, %lo(actorValues)($at)
    addu $a0, $s3, $zero
    addu $a1, $s3, $zero
    jal HandleActorDeath
     ori $a2, $zero, 0x1
    jal RunFormationScripts
     nop
    j .L800B0078
     addu $v1, $zero, $zero
.L800B006C:
    beq $v0, $zero, .L800B0078
     nop
    addu $v1, $a0, $zero
.L800B0078:
    sw $v1, 0x0($s7)
.L800B007C:
    addu $s1, $zero, $zero
    lw $s2, 0x20($sp)
.L800B0084:
    nop
    lbu $s0, 0x0($s2)
    nop
    beq $s0, $zero, .L800B00F8
     nop
    bne $s1, $zero, .L800B00AC
     nop
    lw $v1, 0x10($sp)
    j .L800B00D0
     subu $s0, $s0, $v1
.L800B00AC:
    lw $v1, 0x18($sp)
    bltz $s1, .L800B00CC
     slti $v0, $s1, 0x4
    beq $v0, $zero, .L800B00CC
     slti $v0, $s1, 0x2
    bne $v0, $zero, .L800B00CC
     nop
    addu $v1, $fp, $zero
.L800B00CC:
    subu $s0, $s0, $v1
.L800B00D0:
    bgez $s0, .L800B00DC
     nop
    addu $s0, $zero, $zero
.L800B00DC:
    bne $s0, $zero, .L800B00F4
     ori $a0, $zero, 0x2
    addu $a1, $s3, $zero
    addu $a2, $s1, $zero
    jal QueueBattleEvent
     addu $a3, $s1, $zero
.L800B00F4:
    sb $s0, 0x0($s2)
.L800B00F8:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x10
    bne $v0, $zero, .L800B0084
     addiu $s2, $s2, 0x1
    addiu $s7, $s7, 0x68
    addiu $s4, $s4, 0x68
    addiu $s6, $s6, 0x4
    addiu $s5, $s5, 0x4
    lw $t1, 0x20($sp)
    addiu $s3, $s3, 0x1
    addiu $t1, $t1, 0x44
    sw $t1, 0x20($sp)
    lw $t1, 0x28($sp)
    slti $v0, $s3, 0xA
    addiu $t1, $t1, 0x44
    bne $v0, $zero, .L800AFF78
     sw $t1, 0x28($sp)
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

# @routine battle 800B0170 AddBattleTime
# WHAT IT DOES: Gathers the time of one frame.
# HOW: Adds the battle's step and each unit's two steps to the set that is open.
# Entry: nothing. Exit: nothing.
.section .text.AddBattleTime, "ax", @progbits
.globl AddBattleTime
AddBattleTime:
    addu $t1, $zero, $zero
    addu $t0, $zero, $zero
    lui $a1, %hi(battleTimeSet)
    lw $a1, %lo(battleTimeSet)($a1)
    lui $v1, %hi(battleTimeSet)
    lw $v1, %lo(battleTimeSet)($v1)
    lui $a2, %hi(gatheredActorTime)
    addiu $a2, $a2, %lo(gatheredActorTime)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $v1, %hi(gatheredCountdownTime)
    addiu $v1, $v1, %lo(gatheredCountdownTime)
    addu $a3, $v0, $v1
    sll $a0, $a1, 2
    addu $a0, $a0, $a1
    sll $a0, $a0, 3
    lui $v0, %hi(gatheredBattleTime)
    addiu $v0, $v0, %lo(gatheredBattleTime)
    lui $v1, %hi(battleTimeSet)
    lw $v1, %lo(battleTimeSet)($v1)
    lui $a1, %hi(D_800F81A2)
    lhu $a1, %lo(D_800F81A2)($a1)
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addu $a0, $a0, $a2
    addu $v0, $v0, $a1
    sw $v0, 0x0($v1)
.L800B01E4:
    lui $at, %hi(battleWork)
    addu $at, $at, $t0
    lhu $v1, %lo(battleWork)($at)
    lw $v0, 0x0($a0)
    addiu $t1, $t1, 0x1
    addu $v0, $v0, $v1
    sw $v0, 0x0($a0)
    addiu $a0, $a0, 0x4
    lui $at, %hi(D_800F5FBE)
    addu $at, $at, $t0
    lhu $v1, %lo(D_800F5FBE)($at)
    lw $v0, 0x0($a3)
    addiu $t0, $t0, 0x44
    addu $v0, $v0, $v1
    sw $v0, 0x0($a3)
    slti $v0, $t1, 0xA
    bne $v0, $zero, .L800B01E4
     addiu $a3, $a3, 0x4
    jr $ra
     nop

# @routine battle 800B0234 UpdateMemberGauges
# WHAT IT DOES: Shows the party HP, MP and two countdowns as they are at this moment.
# HOW: Adds what the gathered time will do to the values the rules know. The countdowns are statuses' timers 4
#      and 5, doubled. HP and MP stand still while the scripts have bit 2 set.
# Entry: nothing. Exit: nothing; writes the menu's records.
.section .text.UpdateMemberGauges, "ax", @progbits
.globl UpdateMemberGauges
UpdateMemberGauges:
    addu $t5, $zero, $zero
    addu $t1, $zero, $zero
    addu $t4, $zero, $zero
    lui $v0, %hi(battleTimeSet)
    lw $v0, %lo(battleTimeSet)($v0)
    addu $t0, $zero, $zero
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    lui $v0, %hi(gatheredActorTime)
    addiu $v0, $v0, %lo(gatheredActorTime)
    addu $v1, $v1, $v0
.L800B0264:
    lui $at, %hi(D_800F5FBA)
    addu $at, $at, $t0
    lh $v0, %lo(D_800F5FBA)($at)
    lw $t2, 0x0($v1)
    nop
    mult $v0, $t2
    lui $at, %hi(D_800F5FF0)
    addu $at, $at, $t0
    lhu $a1, %lo(D_800F5FF0)($at)
    lui $at, %hi(D_800F5FC8)
    addu $at, $at, $t0
    lbu $a2, %lo(D_800F5FC8)($at)
    lui $at, %hi(D_800F5FC9)
    addu $at, $at, $t0
    lbu $a3, %lo(D_800F5FC9)($at)
    lui $at, %hi(D_800F5FF2)
    addu $at, $at, $t0
    lhu $t3, %lo(D_800F5FF2)($at)
    mflo $t6
    sra $v0, $t6, 15
    addu $a1, $a1, $v0
    bgez $a1, .L800B02C8
     nop
    j .L800B02E8
     addu $a1, $zero, $zero
.L800B02C8:
    lui $at, %hi(D_800F880C)
    addu $at, $at, $t4
    lw $a0, %lo(D_800F880C)($at)
    nop
    sltu $v0, $a0, $a1
    beq $v0, $zero, .L800B02EC
     sra $v0, $t2, 13
    addu $a1, $a0, $zero
.L800B02E8:
    sra $v0, $t2, 13
.L800B02EC:
    subu $a2, $a2, $v0
    bgez $a2, .L800B02FC
     subu $a3, $a3, $v0
    addu $a2, $zero, $zero
.L800B02FC:
    bgez $a3, .L800B0308
     nop
    addu $a3, $zero, $zero
.L800B0308:
    lui $v0, %hi(D_800F87CC)
    lhu $v0, %lo(D_800F87CC)($v0)
    nop
    andi $v0, $v0, 0x2
    bne $v0, $zero, .L800B0338
     sll $v0, $a2, 1
    lui $at, %hi(D_8009CEAC)
    addu $at, $at, $t1
    sh $a1, %lo(D_8009CEAC)($at)
    lui $at, %hi(D_8009CEB0)
    addu $at, $at, $t1
    sh $t3, %lo(D_8009CEB0)($at)
.L800B0338:
    lui $at, %hi(D_8009CEB8)
    addu $at, $at, $t1
    sh $v0, %lo(D_8009CEB8)($at)
    sll $v0, $a3, 1
    lui $at, %hi(D_8009CEBA)
    addu $at, $at, $t1
    sh $v0, %lo(D_8009CEBA)($at)
    addiu $t1, $t1, 0x440
    addiu $t4, $t4, 0x68
    addiu $v1, $v1, 0x4
    addiu $t5, $t5, 0x1
    slti $v0, $t5, 0x3
    bne $v0, $zero, .L800B0264
     addiu $t0, $t0, 0x44
    jr $ra
     nop
