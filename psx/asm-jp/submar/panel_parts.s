# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine submar 800A6158 SetSubScoreDigits
# WHAT IT DOES: Works out the score and writes it into the result's packets.
# HOW: The hull the enemies lost, the player's own hull and the time left are added up, and 100 is taken off for
#      each torpedo that missed. The score is kept to 0-99999 and its leading zeros stay blank.
# Entry: the enemies, the player. Exit: the last five packets of message_score.
.section .text.SetSubScoreDigits, "ax", @progbits
.globl SetSubScoreDigits
SetSubScoreDigits:
    addu $a0, $zero, $zero
    lui $v0, %hi(enemy_subs)
    addiu $v0, $v0, %lo(enemy_subs)
    addiu $v1, $v0, 0x10
    addiu $a1, $v0, 0x580
.L800A616C:
    lw $v0, 0x24($v1)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800A618C
     nop
    lw $v0, 0x0($v1)
    nop
    addu $a0, $a0, $v0
.L800A618C:
    addiu $v1, $v1, 0x74
    sltu $v0, $v1, $a1
    bne $v0, $zero, .L800A616C
     nop
    lui $v0, %hi(enemy_hull_total)
    lw $v0, %lo(enemy_hull_total)($v0)
    lui $v1, %hi(D_800AE8E0)
    lw $v1, %lo(D_800AE8E0)($v1)
    subu $a0, $v0, $a0
    addu $a0, $a0, $v1
    lui $v0, %hi(sub_time_bonus)
    lw $v0, %lo(sub_time_bonus)($v0)
    lui $v1, %hi(torpedoes_missed)
    lw $v1, %lo(torpedoes_missed)($v1)
    addu $a0, $a0, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $a0, $a0, $v0
    bgez $a0, .L800A61EC
     lui $v0, 0x1
    addu $a0, $zero, $zero
.L800A61EC:
    ori $v0, $v0, 0x869F
    slt $v0, $v0, $a0
    beq $v0, $zero, .L800A6204
     lui $v0, 0x68DB
    lui $a0, 0x1
    ori $a0, $a0, 0x869F
.L800A6204:
    ori $v0, $v0, 0x8BAD
    mult $a0, $v0
    ori $a2, $zero, 0x1
    sra $v0, $a0, 31
    mfhi $a3
    sra $v1, $a3, 12
    subu $v1, $v1, $v0
    bne $v1, $zero, .L800A6230
     addu $a1, $v1, $zero
    j .L800A6234
     ori $a1, $zero, 0xC
.L800A6230:
    addu $a2, $zero, $zero
.L800A6234:
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $a0, $a0, $v0
    lui $v0, 0x1062
    ori $v0, $v0, 0x4DD3
    mult $a0, $v0
    sll $v0, $a1, 4
    lui $at, %hi(D_800AE54C)
    sb $v0, %lo(D_800AE54C)($at)
    sra $v0, $a0, 31
    mfhi $a3
    sra $v1, $a3, 6
    subu $v1, $v1, $v0
    bne $v1, $zero, .L800A6298
     addu $a1, $v1, $zero
    ori $v0, $zero, 0x1
    bne $a2, $v0, .L800A6298
     nop
    j .L800A629C
     ori $a1, $zero, 0xC
.L800A6298:
    addu $a2, $zero, $zero
.L800A629C:
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $a0, $a0, $v0
    lui $v0, 0x51EB
    ori $v0, $v0, 0x851F
    mult $a0, $v0
    sll $v0, $a1, 4
    lui $at, %hi(D_800AE560)
    sb $v0, %lo(D_800AE560)($at)
    sra $v0, $a0, 31
    mfhi $a3
    sra $v1, $a3, 5
    subu $v1, $v1, $v0
    bne $v1, $zero, .L800A62F8
     addu $a1, $v1, $zero
    ori $v0, $zero, 0x1
    bne $a2, $v0, .L800A62F8
     nop
    j .L800A62FC
     ori $a1, $zero, 0xC
.L800A62F8:
    addu $a2, $zero, $zero
.L800A62FC:
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $a0, $a0, $v0
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    mult $a0, $v0
    sll $v0, $a1, 4
    lui $at, %hi(D_800AE574)
    sb $v0, %lo(D_800AE574)($at)
    sra $v0, $a0, 31
    mfhi $a3
    sra $v1, $a3, 2
    subu $v1, $v1, $v0
    bne $v1, $zero, .L800A6354
     addu $a1, $v1, $zero
    ori $v0, $zero, 0x1
    bne $a2, $v0, .L800A6358
     sll $v0, $v1, 2
    ori $a1, $zero, 0xC
.L800A6354:
    sll $v0, $v1, 2
.L800A6358:
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $v1, $a0, $v0
    sll $v0, $a1, 4
    lui $at, %hi(D_800AE588)
    sb $v0, %lo(D_800AE588)($at)
    sll $v0, $v1, 4
    lui $at, %hi(D_800AE59C)
    sb $v0, %lo(D_800AE59C)($at)
    jr $ra
     nop

# @routine submar 800A6384 SetSubTargetDigits
# WHAT IT DOES: Writes the number of enemies sunk into the result's packets.
# HOW: Those that still sink count too.
# Entry: the counts. Exit: two packets of message_targets.
.section .text.SetSubTargetDigits, "ax", @progbits
.globl SetSubTargetDigits
SetSubTargetDigits:
    lui $a0, 0x6666
    lui $v1, %hi(enemy_subs_sunk)
    lw $v1, %lo(enemy_subs_sunk)($v1)
    lui $v0, %hi(enemy_subs_sinking)
    lw $v0, %lo(enemy_subs_sinking)($v0)
    ori $a0, $a0, 0x6667
    addu $v1, $v1, $v0
    mult $v1, $a0
    sra $v0, $v1, 31
    mfhi $a2
    sra $a0, $a2, 2
    subu $a1, $a0, $v0
    sll $a0, $a1, 4
    sll $v0, $a1, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 1
    subu $a1, $v1, $v0
    sll $v0, $a1, 4
    lui $at, %hi(D_800AE484)
    sb $a0, %lo(D_800AE484)($at)
    lui $at, %hi(D_800AE498)
    sb $v0, %lo(D_800AE498)($at)
    jr $ra
     nop

# @routine submar 800A63E4 SubQuitAnswerShow
# WHAT IT DOES: Shows which answer to the question whether to quit is chosen.
# HOW: The chosen word is bright, the other one dark.
# Entry: not 0 for yes. Exit: the colours of two packets of message_quit.
.section .text.SubQuitAnswerShow, "ax", @progbits
.globl SubQuitAnswerShow
SubQuitAnswerShow:
    lui $v1, 0x6480
    ori $v1, $v1, 0x8080
    lui $v0, 0x6420
    bne $a0, $zero, .L800A6408
     ori $v0, $v0, 0x2020
    lui $v1, 0x6420
    ori $v1, $v1, 0x2020
    lui $v0, 0x6480
    ori $v0, $v0, 0x8080
.L800A6408:
    lui $at, %hi(D_800AE3C8)
    sw $v1, %lo(D_800AE3C8)($at)
    lui $at, %hi(D_800AE3F0)
    sw $v0, %lo(D_800AE3F0)($at)
    jr $ra
     nop

# @routine submar 800A6420 SubPanelPartShow
# WHAT IT DOES: Shows a part of the panel, or takes it away.
# HOW: Each part has an entry of its own in the panel's order table. The entry is emptied first; to show the part its
#      chain of packets is put in.
# Entry: the part, 0-19; 1 to show it. Exit: the order table panel_order_table.
.section .text.SubPanelPartShow, "ax", @progbits
.globl SubPanelPartShow
SubPanelPartShow:
    sltiu $v0, $a0, 0x14
    beq $v0, $zero, .L800A64B8
     lui $t0, 0xFF
    ori $t0, $t0, 0xFFFF
    lui $v1, %hi(panel_order_table)
    addiu $v1, $v1, %lo(panel_order_table)
    sll $v0, $a0, 2
    addu $a3, $v0, $v1
    lui $t1, 0xFF00
    addiu $v1, $v1, 0x4
    addu $v0, $v0, $v1
    lw $a2, 0x0($a3)
    and $v0, $v0, $t0
    and $a2, $a2, $t1
    or $a2, $a2, $v0
    ori $v0, $zero, 0x1
    bne $a1, $v0, .L800A64B8
     sw $a2, 0x0($a3)
    sll $v0, $a0, 3
    lui $v1, %hi(panel_parts)
    addiu $v1, $v1, %lo(panel_parts)
    addu $v0, $v0, $v1
    lw $a1, 0x0($v0)
    lw $a0, 0x4($v0)
    beq $a1, $zero, .L800A64B8
     nop
    beq $a0, $zero, .L800A64B8
     and $v1, $a2, $t0
    lw $v0, 0x0($a0)
    nop
    and $v0, $v0, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lw $v0, 0x0($a3)
    and $v1, $a1, $t0
    and $v0, $v0, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
.L800A64B8:
    jr $ra
     nop

# @routine submar 800A64C0 SubMessageShow
# WHAT IT DOES: Shows one of the messages in the middle of the picture, or none.
# HOW: As for a part of the panel, but the entry is always the same one.
# Entry: the message; 0 for none. Exit: entry 16 of the order table panel_order_table.
.section .text.SubMessageShow, "ax", @progbits
.globl SubMessageShow
SubMessageShow:
    lui $a2, 0xFF
    ori $a2, $a2, 0xFFFF
    lui $t0, %hi(D_801BCF48)
    addiu $t0, $t0, %lo(D_801BCF48)
    lui $t1, 0xFF00
    addiu $v0, $t0, 0x4
    lw $a1, 0x0($t0)
    and $v0, $v0, $a2
    and $a1, $a1, $t1
    or $a1, $a1, $v0
    beq $a0, $zero, .L800A6540
     sw $a1, 0x0($t0)
    sll $v0, $a0, 3
    lui $v1, %hi(panel_messages)
    addiu $v1, $v1, %lo(panel_messages)
    addu $v0, $v0, $v1
    lw $a3, 0x0($v0)
    lw $a0, 0x4($v0)
    beq $a3, $zero, .L800A6540
     nop
    beq $a0, $zero, .L800A6540
     and $v1, $a1, $a2
    lw $v0, 0x0($a0)
    nop
    and $v0, $v0, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lw $v0, 0x0($t0)
    and $v1, $a3, $a2
    and $v0, $v0, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($t0)
.L800A6540:
    jr $ra
     nop

# @routine submar 800A6548 SubSecondMessageShow
# WHAT IT DOES: Shows a second message beside the first one, or none.
# HOW: As the routine before, with the entry that follows.
# Entry: the message; 0 for none. Exit: entry 17 of the order table panel_order_table.
.section .text.SubSecondMessageShow, "ax", @progbits
.globl SubSecondMessageShow
SubSecondMessageShow:
    lui $a2, 0xFF
    ori $a2, $a2, 0xFFFF
    lui $t0, %hi(D_801BCF4C)
    addiu $t0, $t0, %lo(D_801BCF4C)
    lui $t1, 0xFF00
    addiu $v0, $t0, 0x4
    lw $a1, 0x0($t0)
    and $v0, $v0, $a2
    and $a1, $a1, $t1
    or $a1, $a1, $v0
    beq $a0, $zero, .L800A65C8
     sw $a1, 0x0($t0)
    sll $v0, $a0, 3
    lui $v1, %hi(panel_messages)
    addiu $v1, $v1, %lo(panel_messages)
    addu $v0, $v0, $v1
    lw $a3, 0x0($v0)
    lw $a0, 0x4($v0)
    beq $a3, $zero, .L800A65C8
     nop
    beq $a0, $zero, .L800A65C8
     and $v1, $a1, $a2
    lw $v0, 0x0($a0)
    nop
    and $v0, $v0, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lw $v0, 0x0($t0)
    and $v1, $a3, $a2
    and $v0, $v0, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($t0)
.L800A65C8:
    jr $ra
     nop
