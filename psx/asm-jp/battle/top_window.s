# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800DCFE0 DrawBattleTopWindow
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
    beq $v0, $zero, .L800DD03C
     sw $s0, 0x120($sp)
    ori $s0, $zero, 0x4
.L800DD008:
    lui $v0, %hi(D_80163B5A)
    lhu $v0, %lo(D_80163B5A)($v0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800DD02C
     nop
    jal DrawActorTurnMarker
     andi $a0, $s0, 0xFF
.L800DD02C:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xC
    bne $v0, $zero, .L800DD008
     nop
.L800DD03C:
    lui $v0, %hi(battle_message_shown)
    lbu $v0, %lo(battle_message_shown)($v0)
    nop
    beq $v0, $zero, .L800DD088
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
    j .L800DD0C0
     nop
.L800DD088:
    lui $v0, %hi(action_name_wanted)
    lw $v0, %lo(action_name_wanted)($v0)
    nop
    beq $v0, $zero, .L800DD0C0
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
.L800DD0C0:
    lui $v0, %hi(menu_settings)
    lhu $v0, %lo(menu_settings)($v0)
    nop
    andi $v0, $v0, 0x4000
    beq $v0, $zero, .L800DD6A4
     nop
    lui $v1, %hi(battleInputWindow)
    lh $v1, %lo(battleInputWindow)($v1)
    lui $v0, %hi(no_help_text)
    addiu $v0, $v0, %lo(no_help_text)
    lui $at, %hi(window_text)
    sw $v0, %lo(window_text)($at)
    sltiu $v0, $v1, 0x19
    beq $v0, $zero, .L800DD68C
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0EDC)
    addiu $at, $at, %lo(D_800A0EDC)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800DD118:
    lui $v1, %hi(commandWindowState)
    lbu $v1, %lo(commandWindowState)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800DD68C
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
    lui $at, %hi(D_800F94BB)
    addiu $at, $at, %lo(D_800F94BB)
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
    j .L800DD684
     nop
.L800DD1A8:
    lui $v1, %hi(D_800F554A)
    lbu $v1, %lo(D_800F554A)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800DD68C
     ori $a0, $zero, 0x5
    ori $a1, $zero, 0x12
    jal GetKernelText
     addu $a2, $zero, $zero
    j .L800DD684
     nop
.L800DD1D0:
    lui $v1, %hi(D_800F554B)
    lbu $v1, %lo(D_800F554B)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800DD68C
     ori $a0, $zero, 0x5
    ori $a1, $zero, 0x13
    jal GetKernelText
     addu $a2, $zero, $zero
    j .L800DD684
     nop
.L800DD1F8:
    lui $v1, %hi(itemWindowState)
    lbu $v1, %lo(itemWindowState)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800DD68C
     nop
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_800F94C4)
    addiu $at, $at, %lo(D_800F94C4)
    addu $at, $at, $v0
    lh $a0, 0x0($at)
    lui $at, %hi(D_800F94CD)
    addiu $at, $at, %lo(D_800F94CD)
    addu $at, $at, $v0
    lb $v1, 0x0($at)
    lui $at, %hi(D_800F94CC)
    addiu $at, $at, %lo(D_800F94CC)
    addu $at, $at, $v0
    lb $v0, 0x0($at)
    sll $a0, $a0, 1
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    addu $a0, $a0, $v1
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $at, %hi(battleItems)
    addiu $at, $at, %lo(battleItems)
    addu $at, $at, $v0
    lhu $a1, 0x0($at)
    ori $v0, $zero, 0xFFFF
    beq $a1, $v0, .L800DD68C
     ori $a0, $zero, 0x4
    jal GetKernelText
     addu $a2, $zero, $zero
    j .L800DD684
     nop
.L800DD29C:
    lui $v1, %hi(magicWindowState)
    lbu $v1, %lo(magicWindowState)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800DD68C
     nop
    lui $v0, %hi(commandMember)
    lbu $v0, %lo(commandMember)($v0)
    lui $a2, %hi(D_8009CFA4)
    addiu $a2, $a2, %lo(D_8009CFA4)
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    sll $a0, $v0, 3
    addu $a0, $a0, $v0
    sll $a0, $a0, 6
    addu $a3, $v1, $a2
    lui $at, %hi(D_800F94D6)
    addiu $at, $at, %lo(D_800F94D6)
    addu $at, $at, $a0
    lh $a1, 0x0($at)
    lui $at, %hi(D_800F94DF)
    addiu $at, $at, %lo(D_800F94DF)
    addu $at, $at, $a0
    lb $a2, 0x0($at)
    lui $at, %hi(D_800F94DE)
    addiu $at, $at, %lo(D_800F94DE)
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
    beq $a1, $v0, .L800DD68C
     addu $a0, $zero, $zero
    jal GetKernelText
     addu $a2, $zero, $zero
    j .L800DD684
     nop
.L800DD34C:
    lui $v1, %hi(summonWindowState)
    lbu $v1, %lo(summonWindowState)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800DD68C
     nop
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    lui $a1, %hi(D_8009D164)
    addiu $a1, $a1, %lo(D_8009D164)
    sll $a0, $v1, 4
    addu $a0, $a0, $v1
    sll $a0, $a0, 6
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    addu $a3, $a0, $a1
    lui $at, %hi(D_800F94E8)
    addiu $at, $at, %lo(D_800F94E8)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    lui $at, %hi(D_800F94F1)
    addiu $at, $at, %lo(D_800F94F1)
    addu $at, $at, $v0
    lb $a0, 0x0($at)
    lui $at, %hi(D_800F94F0)
    addiu $at, $at, %lo(D_800F94F0)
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
    beq $a1, $v0, .L800DD68C
     ori $a0, $zero, 0x1
    jal GetKernelText
     addu $a2, $zero, $zero
    j .L800DD684
     nop
.L800DD3F4:
    lui $v1, %hi(enemySkillWindowState)
    lbu $v1, %lo(enemySkillWindowState)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800DD68C
     nop
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    lui $a1, %hi(D_8009D1E4)
    addiu $a1, $a1, %lo(D_8009D1E4)
    sll $a0, $v1, 4
    addu $a0, $a0, $v1
    sll $a0, $a0, 6
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    addu $a3, $a0, $a1
    lui $at, %hi(D_800F94FA)
    addiu $at, $at, %lo(D_800F94FA)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    lui $at, %hi(D_800F9503)
    addiu $at, $at, %lo(D_800F9503)
    addu $at, $at, $v0
    lb $a0, 0x0($at)
    lui $at, %hi(D_800F9502)
    addiu $at, $at, %lo(D_800F9502)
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
    beq $a1, $v0, .L800DD68C
     ori $a0, $zero, 0x2
    jal GetKernelText
     addu $a2, $zero, $zero
    j .L800DD684
     nop
.L800DD49C:
    lui $v1, %hi(D_800F5560)
    lbu $v1, %lo(D_800F5560)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800DD68C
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
    lui $at, %hi(D_800F9515)
    addiu $at, $at, %lo(D_800F9515)
    addu $at, $at, $v0
    lb $v0, 0x0($at)
    addu $v1, $v1, $a2
    addu $v1, $v1, $v0
    lbu $a1, 0x0($v1)
    jal GetKernelText
     addu $a2, $zero, $zero
    j .L800DD684
     nop
.L800DD504:
    lui $v1, %hi(coinWindowState)
    lbu $v1, %lo(coinWindowState)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800DD68C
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
    lui $at, %hi(D_800F94BB)
    addiu $at, $at, %lo(D_800F94BB)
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
    j .L800DD684
     nop
.L800DD594:
    lui $v0, %hi(targetNotAllowed)
    lh $v0, %lo(targetNotAllowed)($v0)
    nop
    bne $v0, $zero, .L800DD68C
     nop
    lui $v0, %hi(cinematicEffectActive)
    lbu $v0, %lo(cinematicEffectActive)($v0)
    nop
    bne $v0, $zero, .L800DD68C
     nop
    lui $v0, %hi(targetMode)
    lbu $v0, %lo(targetMode)($v0)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L800DD614
     nop
    lui $v0, %hi(pointedActor)
    lbu $v0, %lo(pointedActor)($v0)
    nop
    sltiu $v0, $v0, 0x3
    bne $v0, $zero, .L800DD600
     ori $a0, $zero, 0x8
    ori $a1, $zero, 0x6
    jal GetKernelText
     ori $a2, $zero, 0x8
    j .L800DD684
     nop
.L800DD600:
    ori $a1, $zero, 0x5
    jal GetKernelText
     ori $a2, $zero, 0x8
    j .L800DD684
     nop
.L800DD614:
    lui $a1, %hi(pointedActor)
    lbu $a1, %lo(pointedActor)($a1)
    nop
    sltiu $v0, $a1, 0x3
    bne $v0, $zero, .L800DD640
     ori $a0, $zero, 0x7
    addiu $a1, $a1, -0x4
    jal GetKernelText
     ori $a2, $zero, 0x8
    j .L800DD684
     nop
.L800DD640:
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
    lui $v1, %hi(D_8009BD98)
    addiu $v1, $v1, %lo(D_8009BD98)
    addu $v0, $v0, $v1
.L800DD684:
    lui $at, %hi(window_text)
    sw $v0, %lo(window_text)($at)
.L800DD68C:
    sw $zero, 0x10($sp)
    addu $a0, $s1, $zero
    ori $a1, $zero, 0x17
    addu $a2, $zero, $zero
    jal DrawBattleTextWindow
     addu $a3, $zero, $zero
.L800DD6A4:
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
    .word .L800DD594
    .word .L800DD118
    .word .L800DD1A8
    .word .L800DD1D0
    .word .L800DD3F4
    .word .L800DD1F8
    .word .L800DD29C
    .word .L800DD34C
    .word .L800DD68C
    .word .L800DD68C
    .word .L800DD68C
    .word .L800DD68C
    .word .L800DD68C
    .word .L800DD68C
    .word .L800DD68C
    .word .L800DD68C
    .word .L800DD68C
    .word .L800DD68C
    .word .L800DD68C
    .word .L800DD68C
    .word .L800DD504
    .word .L800DD68C
    .word .L800DD68C
    .word .L800DD68C
    .word .L800DD49C
