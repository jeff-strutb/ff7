# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800C5BEC ClearBattleMessages
# WHAT IT DOES: Empties the queue of battle messages.
# HOW: Marks all 64 places as free.
# Entry: nothing. Exit: nothing.
.section .text.ClearBattleMessages, "ax", @progbits
.globl ClearBattleMessages
ClearBattleMessages:
    addiu $v1, $zero, -0x1
    ori $v0, $zero, 0x17A
.L800C5BF4:
    lui $at, %hi(battleMessageQueue)
    addiu $at, $at, %lo(battleMessageQueue)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    addiu $v0, $v0, -0x6
    bgez $v0, .L800C5BF4
     nop
    jr $ra
     nop

# @routine battle 800C5C18 QueueBattleMessage
# WHAT IT DOES: Puts a message in the first free place of the queue.
# HOW: Without a time it stays as long as the player's setting says.
# Entry: the text, the pictures to wait and one more, the pictures it stays or 0, whether it has a sound. Exit: nothing.
.section .text.QueueBattleMessage, "ax", @progbits
.globl QueueBattleMessage
QueueBattleMessage:
    addiu $sp, $sp, -0x18
    addu $t1, $zero, $zero
    addiu $t2, $zero, -0x1
    addiu $a1, $a1, 0xFF
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_800F9DAD)
    addiu $s0, $s0, %lo(D_800F9DAD)
    addiu $v1, $s0, -0x5
    addu $t0, $zero, $zero
    sw $ra, 0x14($sp)
.L800C5C40:
    lh $v0, 0x0($v1)
    nop
    bne $v0, $t2, .L800C5C94
     andi $v0, $a2, 0xFF
    sh $a0, 0x0($v1)
    lui $at, %hi(D_800F9DAC)
    addiu $at, $at, %lo(D_800F9DAC)
    addu $at, $at, $t0
    sb $a1, 0x0($at)
    lui $at, %hi(D_800F9DAA)
    addiu $at, $at, %lo(D_800F9DAA)
    addu $at, $at, $t0
    sh $a3, 0x0($at)
    bne $v0, $zero, .L800C5C8C
     nop
    jal GetMessageFrames
     nop
    j .L800C5CAC
     sb $v0, 0x0($s0)
.L800C5C8C:
    j .L800C5CAC
     sb $a2, 0x0($s0)
.L800C5C94:
    addiu $s0, $s0, 0x6
    addiu $v1, $v1, 0x6
    addiu $t1, $t1, 0x1
    slti $v0, $t1, 0x40
    bne $v0, $zero, .L800C5C40
     addiu $t0, $t0, 0x6
.L800C5CAC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800C5CC0 RunBattleMessages
# WHAT IT DOES: Shows the first message of the queue, and moves the queue up when its time is over.
# HOW: The first picture plays the sound. While the first message waits, or when there is none, the window is empty. The
#      queue moves up as long as its first place is free.
# Entry: nothing. Exit: nothing.
.section .text.RunBattleMessages, "ax", @progbits
.globl RunBattleMessages
RunBattleMessages:
    lui $v0, %hi(battleMessageFlags)
    lhu $v0, %lo(battleMessageFlags)($v0)
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(battleMessageQueue)
    addiu $s0, $s0, %lo(battleMessageQueue)
    sw $ra, 0x14($sp)
    lh $v1, 0x0($s0)
    ori $v0, $v0, 0x2
    lui $at, %hi(battleMessageFlags)
    sh $v0, %lo(battleMessageFlags)($at)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L800C5E60
     nop
    lui $v0, %hi(D_800F9DAC)
    lbu $v0, %lo(D_800F9DAC)($v0)
    nop
    bne $v0, $zero, .L800C5E58
     addiu $v0, $v0, -0x1
    lui $v0, %hi(D_800F9DAA)
    lh $v0, %lo(D_800F9DAA)($v0)
    nop
    beq $v0, $zero, .L800C5D30
     nop
    jal PlayBattleSoundCentred
     ori $a0, $zero, 0x2D7
    lui $at, %hi(D_800F9DAA)
    sh $zero, %lo(D_800F9DAA)($at)
.L800C5D30:
    lbu $v0, 0x5($s0)
    nop
    bne $v0, $zero, .L800C5E38
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
    addu $a2, $zero, $zero
    addu $t0, $s0, $zero
    addiu $a3, $zero, -0x1
    addiu $t1, $t0, 0x17A
.L800C5D54:
    lh $v0, 0x0($t0)
    nop
    bne $v0, $a3, .L800C5E20
     nop
    addu $a1, $zero, $zero
    sll $a0, $a1, 1
.L800C5D6C:
    addu $a0, $a0, $a1
    addiu $a1, $a1, 0x1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 1
    lui $at, %hi(battleMessageQueue)
    addiu $at, $at, %lo(battleMessageQueue)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    sll $a0, $a0, 1
    lui $at, %hi(battleMessageQueue)
    addiu $at, $at, %lo(battleMessageQueue)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(D_800F9DAC)
    addiu $at, $at, %lo(D_800F9DAC)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(D_800F9DAC)
    addiu $at, $at, %lo(D_800F9DAC)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    lui $at, %hi(D_800F9DAD)
    addiu $at, $at, %lo(D_800F9DAD)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(D_800F9DAD)
    addiu $at, $at, %lo(D_800F9DAD)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    lui $at, %hi(D_800F9DAA)
    addiu $at, $at, %lo(D_800F9DAA)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_800F9DAA)
    addiu $at, $at, %lo(D_800F9DAA)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    slti $v0, $a1, 0x3F
    bne $v0, $zero, .L800C5D6C
     sll $a0, $a1, 1
    sh $a3, 0x0($t1)
.L800C5E20:
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0x40
    beq $v0, $zero, .L800C5E80
     nop
    j .L800C5D54
     nop
.L800C5E38:
    lh $a0, 0x0($s0)
    jal ShowBattleMessage
     nop
    lbu $v0, 0x5($s0)
    nop
    addiu $v0, $v0, -0x1
    j .L800C5E80
     sb $v0, 0x5($s0)
.L800C5E58:
    lui $at, %hi(D_800F9DAC)
    sb $v0, %lo(D_800F9DAC)($at)
.L800C5E60:
    jal ShowBattleMessage
     addiu $a0, $zero, -0x1
    lui $v0, %hi(battleMessageFlags)
    lhu $v0, %lo(battleMessageFlags)($v0)
    nop
    andi $v0, $v0, 0xFFFD
    lui $at, %hi(battleMessageFlags)
    sh $v0, %lo(battleMessageFlags)($at)
.L800C5E80:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800C5E94 ChoosePlayerModels
# WHAT IT DOES: Picks the model of each party member, and sorts the three by the number of the model.
# HOW: Two characters have models that go with the weapon. On one stage the first character is shown in armour. A place
#      with nobody gets a number above all others.
# Entry: nothing. Exit: partyModelsToLoad.
.section .text.ChoosePlayerModels, "ax", @progbits
.globl ChoosePlayerModels
ChoosePlayerModels:
    addiu $sp, $sp, -0x30
    sw $s1, 0x1C($sp)
    addu $s1, $zero, $zero
    sw $s4, 0x28($sp)
    ori $s4, $zero, 0x1
    sw $s3, 0x24($sp)
    ori $s3, $zero, 0x10
    sw $s0, 0x18($sp)
    addu $s0, $zero, $zero
    sw $s2, 0x20($sp)
    lui $s2, %hi(shown_actors)
    addiu $s2, $s2, %lo(shown_actors)
    sw $ra, 0x2C($sp)
.L800C5EC8:
    lb $v1, 0x0($s2)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L800C5FDC
     ori $v0, $zero, 0xC8
    beq $v1, $s4, .L800C5EF0
     ori $v0, $zero, 0x7
    beq $v1, $v0, .L800C5F5C
     ori $v0, $zero, 0x4E
    j .L800C5F90
     nop
.L800C5EF0:
    jal GetMemberBattleRecord
     addu $a0, $s1, $zero
    lbu $v0, 0x411($v0)
    nop
    andi $v1, $v0, 0xF0
    ori $v0, $zero, 0x20
    beq $v1, $v0, .L800C5F3C
     slti $v0, $v1, 0x21
    beq $v0, $zero, .L800C5F28
     nop
    beq $v1, $s3, .L800C5FDC
     ori $v0, $zero, 0xB
    j .L800C5F44
     nop
.L800C5F28:
    ori $v0, $zero, 0x30
    beq $v1, $v0, .L800C5FDC
     ori $v0, $zero, 0xD
    j .L800C5F44
     nop
.L800C5F3C:
    j .L800C5FDC
     ori $v0, $zero, 0xC
.L800C5F44:
    lui $at, %hi(partyModelsToLoad)
    addiu $at, $at, %lo(partyModelsToLoad)
    addu $at, $at, $s0
    sh $s4, 0x0($at)
    j .L800C5FEC
     nop
.L800C5F5C:
    jal GetMemberBattleRecord
     addu $a0, $s1, $zero
    lbu $v0, 0x411($v0)
    nop
    andi $v1, $v0, 0xF0
    beq $v1, $s3, .L800C5F88
     ori $v0, $zero, 0x20
    beq $v1, $v0, .L800C5FDC
     ori $v0, $zero, 0xF
    j .L800C5FDC
     ori $v0, $zero, 0x7
.L800C5F88:
    j .L800C5FDC
     ori $v0, $zero, 0xE
.L800C5F90:
    lui $v1, %hi(battleSetup)
    lhu $v1, %lo(battleSetup)($v1)
    nop
    bne $v1, $v0, .L800C5FCC
     nop
    lb $v0, 0x0($s2)
    nop
    bne $v0, $zero, .L800C5FCC
     nop
    lui $at, %hi(partyModelsToLoad)
    addiu $at, $at, %lo(partyModelsToLoad)
    addu $at, $at, $s0
    sh $s3, 0x0($at)
    j .L800C5FEC
     nop
.L800C5FCC:
    lbu $v0, 0x0($s2)
    nop
    sll $v0, $v0, 24
    sra $v0, $v0, 24
.L800C5FDC:
    lui $at, %hi(partyModelsToLoad)
    addiu $at, $at, %lo(partyModelsToLoad)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
.L800C5FEC:
    lui $at, %hi(D_800FA9C6)
    addiu $at, $at, %lo(D_800FA9C6)
    addu $at, $at, $s0
    sh $s1, 0x0($at)
    addiu $s0, $s0, 0x4
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L800C5EC8
     addiu $s2, $s2, 0x10
    addu $t0, $zero, $zero
    addu $s1, $zero, $zero
.L800C6018:
    sll $a3, $s1, 2
.L800C601C:
    addiu $a0, $s1, 0x1
    sll $a2, $a0, 2
    lui $at, %hi(partyModelsToLoad)
    addiu $at, $at, %lo(partyModelsToLoad)
    addu $at, $at, $a2
    lh $v0, 0x0($at)
    lui $at, %hi(partyModelsToLoad)
    addiu $at, $at, %lo(partyModelsToLoad)
    addu $at, $at, $a3
    lh $a1, 0x0($at)
    addu $v1, $v0, $zero
    slt $v0, $v0, $a1
    beq $v0, $zero, .L800C60B4
     addu $s1, $a0, $zero
    lui $at, %hi(partyModelsToLoad)
    addiu $at, $at, %lo(partyModelsToLoad)
    addu $at, $at, $a3
    sh $v1, 0x0($at)
    lui $at, %hi(D_800FA9C6)
    addiu $at, $at, %lo(D_800FA9C6)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    lui $at, %hi(partyModelsToLoad)
    addiu $at, $at, %lo(partyModelsToLoad)
    addu $at, $at, $a2
    sh $a1, 0x0($at)
    lui $at, %hi(D_800FA9C6)
    addiu $at, $at, %lo(D_800FA9C6)
    addu $at, $at, $a3
    lh $v1, 0x0($at)
    lui $at, %hi(D_800FA9C6)
    addiu $at, $at, %lo(D_800FA9C6)
    addu $at, $at, $a3
    sh $v0, 0x0($at)
    lui $at, %hi(D_800FA9C6)
    addiu $at, $at, %lo(D_800FA9C6)
    addu $at, $at, $a2
    sh $v1, 0x0($at)
.L800C60B4:
    slti $v0, $s1, 0x2
    bne $v0, $zero, .L800C601C
     sll $a3, $s1, 2
    addiu $t0, $t0, 0x1
    slti $v0, $t0, 0x2
    bne $v0, $zero, .L800C6018
     addu $s1, $zero, $zero
    lw $ra, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine battle 800C60F4 GetMessageFrames
# WHAT IT DOES: Tells how many pictures a message stays, by the player's setting.
# HOW: A quarter of the setting, and 4.
# Entry: nothing. Exit: the pictures.
.section .text.GetMessageFrames, "ax", @progbits
.globl GetMessageFrames
GetMessageFrames:
    lui $v0, %hi(battleMessageSpeed)
    lbu $v0, %lo(battleMessageSpeed)($v0)
    nop
    srl $v0, $v0, 2
    jr $ra
     addiu $v0, $v0, 0x4
