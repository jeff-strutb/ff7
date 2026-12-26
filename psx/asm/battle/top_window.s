# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800DCFD4 DrawBattleTopWindow
# WHAT IT DOES: Draws the window at the top of the battle.
# HOW: A message comes before the name of an action, which is asked for again at each picture. When the player wants help
#      texts, a second window tells of the thing under the cursor of the window that has the input: its command,
#      item, spell or limit, or the name of the target. It is empty while that window is not open. With a flag of the
#      saved game set, each living enemy is given to another routine first.
# Entry: the drawing list. Exit: the packets.
.section .text.DrawBattleTopWindow, "ax", @progbits
.globl DrawBattleTopWindow
DrawBattleTopWindow:
    lui $v0, %hi(partyFieldFlags)
    lbu $v0, %lo(partyFieldFlags)($v0)
    addiu $sp, $sp, -0x130
    sw $s1, 0x124($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x128($sp)
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L800DD030
     sw $s0, 0x120($sp)
    ori $s0, $zero, 0x4
.L800DCFFC:
    lui $v0, %hi(D_8016375E)
    lhu $v0, %lo(D_8016375E)($v0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800DD020
     nop
    jal DrawActorTurnMarker
     andi $a0, $s0, 0xFF
.L800DD020:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xC
    bne $v0, $zero, .L800DCFFC
     nop
.L800DD030:
    lui $v0, %hi(battle_message_shown)
    lbu $v0, %lo(battle_message_shown)($v0)
    nop
    beq $v0, $zero, .L800DD07C
     ori $a0, $zero, 0x8
    lui $a1, %hi(battle_message_number)
    lhu $a1, %lo(battle_message_number)($a1)
    jal GetKernelText
     ori $a2, $zero, 0x8
    addu $a0, $s1, $zero
    ori $a1, $zero, 0x19
    addu $a2, $zero, $zero
    addu $a3, $zero, $zero
    lui $at, %hi(window_text)
    sw $v0, %lo(window_text)($at)
    jal DrawBattleTextWindow
     sw $zero, 0x10($sp)
    j .L800DD0B4
     nop
.L800DD07C:
    lui $v0, %hi(action_name_wanted)
    lw $v0, %lo(action_name_wanted)($v0)
    nop
    beq $v0, $zero, .L800DD0B4
     addu $a0, $s1, $zero
    lui $a2, %hi(action_name_command)
    lbu $a2, %lo(action_name_command)($a2)
    lui $a3, %hi(action_name_number)
    lhu $a3, %lo(action_name_number)($a3)
    ori $a1, $zero, 0x16
    jal DrawBattleTextWindow
     sw $zero, 0x10($sp)
    lui $at, %hi(action_name_wanted)
    sw $zero, %lo(action_name_wanted)($at)
.L800DD0B4:
    lui $v0, %hi(menu_settings)
    lhu $v0, %lo(menu_settings)($v0)
    nop
    andi $v0, $v0, 0x4000
    beq $v0, $zero, .L800DD678
     nop
    lui $v1, %hi(battleInputWindow)
    lh $v1, %lo(battleInputWindow)($v1)
    lui $v0, %hi(no_help_text)
    addiu $v0, $v0, %lo(no_help_text)
    lui $at, %hi(window_text)
    sw $v0, %lo(window_text)($at)
    sltiu $v0, $v1, 0x19
    beq $v0, $zero, .L800DD660
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0EDC)
    addiu $at, $at, %lo(D_800A0EDC)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800DD10C:
    lui $v1, %hi(commandWindowState)
    lbu $v1, %lo(commandWindowState)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800DD660
     ori $a0, $zero, 0x5
    lui $v0, %hi(memberBattleRecords)
    addiu $v0, $v0, %lo(memberBattleRecords)
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    nop
    sll $a1, $v1, 4
    addu $a1, $a1, $v1
    sll $a1, $a1, 6
    addu $a1, $a1, $v0
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(memberListPlaces)
    addiu $at, $at, %lo(memberListPlaces)
    addu $at, $at, $v0
    lb $v1, 0x0($at)
    lui $at, %hi(D_800F90BF)
    addiu $at, $at, %lo(D_800F90BF)
    addu $at, $at, $v0
    lb $v0, 0x0($at)
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $a1, $a1, $v0
    lbu $a1, 0x4C($a1)
    jal GetKernelText
     addu $a2, $zero, $zero
    j .L800DD658
     nop
.L800DD19C:
    lui $v1, %hi(D_800F514E)
    lbu $v1, %lo(D_800F514E)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800DD660
     ori $a0, $zero, 0x5
    ori $a1, $zero, 0x12
    jal GetKernelText
     addu $a2, $zero, $zero
    j .L800DD658
     nop
.L800DD1C4:
    lui $v1, %hi(D_800F514F)
    lbu $v1, %lo(D_800F514F)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800DD660
     ori $a0, $zero, 0x5
    ori $a1, $zero, 0x13
    jal GetKernelText
     addu $a2, $zero, $zero
    j .L800DD658
     nop
.L800DD1EC:
    lui $v1, %hi(itemWindowState)
    lbu $v1, %lo(itemWindowState)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800DD660
     nop
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_800F90D1)
    addiu $at, $at, %lo(D_800F90D1)
    addu $at, $at, $v0
    lb $v1, 0x0($at)
    lui $at, %hi(D_800F90C8)
    addiu $at, $at, %lo(D_800F90C8)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    addu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(battleItems)
    addiu $at, $at, %lo(battleItems)
    addu $at, $at, $v0
    lhu $a1, 0x0($at)
    ori $v0, $zero, 0xFFFF
    beq $a1, $v0, .L800DD660
     ori $a0, $zero, 0x4
    jal GetKernelText
     addu $a2, $zero, $zero
    j .L800DD658
     nop
.L800DD278:
    lui $v1, %hi(magicWindowState)
    lbu $v1, %lo(magicWindowState)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800DD660
     nop
    lui $v0, %hi(commandMember)
    lbu $v0, %lo(commandMember)($v0)
    lui $a2, %hi(D_8009D954)
    addiu $a2, $a2, %lo(D_8009D954)
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    sll $a0, $v0, 3
    addu $a0, $a0, $v0
    sll $a0, $a0, 6
    addu $a3, $v1, $a2
    lui $at, %hi(D_800F90DA)
    addiu $at, $at, %lo(D_800F90DA)
    addu $at, $at, $a0
    lh $a1, 0x0($at)
    lui $at, %hi(D_800F90E3)
    addiu $at, $at, %lo(D_800F90E3)
    addu $at, $at, $a0
    lb $a2, 0x0($at)
    lui $at, %hi(D_800F90E2)
    addiu $at, $at, %lo(D_800F90E2)
    addu $at, $at, $a0
    lb $a0, 0x0($at)
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    addu $v1, $v1, $a0
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $a3
    lbu $a1, 0x0($v0)
    ori $v0, $zero, 0xFF
    beq $a1, $v0, .L800DD660
     addu $a0, $zero, $zero
    jal GetKernelText
     addu $a2, $zero, $zero
    j .L800DD658
     nop
.L800DD328:
    lui $v1, %hi(summonWindowState)
    lbu $v1, %lo(summonWindowState)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800DD660
     nop
    lui $a0, %hi(commandMember)
    lbu $a0, %lo(commandMember)($a0)
    lui $v1, %hi(D_8009DB14)
    addiu $v1, $v1, %lo(D_8009DB14)
    sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    addu $a3, $v0, $v1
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
    addu $v1, $v1, $a0
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $a3
    lbu $a1, 0x0($v1)
    ori $v0, $zero, 0xFF
    beq $a1, $v0, .L800DD660
     ori $a0, $zero, 0x1
    jal GetKernelText
     addu $a2, $zero, $zero
    j .L800DD658
     nop
.L800DD3C8:
    lui $v1, %hi(enemySkillWindowState)
    lbu $v1, %lo(enemySkillWindowState)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800DD660
     nop
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    lui $a1, %hi(D_8009DB94)
    addiu $a1, $a1, %lo(D_8009DB94)
    sll $a0, $v1, 4
    addu $a0, $a0, $v1
    sll $a0, $a0, 6
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    addu $a3, $a0, $a1
    lui $at, %hi(D_800F90FE)
    addiu $at, $at, %lo(D_800F90FE)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    lui $at, %hi(D_800F9107)
    addiu $at, $at, %lo(D_800F9107)
    addu $at, $at, $v0
    lb $a0, 0x0($at)
    lui $at, %hi(D_800F9106)
    addiu $at, $at, %lo(D_800F9106)
    addu $at, $at, $v0
    lb $v0, 0x0($at)
    sll $v1, $v1, 1
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a3
    lbu $a1, 0x0($v1)
    ori $v0, $zero, 0xFF
    beq $a1, $v0, .L800DD660
     ori $a0, $zero, 0x2
    jal GetKernelText
     addu $a2, $zero, $zero
    j .L800DD658
     nop
.L800DD470:
    lui $v1, %hi(D_800F5164)
    lbu $v1, %lo(D_800F5164)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800DD660
     ori $a0, $zero, 0x3
    lui $a1, %hi(limitMember)
    lbu $a1, %lo(limitMember)($a1)
    lui $a2, %hi(member_limits)
    addiu $a2, $a2, %lo(member_limits)
    sll $v1, $a1, 4
    addu $v1, $v1, $a1
    sll $v1, $v1, 6
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 6
    lui $at, %hi(D_800F9119)
    addiu $at, $at, %lo(D_800F9119)
    addu $at, $at, $v0
    lb $v0, 0x0($at)
    addu $v1, $v1, $a2
    addu $v1, $v1, $v0
    lbu $a1, 0x0($v1)
    jal GetKernelText
     addu $a2, $zero, $zero
    j .L800DD658
     nop
.L800DD4D8:
    lui $v1, %hi(coinWindowState)
    lbu $v1, %lo(coinWindowState)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800DD660
     ori $a0, $zero, 0x5
    lui $v0, %hi(memberBattleRecords)
    addiu $v0, $v0, %lo(memberBattleRecords)
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    nop
    sll $a1, $v1, 4
    addu $a1, $a1, $v1
    sll $a1, $a1, 6
    addu $a1, $a1, $v0
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(memberListPlaces)
    addiu $at, $at, %lo(memberListPlaces)
    addu $at, $at, $v0
    lb $v1, 0x0($at)
    lui $at, %hi(D_800F90BF)
    addiu $at, $at, %lo(D_800F90BF)
    addu $at, $at, $v0
    lb $v0, 0x0($at)
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $a1, $a1, $v0
    lbu $a1, 0x4C($a1)
    jal GetKernelText
     addu $a2, $zero, $zero
    j .L800DD658
     nop
.L800DD568:
    lui $v0, %hi(targetNotAllowed)
    lh $v0, %lo(targetNotAllowed)($v0)
    nop
    bne $v0, $zero, .L800DD660
     nop
    lui $v0, %hi(cinematicEffectActive)
    lbu $v0, %lo(cinematicEffectActive)($v0)
    nop
    bne $v0, $zero, .L800DD660
     nop
    lui $v0, %hi(targetMode)
    lbu $v0, %lo(targetMode)($v0)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L800DD5E8
     nop
    lui $v0, %hi(pointedActor)
    lbu $v0, %lo(pointedActor)($v0)
    nop
    sltiu $v0, $v0, 0x3
    bne $v0, $zero, .L800DD5D4
     ori $a0, $zero, 0x8
    ori $a1, $zero, 0x6
    jal GetKernelText
     ori $a2, $zero, 0x8
    j .L800DD658
     nop
.L800DD5D4:
    ori $a1, $zero, 0x5
    jal GetKernelText
     ori $a2, $zero, 0x8
    j .L800DD658
     nop
.L800DD5E8:
    lui $a1, %hi(pointedActor)
    lbu $a1, %lo(pointedActor)($a1)
    nop
    sltiu $v0, $a1, 0x3
    bne $v0, $zero, .L800DD614
     ori $a0, $zero, 0x7
    addiu $a1, $a1, -0x4
    jal GetKernelText
     ori $a2, $zero, 0x8
    j .L800DD658
     nop
.L800DD614:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_8009C748)
    addiu $v1, $v1, %lo(D_8009C748)
    addu $v0, $v0, $v1
.L800DD658:
    lui $at, %hi(window_text)
    sw $v0, %lo(window_text)($at)
.L800DD660:
    sw $zero, 0x10($sp)
    addu $a0, $s1, $zero
    ori $a1, $zero, 0x17
    addu $a2, $zero, $zero
    jal DrawBattleTextWindow
     addu $a3, $zero, $zero
.L800DD678:
    lw $ra, 0x128($sp)
    lw $s1, 0x124($sp)
    lw $s0, 0x120($sp)
    addiu $sp, $sp, 0x130
    jr $ra
     nop

# @table battle 800A0EDC D_800A0EDC
.section .rodata.D_800A0EDC, "a", @progbits
.globl D_800A0EDC
D_800A0EDC:
    .word .L800DD568
    .word .L800DD10C
    .word .L800DD19C
    .word .L800DD1C4
    .word .L800DD3C8
    .word .L800DD1EC
    .word .L800DD278
    .word .L800DD328
    .word .L800DD660
    .word .L800DD660
    .word .L800DD660
    .word .L800DD660
    .word .L800DD660
    .word .L800DD660
    .word .L800DD660
    .word .L800DD660
    .word .L800DD660
    .word .L800DD660
    .word .L800DD660
    .word .L800DD660
    .word .L800DD4D8
    .word .L800DD660
    .word .L800DD660
    .word .L800DD660
    .word .L800DD470
