# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800CD834 StorePaletteOpcode
# WHAT IT DOES: Opcode E5, stpal: reads a palette of the field into a stored row.
# HOW: The arguments are the palette, the row and the number of colours less one. The first two may be variables.
# Entry: nothing. Exit: goes on.
.section .text.StorePaletteOpcode, "ax", @progbits
.globl StorePaletteOpcode
StorePaletteOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x28
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CD85C
     sw $ra, 0x20($sp)
    lui $a0, %hi(D_800A0C48)
    addiu $a0, $a0, %lo(D_800A0C48)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x4
.L800CD85C:
    jal ClearPaletteRect
     addiu $a0, $sp, 0x10
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    andi $v0, $v0, 0xFF
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    addiu $v0, $v0, 0x1E0
    sh $v0, 0x12($sp)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    ori $a0, $zero, 0x2
    sh $zero, 0x10($sp)
    sll $v1, $v1, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v1
    lhu $v1, 0x0($at)
    ori $a1, $zero, 0x3
    addu $v0, $v0, $v1
    lbu $v0, 0x4($v0)
    ori $v1, $zero, 0x1
    sh $v1, 0x16($sp)
    addiu $v0, $v0, 0x1
    jal ReadFieldArgumentByte
     sh $v0, 0x14($sp)
    addiu $a0, $sp, 0x10
    andi $v0, $v0, 0xFF
    sll $v0, $v0, 5
    lui $a1, %hi(storedPalettes)
    addiu $a1, $a1, %lo(storedPalettes)
    jal StoreImage
     addu $a1, $v0, $a1
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x5
    sh $v1, 0x0($a0)
    lw $ra, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine field 800CD91C StorePalettePartOpcode
# WHAT IT DOES: Opcode EB, stpls: reads a part of a palette of the field into a stored row.
# HOW: The arguments are the palette, the row, the first colour and the number of colours less one.
# Entry: nothing. Exit: goes on.
.section .text.StorePalettePartOpcode, "ax", @progbits
.globl StorePalettePartOpcode
StorePalettePartOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CD948
     sw $s0, 0x18($sp)
    lui $a0, %hi(D_800A0C50)
    addiu $a0, $a0, %lo(D_800A0C50)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x4
.L800CD948:
    jal ClearPaletteRect
     addiu $a0, $sp, 0x10
    lui $s0, %hi(scriptPlace)
    addiu $s0, $s0, %lo(scriptPlace)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $a1, %hi(fieldScript)
    lw $a1, %lo(fieldScript)($a1)
    sll $a0, $a0, 1
    addu $a0, $a0, $s0
    lhu $v0, 0x0($a0)
    nop
    addu $v0, $a1, $v0
    lbu $v0, 0x1($v0)
    nop
    addiu $v0, $v0, 0x1E0
    sh $v0, 0x12($sp)
    lhu $v0, 0x0($a0)
    nop
    addu $v0, $a1, $v0
    lbu $a2, 0x3($v0)
    nop
    sh $a2, 0x10($sp)
    lhu $v0, 0x0($a0)
    ori $v1, $zero, 0x1
    addu $v0, $a1, $v0
    lbu $v0, 0x4($v0)
    sll $a2, $a2, 1
    sh $v1, 0x16($sp)
    addiu $v0, $v0, 0x1
    sh $v0, 0x14($sp)
    lhu $v0, 0x0($a0)
    addiu $a0, $sp, 0x10
    addu $a1, $a1, $v0
    lui $v0, %hi(storedPalettes)
    addiu $v0, $v0, %lo(storedPalettes)
    lbu $a1, 0x2($a1)
    addu $a2, $a2, $v0
    sll $a1, $a1, 5
    jal StoreImage
     addu $a1, $a1, $a2
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    sll $a0, $a0, 1
    addu $a0, $a0, $s0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x5
    sh $v1, 0x0($a0)
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800CDA24 LoadPaletteOpcode
# WHAT IT DOES: Opcode E6, ldpal: writes a stored row to a palette of the field.
# HOW: The arguments are the row, the palette and the number of colours less one. The first two may be variables.
# Entry: nothing. Exit: goes on.
.section .text.LoadPaletteOpcode, "ax", @progbits
.globl LoadPaletteOpcode
LoadPaletteOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x28
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CDA4C
     sw $ra, 0x20($sp)
    lui $a0, %hi(D_800A0C58)
    addiu $a0, $a0, %lo(D_800A0C58)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x4
.L800CDA4C:
    jal ClearPaletteRect
     addiu $a0, $sp, 0x10
    ori $a0, $zero, 0x2
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x3
    andi $v0, $v0, 0xFF
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    addiu $v0, $v0, 0x1E0
    sh $v0, 0x12($sp)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    ori $a0, $zero, 0x1
    sh $zero, 0x10($sp)
    sll $v1, $v1, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v1
    lhu $v1, 0x0($at)
    ori $a1, $zero, 0x2
    addu $v0, $v0, $v1
    lbu $v0, 0x4($v0)
    ori $v1, $zero, 0x1
    sh $v1, 0x16($sp)
    addiu $v0, $v0, 0x1
    jal ReadFieldArgumentByte
     sh $v0, 0x14($sp)
    addiu $a0, $sp, 0x10
    andi $v0, $v0, 0xFF
    sll $v0, $v0, 5
    lui $a1, %hi(storedPalettes)
    addiu $a1, $a1, %lo(storedPalettes)
    jal LoadImage
     addu $a1, $v0, $a1
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x5
    sh $v1, 0x0($a0)
    lw $ra, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine field 800CDB0C LoadPalettePartOpcode
# WHAT IT DOES: Opcode EC, ldpls: writes a part of a stored row to a palette of the field.
# HOW: The arguments are the row, the palette, the first colour and the number of colours less one.
# Entry: nothing. Exit: goes on.
.section .text.LoadPalettePartOpcode, "ax", @progbits
.globl LoadPalettePartOpcode
LoadPalettePartOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CDB38
     sw $s0, 0x18($sp)
    lui $a0, %hi(D_800A0C60)
    addiu $a0, $a0, %lo(D_800A0C60)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x4
.L800CDB38:
    jal ClearPaletteRect
     addiu $a0, $sp, 0x10
    lui $s0, %hi(scriptPlace)
    addiu $s0, $s0, %lo(scriptPlace)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $a1, %hi(fieldScript)
    lw $a1, %lo(fieldScript)($a1)
    sll $a0, $a0, 1
    addu $a0, $a0, $s0
    lhu $v0, 0x0($a0)
    nop
    addu $v0, $a1, $v0
    lbu $v0, 0x2($v0)
    nop
    addiu $v0, $v0, 0x1E0
    sh $v0, 0x12($sp)
    lhu $v0, 0x0($a0)
    nop
    addu $v0, $a1, $v0
    lbu $a2, 0x3($v0)
    nop
    sh $a2, 0x10($sp)
    lhu $v0, 0x0($a0)
    ori $v1, $zero, 0x1
    addu $v0, $a1, $v0
    lbu $v0, 0x4($v0)
    sll $a2, $a2, 1
    sh $v1, 0x16($sp)
    addiu $v0, $v0, 0x1
    sh $v0, 0x14($sp)
    lhu $v0, 0x0($a0)
    addiu $a0, $sp, 0x10
    addu $a1, $a1, $v0
    lui $v0, %hi(storedPalettes)
    addiu $v0, $v0, %lo(storedPalettes)
    lbu $a1, 0x1($a1)
    addu $a2, $a2, $v0
    sll $a1, $a1, 5
    jal LoadImage
     addu $a1, $a1, $a2
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    sll $a0, $a0, 1
    addu $a0, $a0, $s0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x5
    sh $v1, 0x0($a0)
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800CDC14 ClearPaletteRect
# WHAT IT DOES: Clears a rectangle.
# HOW: Sets its four numbers to 0.
# Entry: the rectangle. Exit: nothing.
.section .text.ClearPaletteRect, "ax", @progbits
.globl ClearPaletteRect
ClearPaletteRect:
    sh $zero, 0x0($a0)
    sh $zero, 0x2($a0)
    sh $zero, 0x4($a0)
    jr $ra
     sh $zero, 0x6($a0)

# @routine field 800CDC28 CopyPaletteOpcode
# WHAT IT DOES: Opcode E7, cppal: copies the first colours of a stored row to another.
# HOW: The arguments are the two rows, which may be variables, and the number of colours less one.
# Entry: nothing. Exit: goes on.
.section .text.CopyPaletteOpcode, "ax", @progbits
.globl CopyPaletteOpcode
CopyPaletteOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CDC58
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0C68)
    addiu $a0, $a0, %lo(D_800A0C68)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x4
.L800CDC58:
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
    ori $a0, $zero, 0x1
    addu $v0, $v0, $v1
    lbu $s0, 0x4($v0)
    ori $a1, $zero, 0x2
    jal ReadFieldArgumentByte
     addiu $s0, $s0, 0x1
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentByte
     addu $s1, $v0, $zero
    beq $s0, $zero, .L800CDD00
     addu $a1, $zero, $zero
    andi $v0, $v0, 0xFF
    lui $v1, %hi(storedPalettes)
    addiu $v1, $v1, %lo(storedPalettes)
    sll $v0, $v0, 5
    addu $a3, $v0, $v1
    andi $v0, $s1, 0xFF
    sll $v0, $v0, 5
    addu $a2, $v0, $v1
.L800CDCD0:
    sll $a0, $a1, 16
    addiu $v1, $a1, 0x1
    addu $a1, $v1, $zero
    sra $a0, $a0, 15
    addu $v0, $a0, $a2
    addu $a0, $a0, $a3
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lhu $v0, 0x0($v0)
    slt $v1, $v1, $s0
    bne $v1, $zero, .L800CDCD0
     sh $v0, 0x0($a0)
.L800CDD00:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0x5
    sh $a0, 0x0($v1)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800CDD40 CopyPalettePartOpcode
# WHAT IT DOES: Opcode ED, cppal: copies a part of a stored row to any place in another.
# HOW: The arguments are the two rows, the first colour in each and the number of colours less one. The last three may
#      be variables.
# Entry: nothing. Exit: goes on.
.section .text.CopyPalettePartOpcode, "ax", @progbits
.globl CopyPalettePartOpcode
CopyPalettePartOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CDD78
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0C68)
    addiu $a0, $a0, %lo(D_800A0C68)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x7
.L800CDD78:
    ori $a0, $zero, 0x4
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x7
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x5
    andi $s0, $v0, 0xFF
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sll $v1, $v1, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v1
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    lbu $s3, 0x3($v0)
    lbu $s2, 0x4($v0)
    jal ReadFieldArgumentByte
     addiu $s0, $s0, 0x1
    andi $s1, $v0, 0xFF
    ori $a0, $zero, 0x2
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x6
    andi $a1, $v0, 0xFF
    addu $a0, $s1, $s0
    slt $v0, $s1, $a0
    beq $v0, $zero, .L800CDE44
     sll $v1, $s2, 5
    lui $v0, %hi(storedPalettes)
    addiu $v0, $v0, %lo(storedPalettes)
    addu $t0, $v1, $v0
    sll $v1, $s3, 5
    addu $a3, $v1, $v0
    addu $a2, $a0, $zero
.L800CDE08:
    sll $a0, $s1, 16
    addiu $v0, $s1, 0x1
    addu $s1, $v0, $zero
    sll $v1, $a1, 16
    addiu $a1, $a1, 0x1
    sra $v1, $v1, 15
    sra $a0, $a0, 15
    addu $a0, $a0, $a3
    addu $v1, $v1, $t0
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lhu $a0, 0x0($a0)
    slt $v0, $v0, $a2
    bne $v0, $zero, .L800CDE08
     sh $a0, 0x0($v1)
.L800CDE44:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0x8
    sh $a0, 0x0($v1)
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine field 800CDE8C RotatePaletteOpcode
# WHAT IT DOES: Opcode E8, rtpal: copies a stored row to another, turned round by some places.
# HOW: The colours from the first on go to the place the third argument names and up, those at the end to the front.
#      Both loops go one colour too far.
# Entry: nothing. Exit: goes on.
.section .text.RotatePaletteOpcode, "ax", @progbits
.globl RotatePaletteOpcode
RotatePaletteOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CDEC4
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0C70)
    addiu $a0, $a0, %lo(D_800A0C70)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x6
.L800CDEC4:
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
    ori $a0, $zero, 0x1
    addu $v0, $v0, $v1
    lbu $s0, 0x6($v0)
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentByte
     addiu $s0, $s0, 0x1
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentByte
     addu $s3, $v0, $zero
    ori $a0, $zero, 0x4
    ori $a1, $zero, 0x5
    jal ReadFieldArgumentByte
     addu $s2, $v0, $zero
    addu $a2, $zero, $zero
    andi $t1, $v0, 0xFF
    addu $a1, $t1, $zero
    slt $v0, $s0, $a1
    bne $v0, $zero, .L800CDF98
     addu $s1, $s0, $zero
    andi $v0, $s2, 0xFF
    lui $v1, %hi(storedPalettes)
    addiu $v1, $v1, %lo(storedPalettes)
    sll $v0, $v0, 5
    addu $t0, $v0, $v1
    andi $v0, $s3, 0xFF
    sll $v0, $v0, 5
    addu $a3, $v0, $v1
.L800CDF5C:
    sll $v1, $a2, 16
    addiu $a2, $a2, 0x1
    sll $a0, $a1, 16
    addiu $v0, $a1, 0x1
    addu $a1, $v0, $zero
    sra $a0, $a0, 15
    sra $v1, $v1, 15
    addu $v1, $v1, $a3
    addu $a0, $a0, $t0
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lhu $v1, 0x0($v1)
    slt $v0, $s0, $v0
    beq $v0, $zero, .L800CDF5C
     sh $v1, 0x0($a0)
.L800CDF98:
    subu $v0, $s1, $t1
    addu $a2, $v0, $zero
    addu $s0, $s1, $zero
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800CE00C
     addu $a1, $zero, $zero
    andi $v0, $s2, 0xFF
    lui $v1, %hi(storedPalettes)
    addiu $v1, $v1, %lo(storedPalettes)
    sll $v0, $v0, 5
    addu $t0, $v0, $v1
    andi $v0, $s3, 0xFF
    sll $v0, $v0, 5
    addu $a3, $v0, $v1
.L800CDFD0:
    sll $a0, $a2, 16
    addiu $v0, $a2, 0x1
    addu $a2, $v0, $zero
    sll $v1, $a1, 16
    addiu $a1, $a1, 0x1
    sra $v1, $v1, 15
    sra $a0, $a0, 15
    addu $a0, $a0, $a3
    addu $v1, $v1, $t0
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lhu $a0, 0x0($a0)
    slt $v0, $s0, $v0
    beq $v0, $zero, .L800CDFD0
     sh $a0, 0x0($v1)
.L800CE00C:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0x7
    sh $a0, 0x0($v1)
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine field 800CE054 RotatePalettePartOpcode
# WHAT IT DOES: Opcode EE, rtpal: the same for a part of a row.
# HOW: The arguments are the two rows, the first colour, the place it goes to and the number of colours less one. The
#      colours at the end go to the front of the part. Both loops go one colour too far.
# Entry: nothing. Exit: goes on.
.section .text.RotatePalettePartOpcode, "ax", @progbits
.globl RotatePalettePartOpcode
RotatePalettePartOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CE08C
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0C70)
    addiu $a0, $a0, %lo(D_800A0C70)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x7
.L800CE08C:
    ori $a0, $zero, 0x4
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x7
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x5
    andi $s0, $v0, 0xFF
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sll $v1, $v1, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v1
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    lbu $s3, 0x3($v0)
    lbu $s2, 0x4($v0)
    jal ReadFieldArgumentByte
     addiu $s0, $s0, 0x1
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x6
    jal ReadFieldArgumentByte
     andi $s1, $v0, 0xFF
    addu $a2, $s1, $zero
    andi $t2, $v0, 0xFF
    addu $a1, $t2, $zero
    addu $s0, $s0, $s1
    slt $v0, $s0, $a1
    bne $v0, $zero, .L800CE160
     addu $t1, $s0, $zero
    lui $v0, %hi(storedPalettes)
    addiu $v0, $v0, %lo(storedPalettes)
    sll $v1, $s2, 5
    addu $t0, $v1, $v0
    sll $v1, $s3, 5
    addu $a3, $v1, $v0
.L800CE124:
    sll $v1, $a2, 16
    addiu $a2, $a2, 0x1
    sll $a0, $a1, 16
    addiu $v0, $a1, 0x1
    addu $a1, $v0, $zero
    sra $a0, $a0, 15
    sra $v1, $v1, 15
    addu $v1, $v1, $a3
    addu $a0, $a0, $t0
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lhu $v1, 0x0($v1)
    slt $v0, $s0, $v0
    beq $v0, $zero, .L800CE124
     sh $v1, 0x0($a0)
.L800CE160:
    subu $v0, $t1, $t2
    addu $a2, $v0, $zero
    addu $s0, $t1, $zero
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800CE1CC
     addu $a1, $s1, $zero
    lui $v0, %hi(storedPalettes)
    addiu $v0, $v0, %lo(storedPalettes)
    sll $v1, $s2, 5
    addu $t0, $v1, $v0
    sll $v1, $s3, 5
    addu $a3, $v1, $v0
.L800CE190:
    sll $a0, $a2, 16
    addiu $v0, $a2, 0x1
    addu $a2, $v0, $zero
    sll $v1, $a1, 16
    addiu $a1, $a1, 0x1
    sra $v1, $v1, 15
    sra $a0, $a0, 15
    addu $a0, $a0, $a3
    addu $v1, $v1, $t0
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lhu $a0, 0x0($a0)
    slt $v0, $s0, $v0
    beq $v0, $zero, .L800CE190
     sh $a0, 0x0($v1)
.L800CE1CC:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0x8
    sh $a0, 0x0($v1)
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine field 800CE214 AddPaletteColourOpcode
# WHAT IT DOES: Opcode E9, adpal: adds a colour to the first colours of a stored row.
# HOW: Adds a number with a sign to blue, green and red and keeps each between 0 and 31. The result goes to another
#      row. A colour that becomes 0 gets its top bit, so it is still drawn as black.
# Entry: nothing. Exit: goes on.
.section .text.AddPaletteColourOpcode, "ax", @progbits
.globl AddPaletteColourOpcode
AddPaletteColourOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CE250
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0C78)
    addiu $a0, $a0, %lo(D_800A0C78)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x8
.L800CE250:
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
    ori $a0, $zero, 0x1
    addu $v0, $v0, $v1
    lbu $v0, 0x9($v0)
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentByte
     addiu $s4, $v0, 0x1
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x5
    jal ReadFieldArgumentByte
     addu $s2, $v0, $zero
    ori $a0, $zero, 0x3
    ori $a1, $zero, 0x6
    jal ReadFieldArgumentByte
     addu $s3, $v0, $zero
    andi $s1, $v0, 0xFF
    ori $a0, $zero, 0x4
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x7
    andi $s0, $v0, 0xFF
    ori $a0, $zero, 0x5
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x8
    andi $t2, $v0, 0xFF
    andi $v0, $s1, 0x80
    beq $v0, $zero, .L800CE2E4
     andi $v0, $s0, 0x80
    xori $s1, $s1, 0xFF00
.L800CE2E4:
    beq $v0, $zero, .L800CE2F0
     andi $v0, $t2, 0x80
    xori $s0, $s0, 0xFF00
.L800CE2F0:
    beq $v0, $zero, .L800CE2FC
     addu $t1, $zero, $zero
    xori $t2, $t2, 0xFF00
.L800CE2FC:
    addu $a0, $s4, $zero
    beq $a0, $zero, .L800CE434
     andi $v0, $s2, 0xFF
    lui $v1, %hi(storedPalettes)
    addiu $v1, $v1, %lo(storedPalettes)
    sll $v0, $v0, 5
    addu $t5, $v0, $v1
    andi $v0, $s3, 0xFF
    sll $v0, $v0, 5
    addu $t4, $v0, $v1
    addu $t3, $a0, $zero
    sll $v0, $t1, 16
.L800CE32C:
    sra $a1, $v0, 15
    addu $v0, $a1, $t5
    lhu $t0, 0x0($v0)
    nop
    andi $v0, $t0, 0x1F
    addu $v0, $t2, $v0
    addu $a2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x20
    bne $v0, $zero, .L800CE364
     sll $v0, $a2, 16
    ori $a2, $zero, 0x1F
    sll $v0, $a2, 16
.L800CE364:
    bgez $v0, .L800CE370
     andi $a3, $t0, 0xFFFF
    addu $a2, $zero, $zero
.L800CE370:
    srl $v0, $a3, 5
    andi $v0, $v0, 0x1F
    addu $v0, $s0, $v0
    addu $v1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x20
    bne $v0, $zero, .L800CE39C
     sll $v0, $v1, 16
    ori $v1, $zero, 0x1F
    sll $v0, $v1, 16
.L800CE39C:
    bgez $v0, .L800CE3A8
     srl $v0, $a3, 10
    addu $v1, $zero, $zero
.L800CE3A8:
    andi $v0, $v0, 0x1F
    addu $v0, $s1, $v0
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x20
    bne $v0, $zero, .L800CE3D0
     sll $v0, $a0, 16
    ori $a0, $zero, 0x1F
    sll $v0, $a0, 16
.L800CE3D0:
    bgez $v0, .L800CE3DC
     addu $a1, $a1, $t4
    addu $a0, $zero, $zero
.L800CE3DC:
    sll $v0, $a0, 10
    sll $v1, $v1, 5
    or $v0, $v0, $v1
    or $v0, $a2, $v0
    andi $v1, $t0, 0x8000
    or $v0, $v0, $v1
    sh $v0, 0x0($a1)
    lhu $v0, 0x0($a1)
    nop
    bne $v0, $zero, .L800CE418
     nop
    beq $a3, $zero, .L800CE41C
     addiu $v0, $t1, 0x1
    ori $v0, $zero, 0x8000
    sh $v0, 0x0($a1)
.L800CE418:
    addiu $v0, $t1, 0x1
.L800CE41C:
    addu $t1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $t3
    bne $v0, $zero, .L800CE32C
     sll $v0, $t1, 16
.L800CE434:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0xA
    sh $a0, 0x0($v1)
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine field 800CE480 AddPalettePartColourOpcode
# WHAT IT DOES: Opcode EF, adpal: adds a colour to a part of a stored row.
# HOW: As AddPaletteColourOpcode; the first colour is an argument too.
# Entry: nothing. Exit: goes on.
.section .text.AddPalettePartColourOpcode, "ax", @progbits
.globl AddPalettePartColourOpcode
AddPalettePartColourOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x30
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CE4C0
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0C78)
    addiu $a0, $a0, %lo(D_800A0C78)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x8
.L800CE4C0:
    ori $a0, $zero, 0x6
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0xA
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x6
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    andi $v0, $v0, 0xFF
    sll $v1, $v1, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v1
    lhu $a2, 0x0($at)
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    nop
    addu $v1, $v1, $a2
    lbu $s4, 0x4($v1)
    lbu $s5, 0x5($v1)
    jal ReadFieldArgumentByte
     addiu $s3, $v0, 0x1
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x7
    jal ReadFieldArgumentByte
     andi $s2, $v0, 0xFF
    andi $s1, $v0, 0xFF
    ori $a0, $zero, 0x3
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x8
    andi $s0, $v0, 0xFF
    ori $a0, $zero, 0x4
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x9
    andi $t2, $v0, 0xFF
    andi $v0, $s1, 0x80
    beq $v0, $zero, .L800CE558
     andi $v0, $s0, 0x80
    xori $s1, $s1, 0xFF00
.L800CE558:
    beq $v0, $zero, .L800CE564
     andi $v0, $t2, 0x80
    xori $s0, $s0, 0xFF00
.L800CE564:
    beq $v0, $zero, .L800CE570
     addu $t1, $s2, $zero
    xori $t2, $t2, 0xFF00
.L800CE570:
    addu $a0, $t1, $s3
    slt $v0, $t1, $a0
    beq $v0, $zero, .L800CE6A4
     sll $v1, $s4, 5
    lui $v0, %hi(storedPalettes)
    addiu $v0, $v0, %lo(storedPalettes)
    addu $t5, $v1, $v0
    sll $v1, $s5, 5
    addu $t4, $v1, $v0
    addu $t3, $a0, $zero
    sll $v0, $t1, 16
.L800CE59C:
    sra $a1, $v0, 15
    addu $v0, $a1, $t5
    lhu $t0, 0x0($v0)
    nop
    andi $v0, $t0, 0x1F
    addu $v0, $t2, $v0
    addu $a2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x20
    bne $v0, $zero, .L800CE5D4
     sll $v0, $a2, 16
    ori $a2, $zero, 0x1F
    sll $v0, $a2, 16
.L800CE5D4:
    bgez $v0, .L800CE5E0
     andi $a3, $t0, 0xFFFF
    addu $a2, $zero, $zero
.L800CE5E0:
    srl $v0, $a3, 5
    andi $v0, $v0, 0x1F
    addu $v0, $s0, $v0
    addu $v1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x20
    bne $v0, $zero, .L800CE60C
     sll $v0, $v1, 16
    ori $v1, $zero, 0x1F
    sll $v0, $v1, 16
.L800CE60C:
    bgez $v0, .L800CE618
     srl $v0, $a3, 10
    addu $v1, $zero, $zero
.L800CE618:
    andi $v0, $v0, 0x1F
    addu $v0, $s1, $v0
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x20
    bne $v0, $zero, .L800CE640
     sll $v0, $a0, 16
    ori $a0, $zero, 0x1F
    sll $v0, $a0, 16
.L800CE640:
    bgez $v0, .L800CE64C
     addu $a1, $a1, $t4
    addu $a0, $zero, $zero
.L800CE64C:
    sll $v0, $a0, 10
    sll $v1, $v1, 5
    or $v0, $v0, $v1
    or $v0, $a2, $v0
    andi $v1, $t0, 0x8000
    or $v0, $v0, $v1
    sh $v0, 0x0($a1)
    lhu $v0, 0x0($a1)
    nop
    bne $v0, $zero, .L800CE688
     nop
    beq $a3, $zero, .L800CE68C
     addiu $v0, $t1, 0x1
    ori $v0, $zero, 0x8000
    sh $v0, 0x0($a1)
.L800CE688:
    addiu $v0, $t1, 0x1
.L800CE68C:
    addu $t1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $t3
    bne $v0, $zero, .L800CE59C
     sll $v0, $t1, 16
.L800CE6A4:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0xB
    sh $a0, 0x0($v1)
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine field 800CE6F4 MultiplyPaletteColourOpcode
# WHAT IT DOES: Opcode EA, mppal: multiplies the first colours of a stored row by a colour.
# HOW: A factor of 64 stands for 1. No part goes over 31. Colours that are 0 are left out, and one that becomes 0 gets
#      its top bit. The result goes to another row.
# Entry: nothing. Exit: goes on.
.section .text.MultiplyPaletteColourOpcode, "ax", @progbits
.globl MultiplyPaletteColourOpcode
MultiplyPaletteColourOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CE730
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0C80)
    addiu $a0, $a0, %lo(D_800A0C80)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x8
.L800CE730:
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
    ori $a0, $zero, 0x1
    addu $v0, $v0, $v1
    lbu $s0, 0x9($v0)
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentByte
     addiu $s0, $s0, 0x1
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x5
    jal ReadFieldArgumentByte
     addu $s2, $v0, $zero
    ori $a0, $zero, 0x3
    ori $a1, $zero, 0x6
    jal ReadFieldArgumentByte
     addu $s3, $v0, $zero
    ori $a0, $zero, 0x4
    ori $a1, $zero, 0x7
    jal ReadFieldArgumentByte
     andi $s4, $v0, 0xFF
    ori $a0, $zero, 0x5
    ori $a1, $zero, 0x8
    jal ReadFieldArgumentByte
     andi $s1, $v0, 0xFF
    addu $t0, $zero, $zero
    beq $s0, $zero, .L800CE8B8
     andi $a0, $v0, 0xFF
    andi $v0, $s2, 0xFF
    lui $v1, %hi(storedPalettes)
    addiu $v1, $v1, %lo(storedPalettes)
    sll $v0, $v0, 5
    addu $t4, $v0, $v1
    andi $t3, $a0, 0xFFFF
    andi $t2, $s1, 0xFFFF
    andi $v0, $s3, 0xFF
    sll $v0, $v0, 5
    addu $t1, $v0, $v1
    sll $v0, $t0, 16
.L800CE7E8:
    sra $a2, $v0, 15
    addu $v0, $a2, $t4
    lhu $a3, 0x0($v0)
    nop
    andi $a1, $a3, 0xFFFF
    beq $a1, $zero, .L800CE8A0
     addiu $v0, $t0, 0x1
    sll $v0, $a3, 1
    andi $v0, $v0, 0x3E
    mult $t3, $v0
    mflo $a0
    srl $v0, $a1, 4
    andi $v0, $v0, 0x3F
    mult $t2, $v0
    mflo $v1
    srl $v0, $a1, 9
    andi $v0, $v0, 0x3F
    mult $s4, $v0
    srl $a0, $a0, 7
    mflo $v0
    srl $a1, $v0, 7
    sltiu $v0, $a1, 0x20
    bne $v0, $zero, .L800CE84C
     srl $v1, $v1, 7
    ori $a1, $zero, 0x1F
.L800CE84C:
    sltiu $v0, $v1, 0x20
    bne $v0, $zero, .L800CE85C
     sltiu $v0, $a0, 0x20
    ori $v1, $zero, 0x1F
.L800CE85C:
    bne $v0, $zero, .L800CE868
     addu $a2, $a2, $t1
    ori $a0, $zero, 0x1F
.L800CE868:
    sll $v0, $a1, 10
    sll $v1, $v1, 5
    or $v0, $v0, $v1
    or $v0, $a0, $v0
    andi $v1, $a3, 0x8000
    or $v0, $v0, $v1
    sh $v0, 0x0($a2)
    lhu $v0, 0x0($a2)
    nop
    bne $v0, $zero, .L800CE8A0
     addiu $v0, $t0, 0x1
    ori $v0, $zero, 0x8000
    sh $v0, 0x0($a2)
    addiu $v0, $t0, 0x1
.L800CE8A0:
    addu $t0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $s0
    bne $v0, $zero, .L800CE7E8
     sll $v0, $t0, 16
.L800CE8B8:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0xA
    sh $a0, 0x0($v1)
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine field 800CE904 MultiplyPalettePartColourOpcode
# WHAT IT DOES: Opcode DF, mppal: multiplies a part of a stored row by a colour.
# HOW: As MultiplyPaletteColourOpcode; the first colour is an argument too.
# Entry: nothing. Exit: goes on.
.section .text.MultiplyPalettePartColourOpcode, "ax", @progbits
.globl MultiplyPalettePartColourOpcode
MultiplyPalettePartColourOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x30
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CE944
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0C80)
    addiu $a0, $a0, %lo(D_800A0C80)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x8
.L800CE944:
    ori $a0, $zero, 0x6
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0xA
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x6
    andi $s0, $v0, 0xFF
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sll $v1, $v1, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v1
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    lbu $s3, 0x4($v0)
    lbu $s4, 0x5($v0)
    jal ReadFieldArgumentByte
     addiu $s0, $s0, 0x1
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x7
    jal ReadFieldArgumentByte
     andi $s1, $v0, 0xFF
    ori $a0, $zero, 0x3
    ori $a1, $zero, 0x8
    jal ReadFieldArgumentByte
     andi $s5, $v0, 0xFF
    ori $a0, $zero, 0x4
    ori $a1, $zero, 0x9
    jal ReadFieldArgumentByte
     andi $s2, $v0, 0xFF
    andi $a1, $v0, 0xFF
    addu $a0, $s1, $s0
    slt $v0, $s1, $a0
    beq $v0, $zero, .L800CEAD0
     sll $v1, $s3, 5
    lui $v0, %hi(storedPalettes)
    addiu $v0, $v0, %lo(storedPalettes)
    addu $t4, $v1, $v0
    andi $t3, $a1, 0xFFFF
    andi $t2, $s2, 0xFFFF
    sll $v1, $s4, 5
    addu $t1, $v1, $v0
    addu $t0, $a0, $zero
    sll $v0, $s1, 16
.L800CEA00:
    sra $a2, $v0, 15
    addu $v0, $a2, $t4
    lhu $a3, 0x0($v0)
    nop
    andi $a1, $a3, 0xFFFF
    beq $a1, $zero, .L800CEAB8
     addiu $v0, $s1, 0x1
    sll $v0, $a3, 1
    andi $v0, $v0, 0x3E
    mult $t3, $v0
    mflo $a0
    srl $v0, $a1, 4
    andi $v0, $v0, 0x3F
    mult $t2, $v0
    mflo $v1
    srl $v0, $a1, 9
    andi $v0, $v0, 0x3F
    mult $s5, $v0
    srl $a0, $a0, 7
    mflo $v0
    srl $a1, $v0, 7
    sltiu $v0, $a1, 0x20
    bne $v0, $zero, .L800CEA64
     srl $v1, $v1, 7
    ori $a1, $zero, 0x1F
.L800CEA64:
    sltiu $v0, $v1, 0x20
    bne $v0, $zero, .L800CEA74
     sltiu $v0, $a0, 0x20
    ori $v1, $zero, 0x1F
.L800CEA74:
    bne $v0, $zero, .L800CEA80
     addu $a2, $a2, $t1
    ori $a0, $zero, 0x1F
.L800CEA80:
    sll $v0, $a1, 10
    sll $v1, $v1, 5
    or $v0, $v0, $v1
    or $v0, $a0, $v0
    andi $v1, $a3, 0x8000
    or $v0, $v0, $v1
    sh $v0, 0x0($a2)
    lhu $v0, 0x0($a2)
    nop
    bne $v0, $zero, .L800CEAB8
     addiu $v0, $s1, 0x1
    ori $v0, $zero, 0x8000
    sh $v0, 0x0($a2)
    addiu $v0, $s1, 0x1
.L800CEAB8:
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $t0
    bne $v0, $zero, .L800CEA00
     sll $v0, $s1, 16
.L800CEAD0:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0xB
    sh $a0, 0x0($v1)
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
