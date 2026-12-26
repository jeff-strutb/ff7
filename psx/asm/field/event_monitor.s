# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800BC9FC ScriptMonitorShow
# WHAT IT DOES: Writes what is known about an entity to a window of the monitor.
# HOW: Lines 0 to 7 are the entity's: its name; the level it runs at and the script; its model with the way it looks,
#      or its line; the place; triangle; animation; what is on or off, with the radii; the speeds. Window 4 stops
#      there. The others go on with the view's place, the corners of the triangle the player stands on, the model's
#      shift, the first variable and the party, the free memory, coloured by how little is left, and the characters
#      that can be used. The same lines can be printed.
# Entry: the window, the entity. Exit: nothing.
.section .text.ScriptMonitorShow, "ax", @progbits
.globl ScriptMonitorShow
ScriptMonitorShow:
    addiu $sp, $sp, -0x38
    sw $s4, 0x20($sp)
    addu $s4, $a0, $zero
    sw $s6, 0x28($sp)
    addu $s6, $a1, $zero
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    ori $v0, $zero, 0x4
    sw $ra, 0x30($sp)
    sw $s7, 0x2C($sp)
    sw $s5, 0x24($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $a0, $v0, .L800BCADC
     sw $s0, 0x10($sp)
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L800BCA74
     sll $v0, $a1, 16
    sra $v0, $v0, 16
    lui $at, %hi(script_traced_entities)
    addiu $at, $at, %lo(script_traced_entities)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800BEAA4
     nop
.L800BCA74:
    sll $v0, $a1, 16
    sra $v0, $v0, 16
    lui $at, %hi(script_monitor_entity)
    sb $s6, %lo(script_monitor_entity)($at)
    lui $at, %hi(script_traced_entities)
    addiu $at, $at, %lo(script_traced_entities)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800BCAB0
     ori $a0, $zero, 0x4
    ori $a1, $zero, 0x7F
    ori $a2, $zero, 0x1
    j .L800BCABC
     ori $a3, $zero, 0x7F
.L800BCAB0:
    ori $a1, $zero, 0x7
    ori $a2, $zero, 0xF
    ori $a3, $zero, 0x1F
.L800BCABC:
    jal DebugWindowColor
     nop
    lui $a0, %hi(script_trace_line)
    addiu $a0, $a0, %lo(script_trace_line)
    lui $a1, %hi(actor_title)
    addiu $a1, $a1, %lo(actor_title)
    j .L800BCAEC
     nop
.L800BCADC:
    lui $a0, %hi(script_trace_line)
    addiu $a0, $a0, %lo(script_trace_line)
    lui $a1, %hi(D_800A01D4)
    addiu $a1, $a1, %lo(D_800A01D4)
.L800BCAEC:
    jal TextCopyLine
     nop
    lui $s1, %hi(script_trace_line)
    addiu $s1, $s1, %lo(script_trace_line)
    addu $a0, $s1, $zero
    sll $v0, $s6, 16
    sra $s2, $v0, 16
    sll $s3, $s2, 3
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    addiu $a1, $s3, 0x20
    jal TextAppend
     addu $a1, $a1, $v0
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    lui $v1, %hi(script_monitor_forced)
    lbu $v1, %lo(script_monitor_forced)($v1)
    andi $v0, $v0, 0x1
    or $v1, $v1, $v0
    beq $v1, $zero, .L800BCB50
     sll $a0, $s4, 16
    sra $a0, $a0, 16
    addu $a1, $zero, $zero
    jal DebugWindowSetLine
     addu $a2, $s1, $zero
.L800BCB50:
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800BCB70
     nop
    jal ScriptTracePrint
     addu $a0, $s1, $zero
.L800BCB70:
    lui $a1, %hi(D_800A01DC)
    addiu $a1, $a1, %lo(D_800A01DC)
    jal TextCopyLine
     addu $a0, $s1, $zero
    lui $s0, %hi(script_trace_text)
    addiu $s0, $s0, %lo(script_trace_text)
    lui $at, %hi(entityPriority)
    addiu $at, $at, %lo(entityPriority)
    addu $at, $at, $s2
    lbu $a0, 0x0($at)
    jal TextHexDigit
     addu $a1, $s0, $zero
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s0, $zero
    lui $a1, %hi(D_800A01E4)
    addiu $a1, $a1, %lo(D_800A01E4)
    jal TextAppend
     addu $a0, $s1, $zero
    lui $v0, %hi(entityScriptNumber)
    addiu $v0, $v0, %lo(entityScriptNumber)
    lui $at, %hi(entityPriority)
    addiu $at, $at, %lo(entityPriority)
    addu $at, $at, $s2
    lbu $v1, 0x0($at)
    addu $v0, $s3, $v0
    addu $v0, $v0, $v1
    lbu $v1, 0x0($v0)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800BCC28
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800BCC04
     nop
    beq $v1, $zero, .L800BCC18
     sll $v1, $s6, 16
    j .L800BCC48
     nop
.L800BCC04:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800BCC38
     sll $v1, $s6, 16
    j .L800BCC48
     nop
.L800BCC18:
    lui $a1, %hi(D_800A01EC)
    addiu $a1, $a1, %lo(D_800A01EC)
    j .L800BCC90
     addu $a0, $s1, $zero
.L800BCC28:
    lui $a1, %hi(D_800A01F0)
    addiu $a1, $a1, %lo(D_800A01F0)
    j .L800BCC90
     addu $a0, $s1, $zero
.L800BCC38:
    lui $a1, %hi(D_800A01F4)
    addiu $a1, $a1, %lo(D_800A01F4)
    j .L800BCC90
     addu $a0, $s1, $zero
.L800BCC48:
    sra $v1, $v1, 16
    lui $a0, %hi(entityScriptNumber)
    addiu $a0, $a0, %lo(entityScriptNumber)
    sll $v0, $v1, 3
    addu $v0, $v0, $a0
    lui $at, %hi(entityPriority)
    addiu $at, $at, %lo(entityPriority)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    lui $s0, %hi(script_trace_text)
    addiu $s0, $s0, %lo(script_trace_text)
    addu $v0, $v0, $v1
    lbu $a0, 0x0($v0)
    jal TextHexByte
     addu $a1, $s0, $zero
    lui $a0, %hi(script_trace_line)
    addiu $a0, $a0, %lo(script_trace_line)
    addu $a1, $s0, $zero
.L800BCC90:
    jal TextAppend
     nop
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    lui $v1, %hi(script_monitor_forced)
    lbu $v1, %lo(script_monitor_forced)($v1)
    andi $v0, $v0, 0x1
    or $v1, $v1, $v0
    beq $v1, $zero, .L800BCCCC
     sll $a0, $s4, 16
    sra $a0, $a0, 16
    lui $a2, %hi(script_trace_line)
    addiu $a2, $a2, %lo(script_trace_line)
    jal DebugWindowSetLine
     ori $a1, $zero, 0x1
.L800BCCCC:
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800BCCF8
     sll $v0, $s6, 16
    lui $a0, %hi(script_trace_line)
    addiu $a0, $a0, %lo(script_trace_line)
    jal ScriptTracePrint
     nop
    sll $v0, $s6, 16
.L800BCCF8:
    sra $s2, $v0, 16
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s2
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800BCE4C
     nop
    lui $at, %hi(entityLine)
    addiu $at, $at, %lo(entityLine)
    addu $at, $at, $s2
    lbu $v0, 0x0($at)
    nop
    bne $v0, $v1, .L800BCD7C
     nop
    lui $a0, %hi(script_trace_line)
    addiu $a0, $a0, %lo(script_trace_line)
    lui $a1, %hi(D_800A01F8)
    addiu $a1, $a1, %lo(D_800A01F8)
    jal TextCopyLine
     nop
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    lui $v1, %hi(script_monitor_forced)
    lbu $v1, %lo(script_monitor_forced)($v1)
    andi $v0, $v0, 0x1
    or $v1, $v1, $v0
    beq $v1, $zero, .L800BCF4C
     sll $a0, $s4, 16
    sra $a0, $a0, 16
    ori $a1, $zero, 0x2
    j .L800BCF10
     ori $a2, $zero, 0x6
.L800BCD7C:
    lui $s1, %hi(script_trace_line)
    addiu $s1, $s1, %lo(script_trace_line)
    lui $a1, %hi(D_800A0200)
    addiu $a1, $a1, %lo(D_800A0200)
    jal TextCopyLine
     addu $a0, $s1, $zero
    lui $s0, %hi(script_trace_text)
    addiu $s0, $s0, %lo(script_trace_text)
    lui $at, %hi(entityLine)
    addiu $at, $at, %lo(entityLine)
    addu $at, $at, $s2
    lbu $a0, 0x0($at)
    jal TextHexByte
     addu $a1, $s0, $zero
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s0, $zero
    lui $at, %hi(entityLine)
    addiu $at, $at, %lo(entityLine)
    addu $at, $at, $s2
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_8007E7B8)
    addiu $at, $at, %lo(D_8007E7B8)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800BCE0C
     addu $a0, $s1, $zero
    lui $a1, %hi(D_800A0208)
    addiu $a1, $a1, %lo(D_800A0208)
    j .L800BCE14
     nop
.L800BCE0C:
    lui $a1, %hi(D_800A020C)
    addiu $a1, $a1, %lo(D_800A020C)
.L800BCE14:
    jal TextAppend
     nop
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    lui $v1, %hi(script_monitor_forced)
    lbu $v1, %lo(script_monitor_forced)($v1)
    andi $v0, $v0, 0x1
    or $v1, $v1, $v0
    beq $v1, $zero, .L800BCF4C
     sll $a0, $s4, 16
    sra $a0, $a0, 16
    ori $a1, $zero, 0x2
    j .L800BCF10
     ori $a2, $zero, 0x3
.L800BCE4C:
    lui $s1, %hi(script_trace_line)
    addiu $s1, $s1, %lo(script_trace_line)
    lui $a1, %hi(D_800A0214)
    addiu $a1, $a1, %lo(D_800A0214)
    jal TextCopyLine
     addu $a0, $s1, $zero
    lui $s0, %hi(script_trace_text)
    addiu $s0, $s0, %lo(script_trace_text)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s2
    lbu $a0, 0x0($at)
    jal TextHexByte
     addu $a1, $s0, $zero
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s0, $zero
    lui $a1, %hi(D_800A021C)
    addiu $a1, $a1, %lo(D_800A021C)
    jal TextAppend
     addu $a0, $s1, $zero
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s2
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lbu $a0, 0x38($v0)
    jal TextHexByte
     addu $a1, $s0, $zero
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s0, $zero
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    lui $v1, %hi(script_monitor_forced)
    lbu $v1, %lo(script_monitor_forced)($v1)
    andi $v0, $v0, 0x1
    or $v1, $v1, $v0
    beq $v1, $zero, .L800BCF4C
     sll $a0, $s4, 16
    sra $a0, $a0, 16
    ori $a1, $zero, 0x2
    ori $a2, $zero, 0x2
.L800BCF10:
    jal DebugWindowLineColor
     nop
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    lui $v1, %hi(script_monitor_forced)
    lbu $v1, %lo(script_monitor_forced)($v1)
    andi $v0, $v0, 0x1
    or $v1, $v1, $v0
    beq $v1, $zero, .L800BCF4C
     sll $a0, $s4, 16
    sra $a0, $a0, 16
    lui $a2, %hi(script_trace_line)
    addiu $a2, $a2, %lo(script_trace_line)
    jal DebugWindowSetLine
     ori $a1, $zero, 0x2
.L800BCF4C:
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800BCF78
     sll $v0, $s6, 16
    lui $a0, %hi(script_trace_line)
    addiu $a0, $a0, %lo(script_trace_line)
    jal ScriptTracePrint
     nop
    sll $v0, $s6, 16
.L800BCF78:
    sra $s2, $v0, 16
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s2
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800BD6A0
     nop
    lui $s1, %hi(script_trace_line)
    addiu $s1, $s1, %lo(script_trace_line)
    lui $a1, %hi(D_800A0224)
    addiu $a1, $a1, %lo(D_800A0224)
    jal TextCopyLine
     addu $a0, $s1, $zero
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s2
    lbu $v1, 0x0($at)
    lui $s3, %hi(script_trace_text)
    addiu $s3, $s3, %lo(script_trace_text)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $a0, 0xC($v0)
    addu $a1, $s3, $zero
    jal TextHexWord
     sra $a0, $a0, 12
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s3, $zero
    lui $a1, %hi(D_800A0228)
    addiu $a1, $a1, %lo(D_800A0228)
    jal TextAppend
     addu $a0, $s1, $zero
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s2
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $a0, 0x10($v0)
    addu $a1, $s3, $zero
    jal TextHexWord
     sra $a0, $a0, 12
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s3, $zero
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    lui $v1, %hi(script_monitor_forced)
    lbu $v1, %lo(script_monitor_forced)($v1)
    andi $v0, $v0, 0x1
    or $v1, $v1, $v0
    beq $v1, $zero, .L800BD098
     sll $s0, $s4, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x3
    jal DebugWindowSetLine
     addu $a2, $s1, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x3
    jal DebugWindowLineColor
     ori $a2, $zero, 0x1
.L800BD098:
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800BD0B8
     nop
    jal ScriptTracePrint
     addu $a0, $s1, $zero
.L800BD0B8:
    lui $a1, %hi(D_800A022C)
    addiu $a1, $a1, %lo(D_800A022C)
    jal TextCopyLine
     addu $a0, $s1, $zero
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s2
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $a0, 0x14($v0)
    addu $a1, $s3, $zero
    jal TextHexWord
     sra $a0, $a0, 12
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s3, $zero
    lui $a1, %hi(D_800A0230)
    addiu $a1, $a1, %lo(D_800A0230)
    jal TextAppend
     addu $a0, $s1, $zero
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s2
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lhu $a0, 0x72($v0)
    jal TextHexWord
     addu $a1, $s3, $zero
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s3, $zero
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    lui $v1, %hi(script_monitor_forced)
    lbu $v1, %lo(script_monitor_forced)($v1)
    andi $v0, $v0, 0x1
    or $v1, $v1, $v0
    beq $v1, $zero, .L800BD194
     sll $a0, $s4, 16
    sra $a0, $a0, 16
    ori $a1, $zero, 0x4
    jal DebugWindowSetLine
     addu $a2, $s1, $zero
.L800BD194:
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800BD1B4
     nop
    jal ScriptTracePrint
     addu $a0, $s1, $zero
.L800BD1B4:
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s2
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(modelAnimState)
    addiu $at, $at, %lo(modelAnimState)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    jal TextHexDigit
     addu $a1, $s1, $zero
    lui $a1, %hi(D_800A0234)
    addiu $a1, $a1, %lo(D_800A0234)
    jal TextAppend
     addu $a0, $s1, $zero
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s2
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lbu $a0, 0x5E($v0)
    jal TextHexByte
     addu $a1, $s3, $zero
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s3, $zero
    addu $a0, $s1, $zero
    lui $s5, %hi(D_800A0238)
    addiu $s5, $s5, %lo(D_800A0238)
    jal TextAppend
     addu $a1, $s5, $zero
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s2
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lh $a0, 0x62($v0)
    jal TextHexWord
     addu $a1, $s3, $zero
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s3, $zero
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s5, $zero
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s2
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lh $a0, 0x64($v0)
    jal TextHexByte
     addu $a1, $s3, $zero
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s3, $zero
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    lui $v1, %hi(script_monitor_forced)
    lbu $v1, %lo(script_monitor_forced)($v1)
    andi $v0, $v0, 0x1
    or $v1, $v1, $v0
    beq $v1, $zero, .L800BD320
     sll $s0, $s4, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x5
    jal DebugWindowSetLine
     addu $a2, $s1, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x5
    jal DebugWindowLineColor
     ori $a2, $zero, 0x7
.L800BD320:
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800BD340
     nop
    jal ScriptTracePrint
     addu $a0, $s1, $zero
.L800BD340:
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s2
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lbu $v0, 0x5C($v0)
    nop
    beq $v0, $zero, .L800BD38C
     addu $a0, $s1, $zero
    lui $a1, %hi(D_800A023C)
    addiu $a1, $a1, %lo(D_800A023C)
    j .L800BD390
     nop
.L800BD38C:
    addu $a1, $s5, $zero
.L800BD390:
    jal TextCopyLine
     nop
    sll $v0, $s6, 16
    sra $v0, $v0, 16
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
    lbu $v0, 0x5B($v0)
    nop
    beq $v0, $zero, .L800BD3F4
     nop
    lui $a0, %hi(script_trace_line)
    addiu $a0, $a0, %lo(script_trace_line)
    lui $a1, %hi(D_800A0238)
    addiu $a1, $a1, %lo(D_800A0238)
    j .L800BD404
     nop
.L800BD3F4:
    lui $a0, %hi(script_trace_line)
    addiu $a0, $a0, %lo(script_trace_line)
    lui $a1, %hi(D_800A0240)
    addiu $a1, $a1, %lo(D_800A0240)
.L800BD404:
    jal TextAppend
     nop
    sll $v0, $s6, 16
    sra $v0, $v0, 16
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
    lbu $v0, 0x59($v0)
    nop
    beq $v0, $zero, .L800BD468
     nop
    lui $a0, %hi(script_trace_line)
    addiu $a0, $a0, %lo(script_trace_line)
    lui $a1, %hi(D_800A0238)
    addiu $a1, $a1, %lo(D_800A0238)
    j .L800BD478
     nop
.L800BD468:
    lui $a0, %hi(script_trace_line)
    addiu $a0, $a0, %lo(script_trace_line)
    lui $a1, %hi(D_800A0244)
    addiu $a1, $a1, %lo(D_800A0244)
.L800BD478:
    jal TextAppend
     nop
    lui $s1, %hi(script_trace_line)
    addiu $s1, $s1, %lo(script_trace_line)
    lui $a1, %hi(D_800A0248)
    addiu $a1, $a1, %lo(D_800A0248)
    jal TextAppend
     addu $a0, $s1, $zero
    sll $v0, $s6, 16
    sra $s2, $v0, 16
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s2
    lbu $v1, 0x0($at)
    lui $s0, %hi(script_trace_text)
    addiu $s0, $s0, %lo(script_trace_text)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lhu $a0, 0x6E($v0)
    jal TextHexByte
     addu $a1, $s0, $zero
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s0, $zero
    lui $a1, %hi(D_800A024C)
    addiu $a1, $a1, %lo(D_800A024C)
    jal TextAppend
     addu $a0, $s1, $zero
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s2
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lhu $a0, 0x6C($v0)
    jal TextHexByte
     addu $a1, $s0, $zero
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s0, $zero
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    lui $v1, %hi(script_monitor_forced)
    lbu $v1, %lo(script_monitor_forced)($v1)
    andi $v0, $v0, 0x1
    or $v1, $v1, $v0
    beq $v1, $zero, .L800BD56C
     sll $a0, $s4, 16
    sra $a0, $a0, 16
    ori $a1, $zero, 0x6
    jal DebugWindowSetLine
     addu $a2, $s1, $zero
.L800BD56C:
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800BD58C
     nop
    jal ScriptTracePrint
     addu $a0, $s1, $zero
.L800BD58C:
    lui $a1, %hi(D_800A0250)
    addiu $a1, $a1, %lo(D_800A0250)
    jal TextCopyLine
     addu $a0, $s1, $zero
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s2
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lhu $a0, 0x70($v0)
    jal TextHexWord
     addu $a1, $s0, $zero
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s0, $zero
    lui $a1, %hi(D_800A0254)
    addiu $a1, $a1, %lo(D_800A0254)
    jal TextAppend
     addu $a0, $s1, $zero
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s2
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lh $a0, 0x60($v0)
    jal TextHexWord
     addu $a1, $s0, $zero
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s0, $zero
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    lui $v1, %hi(script_monitor_forced)
    lbu $v1, %lo(script_monitor_forced)($v1)
    andi $v0, $v0, 0x1
    or $v1, $v1, $v0
    beq $v1, $zero, .L800BD678
     sll $s0, $s4, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x7
    jal DebugWindowSetLine
     addu $a2, $s1, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x7
    jal DebugWindowLineColor
     ori $a2, $zero, 0x7
.L800BD678:
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800BDA90
     sll $v0, $s4, 16
    jal ScriptTracePrint
     addu $a0, $s1, $zero
    j .L800BDA90
     sll $v0, $s4, 16
.L800BD6A0:
    lui $at, %hi(entityLine)
    addiu $at, $at, %lo(entityLine)
    addu $at, $at, $s2
    lbu $v0, 0x0($at)
    nop
    beq $v0, $v1, .L800BDA0C
     nop
    lui $s0, %hi(script_trace_line)
    addiu $s0, $s0, %lo(script_trace_line)
    lui $a1, %hi(D_800A0258)
    addiu $a1, $a1, %lo(D_800A0258)
    jal TextCopyLine
     addu $a0, $s0, $zero
    lui $at, %hi(entityLine)
    addiu $at, $at, %lo(entityLine)
    addu $at, $at, $s2
    lbu $v1, 0x0($at)
    lui $s1, %hi(script_trace_text)
    addiu $s1, $s1, %lo(script_trace_text)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(watch_lines)
    addiu $at, $at, %lo(watch_lines)
    addu $at, $at, $v0
    lh $a0, 0x0($at)
    jal TextHexWord
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal TextAppend
     addu $a1, $s1, $zero
    lui $a1, %hi(D_800A025C)
    addiu $a1, $a1, %lo(D_800A025C)
    jal TextAppend
     addu $a0, $s0, $zero
    lui $at, %hi(entityLine)
    addiu $at, $at, %lo(entityLine)
    addu $at, $at, $s2
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_8007E7AE)
    addiu $at, $at, %lo(D_8007E7AE)
    addu $at, $at, $v0
    lh $a0, 0x0($at)
    jal TextHexWord
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal TextAppend
     addu $a1, $s1, $zero
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    lui $v1, %hi(script_monitor_forced)
    lbu $v1, %lo(script_monitor_forced)($v1)
    andi $v0, $v0, 0x1
    or $v1, $v1, $v0
    beq $v1, $zero, .L800BD7A0
     sll $a0, $s4, 16
    sra $a0, $a0, 16
    ori $a1, $zero, 0x3
    jal DebugWindowSetLine
     addu $a2, $s0, $zero
.L800BD7A0:
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800BD7C0
     nop
    jal ScriptTracePrint
     addu $a0, $s0, $zero
.L800BD7C0:
    lui $a1, %hi(D_800A0260)
    addiu $a1, $a1, %lo(D_800A0260)
    jal TextCopyLine
     addu $a0, $s0, $zero
    lui $at, %hi(entityLine)
    addiu $at, $at, %lo(entityLine)
    addu $at, $at, $s2
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_8007E7B0)
    addiu $at, $at, %lo(D_8007E7B0)
    addu $at, $at, $v0
    lh $a0, 0x0($at)
    jal TextHexWord
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal TextAppend
     addu $a1, $s1, $zero
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    lui $v1, %hi(script_monitor_forced)
    lbu $v1, %lo(script_monitor_forced)($v1)
    andi $v0, $v0, 0x1
    or $v1, $v1, $v0
    beq $v1, $zero, .L800BD844
     sll $a0, $s4, 16
    sra $a0, $a0, 16
    ori $a1, $zero, 0x4
    jal DebugWindowSetLine
     addu $a2, $s0, $zero
.L800BD844:
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800BD864
     nop
    jal ScriptTracePrint
     addu $a0, $s0, $zero
.L800BD864:
    lui $a1, %hi(D_800A0264)
    addiu $a1, $a1, %lo(D_800A0264)
    jal TextCopyLine
     addu $a0, $s0, $zero
    lui $at, %hi(entityLine)
    addiu $at, $at, %lo(entityLine)
    addu $at, $at, $s2
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_8007E7B2)
    addiu $at, $at, %lo(D_8007E7B2)
    addu $at, $at, $v0
    lh $a0, 0x0($at)
    jal TextHexWord
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal TextAppend
     addu $a1, $s1, $zero
    lui $a1, %hi(D_800A0268)
    addiu $a1, $a1, %lo(D_800A0268)
    jal TextAppend
     addu $a0, $s0, $zero
    lui $at, %hi(entityLine)
    addiu $at, $at, %lo(entityLine)
    addu $at, $at, $s2
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_8007E7B4)
    addiu $at, $at, %lo(D_8007E7B4)
    addu $at, $at, $v0
    lh $a0, 0x0($at)
    jal TextHexWord
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal TextAppend
     addu $a1, $s1, $zero
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    lui $v1, %hi(script_monitor_forced)
    lbu $v1, %lo(script_monitor_forced)($v1)
    andi $v0, $v0, 0x1
    or $v1, $v1, $v0
    beq $v1, $zero, .L800BD93C
     sll $a0, $s4, 16
    sra $a0, $a0, 16
    ori $a1, $zero, 0x5
    jal DebugWindowSetLine
     addu $a2, $s0, $zero
.L800BD93C:
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800BD95C
     nop
    jal ScriptTracePrint
     addu $a0, $s0, $zero
.L800BD95C:
    lui $a1, %hi(D_800A026C)
    addiu $a1, $a1, %lo(D_800A026C)
    jal TextCopyLine
     addu $a0, $s0, $zero
    lui $at, %hi(entityLine)
    addiu $at, $at, %lo(entityLine)
    addu $at, $at, $s2
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_8007E7B6)
    addiu $at, $at, %lo(D_8007E7B6)
    addu $at, $at, $v0
    lh $a0, 0x0($at)
    jal TextHexWord
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal TextAppend
     addu $a1, $s1, $zero
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    lui $v1, %hi(script_monitor_forced)
    lbu $v1, %lo(script_monitor_forced)($v1)
    andi $v0, $v0, 0x1
    or $v1, $v1, $v0
    beq $v1, $zero, .L800BD9E0
     sll $a0, $s4, 16
    sra $a0, $a0, 16
    ori $a1, $zero, 0x6
    jal DebugWindowSetLine
     addu $a2, $s0, $zero
.L800BD9E0:
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800BDA00
     nop
    jal ScriptTracePrint
     addu $a0, $s0, $zero
.L800BDA00:
    sll $a0, $s4, 16
    j .L800BDA7C
     sra $a0, $a0, 16
.L800BDA0C:
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    lui $v1, %hi(script_monitor_forced)
    lbu $v1, %lo(script_monitor_forced)($v1)
    andi $v0, $v0, 0x1
    or $v1, $v1, $v0
    beq $v1, $zero, .L800BDA8C
     sll $s0, $s4, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x3
    lui $s1, %hi(D_800A0270)
    addiu $s1, $s1, %lo(D_800A0270)
    jal DebugWindowSetLine
     addu $a2, $s1, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x4
    jal DebugWindowSetLine
     addu $a2, $s1, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x5
    jal DebugWindowSetLine
     addu $a2, $s1, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x6
    jal DebugWindowSetLine
     addu $a2, $s1, $zero
    addu $a0, $s0, $zero
.L800BDA7C:
    lui $a2, %hi(D_800A0270)
    addiu $a2, $a2, %lo(D_800A0270)
    jal DebugWindowSetLine
     ori $a1, $zero, 0x7
.L800BDA8C:
    sll $v0, $s4, 16
.L800BDA90:
    sra $s0, $v0, 16
    ori $v0, $zero, 0x4
    beq $s0, $v0, .L800BEAA4
     nop
    lui $s1, %hi(script_trace_line)
    addiu $s1, $s1, %lo(script_trace_line)
    lui $a1, %hi(D_800A0274)
    addiu $a1, $a1, %lo(D_800A0274)
    jal TextCopyLine
     addu $a0, $s1, $zero
    lui $s2, %hi(script_trace_text)
    addiu $s2, $s2, %lo(script_trace_text)
    lui $a0, %hi(fieldScrollX)
    lh $a0, %lo(fieldScrollX)($a0)
    jal TextHexWord
     addu $a1, $s2, $zero
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s2, $zero
    lui $a1, %hi(D_800A0278)
    addiu $a1, $a1, %lo(D_800A0278)
    jal TextAppend
     addu $a0, $s1, $zero
    lui $a0, %hi(fieldScrollY)
    lh $a0, %lo(fieldScrollY)($a0)
    jal TextHexWord
     addu $a1, $s2, $zero
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s2, $zero
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    lui $v1, %hi(script_monitor_forced)
    lbu $v1, %lo(script_monitor_forced)($v1)
    andi $v0, $v0, 0x1
    or $v1, $v1, $v0
    beq $v1, $zero, .L800BDB44
     addu $a0, $s0, $zero
    ori $a1, $zero, 0x8
    jal DebugWindowSetLine
     addu $a2, $s1, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x8
    jal DebugWindowLineColor
     ori $a2, $zero, 0x3
.L800BDB44:
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800BDB64
     nop
    jal ScriptTracePrint
     addu $a0, $s1, $zero
.L800BDB64:
    lui $a1, %hi(D_800A027C)
    addiu $a1, $a1, %lo(D_800A027C)
    jal TextCopyLine
     addu $a0, $s1, $zero
    lui $s3, %hi(D_8009AC1E)
    addiu $s3, $s3, %lo(D_8009AC1E)
    lh $v1, 0x0($s3)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80074F16)
    addiu $at, $at, %lo(D_80074F16)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $v1, %hi(ground_corners)
    lw $v1, %lo(ground_corners)($v1)
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $a0, 0x0($v0)
    jal TextHexWord
     addu $a1, $s2, $zero
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s2, $zero
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    lui $v1, %hi(script_monitor_forced)
    lbu $v1, %lo(script_monitor_forced)($v1)
    andi $v0, $v0, 0x1
    or $v1, $v1, $v0
    beq $v1, $zero, .L800BDC10
     addu $a0, $s0, $zero
    ori $a1, $zero, 0x9
    jal DebugWindowSetLine
     addu $a2, $s1, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x9
    jal DebugWindowLineColor
     ori $a2, $zero, 0x2
.L800BDC10:
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800BDC34
     addu $a0, $s1, $zero
    jal ScriptTracePrint
     addu $a0, $s1, $zero
    addu $a0, $s1, $zero
.L800BDC34:
    lui $s7, %hi(D_800A0288)
    addiu $s7, $s7, %lo(D_800A0288)
    jal TextCopyLine
     addu $a1, $s7, $zero
    lh $v1, 0x0($s3)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80074F16)
    addiu $at, $at, %lo(D_80074F16)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $v1, %hi(ground_corners)
    lw $v1, %lo(ground_corners)($v1)
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $a0, 0x2($v0)
    jal TextHexWord
     addu $a1, $s2, $zero
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s2, $zero
    addu $a0, $s1, $zero
    lui $s5, %hi(D_800A028C)
    addiu $s5, $s5, %lo(D_800A028C)
    jal TextAppend
     addu $a1, $s5, $zero
    lh $v1, 0x0($s3)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80074F16)
    addiu $at, $at, %lo(D_80074F16)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $v1, %hi(ground_corners)
    lw $v1, %lo(ground_corners)($v1)
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $a0, 0x4($v0)
    jal TextHexWord
     addu $a1, $s2, $zero
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s2, $zero
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    lui $v1, %hi(script_monitor_forced)
    lbu $v1, %lo(script_monitor_forced)($v1)
    andi $v0, $v0, 0x1
    or $v1, $v1, $v0
    beq $v1, $zero, .L800BDD34
     addu $a0, $s0, $zero
    ori $a1, $zero, 0xA
    jal DebugWindowSetLine
     addu $a2, $s1, $zero
.L800BDD34:
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800BDD54
     nop
    jal ScriptTracePrint
     addu $a0, $s1, $zero
.L800BDD54:
    lui $a1, %hi(D_800A0290)
    addiu $a1, $a1, %lo(D_800A0290)
    jal TextCopyLine
     addu $a0, $s1, $zero
    lh $v1, 0x0($s3)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80074F16)
    addiu $at, $at, %lo(D_80074F16)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $v1, %hi(ground_corners)
    lw $v1, %lo(ground_corners)($v1)
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $a0, 0x8($v0)
    jal TextHexWord
     addu $a1, $s2, $zero
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s2, $zero
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    lui $v1, %hi(script_monitor_forced)
    lbu $v1, %lo(script_monitor_forced)($v1)
    andi $v0, $v0, 0x1
    or $v1, $v1, $v0
    beq $v1, $zero, .L800BDDF8
     addu $a0, $s0, $zero
    ori $a1, $zero, 0xB
    jal DebugWindowSetLine
     addu $a2, $s1, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0xB
    jal DebugWindowLineColor
     ori $a2, $zero, 0x4
.L800BDDF8:
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800BDE1C
     addu $a0, $s1, $zero
    jal ScriptTracePrint
     addu $a0, $s1, $zero
    addu $a0, $s1, $zero
.L800BDE1C:
    jal TextCopyLine
     addu $a1, $s7, $zero
    lh $v1, 0x0($s3)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80074F16)
    addiu $at, $at, %lo(D_80074F16)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $v1, %hi(ground_corners)
    lw $v1, %lo(ground_corners)($v1)
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $a0, 0xA($v0)
    jal TextHexWord
     addu $a1, $s2, $zero
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s2, $zero
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s5, $zero
    lh $v1, 0x0($s3)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80074F16)
    addiu $at, $at, %lo(D_80074F16)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $v1, %hi(ground_corners)
    lw $v1, %lo(ground_corners)($v1)
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $a0, 0xC($v0)
    jal TextHexWord
     addu $a1, $s2, $zero
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s2, $zero
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    lui $v1, %hi(script_monitor_forced)
    lbu $v1, %lo(script_monitor_forced)($v1)
    andi $v0, $v0, 0x1
    or $v1, $v1, $v0
    beq $v1, $zero, .L800BDF0C
     addu $a0, $s0, $zero
    ori $a1, $zero, 0xC
    jal DebugWindowSetLine
     addu $a2, $s1, $zero
.L800BDF0C:
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800BDF2C
     nop
    jal ScriptTracePrint
     addu $a0, $s1, $zero
.L800BDF2C:
    lui $a1, %hi(D_800A029C)
    addiu $a1, $a1, %lo(D_800A029C)
    jal TextCopyLine
     addu $a0, $s1, $zero
    lh $v1, 0x0($s3)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80074F16)
    addiu $at, $at, %lo(D_80074F16)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $v1, %hi(ground_corners)
    lw $v1, %lo(ground_corners)($v1)
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $a0, 0x10($v0)
    jal TextHexWord
     addu $a1, $s2, $zero
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s2, $zero
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    lui $v1, %hi(script_monitor_forced)
    lbu $v1, %lo(script_monitor_forced)($v1)
    andi $v0, $v0, 0x1
    or $v1, $v1, $v0
    beq $v1, $zero, .L800BDFD8
     sll $s0, $s4, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    ori $a1, $zero, 0xD
    jal DebugWindowSetLine
     addu $a2, $s1, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0xD
    jal DebugWindowLineColor
     ori $a2, $zero, 0x3
.L800BDFD8:
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800BDFFC
     addu $a0, $s1, $zero
    jal ScriptTracePrint
     addu $a0, $s1, $zero
    addu $a0, $s1, $zero
.L800BDFFC:
    jal TextCopyLine
     addu $a1, $s7, $zero
    lh $v1, 0x0($s3)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80074F16)
    addiu $at, $at, %lo(D_80074F16)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $v1, %hi(ground_corners)
    lw $v1, %lo(ground_corners)($v1)
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $a0, 0x12($v0)
    jal TextHexWord
     addu $a1, $s2, $zero
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s2, $zero
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s5, $zero
    lh $v1, 0x0($s3)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80074F16)
    addiu $at, $at, %lo(D_80074F16)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $v1, %hi(ground_corners)
    lw $v1, %lo(ground_corners)($v1)
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $a0, 0x14($v0)
    jal TextHexWord
     addu $a1, $s2, $zero
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s2, $zero
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    lui $v1, %hi(script_monitor_forced)
    lbu $v1, %lo(script_monitor_forced)($v1)
    andi $v0, $v0, 0x1
    or $v1, $v1, $v0
    beq $v1, $zero, .L800BE0F0
     sll $a0, $s4, 16
    sra $a0, $a0, 16
    ori $a1, $zero, 0xE
    jal DebugWindowSetLine
     addu $a2, $s1, $zero
.L800BE0F0:
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800BE110
     nop
    jal ScriptTracePrint
     addu $a0, $s1, $zero
.L800BE110:
    lui $a1, %hi(D_800A02A8)
    addiu $a1, $a1, %lo(D_800A02A8)
    jal TextCopyLine
     addu $a0, $s1, $zero
    sll $v0, $s6, 16
    sra $s3, $v0, 16
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s3
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lh $a0, 0x40($v0)
    jal TextHexWord
     addu $a1, $s2, $zero
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s2, $zero
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    lui $v1, %hi(script_monitor_forced)
    lbu $v1, %lo(script_monitor_forced)($v1)
    andi $v0, $v0, 0x1
    or $v1, $v1, $v0
    beq $v1, $zero, .L800BE1B0
     sll $s0, $s4, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    ori $a1, $zero, 0xF
    jal DebugWindowSetLine
     addu $a2, $s1, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0xF
    jal DebugWindowLineColor
     ori $a2, $zero, 0x2
.L800BE1B0:
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800BE1D4
     addu $a0, $s1, $zero
    jal ScriptTracePrint
     addu $a0, $s1, $zero
    addu $a0, $s1, $zero
.L800BE1D4:
    jal TextCopyLine
     addu $a1, $s7, $zero
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s3
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lh $a0, 0x46($v0)
    jal TextHexWord
     addu $a1, $s2, $zero
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s2, $zero
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s5, $zero
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s3
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lh $a0, 0x4C($v0)
    jal TextHexWord
     addu $a1, $s2, $zero
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s2, $zero
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    lui $v1, %hi(script_monitor_forced)
    lbu $v1, %lo(script_monitor_forced)($v1)
    andi $v0, $v0, 0x1
    or $v1, $v1, $v0
    beq $v1, $zero, .L800BE2A0
     sll $a0, $s4, 16
    sra $a0, $a0, 16
    ori $a1, $zero, 0x10
    jal DebugWindowSetLine
     addu $a2, $s1, $zero
.L800BE2A0:
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800BE2C0
     nop
    jal ScriptTracePrint
     addu $a0, $s1, $zero
.L800BE2C0:
    lui $a1, %hi(D_800A02B4)
    addiu $a1, $a1, %lo(D_800A02B4)
    jal TextCopyLine
     addu $a0, $s1, $zero
    addu $a1, $s2, $zero
    lui $a0, %hi(savedVarsHigh)
    lbu $a0, %lo(savedVarsHigh)($a0)
    lui $v0, %hi(savedVars)
    lbu $v0, %lo(savedVars)($v0)
    sll $a0, $a0, 8
    jal TextHexWord
     or $a0, $v0, $a0
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s2, $zero
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lbu $v0, 0x32($v0)
    nop
    beq $v0, $zero, .L800BE34C
     nop
    lui $v0, %hi(scriptLocksPlayer)
    lbu $v0, %lo(scriptLocksPlayer)($v0)
    nop
    beq $v0, $zero, .L800BE33C
     nop
    lui $a1, %hi(D_800A0238)
    addiu $a1, $a1, %lo(D_800A0238)
    j .L800BE37C
     addu $a0, $s1, $zero
.L800BE33C:
    lui $a1, %hi(D_800A02B8)
    addiu $a1, $a1, %lo(D_800A02B8)
    j .L800BE37C
     addu $a0, $s1, $zero
.L800BE34C:
    lui $v0, %hi(scriptLocksPlayer)
    lbu $v0, %lo(scriptLocksPlayer)($v0)
    nop
    beq $v0, $zero, .L800BE370
     nop
    lui $a1, %hi(D_800A02BC)
    addiu $a1, $a1, %lo(D_800A02BC)
    j .L800BE37C
     addu $a0, $s1, $zero
.L800BE370:
    addu $a0, $s1, $zero
    lui $a1, %hi(D_800A02C0)
    addiu $a1, $a1, %lo(D_800A02C0)
.L800BE37C:
    jal TextAppend
     nop
    lui $s1, %hi(script_trace_line)
    addiu $s1, $s1, %lo(script_trace_line)
    lui $a1, %hi(D_800A02C4)
    addiu $a1, $a1, %lo(D_800A02C4)
    jal TextAppend
     addu $a0, $s1, $zero
    lui $s0, %hi(script_trace_text)
    addiu $s0, $s0, %lo(script_trace_text)
    lui $a0, %hi(party_members)
    lbu $a0, %lo(party_members)($a0)
    jal TextHexDigit
     addu $a1, $s0, $zero
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s0, $zero
    lui $a0, %hi(D_8009CBDD)
    lbu $a0, %lo(D_8009CBDD)($a0)
    jal TextHexDigit
     addu $a1, $s0, $zero
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s0, $zero
    lui $a0, %hi(D_8009CBDE)
    lbu $a0, %lo(D_8009CBDE)($a0)
    jal TextHexDigit
     addu $a1, $s0, $zero
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s0, $zero
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lbu $v0, 0x3B($v0)
    nop
    beq $v0, $zero, .L800BE424
     addu $a0, $s1, $zero
    lui $a1, %hi(D_800A02C8)
    addiu $a1, $a1, %lo(D_800A02C8)
    j .L800BE42C
     nop
.L800BE424:
    lui $a1, %hi(D_800A02C0)
    addiu $a1, $a1, %lo(D_800A02C0)
.L800BE42C:
    jal TextAppend
     nop
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    lui $v1, %hi(script_monitor_forced)
    lbu $v1, %lo(script_monitor_forced)($v1)
    andi $v0, $v0, 0x1
    or $v1, $v1, $v0
    beq $v1, $zero, .L800BE47C
     sll $s0, $s4, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    lui $a2, %hi(script_trace_line)
    addiu $a2, $a2, %lo(script_trace_line)
    jal DebugWindowSetLine
     ori $a1, $zero, 0x11
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x11
    jal DebugWindowLineColor
     ori $a2, $zero, 0x6
.L800BE47C:
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800BE4A4
     nop
    lui $a0, %hi(script_trace_line)
    addiu $a0, $a0, %lo(script_trace_line)
    jal ScriptTracePrint
     nop
.L800BE4A4:
    lui $s1, %hi(script_trace_line)
    addiu $s1, $s1, %lo(script_trace_line)
    lui $a1, %hi(D_800A02CC)
    addiu $a1, $a1, %lo(D_800A02CC)
    jal TextCopyLine
     addu $a0, $s1, $zero
    lui $s0, %hi(script_trace_text)
    addiu $s0, $s0, %lo(script_trace_text)
    lui $a0, %hi(D_80075E12)
    lhu $a0, %lo(D_80075E12)($a0)
    jal TextHexWord
     addu $a1, $s0, $zero
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s0, $zero
    lui $a1, %hi(D_800A02D0)
    addiu $a1, $a1, %lo(D_800A02D0)
    jal TextAppend
     addu $a0, $s1, $zero
    lui $a0, %hi(free_memory)
    lhu $a0, %lo(free_memory)($a0)
    jal TextHexWord
     addu $a1, $s0, $zero
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s0, $zero
    lui $v0, %hi(musicLocked)
    lbu $v0, %lo(musicLocked)($v0)
    nop
    beq $v0, $zero, .L800BE530
     nop
    lui $a1, %hi(D_800A02D4)
    addiu $a1, $a1, %lo(D_800A02D4)
    jal TextAppend
     addu $a0, $s1, $zero
.L800BE530:
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    lui $v1, %hi(script_monitor_forced)
    lbu $v1, %lo(script_monitor_forced)($v1)
    andi $v0, $v0, 0x1
    or $v1, $v1, $v0
    beq $v1, $zero, .L800BE6A0
     sll $v0, $s4, 16
    sra $s0, $v0, 16
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x12
    jal DebugWindowSetLine
     addu $a2, $s1, $zero
    lui $v0, 0x801A
    lui $v1, %hi(free_memory)
    lw $v1, %lo(free_memory)($v1)
    ori $v0, $v0, 0xFFFF
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L800BE5C0
     lui $v0, 0x801A
    lui $v0, %hi(played_frames)
    lbu $v0, %lo(played_frames)($v0)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L800BE5A4
     addu $a0, $s0, $zero
    ori $a1, $zero, 0x12
    j .L800BE5AC
     ori $a2, $zero, 0x5
.L800BE5A4:
    ori $a1, $zero, 0x12
    ori $a2, $zero, 0x3
.L800BE5AC:
    jal DebugWindowLineColor
     nop
    lui $v0, 0x801A
    lui $v1, %hi(free_memory)
    lw $v1, %lo(free_memory)($v1)
.L800BE5C0:
    ori $v0, $v0, 0xDFFF
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L800BE5E0
     sll $a0, $s4, 16
    sra $a0, $a0, 16
    ori $a1, $zero, 0x12
    j .L800BE698
     ori $a2, $zero, 0x5
.L800BE5E0:
    lui $v0, 0x801A
    ori $v0, $v0, 0xAFFF
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L800BE600
     sra $a0, $a0, 16
    ori $a1, $zero, 0x12
    j .L800BE698
     ori $a2, $zero, 0x4
.L800BE600:
    lui $v0, 0x801A
    ori $v0, $v0, 0x7FFF
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L800BE624
     sll $a0, $s4, 16
    sra $a0, $a0, 16
    ori $a1, $zero, 0x12
    j .L800BE698
     ori $a2, $zero, 0x1
.L800BE624:
    lui $v0, 0x801A
    ori $v0, $v0, 0x3FFF
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L800BE644
     sra $a0, $a0, 16
    ori $a1, $zero, 0x12
    j .L800BE698
     ori $a2, $zero, 0x3
.L800BE644:
    lui $v0, 0x8019
    ori $v0, $v0, 0xFFFF
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L800BE668
     sll $a0, $s4, 16
    sra $a0, $a0, 16
    ori $a1, $zero, 0x12
    j .L800BE698
     ori $a2, $zero, 0x2
.L800BE668:
    lui $v0, 0x8019
    ori $v0, $v0, 0x7FFF
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L800BE688
     sra $a0, $a0, 16
    ori $a1, $zero, 0x12
    j .L800BE698
     addu $a2, $zero, $zero
.L800BE688:
    sll $a0, $s4, 16
    sra $a0, $a0, 16
    ori $a1, $zero, 0x12
    ori $a2, $zero, 0x7
.L800BE698:
    jal DebugWindowLineColor
     nop
.L800BE6A0:
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800BE6C8
     nop
    lui $a0, %hi(script_trace_line)
    addiu $a0, $a0, %lo(script_trace_line)
    jal ScriptTracePrint
     nop
.L800BE6C8:
    lui $s0, %hi(script_trace_text)
    addiu $s0, $s0, %lo(script_trace_text)
    lui $a0, %hi(fieldParty)
    lbu $a0, %lo(fieldParty)($a0)
    jal TextHexDigit
     addu $a1, $s0, $zero
    lui $s1, %hi(script_trace_line)
    addiu $s1, $s1, %lo(script_trace_line)
    addu $a0, $s1, $zero
    jal TextCopyLine
     addu $a1, $s0, $zero
    lui $a0, %hi(D_8009D392)
    lbu $a0, %lo(D_8009D392)($a0)
    jal TextHexDigit
     addu $a1, $s0, $zero
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s0, $zero
    lui $a0, %hi(D_8009D393)
    lbu $a0, %lo(D_8009D393)($a0)
    jal TextHexDigit
     addu $a1, $s0, $zero
    addu $a0, $s1, $zero
    jal TextAppend
     addu $a1, $s0, $zero
    lui $v0, %hi(available_characters)
    lhu $v0, %lo(available_characters)($v0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800BE754
     addu $a0, $s1, $zero
    lui $a1, %hi(D_800A02D8)
    addiu $a1, $a1, %lo(D_800A02D8)
    j .L800BE75C
     nop
.L800BE754:
    lui $a1, %hi(D_800A0238)
    addiu $a1, $a1, %lo(D_800A0238)
.L800BE75C:
    jal TextAppend
     nop
    lui $v0, %hi(available_characters)
    lhu $v0, %lo(available_characters)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800BE794
     nop
    lui $a0, %hi(script_trace_line)
    addiu $a0, $a0, %lo(script_trace_line)
    lui $a1, %hi(D_800A02C4)
    addiu $a1, $a1, %lo(D_800A02C4)
    j .L800BE7A4
     nop
.L800BE794:
    lui $a0, %hi(script_trace_line)
    addiu $a0, $a0, %lo(script_trace_line)
    lui $a1, %hi(D_800A0238)
    addiu $a1, $a1, %lo(D_800A0238)
.L800BE7A4:
    jal TextAppend
     nop
    lui $v0, %hi(available_characters)
    lhu $v0, %lo(available_characters)($v0)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L800BE7DC
     nop
    lui $a0, %hi(script_trace_line)
    addiu $a0, $a0, %lo(script_trace_line)
    lui $a1, %hi(D_800A0240)
    addiu $a1, $a1, %lo(D_800A0240)
    j .L800BE7EC
     nop
.L800BE7DC:
    lui $a0, %hi(script_trace_line)
    addiu $a0, $a0, %lo(script_trace_line)
    lui $a1, %hi(D_800A0238)
    addiu $a1, $a1, %lo(D_800A0238)
.L800BE7EC:
    jal TextAppend
     nop
    lui $v0, %hi(available_characters)
    lhu $v0, %lo(available_characters)($v0)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L800BE824
     nop
    lui $a0, %hi(script_trace_line)
    addiu $a0, $a0, %lo(script_trace_line)
    lui $a1, %hi(D_800A02DC)
    addiu $a1, $a1, %lo(D_800A02DC)
    j .L800BE834
     nop
.L800BE824:
    lui $a0, %hi(script_trace_line)
    addiu $a0, $a0, %lo(script_trace_line)
    lui $a1, %hi(D_800A0238)
    addiu $a1, $a1, %lo(D_800A0238)
.L800BE834:
    jal TextAppend
     nop
    lui $v0, %hi(available_characters)
    lhu $v0, %lo(available_characters)($v0)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L800BE86C
     nop
    lui $a0, %hi(script_trace_line)
    addiu $a0, $a0, %lo(script_trace_line)
    lui $a1, %hi(D_800A02E0)
    addiu $a1, $a1, %lo(D_800A02E0)
    j .L800BE87C
     nop
.L800BE86C:
    lui $a0, %hi(script_trace_line)
    addiu $a0, $a0, %lo(script_trace_line)
    lui $a1, %hi(D_800A0238)
    addiu $a1, $a1, %lo(D_800A0238)
.L800BE87C:
    jal TextAppend
     nop
    lui $v0, %hi(available_characters)
    lhu $v0, %lo(available_characters)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800BE8B4
     nop
    lui $a0, %hi(script_trace_line)
    addiu $a0, $a0, %lo(script_trace_line)
    lui $a1, %hi(D_800A02E4)
    addiu $a1, $a1, %lo(D_800A02E4)
    j .L800BE8C4
     nop
.L800BE8B4:
    lui $a0, %hi(script_trace_line)
    addiu $a0, $a0, %lo(script_trace_line)
    lui $a1, %hi(D_800A0238)
    addiu $a1, $a1, %lo(D_800A0238)
.L800BE8C4:
    jal TextAppend
     nop
    lui $v0, %hi(available_characters)
    lhu $v0, %lo(available_characters)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L800BE8FC
     nop
    lui $a0, %hi(script_trace_line)
    addiu $a0, $a0, %lo(script_trace_line)
    lui $a1, %hi(D_800A02E8)
    addiu $a1, $a1, %lo(D_800A02E8)
    j .L800BE90C
     nop
.L800BE8FC:
    lui $a0, %hi(script_trace_line)
    addiu $a0, $a0, %lo(script_trace_line)
    lui $a1, %hi(D_800A0238)
    addiu $a1, $a1, %lo(D_800A0238)
.L800BE90C:
    jal TextAppend
     nop
    lui $v0, %hi(available_characters)
    lhu $v0, %lo(available_characters)($v0)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L800BE944
     nop
    lui $a0, %hi(script_trace_line)
    addiu $a0, $a0, %lo(script_trace_line)
    lui $a1, %hi(D_800A023C)
    addiu $a1, $a1, %lo(D_800A023C)
    j .L800BE954
     nop
.L800BE944:
    lui $a0, %hi(script_trace_line)
    addiu $a0, $a0, %lo(script_trace_line)
    lui $a1, %hi(D_800A0238)
    addiu $a1, $a1, %lo(D_800A0238)
.L800BE954:
    jal TextAppend
     nop
    lui $v0, %hi(available_characters)
    lhu $v0, %lo(available_characters)($v0)
    nop
    andi $v0, $v0, 0x100
    beq $v0, $zero, .L800BE98C
     nop
    lui $a0, %hi(script_trace_line)
    addiu $a0, $a0, %lo(script_trace_line)
    lui $a1, %hi(D_800A02EC)
    addiu $a1, $a1, %lo(D_800A02EC)
    j .L800BE99C
     nop
.L800BE98C:
    lui $a0, %hi(script_trace_line)
    addiu $a0, $a0, %lo(script_trace_line)
    lui $a1, %hi(D_800A0238)
    addiu $a1, $a1, %lo(D_800A0238)
.L800BE99C:
    jal TextAppend
     nop
    lui $v0, %hi(available_characters)
    lhu $v0, %lo(available_characters)($v0)
    nop
    andi $v0, $v0, 0x200
    beq $v0, $zero, .L800BE9D4
     nop
    lui $a0, %hi(script_trace_line)
    addiu $a0, $a0, %lo(script_trace_line)
    lui $a1, %hi(D_800A02F0)
    addiu $a1, $a1, %lo(D_800A02F0)
    j .L800BE9E4
     nop
.L800BE9D4:
    lui $a0, %hi(script_trace_line)
    addiu $a0, $a0, %lo(script_trace_line)
    lui $a1, %hi(D_800A0238)
    addiu $a1, $a1, %lo(D_800A0238)
.L800BE9E4:
    jal TextAppend
     nop
    lui $v0, %hi(available_characters)
    lhu $v0, %lo(available_characters)($v0)
    nop
    andi $v0, $v0, 0x400
    beq $v0, $zero, .L800BEA1C
     nop
    lui $a0, %hi(script_trace_line)
    addiu $a0, $a0, %lo(script_trace_line)
    lui $a1, %hi(D_800A02F4)
    addiu $a1, $a1, %lo(D_800A02F4)
    j .L800BEA2C
     nop
.L800BEA1C:
    lui $a0, %hi(script_trace_line)
    addiu $a0, $a0, %lo(script_trace_line)
    lui $a1, %hi(D_800A0238)
    addiu $a1, $a1, %lo(D_800A0238)
.L800BEA2C:
    jal TextAppend
     nop
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    lui $v1, %hi(script_monitor_forced)
    lbu $v1, %lo(script_monitor_forced)($v1)
    andi $v0, $v0, 0x1
    or $v1, $v1, $v0
    beq $v1, $zero, .L800BEA7C
     sll $s0, $s4, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    lui $a2, %hi(script_trace_line)
    addiu $a2, $a2, %lo(script_trace_line)
    jal DebugWindowSetLine
     ori $a1, $zero, 0x13
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x13
    jal DebugWindowLineColor
     addu $a2, $zero, $zero
.L800BEA7C:
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800BEAA4
     nop
    lui $a0, %hi(script_trace_line)
    addiu $a0, $a0, %lo(script_trace_line)
    jal ScriptTracePrint
     nop
.L800BEAA4:
    lw $ra, 0x30($sp)
    lw $s7, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop
