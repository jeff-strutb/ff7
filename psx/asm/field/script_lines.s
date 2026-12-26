# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800C1858 AddLineOpcode
# WHAT IT DOES: Opcode D0, line: makes the entity a line on the ground, from one point to another.
# HOW: Takes the next of the 32 lines, reads its two ends from the script, switches it on and notes whose it is
#      (the byte at 0x0D). When all are taken it stops the scripts with a message; in
#      the Japanese release they go on without the line.
# Entry: nothing. Exit: goes on.
.section .text.AddLineOpcode, "ax", @progbits
.globl AddLineOpcode
AddLineOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C1880
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0610)
    addiu $a0, $a0, %lo(D_800A0610)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x8
.L800C1880:
    lui $v0, %hi(fieldLineCount)
    lh $v0, %lo(fieldLineCount)($v0)
    nop
    slti $v0, $v0, 0x20
    beq $v0, $zero, .L800C1A6C
     nop
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(fieldLineCount)
    lbu $v0, %lo(fieldLineCount)($v0)
    lui $a3, %hi(scriptPlace)
    addiu $a3, $a3, %lo(scriptPlace)
    lui $at, %hi(entityLine)
    addiu $at, $at, %lo(entityLine)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    lui $a2, %hi(fieldScript)
    lw $a2, %lo(fieldScript)($a2)
    sll $a1, $a1, 1
    addu $a1, $a1, $a3
    lhu $v0, 0x0($a1)
    nop
    addu $v0, $a2, $v0
    lbu $v1, 0x2($v0)
    lbu $t0, 0x1($v0)
    lui $v0, %hi(fieldLineCount)
    lh $v0, %lo(fieldLineCount)($v0)
    sll $v1, $v1, 8
    or $t0, $t0, $v1
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    lui $at, %hi(watch_lines)
    addiu $at, $at, %lo(watch_lines)
    addu $at, $at, $a0
    sh $t0, 0x0($at)
    lhu $v0, 0x0($a1)
    nop
    addu $v0, $a2, $v0
    lbu $v1, 0x4($v0)
    lbu $t0, 0x3($v0)
    sll $v1, $v1, 8
    or $t0, $t0, $v1
    lui $at, %hi(D_8007E7AE)
    addiu $at, $at, %lo(D_8007E7AE)
    addu $at, $at, $a0
    sh $t0, 0x0($at)
    lhu $v0, 0x0($a1)
    nop
    addu $v0, $a2, $v0
    lbu $v1, 0x6($v0)
    lbu $t0, 0x5($v0)
    sll $v1, $v1, 8
    or $t0, $t0, $v1
    lui $at, %hi(D_8007E7B0)
    addiu $at, $at, %lo(D_8007E7B0)
    addu $at, $at, $a0
    sh $t0, 0x0($at)
    lhu $v0, 0x0($a1)
    nop
    addu $v0, $a2, $v0
    lbu $v1, 0x8($v0)
    lbu $t0, 0x7($v0)
    sll $v1, $v1, 8
    or $t0, $t0, $v1
    lui $at, %hi(D_8007E7B2)
    addiu $at, $at, %lo(D_8007E7B2)
    addu $at, $at, $a0
    sh $t0, 0x0($at)
    lhu $v0, 0x0($a1)
    nop
    addu $v0, $a2, $v0
    lbu $v1, 0xA($v0)
    lbu $t0, 0x9($v0)
    sll $v1, $v1, 8
    or $t0, $t0, $v1
    lui $at, %hi(D_8007E7B4)
    addiu $at, $at, %lo(D_8007E7B4)
    addu $at, $at, $a0
    sh $t0, 0x0($at)
    lhu $v0, 0x0($a1)
    nop
    addu $a2, $a2, $v0
    lbu $t0, 0xB($a2)
    lbu $v1, 0xC($a2)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_8007E7B8)
    addiu $at, $at, %lo(D_8007E7B8)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    lui $a1, %hi(fieldLineCount)
    lh $a1, %lo(fieldLineCount)($a1)
    sll $v1, $v1, 8
    or $t0, $t0, $v1
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    sll $v0, $v0, 3
    lui $at, %hi(D_8007E7B6)
    addiu $at, $at, %lo(D_8007E7B6)
    addu $at, $at, $a0
    sh $t0, 0x0($at)
    lui $at, %hi(D_8007E7B9)
    addiu $at, $at, %lo(D_8007E7B9)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    addu $v0, $zero, $zero
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    lui $v1, %hi(fieldLineCount)
    lhu $v1, %lo(fieldLineCount)($v1)
    sll $a1, $a1, 1
    addu $a1, $a1, $a3
    lhu $a0, 0x0($a1)
    addiu $v1, $v1, 0x1
    lui $at, %hi(fieldLineCount)
    sh $v1, %lo(fieldLineCount)($at)
    addiu $a0, $a0, 0xD
    j .L800C1AA4
     sh $a0, 0x0($a1)
.L800C1A6C:
    lui $a0, %hi(D_800A0618)
    addiu $a0, $a0, %lo(D_800A0618)
    jal ScriptErrorShow
     nop
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0xD
    sh $a0, 0x0($v1)
.L800C1AA4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C1AB4 MoveLineOpcode
# WHAT IT DOES: Opcode D3, sline: moves the entity's line to another place.
# HOW: The six numbers may come from variables.
# Entry: nothing. Exit: goes on.
.section .text.MoveLineOpcode, "ax", @progbits
.globl MoveLineOpcode
MoveLineOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C1AE4
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0628)
    addiu $a0, $a0, %lo(D_800A0628)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x8
.L800C1AE4:
    ori $a0, $zero, 0x1
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    lui $at, %hi(entityLine)
    addiu $at, $at, %lo(entityLine)
    addu $at, $at, $v0
    lbu $s1, 0x0($at)
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x4
    ori $a0, $zero, 0x2
    sll $s0, $s1, 1
    addu $s0, $s0, $s1
    sll $s0, $s0, 3
    lui $at, %hi(watch_lines)
    addiu $at, $at, %lo(watch_lines)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x6
    ori $a0, $zero, 0x3
    lui $at, %hi(D_8007E7AE)
    addiu $at, $at, %lo(D_8007E7AE)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x8
    ori $a0, $zero, 0x4
    lui $at, %hi(D_8007E7B0)
    addiu $at, $at, %lo(D_8007E7B0)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0xA
    ori $a0, $zero, 0x5
    lui $at, %hi(D_8007E7B2)
    addiu $at, $at, %lo(D_8007E7B2)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0xC
    ori $a0, $zero, 0x6
    lui $at, %hi(D_8007E7B4)
    addiu $at, $at, %lo(D_8007E7B4)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0xE
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $at, %hi(D_8007E7B6)
    addiu $at, $at, %lo(D_8007E7B6)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x10
    sh $v1, 0x0($a0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800C1BF4 SwitchLineOpcode
# WHAT IT DOES: Opcode D1, linon: switches the entity's line on or off.
# HOW: A line that is switched off also forgets that the player stands in it.
# Entry: nothing. Exit: goes on.
.section .text.SwitchLineOpcode, "ax", @progbits
.globl SwitchLineOpcode
SwitchLineOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x28
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C1C1C
     sw $ra, 0x20($sp)
    lui $a0, %hi(D_800A0630)
    addiu $a0, $a0, %lo(D_800A0630)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x1
.L800C1C1C:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    lui $at, %hi(entityLine)
    addiu $at, $at, %lo(entityLine)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    addu $v0, $v0, $a0
    lbu $v0, 0x1($v0)
    sll $v1, $v1, 3
    lui $at, %hi(D_8007E7B8)
    addiu $at, $at, %lo(D_8007E7B8)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    nop
    sll $v0, $a1, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lbu $v0, 0x1($v0)
    lui $a0, %hi(scriptPlace)
    addiu $a0, $a0, %lo(scriptPlace)
    bne $v0, $zero, .L800C1CEC
     nop
    lui $at, %hi(entityLine)
    addiu $at, $at, %lo(entityLine)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_8007E7BA)
    addiu $at, $at, %lo(D_8007E7BA)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
.L800C1CEC:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    sll $v1, $v1, 1
    addu $v1, $v1, $a0
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x2
    sh $v0, 0x0($v1)
    addu $v0, $zero, $zero
    lw $ra, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine field 800C1D24 SetLineSlideOpcode
# WHAT IT DOES: Opcode 2B, slip: says whether the player slides along where the entity's line stands.
# HOW: Puts the argument in the line's record.
# Entry: nothing. Exit: goes on.
.section .text.SetLineSlideOpcode, "ax", @progbits
.globl SetLineSlideOpcode
SetLineSlideOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C1D4C
     sw $ra, 0x18($sp)
    lui $a0, %hi(D_800A0638)
    addiu $a0, $a0, %lo(D_800A0638)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x1
.L800C1D4C:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    lui $at, %hi(entityLine)
    addiu $at, $at, %lo(entityLine)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    addu $v0, $v0, $a0
    lbu $v0, 0x1($v0)
    sll $v1, $v1, 3
    lui $at, %hi(D_8007E7C2)
    addiu $at, $at, %lo(D_8007E7C2)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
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
