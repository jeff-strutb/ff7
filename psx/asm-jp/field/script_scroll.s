# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800C6F64 SwitchGatewaysOpcode
# WHAT IT DOES: Opcode D2, mpjpo: shuts the lines that lead to other fields, or opens them.
# HOW: Puts the argument in the state of the field; 0 is open.
# Entry: nothing. Exit: goes on.
.section .text.SwitchGatewaysOpcode, "ax", @progbits
.globl SwitchGatewaysOpcode
SwitchGatewaysOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    lbu $v0, 0x1($v0)
    nop
    sb $v0, 0x36($v1)
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $v0, 0x0($v1)
    addiu $sp, $sp, -0x8
    addiu $v0, $v0, 0x2
    sh $v0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine field 800C6FE0 ScrollToPointOpcode
# WHAT IT DOES: Opcode 64, scr2d: puts the view at a point at once.
# HOW: The two arguments are the point; the view stays there.
# Entry: nothing. Exit: goes on.
.section .text.ScrollToPointOpcode, "ax", @progbits
.globl ScrollToPointOpcode
ScrollToPointOpcode:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    ori $v0, $zero, 0x4
    sw $ra, 0x10($sp)
    jal ReadFieldArgumentWord
     sb $v0, 0x1D($v1)
    ori $a0, $zero, 0x2
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentWord
     sh $v0, 0xA($v1)
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    nop
    sb $zero, 0x1F($v1)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    sh $v0, 0xC($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x6
    sh $v1, 0x0($a0)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C7068 ScrollToPlayerOpcode
# WHAT IT DOES: Opcode 62, scrlc: moves the view to the player's model.
# HOW: The arguments are the number of steps and the way to move.
# Entry: nothing. Exit: goes on.
.section .text.ScrollToPlayerOpcode, "ax", @progbits
.globl ScrollToPlayerOpcode
ScrollToPlayerOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    lbu $v0, 0x4($v0)
    nop
    sb $v0, 0x1D($v1)
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    ori $a0, $zero, 0x2
    lbu $v0, 0x2A($v1)
    ori $a1, $zero, 0x2
    jal ReadFieldArgumentWord
     sb $v0, 0x1E($v1)
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    nop
    sb $zero, 0x1F($v1)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    sh $v0, 0x20($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x5
    sh $v1, 0x0($a0)
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800C7118 ScrollToEntityOpcode
# WHAT IT DOES: Opcode 63, scrla: moves the view to the model of an entity.
# HOW: The arguments are the number of steps, the entity and the way to move. An entity without a model is ignored.
# Entry: nothing. Exit: goes on.
.section .text.ScrollToEntityOpcode, "ax", @progbits
.globl ScrollToEntityOpcode
ScrollToEntityOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $a0, $v0, $v1
    lbu $a1, 0x4($a0)
    lui $s0, %hi(scriptPlace)
    addiu $s0, $s0, %lo(scriptPlace)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800C71C4
     nop
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    lbu $v0, 0x5($a0)
    ori $a0, $zero, 0x2
    sb $v0, 0x1D($v1)
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    ori $a1, $zero, 0x2
    jal ReadFieldArgumentWord
     sb $v0, 0x1E($v1)
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    nop
    sh $v0, 0x20($v1)
    sb $zero, 0x1F($v1)
.L800C71C4:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    sll $a0, $a0, 1
    addu $a0, $a0, $s0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x6
    sh $v1, 0x0($a0)
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800C71FC ScrollToPartyMemberOpcode
# WHAT IT DOES: Opcode 6F, scrlp: moves the view to the model of a member of the party.
# HOW: The arguments are the number of steps, the place in the party and the way to move. For an empty place it asks
#      for the model of entity 255, which lies behind the table.
# Entry: nothing. Exit: goes on.
.section .text.ScrollToPartyMemberOpcode, "ax", @progbits
.globl ScrollToPartyMemberOpcode
ScrollToPartyMemberOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lbu $v0, 0x4($v0)
    nop
    lui $at, %hi(fieldParty)
    addiu $at, $at, %lo(fieldParty)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800C7264
     ori $v0, $zero, 0xFF
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
.L800C7264:
    nop
    addu $a0, $v0, $zero
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800C7304
     ori $a1, $zero, 0x2
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    lbu $v0, 0x5($v0)
    nop
    sb $v0, 0x1D($v1)
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    ori $a0, $zero, 0x2
    jal ReadFieldArgumentWord
     sb $v0, 0x1E($v1)
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    nop
    sh $v0, 0x20($v1)
    sb $zero, 0x1F($v1)
.L800C7304:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0x6
    sh $a0, 0x0($v1)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C733C EndScrollOpcode
# WHAT IT DOES: Opcode 65, scrcc: lets the view follow the player's model again.
# HOW: Sets the way to move to 0.
# Entry: nothing. Exit: goes on.
.section .text.EndScrollOpcode, "ax", @progbits
.globl EndScrollOpcode
EndScrollOpcode:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    sb $zero, 0x1D($v0)
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    nop
    lbu $v0, 0x2A($v1)
    nop
    sb $v0, 0x1E($v1)
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    sb $zero, 0x1F($v0)
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($v1)
    jr $ra
     addu $v0, $zero, $zero

# @routine field 800C73A4 ScrollToPointSmoothOpcode
# WHAT IT DOES: Opcode 66, scr2dc: moves the view to a point, slow at both ends.
# HOW: The arguments are the point and the number of steps.
# Entry: nothing. Exit: goes on.
.section .text.ScrollToPointSmoothOpcode, "ax", @progbits
.globl ScrollToPointSmoothOpcode
ScrollToPointSmoothOpcode:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x3
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    ori $v0, $zero, 0x6
    sw $ra, 0x10($sp)
    jal ReadFieldArgumentWord
     sb $v0, 0x1D($v1)
    ori $a0, $zero, 0x2
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    ori $a1, $zero, 0x5
    jal ReadFieldArgumentWord
     sh $v0, 0xA($v1)
    ori $a0, $zero, 0x4
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    ori $a1, $zero, 0x7
    jal ReadFieldArgumentWord
     sh $v0, 0xC($v1)
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    nop
    sb $zero, 0x1F($v1)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    sh $v0, 0x20($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x9
    sh $v1, 0x0($a0)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C7444 ScrollToPointEvenOpcode
# WHAT IT DOES: Opcode 68, scr2dl: moves the view to a point in even steps.
# HOW: The arguments are the point and the number of steps.
# Entry: nothing. Exit: goes on.
.section .text.ScrollToPointEvenOpcode, "ax", @progbits
.globl ScrollToPointEvenOpcode
ScrollToPointEvenOpcode:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x3
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    ori $v0, $zero, 0x5
    sw $ra, 0x10($sp)
    jal ReadFieldArgumentWord
     sb $v0, 0x1D($v1)
    ori $a0, $zero, 0x2
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    ori $a1, $zero, 0x5
    jal ReadFieldArgumentWord
     sh $v0, 0xA($v1)
    ori $a0, $zero, 0x4
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    ori $a1, $zero, 0x7
    jal ReadFieldArgumentWord
     sh $v0, 0xC($v1)
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    nop
    sb $zero, 0x1F($v1)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    sh $v0, 0x20($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x9
    sh $v1, 0x0($a0)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C74E4 WaitForScrollOpcode
# WHAT IT DOES: Opcode 67, scrlw: waits until the view has arrived.
# HOW: Then a view that went to a model stays with it, and one that went to a point stays there.
# Entry: nothing. Exit: goes on, or the turn is over while the view moves.
.section .text.WaitForScrollOpcode, "ax", @progbits
.globl WaitForScrollOpcode
WaitForScrollOpcode:
    lui $a0, %hi(fieldState)
    lw $a0, %lo(fieldState)($a0)
    nop
    lbu $v1, 0x1F($a0)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800C756C
     nop
    lbu $v1, 0x1D($a0)
    nop
    beq $v1, $zero, .L800C7530
     slti $v0, $v1, 0x4
    bne $v0, $zero, .L800C752C
     ori $v0, $zero, 0x1
    slti $v0, $v1, 0x7
    beq $v0, $zero, .L800C7530
     slti $v0, $v1, 0x5
    bne $v0, $zero, .L800C7530
     ori $v0, $zero, 0x4
.L800C752C:
    sb $v0, 0x1D($a0)
.L800C7530:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    sb $zero, 0x1F($v0)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x1
    j .L800C7570
     sh $v1, 0x0($a0)
.L800C756C:
    ori $v0, $zero, 0x1
.L800C7570:
    jr $ra
     nop
