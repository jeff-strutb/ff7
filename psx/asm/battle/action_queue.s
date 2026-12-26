# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800A1798 ExecuteAction
# WHAT IT DOES: Carries out one action.
# HOW: Clears the work record and fills it from the action, the command's tables and the actor. A repeat
#      takes its kept link and pays nothing. A party member's list line gives the use to pay and the link.
#      The steps of the command then run one by one; a step ends the action when it sets a message. After
#      them the action is kept for a mime, a counter action is queued, and the scripts of the units that
#      fell or were hit are run. At last units with 7777 HP get their attacks and the actor's turn is counted.
# Entry: the action; its command loses the repeat bit. Exit: nothing.
.section .text.ExecuteAction, "ax", @progbits
.globl ExecuteAction
ExecuteAction:
    addiu $sp, $sp, -0x58
    sw $s4, 0x40($sp)
    sw $ra, 0x54($sp)
    sw $fp, 0x50($sp)
    sw $s7, 0x4C($sp)
    sw $s6, 0x48($sp)
    sw $s5, 0x44($sp)
    sw $s3, 0x3C($sp)
    sw $s2, 0x38($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    lui $at, %hi(D_800F7DB8)
    sh $zero, %lo(D_800F7DB8)($at)
    jal NextRandomStream
     addu $s4, $a0, $zero
    lbu $v0, 0x0($s4)
    nop
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L800A17FC
     ori $v0, $zero, 0x1
    lb $v1, 0x2($s4)
    nop
    sllv $v0, $v0, $v1
    lui $at, %hi(D_800F7DD8)
    sh $v0, %lo(D_800F7DD8)($at)
.L800A17FC:
    lbu $v0, 0x3($s4)
    nop
    andi $v0, $v0, 0x3F
    lui $at, %hi(battleScriptVars)
    sb $v0, %lo(battleScriptVars)($at)
    lhu $v0, 0x4($s4)
    lui $at, %hi(D_800F83A5)
    sb $v0, %lo(D_800F83A5)($at)
    lbu $v0, 0x0($s4)
    nop
    beq $v0, $zero, .L800A184C
     addu $s0, $zero, $zero
    addu $a0, $s0, $zero
.L800A1830:
    ori $a1, $zero, 0x7
    jal RunActorAiScript
     addu $a2, $zero, $zero
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L800A1830
     addu $a0, $s0, $zero
.L800A184C:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    ori $s0, $zero, 0xFF
    addiu $v0, $v0, 0x3FC
.L800A185C:
    sw $zero, 0x0($v0)
    addiu $s0, $s0, -0x1
    bgez $s0, .L800A185C
     addiu $v0, $v0, -0x4
    lbu $v0, 0x3($s4)
    lb $s2, 0x2($s4)
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L800A18C8
     addiu $s1, $zero, -0x1
    addu $s0, $zero, $zero
    ori $a1, $zero, 0xFFFF
    sll $v0, $s2, 1
    addu $v0, $v0, $s2
    sll $v0, $v0, 2
    addu $v0, $v0, $s2
    sll $v0, $v0, 2
    lui $v1, %hi(D_800F5E78)
    addiu $v1, $v1, %lo(D_800F5E78)
    addu $a0, $v0, $v1
.L800A18A8:
    addu $v1, $a0, $zero
    lhu $v0, 0x0($v1)
    nop
    bne $v0, $a1, .L800A1A8C
     addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x2
    bne $v0, $zero, .L800A18A8
     addiu $a0, $v1, 0x2
.L800A18C8:
    lbu $v0, 0x3($s4)
    nop
    andi $s0, $v0, 0x3F
    slti $v0, $s2, 0x3
    beq $v0, $zero, .L800A1930
     sb $s0, 0x3($s4)
    sll $v0, $s2, 1
    addu $v0, $v0, $s2
    sll $v0, $v0, 2
    addu $v0, $v0, $s2
    sll $v0, $v0, 3
    lui $at, %hi(actorValues)
    addu $at, $at, $v0
    lw $v0, %lo(actorValues)($at)
    nop
    andi $v0, $v0, 0x800
    beq $v0, $zero, .L800A1930
     nop
    jal GetFirstCommand
     addu $a0, $s2, $zero
    bne $s0, $v0, .L800A1930
     ori $v0, $zero, 0x1
    lhu $a0, 0x6($s4)
    jal PickRandomBit
     sb $v0, 0x3($s4)
    sh $v0, 0x6($s4)
.L800A1930:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    sw $s2, 0x0($v0)
    lb $v1, 0x3($s4)
    addu $s0, $zero, $zero
    sw $v1, 0xC($v0)
    lhu $v1, 0x4($s4)
    lw $a1, 0xC($v0)
    lw $a2, 0xC($v0)
    sll $a1, $a1, 2
    sw $v1, 0x10($v0)
    lhu $v1, 0x6($s4)
    lui $at, %hi(D_800A0002)
    addu $at, $at, $a1
    lhu $a1, %lo(D_800A0002)($at)
    ori $t0, $zero, 0xFF
    sw $v1, 0x18($v0)
    sll $v1, $s2, 1
    addu $v1, $v1, $s2
    sll $v1, $v1, 2
    addu $v1, $v1, $s2
    sll $v1, $v1, 3
    lui $at, %hi(D_800F83E9)
    addu $at, $at, $v1
    lbu $a0, %lo(D_800F83E9)($at)
    sll $a2, $a2, 2
    sw $a0, 0x4($v0)
    lw $a0, 0xC($v0)
    lui $at, %hi(actorValues)
    addu $at, $at, $v1
    lw $a3, %lo(actorValues)($at)
    lui $at, %hi(commandStarts)
    addu $at, $at, $a2
    lbu $v1, %lo(commandStarts)($at)
    sll $a0, $a0, 2
    lui $at, %hi(D_800A0001)
    addu $at, $at, $a0
    lbu $a0, %lo(D_800A0001)($at)
    ori $a2, $zero, 0x1
    sw $a2, 0x1C($v0)
    sw $a1, 0x90($v0)
    sw $v1, 0x20($v0)
    addiu $v1, $zero, -0x1
    sw $v1, 0x14($v0)
    sw $v1, 0x54($v0)
    sw $v1, 0x58($v0)
    sw $v1, 0x5C($v0)
    sw $v1, 0x68($v0)
    sw $v1, 0x8($v0)
    sw $v1, 0x6C($v0)
    sw $v1, 0x60($v0)
    sw $v1, 0x64($v0)
    sw $v1, 0xBC($v0)
    sw $v1, 0xDC($v0)
    sw $a3, 0xC8($v0)
    sw $a0, 0x40($v0)
    sw $v1, 0xE4($v0)
    lw $a0, 0x18($v0)
    lw $a1, 0x10($v0)
    sllv $v1, $a2, $s2
    sw $v1, 0x30($v0)
    ori $v1, $zero, 0xFF
    sw $a2, 0xB4($v0)
    sw $v1, 0x8C($v0)
    sw $a0, 0x94($v0)
    sw $a1, 0x98($v0)
.L800A1A3C:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    addu $v0, $v0, $s0
    addiu $s0, $s0, 0x1
    sb $t0, 0xD0($v0)
    slti $v0, $s0, 0x8
    bne $v0, $zero, .L800A1A3C
     nop
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $a0, 0x94($v1)
    nop
    bne $a0, $zero, .L800A1A9C
     slti $v0, $s2, 0x3
    beq $v0, $zero, .L800A1AD4
     nop
    j .L800A1AB8
     nop
.L800A1A8C:
    addu $s1, $v0, $zero
    ori $v0, $zero, 0xFFFF
    j .L800A18C8
     sh $v0, 0x0($a0)
.L800A1A9C:
    jal CountBits
     nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L800A1ACC
     nop
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
.L800A1AB8:
    nop
    lw $v0, 0x90($v1)
    nop
    ori $v0, $v0, 0x200
    sw $v0, 0x90($v1)
.L800A1ACC:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
.L800A1AD4:
    nop
    lw $a0, 0xC($v1)
    ori $v0, $zero, 0xFF
    sw $v0, 0x50($v1)
    slti $v0, $a0, 0x20
    beq $v0, $zero, .L800A1B04
     sll $v0, $a0, 3
    lui $at, %hi(D_800707C5)
    addu $at, $at, $v0
    lbu $v0, %lo(D_800707C5)($at)
    nop
    sw $v0, 0x50($v1)
.L800A1B04:
    addiu $v0, $zero, -0x1
    beq $s1, $v0, .L800A1B40
     sra $a0, $s1, 8
    beq $a0, $zero, .L800A1B20
     nop
    jal SetAttackSupportEffect
     nop
.L800A1B20:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    andi $v0, $s1, 0xFF
    sw $v0, 0xF0($a0)
    lw $v0, 0x90($a0)
    lui $v1, 0x40
    or $v0, $v0, $v1
    sw $v0, 0x90($a0)
.L800A1B40:
    slti $v0, $s2, 0x3
    beq $v0, $zero, .L800A1C90
     sll $v0, $s2, 4
    jal FindAttackMagicSlot
     addu $a0, $s2, $zero
    sll $v0, $s2, 4
    addu $v0, $v0, $s2
    sll $v0, $v0, 6
    lui $v1, %hi(D_8009D898)
    addiu $v1, $v1, %lo(D_8009D898)
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    addu $a1, $v0, $v1
    lw $v0, 0x90($a0)
    lui $v1, 0x40
    and $v0, $v0, $v1
    bne $v0, $zero, .L800A1C90
     sll $v0, $s2, 4
    addu $s0, $zero, $zero
    addu $s1, $a1, $zero
.L800A1B90:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    lbu $v1, 0x0($s1)
    lw $v0, 0xC($a0)
    nop
    bne $v1, $v0, .L800A1C7C
     nop
    lui $v0, %hi(D_800F692C)
    lbu $v0, %lo(D_800F692C)($v0)
    nop
    sltiu $v0, $v0, 0x5
    bne $v0, $zero, .L800A1BD0
     nop
    lbu $v0, 0x5($s1)
    nop
    sw $v0, 0xF0($a0)
.L800A1BD0:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v0, 0xC($v0)
    nop
    addiu $v1, $v0, -0x5
    sltiu $v0, $v1, 0xD
    beq $v0, $zero, .L800A1C8C
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0120)
    addu $at, $at, $v0
    lw $v0, %lo(D_800A0120)($at)
    nop
    jr $v0
     nop
.L800A1C0C:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v1, 0x90($a0)
    nop
    andi $v0, $v1, 0x200
    beq $v0, $zero, .L800A1C68
     nop
    lbu $v0, 0x4($s1)
    nop
    beq $v0, $zero, .L800A1C5C
     addiu $v0, $v0, -0x1
    sb $v0, 0x4($s1)
    ori $a0, $zero, 0x2
    addu $a1, $s2, $zero
    ori $a2, $zero, 0x15
    jal QueueBattleEvent
     ori $a3, $zero, 0x1
    j .L800A1C68
     nop
.L800A1C5C:
    lui $v0, 0x10
    or $v0, $v1, $v0
    sw $v0, 0x90($a0)
.L800A1C68:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    lbu $v0, 0x2($s1)
    j .L800A1C8C
     sw $v0, 0x50($v1)
.L800A1C7C:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x10
    bne $v0, $zero, .L800A1B90
     addiu $s1, $s1, 0x6
.L800A1C8C:
    sll $v0, $s2, 4
.L800A1C90:
    addu $v0, $v0, $s2
    sll $v1, $v0, 2
    lui $at, %hi(D_800F5BE1)
    addu $at, $at, $v1
    lbu $a0, %lo(D_800F5BE1)($at)
    nop
    andi $v0, $a0, 0x80
    beq $v0, $zero, .L800A1CEC
     andi $v0, $a0, 0x7F
    lui $at, %hi(D_800F5BE1)
    addu $at, $at, $v1
    sb $v0, %lo(D_800F5BE1)($at)
    lui $at, %hi(D_800F5BF4)
    addu $at, $at, $v1
    lhu $v1, %lo(D_800F5BF4)($at)
    ori $v0, $zero, 0x1E61
    bne $v1, $v0, .L800A1CEC
     ori $v0, $zero, 0x51
    lui $at, %hi(D_800F7DBE)
    sh $v0, %lo(D_800F7DBE)($at)
    ori $v0, $zero, 0x2F
    lui $at, %hi(D_800F7DC0)
    sh $v0, %lo(D_800F7DC0)($at)
.L800A1CEC:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    addu $a0, $zero, $zero
    lw $v1, 0xC($v0)
    addu $a1, $v0, $zero
    sw $v1, 0x28($a1)
.L800A1D04:
    lw $v1, 0x28($a1)
    lui $at, %hi(effectKindChanges)
    addu $at, $at, $a0
    lw $v0, %lo(effectKindChanges)($at)
    nop
    bne $v1, $v0, .L800A1D34
     nop
    lui $at, %hi(D_800A010C)
    addu $at, $at, $a0
    lw $v0, %lo(D_800A010C)($at)
    nop
    sw $v0, 0x28($a1)
.L800A1D34:
    addiu $a0, $a0, 0x8
    slti $v0, $a0, 0x18
    bne $v0, $zero, .L800A1D04
     nop
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v1, 0xC($a0)
    nop
    slti $v0, $v1, 0x20
    beq $v0, $zero, .L800A1D94
     sll $v0, $v1, 3
    lui $at, %hi(D_800707C8)
    addu $at, $at, $v0
    lhu $v1, %lo(D_800707C8)($at)
    lw $v0, 0xC($a0)
    nop
    sll $v0, $v0, 3
    sw $v1, 0x60($a0)
    lui $at, %hi(D_800707CA)
    addu $at, $at, $v0
    lhu $v0, %lo(D_800707CA)($at)
    nop
    sw $v0, 0x64($a0)
.L800A1D94:
    slti $v0, $s2, 0x4
    bne $v0, $zero, .L800A1DC8
     sll $v0, $s2, 4
    addiu $v0, $s2, -0x4
    sll $v0, $v0, 4
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    lui $at, %hi(D_80163658)
    addu $at, $at, $v0
    lh $v0, %lo(D_80163658)($at)
    nop
    sw $v0, 0x8($v1)
    sll $v0, $s2, 4
.L800A1DC8:
    addu $v0, $v0, $s2
    sll $s0, $v0, 2
    lui $at, %hi(D_800F5BE1)
    addu $at, $at, $s0
    lbu $v0, %lo(D_800F5BE1)($at)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L800A1E20
     ori $a1, $zero, 0x7A
    addu $a0, $s2, $zero
    ori $a2, $zero, 0x1
    addiu $a3, $sp, 0x18
    jal ShowBattleTextWithValues
     sh $s2, 0x18($sp)
    lui $at, %hi(D_800F5BE1)
    addu $at, $at, $s0
    lbu $v0, %lo(D_800F5BE1)($at)
    nop
    andi $v0, $v0, 0xFB
    lui $at, %hi(D_800F5BE1)
    addu $at, $at, $s0
    sb $v0, %lo(D_800F5BE1)($at)
.L800A1E20:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v0, 0xC($v0)
    lui $a1, %hi(commandSteps)
    addiu $a1, $a1, %lo(commandSteps)
    sll $v0, $v0, 2
    lui $at, %hi(commandStepStarts)
    addu $at, $at, $v0
    lw $a0, %lo(commandStepStarts)($at)
    ori $v0, $zero, 0x1F
    lui $at, %hi(commandSteps)
    addu $at, $at, $a0
    lbu $v1, %lo(commandSteps)($at)
    nop
    beq $v1, $v0, .L800A1EB0
     addiu $a0, $a0, 0x1
    lui $s3, %hi(commandStepRoutines)
    addiu $s3, $s3, %lo(commandStepRoutines)
    ori $s1, $zero, 0x1F
    addu $s0, $a0, $a1
.L800A1E74:
    sll $v0, $v1, 2
    addu $v0, $v0, $s3
    lw $v0, 0x0($v0)
    nop
    jalr $v0
     nop
    lui $v0, %hi(battle_error)
    lw $v0, %lo(battle_error)($v0)
    nop
    bgez $v0, .L800A228C
     nop
    lbu $v1, 0x0($s0)
    nop
    bne $v1, $s1, .L800A1E74
     addiu $s0, $s0, 0x1
.L800A1EB0:
    jal KeepLastKillFlag
     nop
    slti $v0, $s2, 0x3
    beq $v0, $zero, .L800A2028
     nop
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v1, 0xC($v0)
    ori $v0, $zero, 0xC
    beq $v1, $v0, .L800A2028
     slti $v0, $v1, 0x20
    beq $v0, $zero, .L800A2028
     sll $v0, $s2, 4
    addu $v0, $v0, $s2
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5BE2)
    addu $at, $at, $v0
    lbu $a3, %lo(D_800F5BE2)($at)
    addu $a2, $zero, $zero
    ori $t0, $zero, 0x3
    addiu $t1, $zero, -0x1
    lui $a1, %hi(D_800F7DDA)
    addiu $a1, $a1, %lo(D_800F7DDA)
    addiu $v1, $a1, -0x1254
    addu $a0, $zero, $zero
.L800A1F18:
    lbu $v0, 0x0($s4)
    nop
    beq $v0, $t0, .L800A2010
     nop
    lb $v0, 0x0($v1)
    nop
    bne $v0, $s2, .L800A1F70
     nop
    lui $at, %hi(D_800F6B85)
    addu $at, $at, $a0
    lbu $v0, %lo(D_800F6B85)($at)
    nop
    bne $v0, $a3, .L800A1F70
     nop
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v0, 0xC($v0)
    nop
    slti $v0, $v0, 0x15
    beq $v0, $zero, .L800A2010
     nop
.L800A1F70:
    sb $s2, 0x0($v1)
    lui $at, %hi(D_800F6B85)
    addu $at, $at, $a0
    sb $a3, %lo(D_800F6B85)($at)
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v0, 0xC($v0)
    lui $at, %hi(D_800F6B87)
    addu $at, $at, $a0
    sb $v0, %lo(D_800F6B87)($at)
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x10($v1)
    lui $at, %hi(D_800F6B88)
    addu $at, $at, $a0
    sh $v0, %lo(D_800F6B88)($at)
    lw $v0, 0x94($v1)
    lui $at, %hi(D_800F6B8A)
    addu $at, $at, $a0
    sh $v0, %lo(D_800F6B8A)($at)
    lw $a0, 0xF0($v1)
    nop
    sh $a0, 0x0($a1)
    lw $v0, 0xF8($v1)
    nop
    beq $v0, $zero, .L800A1FEC
     sll $v0, $v0, 8
    or $v0, $a0, $v0
    sh $v0, 0x0($a1)
.L800A1FEC:
    addiu $v1, $a2, 0x1
    slti $v0, $v1, 0x2
    beq $v0, $zero, .L800A2028
     sll $v0, $v1, 3
    lui $at, %hi(D_800F6B86)
    addu $at, $at, $v0
    sb $t1, %lo(D_800F6B86)($at)
    j .L800A2028
     nop
.L800A2010:
    addiu $a1, $a1, 0x2
    addiu $v1, $v1, 0x8
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0x2
    bne $v0, $zero, .L800A1F18
     addiu $a0, $a0, 0x8
.L800A2028:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x90($v1)
    nop
    andi $v0, $v0, 0x800
    beq $v0, $zero, .L800A2060
     addu $a0, $s2, $zero
    ori $a1, $zero, 0x3
    ori $a2, $zero, 0x1
    lw $v0, 0x94($v1)
    addu $a3, $zero, $zero
    jal QueueBattleCommand
     sw $v0, 0x10($sp)
.L800A2060:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v1, 0x28($a0)
    ori $v0, $zero, 0x6
    bne $v1, $v0, .L800A2084
     nop
    sw $zero, 0x78($a0)
    sw $zero, 0xA8($a0)
.L800A2084:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    addu $s0, $zero, $zero
    lw $v0, 0x6C($v1)
    ori $s7, $zero, 0x1
    lui $at, %hi(D_800F83D2)
    sh $v0, %lo(D_800F83D2)($at)
    lw $v0, 0xC($v1)
    sllv $s3, $s7, $s2
    lui $at, %hi(battleScriptVars)
    sb $v0, %lo(battleScriptVars)($at)
    lw $v0, 0x10($v1)
    lui $a0, %hi(D_800F7DCC)
    addiu $a0, $a0, %lo(D_800F7DCC)
    lui $at, %hi(D_800F83A5)
    sb $v0, %lo(D_800F83A5)($at)
    lw $v0, 0x2C($v1)
    addiu $s5, $a0, 0xC
    lui $at, %hi(D_800F83CE)
    sh $v0, %lo(D_800F83CE)($at)
    lw $v0, 0x44($v1)
    addu $s1, $zero, $zero
    lui $at, %hi(D_800F83C8)
    sh $v0, %lo(D_800F83C8)($at)
    lhu $a1, 0x0($a0)
    lui $v0, %hi(D_800F7DE0)
    lhu $v0, %lo(D_800F7DE0)($v0)
    lw $a0, 0x78($v1)
    nor $v0, $v0, $a1
    and $a0, $a0, $v0
    sw $a0, 0x20($sp)
    lw $a0, 0xA8($v1)
    lw $v1, 0x7C($v1)
    and $fp, $a0, $v0
    and $s6, $v1, $v0
.L800A2110:
    srav $v0, $s6, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A2140
     addu $a0, $s2, $zero
    lui $at, %hi(D_800F83FA)
    addu $at, $at, $s1
    sh $s3, %lo(D_800F83FA)($at)
    addu $a1, $s0, $zero
    jal HandleActorDeath
     addu $a2, $zero, $zero
    j .L800A2218
     addiu $s0, $s0, 0x1
.L800A2140:
    lw $t2, 0x20($sp)
    nop
    srav $v0, $t2, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A2214
     nop
    lhu $a3, 0x0($s5)
    nop
    srav $v0, $a3, $s0
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800A2214
     lui $v1, 0x240
    lui $at, %hi(actorValues)
    addu $at, $at, $s1
    lw $v0, %lo(actorValues)($at)
    ori $v1, $v1, 0x4404
    and $v0, $v0, $v1
    bne $v0, $zero, .L800A2214
     addu $a0, $s0, $zero
    ori $a1, $zero, 0x2
    sllv $v0, $s7, $s0
    or $v0, $a3, $v0
    sh $v0, 0x0($s5)
    lui $at, %hi(D_800F83FA)
    addu $at, $at, $s1
    sh $s3, %lo(D_800F83FA)($at)
    jal RunActorAiScript
     addu $a2, $zero, $zero
    srav $v0, $fp, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A2214
     slti $v0, $s2, 0x4
    bne $v0, $zero, .L800A21D0
     addu $a0, $s0, $zero
    jal QueueSupportReactions
     ori $a1, $zero, 0x2
.L800A21D0:
    lui $v0, %hi(D_800F83D2)
    lhu $v0, %lo(D_800F83D2)($v0)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L800A21FC
     addu $a0, $s0, $zero
    lui $at, %hi(D_800F83FE)
    addu $at, $at, $s1
    sh $s3, %lo(D_800F83FE)($at)
    j .L800A220C
     ori $a1, $zero, 0x5
.L800A21FC:
    lui $at, %hi(D_800F83FC)
    addu $at, $at, $s1
    sh $s3, %lo(D_800F83FC)($at)
    ori $a1, $zero, 0x4
.L800A220C:
    jal RunActorAiScript
     addu $a2, $zero, $zero
.L800A2214:
    addiu $s0, $s0, 0x1
.L800A2218:
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L800A2110
     addiu $s1, $s1, 0x68
    jal StartLuckySevens
     nop
    lui $v0, %hi(mimicActionsLeft)
    lw $v0, %lo(mimicActionsLeft)($v0)
    nop
    beq $v0, $zero, .L800A2250
     addiu $v0, $v0, -0x1
    lui $at, %hi(mimicActionsLeft)
    sw $v0, %lo(mimicActionsLeft)($at)
    j .L800A228C
     nop
.L800A2250:
    lbu $v0, 0x0($s4)
    nop
    sltiu $v0, $v0, 0x3
    beq $v0, $zero, .L800A228C
     sll $v1, $s2, 4
    addu $v1, $v1, $s2
    sll $v1, $v1, 2
    lui $at, %hi(D_800F5BE2)
    addu $at, $at, $v1
    lbu $v0, %lo(D_800F5BE2)($at)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_800F5BE2)
    addu $at, $at, $v1
    sb $v0, %lo(D_800F5BE2)($at)
.L800A228C:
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

# @table battle 800A0120 D_800A0120
.section .rodata.D_800A0120, "a", @progbits
.globl D_800A0120
D_800A0120:
    .word .L800A1C0C
    .word .L800A1C0C
    .word .L800A1C8C
    .word .L800A1C8C
    .word .L800A1C0C
    .word .L800A1C0C
    .word .L800A1C0C
    .word .L800A1C8C
    .word .L800A1C8C
    .word .L800A1C8C
    .word .L800A1C8C
    .word .L800A1C8C
    .word .L800A1C0C

# @routine battle 800A22C0 SetTurnActor
# WHAT IT DOES: Makes a unit the one whose turn it is, and closes the turn of the one before.
# HOW: The turn is closed only when that unit has nothing left in the queue at the last priority: it is
#      counted, its reserved items are given back and its menu is told.
# Entry: the unit, or -1 for none. Exit: nothing; sets turnActor.
.section .text.SetTurnActor, "ax", @progbits
.globl SetTurnActor
SetTurnActor:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $v1, %hi(turnActor)
    lw $v1, %lo(turnActor)($v1)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L800A23A0
     sw $ra, 0x14($sp)
    beq $v1, $s0, .L800A23A8
     addu $a0, $zero, $zero
    ori $a2, $zero, 0x6
    addu $a1, $v1, $zero
    addu $v1, $zero, $zero
.L800A22F4:
    lui $at, %hi(D_800F6934)
    addu $at, $at, $v1
    lbu $v0, %lo(D_800F6934)($at)
    nop
    bne $v0, $a2, .L800A2324
     nop
    lui $at, %hi(D_800F6936)
    addu $at, $at, $v1
    lb $v0, %lo(D_800F6936)($at)
    nop
    beq $v0, $a1, .L800A2338
     ori $v0, $zero, 0x40
.L800A2324:
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x40
    bne $v0, $zero, .L800A22F4
     addiu $v1, $v1, 0x8
    ori $v0, $zero, 0x40
.L800A2338:
    bne $a0, $v0, .L800A23A0
     nop
    lui $v0, %hi(turnActor)
    lw $v0, %lo(turnActor)($v0)
    nop
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(D_800F5BE2)
    addu $at, $at, $v1
    lbu $v0, %lo(D_800F5BE2)($at)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_800F5BE2)
    addu $at, $at, $v1
    sb $v0, %lo(D_800F5BE2)($at)
    lui $a0, %hi(turnActor)
    lh $a0, %lo(turnActor)($a0)
    jal ReturnReservedItems
     nop
    addu $a0, $zero, $zero
    addu $a2, $zero, $zero
    lui $a1, %hi(turnActor)
    lw $a1, %lo(turnActor)($a1)
    jal QueueBattleEvent
     addu $a3, $zero, $zero
.L800A23A0:
    lui $at, %hi(turnActor)
    sw $s0, %lo(turnActor)($at)
.L800A23A8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A23BC ClearReadyActor
# WHAT IT DOES: Forgets the unit whose turn it is when it is the one given, without closing its turn.
# HOW: One comparison.
# Entry: the unit. Exit: nothing.
.section .text.ClearReadyActor, "ax", @progbits
.globl ClearReadyActor
ClearReadyActor:
    lui $v0, %hi(turnActor)
    lw $v0, %lo(turnActor)($v0)
    nop
    bne $v0, $a0, .L800A23D8
     addiu $v0, $zero, -0x1
    lui $at, %hi(turnActor)
    sw $v0, %lo(turnActor)($at)
.L800A23D8:
    jr $ra
     nop

# @routine battle 800A23E0 RunActionQueue
# WHAT IT DOES: Takes the next action from the queue and carries it out.
# HOW: Looks for the oldest entry from the first priority down. The entry is dropped when its actor is gone
#      or dead, or put aside when its gauge has no step yet. An entry without a command belongs to a unit
#      that acts by itself: a silenced or berserk enemy uses its first fixed attack, the others run their
#      script, and the search starts again because the script may have queued something more urgent.
# Entry: how many priorities to look through. Exit: 1 when all of them were empty.
.section .text.RunActionQueue, "ax", @progbits
.globl RunActionQueue
RunActionQueue:
    addiu $sp, $sp, -0x48
    sw $s4, 0x30($sp)
    addu $s4, $a0, $zero
    sw $s7, 0x3C($sp)
    addiu $s7, $zero, -0x1
    sw $s5, 0x34($sp)
    lui $s5, %hi(D_800F692E)
    addiu $s5, $s5, %lo(D_800F692E)
    sw $s3, 0x2C($sp)
    addiu $s3, $s5, -0x2
    sw $ra, 0x40($sp)
    sw $s6, 0x38($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
.L800A241C:
    addu $s6, $zero, $zero
    blez $s4, .L800A27EC
     addu $s2, $zero, $zero
    lui $t1, %hi(D_800F6B94)
    addiu $t1, $t1, %lo(D_800F6B94)
.L800A2430:
    lui $at, %hi(D_800F7DBA)
    sh $s2, %lo(D_800F7DBA)($at)
    lbu $v1, 0x0($t1)
    lui $at, %hi(D_800F6B9B)
    addu $at, $at, $s2
    lbu $v0, %lo(D_800F6B9B)($at)
    nop
    beq $v1, $v0, .L800A27DC
     addu $t0, $zero, $zero
    addu $a3, $zero, $zero
.L800A2458:
    addu $a0, $a3, $zero
    lui $at, %hi(D_800F6934)
    addu $at, $at, $a0
    lbu $v0, %lo(D_800F6934)($at)
    nop
    bne $v0, $s2, .L800A2490
     nop
    lui $at, %hi(D_800F6935)
    addu $at, $at, $a0
    lbu $v1, %lo(D_800F6935)($at)
    lbu $v0, 0x0($t1)
    nop
    beq $v1, $v0, .L800A2578
     addiu $v0, $s3, 0x8
.L800A2490:
    addiu $t0, $t0, 0x1
    slti $v0, $t0, 0x40
    bne $v0, $zero, .L800A2458
     addiu $a3, $a0, 0x8
.L800A24A0:
    lbu $v0, 0x0($t1)
    nop
    addiu $v0, $v0, 0x1
    sb $v0, 0x0($t1)
    ori $v0, $zero, 0x40
    beq $t0, $v0, .L800A27DC
     nop
    lb $s1, 0x0($s5)
    nop
    beq $s1, $s7, .L800A27EC
     ori $v0, $zero, 0x3
    beq $s1, $v0, .L800A25BC
     sll $v0, $s1, 1
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    sll $v1, $v0, 3
    lui $at, %hi(D_800F83E8)
    addu $at, $at, $v1
    lb $v0, %lo(D_800F83E8)($at)
    nop
    beq $v0, $s7, .L800A27EC
     nop
    blez $s2, .L800A2520
     slti $v0, $s2, 0x5
    lui $at, %hi(actorValues)
    addu $at, $at, $v1
    lw $v0, %lo(actorValues)($at)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800A27EC
     slti $v0, $s2, 0x5
.L800A2520:
    bne $v0, $zero, .L800A25BC
     sll $v0, $s1, 4
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5BBA)
    addu $at, $at, $v0
    lhu $v0, %lo(D_800F5BBA)($at)
    nop
    bne $v0, $zero, .L800A25B4
     addiu $v1, $s5, 0x206
    sll $v0, $s1, 3
    addu $v0, $v0, $v1
    lwl $v1, 0x1($s5)
    lwr $v1, -0x2($s5)
    lwl $a0, 0x5($s5)
    lwr $a0, 0x2($s5)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    j .L800A27EC
     nop
.L800A2578:
    addu $v0, $a3, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x3($s3)
    swr $v1, 0x0($s3)
    swl $a0, 0x7($s3)
    swr $a0, 0x4($s3)
    ori $v0, $zero, 0xFF
    lui $at, %hi(D_800F6934)
    addu $at, $at, $a3
    sb $v0, %lo(D_800F6934)($at)
    j .L800A24A0
     nop
.L800A25B4:
    jal SetTurnActor
     addu $a0, $s1, $zero
.L800A25BC:
    lui $v0, %hi(D_800F692F)
    lb $v0, %lo(D_800F692F)($v0)
    nop
    bne $v0, $s7, .L800A2710
     addu $a3, $zero, $zero
    slti $v0, $s1, 0x4
    bne $v0, $zero, .L800A2650
     addu $a0, $zero, $zero
    sll $v0, $s1, 4
    addu $v0, $v0, $s1
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v1, $v1, 2
    addu $v1, $v1, $s1
    sll $v1, $v1, 3
    sll $v0, $v0, 2
    lui $at, %hi(actorValues)
    addu $at, $at, $v1
    lw $a1, %lo(actorValues)($at)
    lui $at, %hi(D_800F5BF0)
    addu $at, $at, $v0
    lw $a2, %lo(D_800F5BF0)($at)
    andi $v1, $a1, 0x80
    beq $v1, $zero, .L800A2634
     lui $v0, 0x80
    lhu $v0, 0x9A($a2)
    nop
    andi $v0, $v0, 0x1
    sltiu $a3, $v0, 0x1
    lui $v0, 0x80
.L800A2634:
    and $v0, $a1, $v0
    beq $v0, $zero, .L800A2644
     nop
    ori $a3, $zero, 0x1
.L800A2644:
    beq $a3, $zero, .L800A2654
     sll $v0, $s1, 1
    lhu $a0, 0x94($a2)
.L800A2650:
    sll $v0, $s1, 1
.L800A2654:
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    sll $a1, $v0, 3
    lui $at, %hi(actorValues)
    addu $at, $at, $a1
    lw $v0, %lo(actorValues)($at)
    lui $v1, 0x40
    and $v0, $v0, $v1
    bne $v0, $zero, .L800A27EC
     nop
    beq $a3, $zero, .L800A26B0
     nop
    jal FindSceneAttackIndex
     nop
    sw $zero, 0x10($sp)
    addu $a0, $s1, $zero
    ori $a1, $zero, 0x2
    ori $a2, $zero, 0x20
    jal QueueBattleCommand
     addu $a3, $v0, $zero
    j .L800A27CC
     nop
.L800A26B0:
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $a1
    lw $v0, %lo(D_800F83E4)($at)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L800A27CC
     nop
    jal UpdateGaugeWait
     ori $a0, $zero, 0x1
    addu $a0, $s1, $zero
    ori $a1, $zero, 0x1
    jal RunActorAiScript
     ori $a2, $zero, 0x2
    lui $v1, %hi(D_800F6B96)
    lbu $v1, %lo(D_800F6B96)($v1)
    lui $v0, %hi(D_800F6B9D)
    lbu $v0, %lo(D_800F6B9D)($v0)
    nop
    bne $v1, $v0, .L800A27CC
     ori $s6, $zero, 0x1
    jal SetTurnActor
     addu $a0, $s1, $zero
    j .L800A27CC
     ori $s6, $zero, 0x1
.L800A2710:
    lui $v0, %hi(D_800F83D0)
    lhu $v0, %lo(D_800F83D0)($v0)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L800A2754
     slti $v0, $s1, 0x3
    addu $s0, $zero, $zero
    addu $a0, $zero, $zero
.L800A2730:
    addu $a1, $s0, $zero
    ori $a2, $zero, 0x4
    jal QueueBattleEvent
     addu $a3, $zero, $zero
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800A2730
     addu $a0, $zero, $zero
    slti $v0, $s1, 0x3
.L800A2754:
    beq $v0, $zero, .L800A27BC
     nop
    lbu $v0, 0x0($s3)
    nop
    sltiu $v0, $v0, 0x5
    bne $v0, $zero, .L800A27BC
     sll $v0, $s1, 1
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    sll $v0, $v0, 3
    lui $at, %hi(actorValues)
    addu $at, $at, $v0
    lw $v0, %lo(actorValues)($at)
    lui $v1, 0x80
    and $v0, $v0, $v1
    beq $v0, $zero, .L800A27BC
     nop
    jal GetFirstCommand
     addu $a0, $s1, $zero
    addu $a0, $s1, $zero
    ori $a1, $zero, 0x6
    sb $v0, 0x3($s3)
    sh $zero, 0x4($s3)
    jal CancelActorActions
     sh $zero, 0x6($s3)
.L800A27BC:
    lui $a0, %hi(D_800F692C)
    addiu $a0, $a0, %lo(D_800F692C)
    jal ExecuteAction
     nop
.L800A27CC:
    jal RunFormationScripts
     nop
    j .L800A27EC
     nop
.L800A27DC:
    addiu $s2, $s2, 0x1
    slt $v0, $s2, $s4
    bne $v0, $zero, .L800A2430
     addiu $t1, $t1, 0x1
.L800A27EC:
    bne $s6, $zero, .L800A241C
     nop
    bne $s2, $s4, .L800A2808
     xor $v0, $s2, $s4
    jal SetTurnActor
     addiu $a0, $zero, -0x1
    xor $v0, $s2, $s4
.L800A2808:
    sltiu $v0, $v0, 0x1
    lw $ra, 0x40($sp)
    lw $s7, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine battle 800A283C BuildCommandStepIndex
# WHAT IT DOES: Finds where each command's list of steps begins.
# HOW: The lists lie one behind the other, each ended by 31. The place after each end is a start.
# Entry: nothing. Exit: nothing; fills commandStepStarts.
.section .text.BuildCommandStepIndex, "ax", @progbits
.globl BuildCommandStepIndex
BuildCommandStepIndex:
    addu $v1, $zero, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1F
    lui $a0, %hi(commandStepStarts)
    addiu $a0, $a0, %lo(commandStepStarts)
.L800A2850:
    bne $v1, $a1, .L800A2860
     nop
    sw $v1, 0x0($a0)
    addiu $a0, $a0, 0x4
.L800A2860:
    lui $at, %hi(commandSteps)
    addu $at, $at, $v1
    lbu $v0, %lo(commandSteps)($at)
    nop
    bne $v0, $a2, .L800A287C
     nop
    addiu $a1, $v1, 0x1
.L800A287C:
    addiu $v1, $v1, 0x1
    sltiu $v0, $v1, 0x6D
    bne $v0, $zero, .L800A2850
     nop
    jr $ra
     nop

# @routine battle 800A2894 StartLuckySevens
# WHAT IT DOES: Queues an attack for each party member that stands at 7777 HP.
# HOW: Once for each, until the attack begins, and at most 64 times in a battle.
# Entry: nothing. Exit: nothing.
.section .text.StartLuckySevens, "ax", @progbits
.globl StartLuckySevens
StartLuckySevens:
    addiu $sp, $sp, -0x30
    sw $s1, 0x1C($sp)
    addu $s1, $zero, $zero
    sw $s3, 0x24($sp)
    lui $s3, %hi(D_800F7DE2)
    addiu $s3, $s3, %lo(D_800F7DE2)
    sw $s0, 0x18($sp)
    addu $s0, $zero, $zero
    sw $s2, 0x20($sp)
    addu $s2, $zero, $zero
    sw $ra, 0x28($sp)
.L800A28C0:
    lui $at, %hi(D_800F840C)
    addu $at, $at, $s2
    lw $v1, %lo(D_800F840C)($at)
    ori $v0, $zero, 0x1E61
    bne $v1, $v0, .L800A2940
     nop
    lui $at, %hi(D_800F5BE1)
    addu $at, $at, $s0
    lbu $v0, %lo(D_800F5BE1)($at)
    nop
    andi $v0, $v0, 0x80
    bne $v0, $zero, .L800A2940
     nop
    lhu $v1, 0x0($s3)
    nop
    addiu $v0, $v1, 0x1
    sltiu $v1, $v1, 0x40
    beq $v1, $zero, .L800A2940
     sh $v0, 0x0($s3)
    addu $a0, $s1, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1
    lui $at, %hi(D_800F5BE1)
    addu $at, $at, $s0
    lbu $v0, %lo(D_800F5BE1)($at)
    addu $a3, $zero, $zero
    ori $v0, $v0, 0x80
    lui $at, %hi(D_800F5BE1)
    addu $at, $at, $s0
    sb $v0, %lo(D_800F5BE1)($at)
    jal QueueBattleCommand
     sw $zero, 0x10($sp)
.L800A2940:
    addiu $s0, $s0, 0x44
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L800A28C0
     addiu $s2, $s2, 0x68
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
