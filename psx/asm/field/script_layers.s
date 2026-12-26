# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800CCA68 ShowTileStateOpcode
# WHAT IT DOES: Opcode E0, bgon: shows one state of a group of tiles.
# HOW: The arguments are the group and the number of the bit.
# Entry: nothing. Exit: goes on.
.section .text.ShowTileStateOpcode, "ax", @progbits
.globl ShowTileStateOpcode
ShowTileStateOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CCA94
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0BC8)
    addiu $a0, $a0, %lo(D_800A0BC8)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800CCA94:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentByte
     addu $s0, $v0, $zero
    andi $s0, $s0, 0xFF
    lui $a1, %hi(fieldState)
    lw $a1, %lo(fieldState)($a1)
    ori $v1, $zero, 0x1
    addu $a1, $a1, $s0
    lbu $a0, 0xF2($a1)
    sllv $v1, $v1, $v0
    or $a0, $a0, $v1
    sb $a0, 0xF2($a1)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x4
    sh $v1, 0x0($a0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CCB10 HideTileStateOpcode
# WHAT IT DOES: Opcode E1, bgoff: hides one state of a group of tiles.
# HOW: The arguments are the group and the number of the bit.
# Entry: nothing. Exit: goes on.
.section .text.HideTileStateOpcode, "ax", @progbits
.globl HideTileStateOpcode
HideTileStateOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CCB3C
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0BD0)
    addiu $a0, $a0, %lo(D_800A0BD0)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800CCB3C:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentByte
     addu $s0, $v0, $zero
    andi $s0, $s0, 0xFF
    ori $v1, $zero, 0x1
    lui $a0, %hi(fieldState)
    lw $a0, %lo(fieldState)($a0)
    sllv $v1, $v1, $v0
    addu $a0, $a0, $s0
    lbu $v0, 0xF2($a0)
    nor $v1, $zero, $v1
    and $v0, $v0, $v1
    sb $v0, 0xF2($a0)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x4
    sh $v1, 0x0($a0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CCBBC HideTileGroupOpcode
# WHAT IT DOES: Opcode E4, bgclr: hides all states of a group of tiles.
# HOW: The argument is the group.
# Entry: nothing. Exit: goes on.
.section .text.HideTileGroupOpcode, "ax", @progbits
.globl HideTileGroupOpcode
HideTileGroupOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CCBE4
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0BD8)
    addiu $a0, $a0, %lo(D_800A0BD8)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800CCBE4:
    ori $a0, $zero, 0x2
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    andi $v0, $v0, 0xFF
    addu $v1, $v1, $v0
    sb $zero, 0xF2($v1)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x3
    sh $v1, 0x0($a0)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CCC3C NextTileStateOpcode
# WHAT IT DOES: Opcode E2, bgrol: goes on to the next state of a group of tiles.
# HOW: Moves the group's bits up by one. The last one falls out and does not come back at the other end.
# Entry: nothing. Exit: goes on.
.section .text.NextTileStateOpcode, "ax", @progbits
.globl NextTileStateOpcode
NextTileStateOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CCC64
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0BE0)
    addiu $a0, $a0, %lo(D_800A0BE0)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800CCC64:
    ori $a0, $zero, 0x2
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    andi $v0, $v0, 0xFF
    addu $v1, $v1, $v0
    lbu $v0, 0xF2($v1)
    nop
    sll $v0, $v0, 1
    sb $v0, 0xF2($v1)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x3
    sh $v1, 0x0($a0)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CCCC8 PreviousTileStateOpcode
# WHAT IT DOES: Opcode E3: goes back to the state before of a group of tiles.
# HOW: Moves the group's bits down by one. The trace has the name of opcode E2 here too.
# Entry: nothing. Exit: goes on.
.section .text.PreviousTileStateOpcode, "ax", @progbits
.globl PreviousTileStateOpcode
PreviousTileStateOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CCCF0
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0BE0)
    addiu $a0, $a0, %lo(D_800A0BE0)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800CCCF0:
    ori $a0, $zero, 0x2
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    andi $v0, $v0, 0xFF
    addu $v1, $v1, $v0
    lbu $v0, 0xF2($v1)
    nop
    srl $v0, $v0, 1
    sb $v0, 0xF2($v1)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x3
    sh $v1, 0x0($a0)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
