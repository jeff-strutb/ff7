# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine batres 801B0000 RunBattleEnd
# WHAT IT DOES: Ends a battle: the last scripts, the victory pose, the experience, AP, gil and items, and the
#      party as it is saved.
# HOW: The next program is loaded while the pose is shown, or after it when a pose or its music has to begin
#      first. Only a battle that was won brings anything. An enemy counts when it was beaten and did not
#      leave; it drops an item unless one was stolen from it or it was changed into one. Characters who did
#      not fight get half the experience.
# Entry: nothing. Exit: nothing.
.section .text.RunBattleEnd, "ax", @progbits
.globl RunBattleEnd
RunBattleEnd:
    addiu $sp, $sp, -0x88
    sw $s2, 0x68($sp)
    lui $s2, %hi(D_800F87C2)
    lhu $s2, %lo(D_800F87C2)($s2)
    lui $t0, %hi(available_characters)
    lhu $t0, %lo(available_characters)($t0)
    sw $s4, 0x70($sp)
    addu $s4, $zero, $zero
    sw $s5, 0x74($sp)
    addu $s5, $zero, $zero
    sw $s1, 0x64($sp)
    addu $s1, $zero, $zero
    sw $s3, 0x6C($sp)
    addiu $s3, $zero, -0x1
    sw $s0, 0x60($sp)
    addu $s0, $zero, $zero
    sw $ra, 0x84($sp)
    sw $fp, 0x80($sp)
    sw $s7, 0x7C($sp)
    sw $s6, 0x78($sp)
    sw $zero, 0x10($sp)
    sw $zero, 0x20($sp)
    sw $zero, 0x28($sp)
    sw $t0, 0x18($sp)
.L801B0060:
    lui $at, %hi(D_800F87E4)
    addu $at, $at, $s0
    lb $v0, %lo(D_800F87E4)($at)
    nop
    beq $v0, $s3, .L801B0084
     addu $a0, $s1, $zero
    ori $a1, $zero, 0x6
    jal RunActorAiScript
     ori $a2, $zero, 0x6
.L801B0084:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0xA
    bne $v0, $zero, .L801B0060
     addiu $s0, $s0, 0x68
    lui $v0, %hi(D_800F87CC)
    lhu $v0, %lo(D_800F87CC)($v0)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L801B00F8
     nop
    addu $s1, $zero, $zero
    ori $a1, $zero, 0x1A0
    lui $v0, %hi(D_80075B6C)
    addiu $v0, $v0, %lo(D_80075B6C)
    lw $a0, 0x0($v0)
    addiu $v0, $v0, 0x4
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
.L801B00D4:
    lui $at, %hi(D_800F8808)
    addu $at, $at, $a1
    lw $v0, %lo(D_800F8808)($at)
    addiu $a1, $a1, 0x68
    addiu $s1, $s1, 0x1
    sw $v0, 0x0($v1)
    slti $v0, $s1, 0x6
    bne $v0, $zero, .L801B00D4
     addiu $v1, $v1, 0x4
.L801B00F8:
    lui $a0, %hi(D_800F81CE)
    lhu $a0, %lo(D_800F81CE)($a0)
    nop
    beq $a0, $zero, .L801B0200
     nop
    jal CountBits
     addu $s1, $zero, $zero
    addu $a2, $v0, $zero
    addu $a1, $zero, $zero
    addiu $a3, $zero, -0x1
    addu $a0, $zero, $zero
.L801B0124:
    lui $at, %hi(D_800F87E4)
    addu $at, $at, $a0
    lb $v0, %lo(D_800F87E4)($at)
    nop
    beq $v0, $a3, .L801B0170
     nop
    lui $at, %hi(D_800F8808)
    addu $at, $at, $a0
    lw $v0, %lo(D_800F8808)($at)
    lw $t0, 0x20($sp)
    lui $at, %hi(D_800F8804)
    addu $at, $at, $a0
    lhu $v1, %lo(D_800F8804)($at)
    addu $t0, $t0, $v0
    sw $t0, 0x20($sp)
    lw $t0, 0x28($sp)
    addiu $a1, $a1, 0x1
    addu $t0, $t0, $v1
    sw $t0, 0x28($sp)
.L801B0170:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x4
    bne $v0, $zero, .L801B0124
     addiu $a0, $a0, 0x68
    lw $t0, 0x20($sp)
    nop
    div $zero, $t0, $a2
    bne $a2, $zero, .L801B0198
     nop
    break 7
.L801B0198:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L801B01B0
     lui $at, 0x8000
    bne $t0, $at, .L801B01B0
     nop
    break 6
.L801B01B0:
    mflo $t0
    nop
    sw $t0, 0x20($sp)
    lw $t0, 0x28($sp)
    nop
    div $zero, $t0, $a2
    bne $a2, $zero, .L801B01D4
     nop
    break 7
.L801B01D4:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L801B01EC
     lui $at, 0x8000
    bne $t0, $at, .L801B01EC
     nop
    break 6
.L801B01EC:
    mflo $t0
    bne $a1, $zero, .L801B0200
     sw $t0, 0x28($sp)
    lui $at, %hi(D_800F81CE)
    sh $zero, %lo(D_800F81CE)($at)
.L801B0200:
    lui $v1, %hi(D_80163B66)
    lhu $v1, %lo(D_80163B66)($v1)
    nop
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L801B021C
     andi $v0, $v1, 0x80
    ori $s2, $s2, 0x40
.L801B021C:
    beq $v0, $zero, .L801B022C
     andi $v0, $s2, 0x40
    ori $s2, $s2, 0x80
    andi $v0, $s2, 0x40
.L801B022C:
    beq $v0, $zero, .L801B0238
     addiu $v0, $zero, -0x21
    and $s2, $s2, $v0
.L801B0238:
    andi $v0, $s2, 0x20
    beq $v0, $zero, .L801B0248
     addiu $v0, $zero, -0x5
    and $s2, $s2, $v0
.L801B0248:
    andi $v0, $s2, 0x2
    beq $v0, $zero, .L801B0278
     addiu $v1, $zero, -0x9
    lui $v0, %hi(D_800F81C8)
    lhu $v0, %lo(D_800F81C8)($v0)
    nop
    andi $v0, $v0, 0xF
    beq $v0, $zero, .L801B0278
     and $s2, $s2, $v1
    addiu $v0, $zero, -0x3
    and $s2, $s2, $v0
    ori $s2, $s2, 0x8
.L801B0278:
    jal ResetBattleSpoils
     addu $s1, $zero, $zero
.L801B0280:
    addu $a0, $zero, $zero
    addu $a1, $s1, $zero
    ori $a2, $zero, 0x4
    jal QueueBattleEvent
     addu $a3, $zero, $zero
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0xA
    bne $v0, $zero, .L801B0280
     addu $a0, $zero, $zero
    lui $v1, %hi(D_80163ABC)
    addiu $v1, $v1, %lo(D_80163ABC)
    addiu $a1, $v1, 0x30
.L801B02B0:
    lw $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0x1831
    sw $v0, 0x0($v1)
    addiu $v1, $v1, 0x10
    lui $at, %hi(D_80163AC0)
    addu $at, $at, $a0
    sw $v0, %lo(D_80163AC0)($at)
    slt $v0, $v1, $a1
    bne $v0, $zero, .L801B02B0
     addiu $a0, $a0, 0x10
    andi $v0, $s2, 0x8
    bne $v0, $zero, .L801B03B0
     andi $v0, $s2, 0x2
    beq $v0, $zero, .L801B0318
     andi $v0, $s2, 0x40
    bne $v0, $zero, .L801B03B0
     nop
    ori $s4, $zero, 0x1E
    jal ShowBattleText
     ori $a0, $zero, 0x8
    ori $v0, $zero, 0x1
    lui $at, %hi(battleEndMusicPending)
    sh $v0, %lo(battleEndMusicPending)($at)
    j .L801B03B0
     nop
.L801B0318:
    andi $v0, $s2, 0x4
    beq $v0, $zero, .L801B0354
     andi $v0, $s2, 0x40
    bne $v0, $zero, .L801B03B0
     ori $v1, $zero, 0xE
    ori $s4, $zero, 0x8
    ori $v0, $zero, 0xD0
.L801B0334:
    lui $at, %hi(D_800F87F2)
    addu $at, $at, $v0
    sb $v1, %lo(D_800F87F2)($at)
    addiu $v0, $v0, -0x68
    bltz $v0, .L801B03B0
     nop
    j .L801B0334
     nop
.L801B0354:
    lui $v0, %hi(D_80163A20)
    lhu $v0, %lo(D_80163A20)($v0)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B03B0
     nop
    lui $v0, %hi(D_80163B66)
    lhu $v0, %lo(D_80163B66)($v0)
    nop
    andi $v0, $v0, 0x100
    bne $v0, $zero, .L801B03B0
     ori $v1, $zero, 0xC
    ori $v0, $zero, 0xD0
.L801B0388:
    lui $at, %hi(D_800F87F2)
    addu $at, $at, $v0
    sb $v1, %lo(D_800F87F2)($at)
    addiu $v0, $v0, -0x68
    bgez $v0, .L801B0388
     nop
    ori $s4, $zero, 0x31
    ori $v0, $zero, 0x1
    lui $at, %hi(victoryPosePending)
    sh $v0, %lo(victoryPosePending)($at)
.L801B03B0:
    lui $v1, %hi(victoryPosePending)
    lhu $v1, %lo(victoryPosePending)($v1)
    lui $v0, %hi(battleEndMusicPending)
    lhu $v0, %lo(battleEndMusicPending)($v0)
    nop
    or $s0, $v1, $v0
    bne $s0, $zero, .L801B03D8
     nop
    jal NextProgramLoad
     nop
.L801B03D8:
    beq $s4, $zero, .L801B0404
     addu $s1, $zero, $zero
.L801B03E0:
    jal RunBattleAnimations
     addiu $s1, $s1, 0x1
    slt $v0, $s1, $s4
    beq $v0, $zero, .L801B0404
     nop
    j .L801B03E0
     nop
.L801B03FC:
    jal RunBattleAnimations
     nop
.L801B0404:
    lui $v0, %hi(victoryPosePending)
    lhu $v0, %lo(victoryPosePending)($v0)
    lui $v1, %hi(battleEndMusicPending)
    lhu $v1, %lo(battleEndMusicPending)($v1)
    nop
    or $v0, $v0, $v1
    bne $v0, $zero, .L801B03FC
     nop
    beq $s0, $zero, .L801B0434
     nop
    jal NextProgramLoad
     nop
.L801B0434:
    lui $v0, %hi(D_800F87CC)
    lhu $v0, %lo(D_800F87CC)($v0)
    nop
    andi $v0, $v0, 0x8
    bne $v0, $zero, .L801B0464
     andi $v0, $s2, 0x2
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal QueueAnimNote
     addu $a3, $zero, $zero
    andi $v0, $s2, 0x2
.L801B0464:
    beq $v0, $zero, .L801B0480
     nop
    lui $v1, %hi(battleExitFlags)
    addiu $v1, $v1, %lo(battleExitFlags)
    lhu $v0, 0x0($v1)
    j .L801B04A0
     ori $v0, $v0, 0x1
.L801B0480:
    andi $v0, $s2, 0xC
    beq $v0, $zero, .L801B04A8
     addu $s1, $zero, $zero
    lui $v1, %hi(battleExitFlags)
    addiu $v1, $v1, %lo(battleExitFlags)
    lhu $v0, 0x0($v1)
    nop
    ori $v0, $v0, 0x8
.L801B04A0:
    sh $v0, 0x0($v1)
    addu $s1, $zero, $zero
.L801B04A8:
    addiu $a2, $zero, -0x1
    lui $a1, %hi(D_800F81C8)
    addiu $a1, $a1, %lo(D_800F81C8)
    ori $a0, $zero, 0x1A0
.L801B04B8:
    lui $at, %hi(D_800F87E4)
    addu $at, $at, $a0
    lb $v0, %lo(D_800F87E4)($at)
    nop
    beq $v0, $a2, .L801B04E8
     addiu $v1, $s1, 0x4
    lhu $v0, 0x0($a1)
    nop
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B04FC
     ori $v0, $zero, 0x6
.L801B04E8:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x6
    bne $v0, $zero, .L801B04B8
     addiu $a0, $a0, 0x68
    ori $v0, $zero, 0x6
.L801B04FC:
    bne $s1, $v0, .L801B051C
     addu $s1, $zero, $zero
    lui $v1, %hi(battleExitFlags)
    addiu $v1, $v1, %lo(battleExitFlags)
    lhu $v0, 0x0($v1)
    nop
    ori $v0, $v0, 0x8
    sh $v0, 0x0($v1)
.L801B051C:
    jal RunBattleAnimations
     addu $s0, $zero, $zero
    jal ReturnReservedItems
     ori $a0, $zero, 0xA
.L801B052C:
    sll $a0, $s0, 16
    jal ReturnReservedItems
     sra $a0, $a0, 16
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L801B052C
     nop
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x10
    bne $v0, $zero, .L801B051C
     nop
    jal ShowBattleMessage
     addiu $a0, $zero, -0x1
    addu $s1, $zero, $zero
    ori $a2, $zero, 0xFFFF
    addiu $a3, $zero, -0x200
    lui $a1, %hi(item_stock)
    addiu $a1, $a1, %lo(item_stock)
    lui $a0, %hi(battleItems)
    addiu $a0, $a0, %lo(battleItems)
.L801B057C:
    sh $a2, 0x0($a1)
    lhu $v1, 0x0($a0)
    nop
    beq $v1, $a2, .L801B05A8
     andi $v1, $v1, 0x1FF
    lbu $v0, 0x2($a0)
    nop
    sll $v0, $v0, 9
    and $v0, $v0, $a3
    or $v1, $v1, $v0
    sh $v1, 0x0($a1)
.L801B05A8:
    addiu $a1, $a1, 0x2
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x140
    bne $v0, $zero, .L801B057C
     addiu $a0, $a0, 0x6
    andi $v0, $s2, 0xDE
    bne $v0, $zero, .L801B0944
     nop
    lui $v0, %hi(D_800F87CC)
    lhu $v0, %lo(D_800F87CC)($v0)
    nop
    andi $v0, $v0, 0x20
    bne $v0, $zero, .L801B0944
     ori $t0, $zero, 0x4
    sw $t0, 0x10($sp)
    addu $s1, $zero, $zero
    lui $s6, %hi(D_800F6340)
    addiu $s6, $s6, %lo(D_800F6340)
    lui $s3, %hi(battle_exp)
    addiu $s3, $s3, %lo(battle_exp)
    ori $s2, $zero, 0x1A0
    addu $s4, $zero, $zero
.L801B0600:
    lui $at, %hi(D_80163A54)
    addu $at, $at, $s4
    lh $v1, %lo(D_80163A54)($at)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L801B0780
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $a0, $v0, $s6
    lui $at, %hi(actorValues)
    addu $at, $at, $s2
    lw $v0, %lo(actorValues)($at)
    nop
    andi $v0, $v0, 0x4001
    beq $v0, $zero, .L801B0780
     addiu $a1, $s1, 0x4
    lhu $v0, 0x1E88($s6)
    nop
    srav $v0, $v0, $a1
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B0780
     nop
    lw $v0, 0x0($s3)
    lui $at, %hi(D_800F8838)
    addu $at, $at, $s2
    lw $v1, %lo(D_800F8838)($at)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x0($s3)
    lw $v0, 0x8($s3)
    lui $at, %hi(D_800F8834)
    addu $at, $at, $s2
    lw $v1, %lo(D_800F8834)($at)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x8($s3)
    lhu $v1, 0x9E($a0)
    lw $v0, 0x4($s3)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x4($s3)
    sll $v0, $a1, 4
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5FDD)
    addu $at, $at, $v0
    lbu $v0, %lo(D_800F5FDD)($at)
    nop
    andi $v0, $v0, 0x11
    bne $v0, $zero, .L801B0780
     addu $a2, $zero, $zero
    addu $a1, $zero, $zero
    jal RollEnemyItem
     ori $a3, $zero, 0x100
    addu $a2, $v0, $zero
    andi $v1, $a2, 0xFFFF
    ori $v0, $zero, 0xFFFF
    beq $v1, $v0, .L801B0780
     nop
    blez $s5, .L801B0750
     addu $s0, $zero, $zero
    addu $a1, $v1, $zero
    addu $a0, $s3, $zero
    addu $v1, $zero, $zero
.L801B0708:
    lui $at, %hi(items_won)
    addu $at, $at, $v1
    lh $v0, %lo(items_won)($at)
    nop
    bne $v0, $a1, .L801B073C
     nop
    lui $at, %hi(D_8009CE5A)
    addu $at, $at, $v1
    lhu $v0, %lo(D_8009CE5A)($at)
    nop
    addiu $v0, $v0, 0x1
    j .L801B0750
     sh $v0, 0x32($a0)
.L801B073C:
    addiu $a0, $a0, 0x6
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $s5
    bne $v0, $zero, .L801B0708
     addiu $v1, $v1, 0x6
.L801B0750:
    bne $s0, $s5, .L801B0780
     sll $v0, $s0, 1
    addiu $s5, $s0, 0x1
    addu $v0, $v0, $s0
    sll $v0, $v0, 1
    ori $v1, $zero, 0x1
    lui $at, %hi(items_won)
    addu $at, $at, $v0
    sh $a2, %lo(items_won)($at)
    lui $at, %hi(D_8009CE5A)
    addu $at, $at, $v0
    sh $v1, %lo(D_8009CE5A)($at)
.L801B0780:
    addiu $s2, $s2, 0x68
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x6
    bne $v0, $zero, .L801B0600
     addiu $s4, $s4, 0x10
    lui $a0, %hi(gil_bonus)
    lbu $a0, %lo(gil_bonus)($a0)
    nop
    beq $a0, $zero, .L801B07C8
     nop
    lui $v1, %hi(battle_gil)
    addiu $v1, $v1, %lo(battle_gil)
    lw $v0, 0x0($v1)
    nop
    mult $v0, $a0
    mflo $t0
    sra $v0, $t0, 4
    sw $v0, 0x0($v1)
.L801B07C8:
    jal ClearNewMateria
     addu $s1, $zero, $zero
    sw $zero, 0x58($sp)
    addu $fp, $zero, $zero
    addu $s7, $zero, $zero
    addu $s6, $zero, $zero
.L801B07E0:
    addu $s0, $zero, $zero
    lw $s5, 0x58($sp)
    addu $s4, $zero, $zero
    sw $s6, 0x30($sp)
    sw $s7, 0x38($sp)
    sw $fp, 0x40($sp)
.L801B07F8:
    lui $at, %hi(party_members)
    addu $at, $at, $s1
    lbu $v1, %lo(party_members)($at)
    lui $at, %hi(character_records)
    addu $at, $at, $s4
    lbu $v0, %lo(character_records)($at)
    nop
    bne $v1, $v0, .L801B0904
     addu $a2, $zero, $zero
    ori $v0, $zero, 0x1
    sllv $v0, $v0, $v1
    lw $t0, 0x18($sp)
    nor $v0, $zero, $v0
    and $t0, $t0, $v0
    lui $v0, %hi(character_records)
    addiu $v0, $v0, %lo(character_records)
    sw $t0, 0x18($sp)
    lw $t0, 0x40($sp)
    addu $s3, $s4, $v0
    lui $at, %hi(actorValues)
    addu $at, $at, $t0
    lw $v0, %lo(actorValues)($at)
    lw $t0, 0x30($sp)
    lui $v1, %hi(memberBattleRecords)
    addiu $v1, $v1, %lo(memberBattleRecords)
    andi $v0, $v0, 0x4001
    bne $v0, $zero, .L801B0894
     addu $s2, $t0, $v1
    lui $a1, %hi(battle_ap)
    lw $a1, %lo(battle_ap)($a1)
    jal GiveMateriaAp
     addu $a0, $s1, $zero
    lbu $a1, 0x0($s2)
    lui $a2, %hi(battle_exp)
    lw $a2, %lo(battle_exp)($a2)
    beq $a1, $zero, .L801B0894
     mult $a2, $a1
    mflo $t0
    srl $a2, $t0, 4
.L801B0894:
    addu $a0, $s3, $zero
    addu $a1, $a2, $zero
    jal GiveCharacterExp
     addu $a2, $s1, $zero
    lui $at, %hi(D_800F6263)
    addu $at, $at, $s5
    lbu $a1, %lo(D_800F6263)($at)
    lui $at, %hi(D_800F6260)
    addu $at, $at, $s5
    lbu $a2, %lo(D_800F6260)($at)
    jal UpdateLearnedLimits
     addu $a0, $s3, $zero
    lw $t0, 0x38($sp)
    lui $at, %hi(D_8009CE3E)
    addu $at, $at, $t0
    sh $v0, %lo(D_8009CE3E)($at)
    lui $at, %hi(D_800F6280)
    addu $at, $at, $s5
    lw $v1, %lo(D_800F6280)($at)
    lui $at, %hi(D_800F6284)
    addu $at, $at, $s5
    lw $v0, %lo(D_800F6284)($at)
    nop
    xor $a1, $v1, $v0
    beq $a1, $zero, .L801B0904
     nop
    jal SaveLearnedEnemySkills
     addu $a0, $s3, $zero
.L801B0904:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x9
    bne $v0, $zero, .L801B07F8
     addiu $s4, $s4, 0x84
    addiu $fp, $fp, 0x68
    addiu $s7, $s7, 0xC
    addiu $s6, $s6, 0x440
    addiu $s1, $s1, 0x1
    lw $t0, 0x58($sp)
    slti $v0, $s1, 0x3
    addiu $t0, $t0, 0x34
    bne $v0, $zero, .L801B07E0
     sw $t0, 0x58($sp)
    lw $a0, 0x18($sp)
    jal GiveExpToAbsentMembers
     nop
.L801B0944:
    lw $a0, 0x20($sp)
    lw $a1, 0x28($sp)
    jal SaveBattleStateToParty
     nop
    jal StopBattleSounds
     nop
    lhu $t0, 0x10($sp)
    lui $at, %hi(blank_picture)
    sh $t0, %lo(blank_picture)($at)
    lui $v0, %hi(blank_picture)
    lhu $v0, %lo(blank_picture)($v0)
    ori $v1, $zero, 0x4
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B098C
     nop
    jal InitBattleResults
     nop
.L801B098C:
    lw $ra, 0x84($sp)
    lw $fp, 0x80($sp)
    lw $s7, 0x7C($sp)
    lw $s6, 0x78($sp)
    lw $s5, 0x74($sp)
    lw $s4, 0x70($sp)
    lw $s3, 0x6C($sp)
    lw $s2, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x88
    jr $ra
     nop
