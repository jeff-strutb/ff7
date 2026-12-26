# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800C5E80 PlayAnimationHoldOpcode
# WHAT IT DOES: Opcodes AF and BA, anim!: plays an animation once and leaves the model in its last frame.
# HOW: Opcode BA waits for the end, AF does not. An entity without a model skips it.
# Entry: nothing. Exit: goes on, or the turn is over while the animation plays.
.section .text.PlayAnimationHoldOpcode, "ax", @progbits
.globl PlayAnimationHoldOpcode
PlayAnimationHoldOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C5EA8
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0944)
    addiu $a0, $a0, %lo(D_800A0944)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x2
.L800C5EA8:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $a1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $a1, $v0, .L800C5FBC
     ori $v0, $zero, 0x3
    lui $at, %hi(modelAnimState)
    addiu $at, $at, %lo(modelAnimState)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    nop
    beq $v1, $v0, .L800C5F18
     slti $v0, $v1, 0x4
    bne $v0, $zero, .L800C5F08
     slti $v0, $v1, 0x2
    ori $v0, $zero, 0x4
    beq $v1, $v0, .L800C5FA4
     ori $v0, $zero, 0x3
    j .L800C5FE4
     ori $v0, $zero, 0x1
.L800C5F08:
    beq $v0, $zero, .L800C5FE0
     nop
    bltz $v1, .L800C5FE4
     ori $v0, $zero, 0x1
.L800C5F18:
    jal StartScriptAnimation
     nop
    lui $v1, %hi(currentOpcode)
    lbu $v1, %lo(currentOpcode)($v1)
    ori $v0, $zero, 0xAF
    bne $v1, $v0, .L800C5F6C
     nop
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x6
    lui $at, %hi(modelAnimState)
    addiu $at, $at, %lo(modelAnimState)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    j .L800C5FB4
     nop
.L800C5F6C:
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
    j .L800C5FE4
     ori $v0, $zero, 0x1
.L800C5FA4:
    lui $at, %hi(modelAnimState)
    addiu $at, $at, %lo(modelAnimState)
    addu $at, $at, $a1
    sb $v0, 0x0($at)
.L800C5FB4:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
.L800C5FBC:
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x3
    j .L800C5FE4
     sh $v1, 0x0($a0)
.L800C5FE0:
    ori $v0, $zero, 0x1
.L800C5FE4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C5FF4 PlayAnimationPartOpcode
# WHAT IT DOES: Opcodes B0 and BB, canim: plays a part of an animation once.
# HOW: The arguments are the animation, its first and last frame and what the usual speed is divided by. Both frames
#      are divided by that too. The end is never past the last frame the model's file has. Opcode BB waits for the
#      end, B0 does not.
# Entry: nothing. Exit: goes on, or the turn is over while the animation plays.
.section .text.PlayAnimationPartOpcode, "ax", @progbits
.globl PlayAnimationPartOpcode
PlayAnimationPartOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C601C
     sw $ra, 0x18($sp)
    lui $a0, %hi(D_800A094C)
    addiu $a0, $a0, %lo(D_800A094C)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x4
.L800C601C:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $a1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $a1, $v0, .L800C6320
     ori $v0, $zero, 0x3
    lui $at, %hi(modelAnimState)
    addiu $at, $at, %lo(modelAnimState)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    nop
    beq $v1, $v0, .L800C6094
     slti $v0, $v1, 0x4
    bne $v0, $zero, .L800C607C
     slti $v0, $v1, 0x2
    ori $v0, $zero, 0x4
    beq $v1, $v0, .L800C637C
     ori $v0, $zero, 0x1
    j .L800C63BC
     nop
.L800C607C:
    beq $v0, $zero, .L800C63B8
     nop
    bltz $v1, .L800C63BC
     ori $v0, $zero, 0x1
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
.L800C6094:
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    sll $v0, $a0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $a0, 0x0($at)
    addu $v1, $v1, $v0
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lbu $a1, 0x4($v1)
    lui $a0, %hi(scriptModels)
    lw $a0, %lo(scriptModels)($a0)
    lbu $v1, 0x1($v1)
    addu $v0, $v0, $a0
    sb $v1, 0x5E($v0)
    lui $t0, %hi(currentEntity)
    lbu $t0, %lo(currentEntity)($t0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $t0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    lui $at, %hi(modelAnimSpeed)
    addiu $at, $at, %lo(modelAnimSpeed)
    addu $at, $at, $v0
    lh $a0, 0x0($at)
    nop
    div $zero, $a0, $a1
    bne $a1, $zero, .L800C6130
     nop
    break 7
.L800C6130:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L800C6148
     lui $at, 0x8000
    bne $a0, $at, .L800C6148
     nop
    break 6
.L800C6148:
    mflo $a0
    lui $t1, %hi(scriptModels)
    lw $t1, %lo(scriptModels)($t1)
    lui $a2, %hi(fieldScript)
    lw $a2, %lo(fieldScript)($a2)
    sll $a3, $t0, 1
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $t1
    sh $a0, 0x60($v0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    addu $a3, $a3, $v0
    lhu $v0, 0x0($a3)
    nop
    addu $v0, $a2, $v0
    lbu $v1, 0x2($v0)
    nop
    div $zero, $v1, $a1
    bne $a1, $zero, .L800C61A4
     nop
    break 7
.L800C61A4:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L800C61BC
     lui $at, 0x8000
    bne $v1, $at, .L800C61BC
     nop
    break 6
.L800C61BC:
    mflo $v1
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $t0
    lbu $a0, 0x0($at)
    nop
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $t1
    sll $v1, $v1, 4
    sh $v1, 0x62($v0)
    lhu $v0, 0x0($a3)
    nop
    addu $a2, $a2, $v0
    lbu $a2, 0x3($a2)
    nop
    div $zero, $a2, $a1
    bne $a1, $zero, .L800C6210
     nop
    break 7
.L800C6210:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L800C6228
     lui $at, 0x8000
    bne $a2, $at, .L800C6228
     nop
    break 6
.L800C6228:
    mflo $a2
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $t0
    lbu $a1, 0x0($at)
    lui $v1, %hi(model_entries)
    lw $v1, %lo(model_entries)($v1)
    sll $v0, $a1, 3
    addu $v0, $v0, $v1
    lbu $v0, 0x4($v0)
    lui $a0, %hi(model_set)
    lw $a0, %lo(model_set)($a0)
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    lw $v0, 0x4($a0)
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v0, $a1, 5
    addu $v0, $v0, $a1
    sll $a1, $v0, 2
    lhu $a0, 0x1A($v1)
    lw $v1, 0x1C($v1)
    lui $at, %hi(D_80074F02)
    addiu $at, $at, %lo(D_80074F02)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    addu $a0, $a0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $a0
    lhu $v0, 0x0($v0)
    ori $v1, $zero, 0xFFFF
    addu $v0, $v0, $v1
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $a2
    beq $v0, $zero, .L800C62CC
     addu $v1, $a2, $zero
    addu $v0, $a1, $t1
    j .L800C62D4
     sh $a0, 0x64($v0)
.L800C62CC:
    addu $v0, $a1, $t1
    sh $v1, 0x64($v0)
.L800C62D4:
    lui $v1, %hi(currentOpcode)
    lbu $v1, %lo(currentOpcode)($v1)
    ori $v0, $zero, 0xB0
    bne $v1, $v0, .L800C6344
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
.L800C6320:
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x5
    j .L800C63BC
     sh $v1, 0x0($a0)
.L800C6344:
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
    j .L800C63BC
     ori $v0, $zero, 0x1
.L800C637C:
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
    addiu $a0, $a0, 0x5
    j .L800C63BC
     sh $a0, 0x0($v1)
.L800C63B8:
    ori $v0, $zero, 0x1
.L800C63BC:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800C63CC PlayAnimationPartHoldOpcode
# WHAT IT DOES: Opcodes B1 and BC, canm!: plays a part of an animation once and leaves the model in its last frame.
# HOW: The arguments are the animation, its first and last frame and what the usual speed is divided by. Here only the
#      last frame is divided by that too. The end is never past the last frame the model's file has. Opcode BC waits
#      for the end, B1 does not.
# Entry: nothing. Exit: goes on, or the turn is over while the animation plays.
.section .text.PlayAnimationPartHoldOpcode, "ax", @progbits
.globl PlayAnimationPartHoldOpcode
PlayAnimationPartHoldOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C63F4
     sw $ra, 0x18($sp)
    lui $a0, %hi(D_800A0954)
    addiu $a0, $a0, %lo(D_800A0954)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x4
.L800C63F4:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $a1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $a1, $v0, .L800C6710
     ori $v0, $zero, 0x3
    lui $at, %hi(modelAnimState)
    addiu $at, $at, %lo(modelAnimState)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    nop
    beq $v1, $v0, .L800C646C
     slti $v0, $v1, 0x4
    bne $v0, $zero, .L800C6454
     slti $v0, $v1, 0x2
    ori $v0, $zero, 0x4
    beq $v1, $v0, .L800C66F8
     ori $v0, $zero, 0x3
    j .L800C6738
     ori $v0, $zero, 0x1
.L800C6454:
    beq $v0, $zero, .L800C6734
     nop
    bltz $v1, .L800C6738
     ori $v0, $zero, 0x1
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
.L800C646C:
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    sll $v0, $a0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $a0, 0x0($at)
    addu $v1, $v1, $v0
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lbu $a3, 0x4($v1)
    lui $a0, %hi(scriptModels)
    lw $a0, %lo(scriptModels)($a0)
    lbu $v1, 0x1($v1)
    addu $v0, $v0, $a0
    sb $v1, 0x5E($v0)
    lui $t0, %hi(currentEntity)
    lbu $t0, %lo(currentEntity)($t0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $t0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    lui $at, %hi(modelAnimSpeed)
    addiu $at, $at, %lo(modelAnimSpeed)
    addu $at, $at, $v0
    lh $a0, 0x0($at)
    nop
    div $zero, $a0, $a3
    bne $a3, $zero, .L800C6508
     nop
    break 7
.L800C6508:
    addiu $at, $zero, -0x1
    bne $a3, $at, .L800C6520
     lui $at, 0x8000
    bne $a0, $at, .L800C6520
     nop
    break 6
.L800C6520:
    mflo $a0
    lui $t1, %hi(scriptModels)
    lw $t1, %lo(scriptModels)($t1)
    sll $a1, $t0, 1
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $t1
    sh $a0, 0x60($v0)
    lui $a0, %hi(scriptPlace)
    addiu $a0, $a0, %lo(scriptPlace)
    addu $a1, $a1, $a0
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $t0
    lbu $v0, 0x0($at)
    lui $a0, %hi(fieldScript)
    lw $a0, %lo(fieldScript)($a0)
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    lhu $v0, 0x0($a1)
    sll $v1, $v1, 2
    addu $v0, $a0, $v0
    lbu $v0, 0x2($v0)
    addu $v1, $v1, $t1
    sll $v0, $v0, 4
    sh $v0, 0x62($v1)
    lhu $v0, 0x0($a1)
    nop
    addu $a0, $a0, $v0
    lbu $a2, 0x3($a0)
    nop
    div $zero, $a2, $a3
    bne $a3, $zero, .L800C65B0
     nop
    break 7
.L800C65B0:
    addiu $at, $zero, -0x1
    bne $a3, $at, .L800C65C8
     lui $at, 0x8000
    bne $a2, $at, .L800C65C8
     nop
    break 6
.L800C65C8:
    mflo $a2
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $t0
    lbu $a1, 0x0($at)
    lui $v1, %hi(model_entries)
    lw $v1, %lo(model_entries)($v1)
    sll $v0, $a1, 3
    addu $v0, $v0, $v1
    lbu $v0, 0x4($v0)
    lui $a0, %hi(model_set)
    lw $a0, %lo(model_set)($a0)
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    lw $v0, 0x4($a0)
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v0, $a1, 5
    addu $v0, $v0, $a1
    sll $a1, $v0, 2
    lhu $a0, 0x1A($v1)
    lw $v1, 0x1C($v1)
    lui $at, %hi(D_80074F02)
    addiu $at, $at, %lo(D_80074F02)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    addu $a0, $a0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $a0
    lhu $v0, 0x0($v0)
    ori $v1, $zero, 0xFFFF
    addu $v0, $v0, $v1
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $a2
    beq $v0, $zero, .L800C666C
     addu $v1, $a2, $zero
    addu $v0, $a1, $t1
    j .L800C6674
     sh $a0, 0x64($v0)
.L800C666C:
    addu $v0, $a1, $t1
    sh $v1, 0x64($v0)
.L800C6674:
    lui $v1, %hi(currentOpcode)
    lbu $v1, %lo(currentOpcode)($v1)
    ori $v0, $zero, 0xB1
    bne $v1, $v0, .L800C66C0
     nop
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x6
    lui $at, %hi(modelAnimState)
    addiu $at, $at, %lo(modelAnimState)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    j .L800C6708
     nop
.L800C66C0:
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
    j .L800C6738
     ori $v0, $zero, 0x1
.L800C66F8:
    lui $at, %hi(modelAnimState)
    addiu $at, $at, %lo(modelAnimState)
    addu $at, $at, $a1
    sb $v0, 0x0($at)
.L800C6708:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
.L800C6710:
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x5
    j .L800C6738
     sh $v1, 0x0($a0)
.L800C6734:
    ori $v0, $zero, 0x1
.L800C6738:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800C6748 WaitForAnimationOpcode
# WHAT IT DOES: Opcode AC, animw: waits until the animation of the entity's model has played.
# HOW: The turn is over as long as it plays once. A model whose animation is done is set free.
# Entry: nothing. Exit: goes on, or the turn is over while the animation plays.
.section .text.WaitForAnimationOpcode, "ax", @progbits
.globl WaitForAnimationOpcode
WaitForAnimationOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C6770
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A095C)
    addiu $a0, $a0, %lo(D_800A095C)
    jal ScriptTraceOpcode
     addu $a1, $zero, $zero
.L800C6770:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $a1, 0x0($at)
    ori $v0, $zero, 0xFF
    bne $a1, $v0, .L800C67BC
     ori $v0, $zero, 0x4
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x1
    j .L800C683C
     sh $v1, 0x0($a0)
.L800C67BC:
    lui $at, %hi(modelAnimState)
    addiu $at, $at, %lo(modelAnimState)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    nop
    beq $v1, $v0, .L800C6804
     slti $v0, $v1, 0x5
    beq $v0, $zero, .L800C67F0
     ori $v0, $zero, 0x2
    beq $v1, $v0, .L800C683C
     ori $v0, $zero, 0x1
    j .L800C6814
     nop
.L800C67F0:
    slti $v0, $v1, 0x7
    beq $v0, $zero, .L800C6814
     ori $v0, $zero, 0x1
    j .L800C683C
     nop
.L800C6804:
    lui $at, %hi(modelAnimState)
    addiu $at, $at, %lo(modelAnimState)
    addu $at, $at, $a1
    sb $zero, 0x0($at)
.L800C6814:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0x1
    sh $a0, 0x0($v1)
.L800C683C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C684C StopAnimationOpcode
# WHAT IT DOES: Opcode DD, animb: stops the animation of the entity's model where it is.
# HOW: The frame it shows becomes its last one, and the model is held on it.
# Entry: nothing. Exit: goes on.
.section .text.StopAnimationOpcode, "ax", @progbits
.globl StopAnimationOpcode
StopAnimationOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C6874
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0964)
    addiu $a0, $a0, %lo(D_800A0964)
    jal ScriptTraceOpcode
     addu $a1, $zero, $zero
.L800C6874:
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $a0, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $a0, $v0, .L800C68E8
     sll $v1, $a0, 5
    addu $v1, $v1, $a0
    lui $v0, %hi(scriptModels)
    lw $v0, %lo(scriptModels)($v0)
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lhu $v0, 0x62($v1)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 20
    sh $v0, 0x64($v1)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x3
    lui $at, %hi(modelAnimState)
    addiu $at, $at, %lo(modelAnimState)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
.L800C68E8:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    nop
    addiu $v1, $v1, 0x1
    sh $v1, 0x0($v0)
    addu $v0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
