# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800C814C FaceEntityOpcode
# WHAT IT DOES: Opcode B6, dira: turns the entity's model toward another entity's at once.
# HOW: The argument is the other entity.
# Entry: nothing. Exit: the turn is over, or goes on when one of the two has no model.
.section .text.FaceEntityOpcode, "ax", @progbits
.globl FaceEntityOpcode
FaceEntityOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C8174
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A09AC)
    addiu $a0, $a0, %lo(D_800A09AC)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x1
.L800C8174:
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
    lbu $a0, 0x1($v0)
    jal FaceModelOfEntity
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C81C0 FacePartyMemberOpcode
# WHAT IT DOES: Opcode 34, pdira: turns the entity's model toward a member of the party at once.
# HOW: The argument is the member's place in the party. An empty place gives an entity without a model.
# Entry: nothing. Exit: the turn is over, or goes on when one of the two has no model.
.section .text.FacePartyMemberOpcode, "ax", @progbits
.globl FacePartyMemberOpcode
FacePartyMemberOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C81E8
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A09B4)
    addiu $a0, $a0, %lo(D_800A09B4)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x1
.L800C81E8:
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
    lbu $v0, 0x1($v0)
    nop
    lui $at, %hi(fieldParty)
    addiu $at, $at, %lo(fieldParty)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    ori $v0, $zero, 0xFF
    bne $a0, $v0, .L800C8244
     nop
    j .L800C8254
     ori $a0, $zero, 0xFF
.L800C8244:
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $a0
    lbu $a0, 0x0($at)
.L800C8254:
    jal FaceModelOfEntity
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C826C FaceModelOfEntity
# WHAT IT DOES: Turns the running entity's model toward another entity's at once for an opcode.
# HOW: Two models in one place are taken as one unit apart, for the direction divides by the distance. A turn that
#      still runs is dropped.
# Entry: the other entity. Exit: the turn is over, or goes on when one of the two has no model.
.section .text.FaceModelOfEntity, "ax", @progbits
.globl FaceModelOfEntity
FaceModelOfEntity:
    lui $a2, %hi(currentEntity)
    lbu $a2, %lo(currentEntity)($a2)
    addiu $sp, $sp, -0x40
    sw $ra, 0x38($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a2
    lbu $v1, 0x0($at)
    ori $a1, $zero, 0xFF
    beq $v1, $a1, .L800C82BC
     nop
    sll $v0, $a0, 16
    sra $a3, $v0, 16
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a3
    lbu $v0, 0x0($at)
    nop
    bne $v0, $a1, .L800C82D8
     nop
.L800C82BC:
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a2, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    j .L800C84FC
     addu $v0, $zero, $zero
.L800C82D8:
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $a1, %hi(scriptModels)
    lw $a1, %lo(scriptModels)($a1)
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lw $v0, 0xC($v0)
    nop
    sra $t0, $v0, 12
    sw $t0, 0x10($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a2
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lw $v0, 0x10($v0)
    nop
    sra $t1, $v0, 12
    sw $t1, 0x14($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a2
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lw $v0, 0x14($v0)
    nop
    sra $v0, $v0, 12
    sw $v0, 0x18($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a3
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lw $a0, 0xC($v0)
    nop
    sra $a0, $a0, 12
    sw $a0, 0x20($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a3
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lw $v0, 0x10($v0)
    nop
    sra $a2, $v0, 12
    sw $a2, 0x24($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a3
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lw $v0, 0x14($v0)
    nop
    sra $v0, $v0, 12
    bne $t0, $a0, .L800C8418
     sw $v0, 0x28($sp)
    bne $t1, $a2, .L800C841C
     addiu $a0, $sp, 0x10
    addiu $v0, $t0, 0x1
    sw $v0, 0x10($sp)
.L800C8418:
    addiu $a0, $sp, 0x10
.L800C841C:
    addiu $a1, $sp, 0x20
    jal GetFieldDirection
     addiu $a2, $sp, 0x30
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    nop
    sll $v1, $a0, 5
    addu $v1, $v1, $a0
    lui $a0, %hi(scriptModels)
    lw $a0, %lo(scriptModels)($a0)
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sb $v0, 0x38($v1)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sb $zero, 0x3B($v0)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sb $zero, 0x3A($v0)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    ori $v0, $zero, 0x1
.L800C84FC:
    addiu $v1, $v1, 0x2
    sh $v1, 0x0($a0)
    lw $ra, 0x38($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine field 800C8514 TurnToEntityOpcode
# WHAT IT DOES: Opcode AB, tura: turns the entity's model toward another entity's step by step.
# HOW: The arguments are the other entity, the number of steps and the way round.
# Entry: nothing. Exit: goes on when the model has turned, else the turn is over.
.section .text.TurnToEntityOpcode, "ax", @progbits
.globl TurnToEntityOpcode
TurnToEntityOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C853C
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A09BC)
    addiu $a0, $a0, %lo(D_800A09BC)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800C853C:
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
    lbu $a0, 0x1($v0)
    jal TurnToModelOfEntity
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C8588 TurnToPartyMemberOpcode
# WHAT IT DOES: Opcode 35, ptura: turns the entity's model toward a member of the party step by step.
# HOW: The arguments are the member's place in the party, the number of steps and the way round. An empty place gives an
#      entity without a model.
# Entry: nothing. Exit: goes on when the model has turned, else the turn is over.
.section .text.TurnToPartyMemberOpcode, "ax", @progbits
.globl TurnToPartyMemberOpcode
TurnToPartyMemberOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C85B0
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A09C4)
    addiu $a0, $a0, %lo(D_800A09C4)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800C85B0:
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
    lbu $v0, 0x1($v0)
    nop
    lui $at, %hi(fieldParty)
    addiu $at, $at, %lo(fieldParty)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    ori $v0, $zero, 0xFF
    bne $a0, $v0, .L800C860C
     nop
    j .L800C861C
     ori $a0, $zero, 0xFF
.L800C860C:
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $a0
    lbu $a0, 0x0($at)
.L800C861C:
    jal TurnToModelOfEntity
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C8634 TurnToModelOfEntity
# WHAT IT DOES: Turns the running entity's model toward another entity's step by step for an opcode.
# HOW: The turn is smooth and the program makes its steps. It is set up in the first turn, or when another number of
#      steps is asked for. The end lies above 255 or below 0 when the way asked for passes 0: way 0 goes up,
#      way 1 down, way 2 the shorter way.
# Entry: the other entity. Exit: goes on when the model has turned or one of the two has none, else the turn is over.
.section .text.TurnToModelOfEntity, "ax", @progbits
.globl TurnToModelOfEntity
TurnToModelOfEntity:
    addiu $sp, $sp, -0x50
    lui $a2, %hi(currentEntity)
    lbu $a2, %lo(currentEntity)($a2)
    sw $ra, 0x48($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a2
    lbu $v1, 0x0($at)
    ori $a1, $zero, 0xFF
    beq $v1, $a1, .L800C8684
     addu $a3, $a0, $zero
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    bne $v0, $a1, .L800C8694
     sll $v0, $v1, 5
.L800C8684:
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    j .L800C8748
     sll $a0, $a2, 1
.L800C8694:
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $a1, $v0, $v1
    lbu $v1, 0x3B($a1)
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L800C8760
     nop
    sb $zero, 0x3B($a1)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sb $zero, 0x3A($v0)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sb $zero, 0x39($v0)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
.L800C8748:
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x4
    j .L800C8B88
     sh $v1, 0x0($a0)
.L800C8760:
    lbu $v0, 0x3A($a1)
    nop
    beq $v0, $zero, .L800C87AC
     ori $v0, $zero, 0x2
    bne $v1, $v0, .L800C87AC
     sll $v0, $a2, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lbu $v1, 0x39($a1)
    lbu $v0, 0x2($v0)
    nop
    beq $v1, $v0, .L800C8B88
     ori $v0, $zero, 0x1
.L800C87AC:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    lui $a1, %hi(scriptModels)
    lw $a1, %lo(scriptModels)($a1)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lbu $v1, 0x38($v0)
    nop
    sh $v1, 0x3C($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    ori $v1, $zero, 0x2
    sb $v1, 0x3B($v0)
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    sll $v1, $v1, 1
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v1
    lhu $a0, 0x0($at)
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    sll $v0, $v0, 2
    addu $v1, $v1, $a0
    lui $a0, %hi(scriptModels)
    lw $a0, %lo(scriptModels)($a0)
    lbu $v1, 0x2($v1)
    addu $v0, $v0, $a0
    sb $v1, 0x39($v0)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    lui $a2, %hi(scriptModels)
    lw $a2, %lo(scriptModels)($a2)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    lw $v0, 0xC($v0)
    nop
    sra $t0, $v0, 12
    sw $t0, 0x10($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    lw $v0, 0x10($v0)
    nop
    sra $t1, $v0, 12
    sw $t1, 0x14($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    sll $a0, $a3, 16
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    lw $v0, 0x14($v0)
    sra $a0, $a0, 16
    sra $v0, $v0, 12
    sw $v0, 0x18($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    lw $a1, 0xC($v0)
    nop
    sra $a1, $a1, 12
    sw $a1, 0x20($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    lw $v0, 0x10($v0)
    nop
    sra $a3, $v0, 12
    sw $a3, 0x24($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    lw $v0, 0x14($v0)
    nop
    sra $v0, $v0, 12
    bne $t0, $a1, .L800C89D0
     sw $v0, 0x28($sp)
    bne $t1, $a3, .L800C89D4
     addiu $a0, $sp, 0x10
    addiu $v0, $t0, 0x1
    sw $v0, 0x10($sp)
.L800C89D0:
    addiu $a0, $sp, 0x10
.L800C89D4:
    addiu $a1, $sp, 0x20
    jal GetFieldDirection
     addiu $a2, $sp, 0x30
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $a0, 0x0($at)
    andi $v0, $v0, 0xFF
    sll $v1, $a0, 5
    addu $v1, $v1, $a0
    lui $a0, %hi(scriptModels)
    lw $a0, %lo(scriptModels)($a0)
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sh $v0, 0x3E($v1)
    sll $v0, $a1, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lbu $v1, 0x3($v0)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800C8B00
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800C8A68
     nop
    beq $v1, $zero, .L800C8B44
     ori $v0, $zero, 0x1
    j .L800C8B88
     nop
.L800C8A68:
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800C8B88
     ori $v0, $zero, 0x1
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    nop
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $a2, $v1, $a0
    lhu $a1, 0x3E($a2)
    lhu $a3, 0x3C($a2)
    nop
    subu $v1, $a1, $a3
    sll $v0, $v1, 16
    bgez $v0, .L800C8ABC
     addu $a0, $v1, $zero
    nor $v0, $zero, $v1
    addiu $a0, $v0, 0x1
.L800C8ABC:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x81
    bne $v0, $zero, .L800C8B88
     ori $v0, $zero, 0x1
    sll $v1, $a1, 16
    sra $v1, $v1, 16
    sll $v0, $a3, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800C8AF4
     addiu $v0, $a1, -0x100
    j .L800C8B84
     sh $v0, 0x3E($a2)
.L800C8AF4:
    addiu $v0, $a1, 0x100
    j .L800C8B84
     sh $v0, 0x3E($a2)
.L800C8B00:
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $a0, $v0, $a0
    lh $v1, 0x3E($a0)
    lbu $v0, 0x38($a0)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800C8B84
     addu $a1, $v1, $zero
    j .L800C8B80
     addiu $v0, $a1, -0x100
.L800C8B44:
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $a0, $v0, $a0
    lh $v0, 0x3E($a0)
    lbu $v1, 0x38($a0)
    addu $a1, $v0, $zero
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800C8B84
     addiu $v0, $a1, 0x100
.L800C8B80:
    sh $v0, 0x3E($a0)
.L800C8B84:
    ori $v0, $zero, 0x1
.L800C8B88:
    lw $ra, 0x48($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop
