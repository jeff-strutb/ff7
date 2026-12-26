# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800D1654 FadeScreenOpcode
# WHAT IT DOES: Opcode 6B, fade: starts a fade of the picture.
# HOW: The arguments are the colour, the speed, the kind and the amount it begins with. Kinds 1, 5, 7 and 9
#      begin one higher. The other kinds keep the amount there is.
# Entry: nothing. Exit: goes on.
.section .text.FadeScreenOpcode, "ax", @progbits
.globl FadeScreenOpcode
FadeScreenOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D167C
     sw $ra, 0x18($sp)
    lui $a0, %hi(D_800A0DA8)
    addiu $a0, $a0, %lo(D_800A0DA8)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x8
.L800D167C:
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
    lbu $v0, 0x7($v0)
    nop
    sh $v0, 0x4C($v1)
    lhu $v0, 0x4C($v1)
    nop
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    sltiu $v0, $v1, 0xB
    beq $v0, $zero, .L800D1780
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0DB4)
    addiu $at, $at, %lo(D_800A0DB4)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800D16F8:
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
    lbu $v0, 0x8($v0)
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    j .L800D1778
     addiu $v0, $v0, 0x1
.L800D173C:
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
    lbu $v0, 0x8($v0)
.L800D1778:
    nop
    sh $v0, 0x4E($v1)
.L800D1780:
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
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    lbu $v0, 0x6($v0)
    ori $a1, $zero, 0x3
    sh $v0, 0x50($v1)
    jal ReadFieldArgumentByte
     nop
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    andi $v0, $v0, 0xFF
    jal ReadFieldArgumentByte
     sh $v0, 0x52($v1)
    ori $a0, $zero, 0x4
    ori $a1, $zero, 0x5
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    andi $v0, $v0, 0xFF
    jal ReadFieldArgumentByte
     sh $v0, 0x54($v1)
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    andi $v0, $v0, 0xFF
    sh $v0, 0x56($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x9
    sh $v1, 0x0($a0)
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @table field 800A0DB4 D_800A0DB4
.section .rodata.D_800A0DB4, "a", @progbits
.globl D_800A0DB4
D_800A0DB4:
    .word .L800D1780
    .word .L800D16F8
    .word .L800D173C
    .word .L800D1780
    .word .L800D1780
    .word .L800D16F8
    .word .L800D173C
    .word .L800D16F8
    .word .L800D173C
    .word .L800D16F8
    .word .L800D173C

# @routine field 800D184C FadeToColourOpcode
# WHAT IT DOES: Opcode 25, nfade: starts a fade to a colour in a number of steps.
# HOW: The arguments are the kind, the colour and the number of steps. The count of steps begins at 0.
# Entry: nothing. Exit: goes on.
.section .text.FadeToColourOpcode, "ax", @progbits
.globl FadeToColourOpcode
FadeToColourOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D1874
     sw $ra, 0x18($sp)
    lui $a0, %hi(D_800A0DE0)
    addiu $a0, $a0, %lo(D_800A0DE0)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x8
.L800D1874:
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
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    lbu $v0, 0x3($v0)
    ori $a1, $zero, 0x4
    sh $v0, 0x4C($v1)
    jal ReadFieldArgumentByte
     nop
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x5
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    andi $v0, $v0, 0xFF
    jal ReadFieldArgumentByte
     sh $v0, 0x5E($v1)
    ori $a0, $zero, 0x3
    ori $a1, $zero, 0x6
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    andi $v0, $v0, 0xFF
    jal ReadFieldArgumentByte
     sh $v0, 0x60($v1)
    ori $a0, $zero, 0x4
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    andi $v0, $v0, 0xFF
    sh $v0, 0x62($v1)
    sh $zero, 0x4E($v1)
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x7
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    sh $v0, 0x50($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x9
    sh $v1, 0x0($a0)
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800D195C WaitForFadeOpcode
# WHAT IT DOES: Opcode 6C, fadew: waits until the fade is over.
# HOW: Kinds 1, 5, 7 and 9 end at 0, kinds 2, 6, 8 and 10 at 255. Kinds 0 and 4 are not waited for.
#      For all others the amount counts up to the number of steps.
# Entry: nothing. Exit: goes on, or the turn is over while the picture fades.
.section .text.WaitForFadeOpcode, "ax", @progbits
.globl WaitForFadeOpcode
WaitForFadeOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D1984
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0DE8)
    addiu $a0, $a0, %lo(D_800A0DE8)
    jal ScriptTraceOpcode
     addu $a1, $zero, $zero
.L800D1984:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lhu $v0, 0x4C($v0)
    nop
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    sltiu $v0, $v1, 0xB
    beq $v0, $zero, .L800D1A1C
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0DF4)
    addiu $at, $at, %lo(D_800A0DF4)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800D19C8:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lhu $v0, 0x4E($v0)
    nop
    beq $v0, $zero, .L800D1A48
     ori $v0, $zero, 0x1
    j .L800D1A70
     nop
.L800D19EC:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lhu $v0, 0x4E($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xFF
    beq $v0, $zero, .L800D1A48
     ori $v0, $zero, 0x1
    j .L800D1A70
     nop
.L800D1A1C:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lhu $v1, 0x4E($v0)
    lhu $v0, 0x50($v0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v1, $v0, .L800D1A70
     ori $v0, $zero, 0x1
.L800D1A48:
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
.L800D1A70:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table field 800A0DF4 D_800A0DF4
.section .rodata.D_800A0DF4, "a", @progbits
.globl D_800A0DF4
D_800A0DF4:
    .word .L800D1A48
    .word .L800D19C8
    .word .L800D19EC
    .word .L800D1A1C
    .word .L800D1A48
    .word .L800D19C8
    .word .L800D19EC
    .word .L800D19C8
    .word .L800D19EC
    .word .L800D19C8
    .word .L800D19EC

# @routine field 800D1A80 LockTriangleOpcode
# WHAT IT DOES: Opcode 6D, idlck: locks a triangle of the ground, or opens it.
# HOW: Sets or clears the triangle's bit. Nobody walks onto a locked one.
# Entry: nothing. Exit: goes on.
.section .text.LockTriangleOpcode, "ax", @progbits
.globl LockTriangleOpcode
LockTriangleOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D1AA8
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0E20)
    addiu $a0, $a0, %lo(D_800A0E20)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800D1AA8:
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
    addu $a2, $v0, $v1
    lbu $v1, 0x2($a2)
    lbu $v0, 0x1($a2)
    sll $v1, $v1, 8
    or $v0, $v0, $v1
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    bgez $a0, .L800D1AFC
     addu $v0, $a0, $zero
    addiu $v0, $a0, 0x7
.L800D1AFC:
    sra $a1, $v0, 3
    sll $v0, $a1, 3
    lbu $v1, 0x3($a2)
    nop
    beq $v1, $zero, .L800D1B34
     subu $a2, $a0, $v0
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    ori $v1, $zero, 0x1
    addu $v0, $v0, $a1
    lbu $a0, 0xB2($v0)
    sllv $v1, $v1, $a2
    j .L800D1B54
     or $a0, $a0, $v1
.L800D1B34:
    ori $v1, $zero, 0x1
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    sllv $v1, $v1, $a2
    addu $v0, $v0, $a1
    lbu $a0, 0xB2($v0)
    nor $v1, $zero, $v1
    and $a0, $a0, $v1
.L800D1B54:
    sb $a0, 0xB2($v0)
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

# @routine field 800D1B94 GetWindowColourOpcode
# WHAT IT DOES: Opcode 56, gwcol: puts the colour of a corner of the windows into three variables.
# HOW: The first argument is the corner.
# Entry: nothing. Exit: goes on.
.section .text.GetWindowColourOpcode, "ax", @progbits
.globl GetWindowColourOpcode
GetWindowColourOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D1BC0
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0E28)
    addiu $a0, $a0, %lo(D_800A0E28)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x6
.L800D1BC0:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x3
    andi $v0, $v0, 0xFF
    ori $a0, $zero, 0x2
    sll $s0, $v0, 1
    addu $s0, $s0, $v0
    lui $at, %hi(window_colours)
    addiu $at, $at, %lo(window_colours)
    addu $at, $at, $s0
    lbu $a2, 0x0($at)
    jal WriteFieldVariableByte
     ori $a1, $zero, 0x4
    ori $a0, $zero, 0x3
    lui $at, %hi(chosenWindowGreen)
    addiu $at, $at, %lo(chosenWindowGreen)
    addu $at, $at, $s0
    lbu $a2, 0x0($at)
    jal WriteFieldVariableByte
     ori $a1, $zero, 0x5
    ori $a0, $zero, 0x4
    lui $at, %hi(chosenWindowBlue)
    addiu $at, $at, %lo(chosenWindowBlue)
    addu $at, $at, $s0
    lbu $a2, 0x0($at)
    jal WriteFieldVariableByte
     ori $a1, $zero, 0x6
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x7
    sh $v1, 0x0($a0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800D1C68 SetWindowColourOpcode
# WHAT IT DOES: Opcode 57, swcol: sets the colour of a corner of the windows.
# HOW: The arguments are the corner, red, green and blue.
# Entry: nothing. Exit: goes on.
.section .text.SetWindowColourOpcode, "ax", @progbits
.globl SetWindowColourOpcode
SetWindowColourOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D1C94
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0E30)
    addiu $a0, $a0, %lo(D_800A0E30)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x6
.L800D1C94:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x3
    andi $v0, $v0, 0xFF
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    sll $s0, $v0, 1
    jal ReadFieldArgumentByte
     addu $s0, $s0, $v0
    ori $a0, $zero, 0x3
    lui $at, %hi(window_colours)
    addiu $at, $at, %lo(window_colours)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x5
    ori $a0, $zero, 0x4
    lui $at, %hi(chosenWindowGreen)
    addiu $at, $at, %lo(chosenWindowGreen)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x6
    lui $at, %hi(chosenWindowBlue)
    addiu $at, $at, %lo(chosenWindowBlue)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x7
    sh $v1, 0x0($a0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800D1D3C GetPreviousFieldOpcode
# WHAT IT DOES: Opcode 6E, lstmp: puts the field the player came from into a variable.
# HOW: Reads it from the state of the field.
# Entry: nothing. Exit: goes on.
.section .text.GetPreviousFieldOpcode, "ax", @progbits
.globl GetPreviousFieldOpcode
GetPreviousFieldOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D1D64
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0E38)
    addiu $a0, $a0, %lo(D_800A0E38)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x2
.L800D1D64:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    ori $a0, $zero, 0x2
    lh $a2, 0x64($v0)
    jal WriteFieldVariableWord
     ori $a1, $zero, 0x2
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x3
    sh $v0, 0x0($v1)
    addu $v0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800D1DB8 ShakeScreenOpcode
# WHAT IT DOES: Opcode 5E, shake: shakes the picture, or lets it rest.
# HOW: Bit 0 of the first argument is for left and right, bit 1 for up and down. Each has a size and a number of steps.
# Entry: nothing. Exit: goes on.
.section .text.ShakeScreenOpcode, "ax", @progbits
.globl ShakeScreenOpcode
ShakeScreenOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D1DE4
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0E40)
    addiu $a0, $a0, %lo(D_800A0E40)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x7
.L800D1DE4:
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
    lbu $s0, 0x3($v0)
    nop
    andi $v0, $s0, 0x1
    beq $v0, $zero, .L800D1E70
     ori $a0, $zero, 0x1
    ori $a1, $zero, 0x4
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    ori $v0, $zero, 0x1
    jal ReadFieldArgumentByte
     sb $v0, 0x8A($v1)
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x5
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    andi $v0, $v0, 0xFF
    jal ReadFieldArgumentByte
     sh $v0, 0x8E($v1)
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    andi $v0, $v0, 0xFF
    j .L800D1E80
     sh $v0, 0x94($v1)
.L800D1E70:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    sb $zero, 0x8A($v0)
.L800D1E80:
    andi $v0, $s0, 0x2
    beq $v0, $zero, .L800D1ED4
     ori $a0, $zero, 0x3
    ori $a1, $zero, 0x6
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    ori $v0, $zero, 0x1
    jal ReadFieldArgumentByte
     sb $v0, 0x98($v1)
    ori $a0, $zero, 0x4
    ori $a1, $zero, 0x7
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    andi $v0, $v0, 0xFF
    jal ReadFieldArgumentByte
     sh $v0, 0x9C($v1)
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    andi $v0, $v0, 0xFF
    j .L800D1EE4
     sh $v0, 0xA2($v1)
.L800D1ED4:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    sb $zero, 0x98($v0)
.L800D1EE4:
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
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
