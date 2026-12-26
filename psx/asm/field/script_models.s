# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800C5668 SetPlayerEntityOpcode
# WHAT IT DOES: Opcode BF, cc: chooses the entity whose model the player moves.
# HOW: An entity without a model is ignored.
# Entry: nothing. Exit: goes on.
.section .text.SetPlayerEntityOpcode, "ax", @progbits
.globl SetPlayerEntityOpcode
SetPlayerEntityOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C5690
     sw $ra, 0x18($sp)
    lui $a0, %hi(D_800A0920)
    addiu $a0, $a0, %lo(D_800A0920)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x1
.L800C5690:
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
    lui $a1, %hi(scriptPlace)
    addiu $a1, $a1, %lo(scriptPlace)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800C5708
     nop
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    sh $v0, 0x2A($v1)
.L800C5708:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    sll $v1, $v1, 1
    addu $v1, $v1, $a1
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x2
    sh $v0, 0x0($v1)
    addu $v0, $zero, $zero
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800C5740 TakeModelOpcode
# WHAT IT DOES: Opcode A1, char: makes the entity a model on the field.
# HOW: Takes the next of the field's models, shows it and notes whose it is.
# Entry: nothing. Exit: goes on.
.section .text.TakeModelOpcode, "ax", @progbits
.globl TakeModelOpcode
TakeModelOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C5768
     sw $ra, 0x18($sp)
    lui $a0, %hi(D_800A0924)
    addiu $a0, $a0, %lo(D_800A0924)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x1
.L800C5768:
    lui $v1, %hi(scriptModelCount)
    lbu $v1, %lo(scriptModelCount)($v1)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    addiu $v0, $v1, 0x1
    lui $at, %hi(scriptModelCount)
    sb $v0, %lo(scriptModelCount)($at)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    sb $v1, 0x0($at)
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v1, $a1, 1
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
    lbu $v1, 0x1($v1)
    addu $v0, $v0, $a0
    sh $v1, 0x66($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    ori $v1, $zero, 0x1
    sb $v1, 0x5C($v0)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sb $a0, 0x57($v0)
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x2
    sh $v0, 0x0($v1)
    addu $v0, $zero, $zero
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800C5898 SetIdleAnimationOpcode
# WHAT IT DOES: Opcode A2, dfanm: sets the animation a model shows while it stands, and its speed.
# HOW: The speed is the usual one divided by the second argument. A model held on a last frame is let go.
# Entry: nothing. Exit: the turn is over.
.section .text.SetIdleAnimationOpcode, "ax", @progbits
.globl SetIdleAnimationOpcode
SetIdleAnimationOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C58C0
     sw $ra, 0x18($sp)
    lui $a0, %hi(D_800A092C)
    addiu $a0, $a0, %lo(D_800A092C)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x2
.L800C58C0:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $a0, $v0, .L800C59F0
     sll $v0, $v1, 1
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
    lui $at, %hi(modelIdleAnim)
    addiu $at, $at, %lo(modelIdleAnim)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    nop
    sll $v0, $a1, 1
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $a0, 0x0($at)
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sll $a0, $a0, 1
    addu $v0, $v0, $v1
    lui $at, %hi(modelAnimSpeed)
    addiu $at, $at, %lo(modelAnimSpeed)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    lbu $v0, 0x2($v0)
    nop
    div $zero, $v1, $v0
    bne $v0, $zero, .L800C5988
     nop
    break 7
.L800C5988:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800C59A0
     lui $at, 0x8000
    bne $v1, $at, .L800C59A0
     nop
    break 6
.L800C59A0:
    mflo $v1
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $a1, 0x0($at)
    lui $at, %hi(idleAnimSpeed)
    addiu $at, $at, %lo(idleAnimSpeed)
    addu $at, $at, $a0
    sh $v1, 0x0($at)
    lui $at, %hi(modelAnimState)
    addiu $at, $at, %lo(modelAnimState)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L800C59F0
     nop
    lui $at, %hi(modelAnimState)
    addiu $at, $at, %lo(modelAnimState)
    addu $at, $at, $a1
    sb $zero, 0x0($at)
.L800C59F0:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    nop
    addiu $v1, $v1, 0x3
    sh $v1, 0x0($v0)
    ori $v0, $zero, 0x1
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800C5A2C SetPlayerAnimationOpcode
# WHAT IT DOES: Opcode DC, ccanm: changes the animations of the player's model.
# HOW: The third argument says which: 0 to stand, 1 to walk, 2 to run.
# Entry: nothing. Exit: goes on.
.section .text.SetPlayerAnimationOpcode, "ax", @progbits
.globl SetPlayerAnimationOpcode
SetPlayerAnimationOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C5A54
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0934)
    addiu $a0, $a0, %lo(D_800A0934)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800C5A54:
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
    addu $a0, $v0, $v1
    lbu $v1, 0x3($a0)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800C5AD4
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800C5AAC
     nop
    beq $v1, $zero, .L800C5AC0
     nop
    j .L800C5AFC
     nop
.L800C5AAC:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800C5AE8
     nop
    j .L800C5AFC
     nop
.L800C5AC0:
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    lbu $v0, 0x1($a0)
    j .L800C5AFC
     sh $v0, 0x2C($v1)
.L800C5AD4:
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    lbu $v0, 0x1($a0)
    j .L800C5AFC
     sh $v0, 0x2E($v1)
.L800C5AE8:
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    lbu $v0, 0x1($a0)
    nop
    sh $v0, 0x30($v1)
.L800C5AFC:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    nop
    addiu $v1, $v1, 0x4
    sh $v1, 0x0($v0)
    addu $v0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C5B38 StartScriptAnimation
# WHAT IT DOES: Starts the animation an opcode names on the running entity's model.
# HOW: The speed is the usual one divided by the second argument. It begins at frame 0 and ends at the last frame
#      the model's file has.
# Entry: nothing. Exit: nothing.
.section .text.StartScriptAnimation, "ax", @progbits
.globl StartScriptAnimation
StartScriptAnimation:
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
    lbu $v1, 0x1($v1)
    addu $v0, $v0, $a0
    sb $v1, 0x5E($v0)
    lui $a2, %hi(currentEntity)
    lbu $a2, %lo(currentEntity)($a2)
    nop
    sll $v0, $a2, 1
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a2
    lbu $a0, 0x0($at)
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sll $v1, $a0, 1
    addu $v0, $v0, $a1
    lui $at, %hi(modelAnimSpeed)
    addiu $at, $at, %lo(modelAnimSpeed)
    addu $at, $at, $v1
    lh $v1, 0x0($at)
    lbu $v0, 0x2($v0)
    nop
    div $zero, $v1, $v0
    bne $v0, $zero, .L800C5BFC
     nop
    break 7
.L800C5BFC:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800C5C14
     lui $at, 0x8000
    bne $v1, $at, .L800C5C14
     nop
    break 6
.L800C5C14:
    mflo $v1
    lui $a3, %hi(scriptModels)
    lw $a3, %lo(scriptModels)($a3)
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    sh $v1, 0x60($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a2
    lbu $v1, 0x0($at)
    addiu $sp, $sp, -0x8
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    sh $zero, 0x62($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a2
    lbu $a1, 0x0($at)
    lui $v1, %hi(model_entries)
    lw $v1, %lo(model_entries)($v1)
    sll $v0, $a1, 3
    addu $v0, $v0, $v1
    lbu $v1, 0x4($v0)
    lui $a0, %hi(model_set)
    lw $a0, %lo(model_set)($a0)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    lw $v1, 0x4($a0)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v1, $a1, 5
    addu $v1, $v1, $a1
    sll $v1, $v1, 2
    lhu $a0, 0x1A($v0)
    lw $a1, 0x1C($v0)
    lui $at, %hi(D_80074F02)
    addiu $at, $at, %lo(D_80074F02)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    addu $a0, $a0, $a1
    sll $v0, $v0, 4
    addu $v0, $v0, $a0
    lhu $v0, 0x0($v0)
    addu $v1, $v1, $a3
    addiu $v0, $v0, -0x1
    sh $v0, 0x64($v1)
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine field 800C5CE8 PlayAnimationOpcode
# WHAT IT DOES: Opcode A3 and AE, anime: plays an animation once.
# HOW: Opcode A3 waits for its end, AE does not. An entity without a model skips it.
# Entry: nothing. Exit: goes on, or the turn is over while the animation plays.
.section .text.PlayAnimationOpcode, "ax", @progbits
.globl PlayAnimationOpcode
PlayAnimationOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C5D10
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A093C)
    addiu $a0, $a0, %lo(D_800A093C)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x2
.L800C5D10:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $a1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $a1, $v0, .L800C5DD4
     ori $v0, $zero, 0x3
    lui $at, %hi(modelAnimState)
    addiu $at, $at, %lo(modelAnimState)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    nop
    beq $v1, $v0, .L800C5D80
     slti $v0, $v1, 0x4
    bne $v0, $zero, .L800C5D70
     slti $v0, $v1, 0x2
    ori $v0, $zero, 0x4
    beq $v1, $v0, .L800C5E30
     ori $v0, $zero, 0x1
    j .L800C5E70
     nop
.L800C5D70:
    beq $v0, $zero, .L800C5E6C
     nop
    bltz $v1, .L800C5E70
     ori $v0, $zero, 0x1
.L800C5D80:
    jal StartScriptAnimation
     nop
    lui $v1, %hi(currentOpcode)
    lbu $v1, %lo(currentOpcode)($v1)
    ori $v0, $zero, 0xAE
    bne $v1, $v0, .L800C5DF8
     nop
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x5
    lui $at, %hi(modelAnimState)
    addiu $at, $at, %lo(modelAnimState)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
.L800C5DD4:
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x3
    j .L800C5E70
     sh $v1, 0x0($a0)
.L800C5DF8:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x2
    lui $at, %hi(modelAnimState)
    addiu $at, $at, %lo(modelAnimState)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    j .L800C5E70
     ori $v0, $zero, 0x1
.L800C5E30:
    lui $at, %hi(modelAnimState)
    addiu $at, $at, %lo(modelAnimState)
    addu $at, $at, $a1
    sb $zero, 0x0($at)
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0x3
    j .L800C5E70
     sh $a0, 0x0($v1)
.L800C5E6C:
    ori $v0, $zero, 0x1
.L800C5E70:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
