# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800DBFA8 WriteThrownGilText
# WHAT IT DOES: Writes a sum of gil as a text, for the action of throwing coins.
# HOW: The sum comes in tens of gil: five digits without noughts in front, then a nought. The kernel's word for gil
#      follows, in the Japanese release two signs written here. The first number that divides is the greatest.
# Entry: the sum. Exit: the text at thrown_gil_text.
.section .text.WriteThrownGilText, "ax", @progbits
.globl WriteThrownGilText
WriteThrownGilText:
    addu $a2, $zero, $zero
    ori $t0, $zero, 0x1
    ori $t2, $zero, 0x33
    lui $a3, %hi(gil_divisors)
    addiu $a3, $a3, %lo(gil_divisors)
    addiu $t1, $a3, 0xA
.L800DBFC0:
    lhu $v0, 0x0($a3)
    nop
    div $zero, $a0, $v0
    bne $v0, $zero, .L800DBFD8
     nop
    break 7
.L800DBFD8:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800DBFF0
     lui $at, 0x8000
    bne $a0, $at, .L800DBFF0
     nop
    break 6
.L800DBFF0:
    mflo $a1
    nop
    bne $a1, $zero, .L800DC028
     addu $v1, $a2, $zero
    andi $v0, $t0, 0xFF
    bne $v0, $zero, .L800DC048
     addu $v0, $a2, $zero
    andi $v0, $v0, 0xFF
    lui $at, %hi(thrown_gil_text)
    addiu $at, $at, %lo(thrown_gil_text)
    addu $at, $at, $v0
    sb $t2, 0x0($at)
    j .L800DC048
     addiu $a2, $a2, 0x1
.L800DC028:
    addu $t0, $zero, $zero
    addiu $a2, $a2, 0x1
    andi $v1, $v1, 0xFF
    addiu $v0, $a1, 0x33
    lui $at, %hi(thrown_gil_text)
    addiu $at, $at, %lo(thrown_gil_text)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
.L800DC048:
    lhu $v0, 0x0($a3)
    addiu $a3, $a3, 0x2
    div $zero, $a0, $v0
    bne $v0, $zero, .L800DC060
     nop
    break 7
.L800DC060:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800DC078
     lui $at, 0x8000
    bne $a0, $at, .L800DC078
     nop
    break 6
.L800DC078:
    mfhi $a0
    slt $v0, $a3, $t1
    bne $v0, $zero, .L800DBFC0
     addu $v0, $a2, $zero
    addiu $a0, $a2, 0x1
    addiu $a1, $a0, 0x1
    addiu $a2, $a0, 0x2
    andi $v0, $v0, 0xFF
    ori $v1, $zero, 0x33
    andi $a0, $a0, 0xFF
    lui $at, %hi(thrown_gil_text)
    addiu $at, $at, %lo(thrown_gil_text)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    ori $v0, $zero, 0xC
    andi $a1, $a1, 0xFF
    lui $at, %hi(thrown_gil_text)
    addiu $at, $at, %lo(thrown_gil_text)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    ori $v0, $zero, 0x8A
    andi $v1, $a2, 0xFF
    lui $at, %hi(thrown_gil_text)
    addiu $at, $at, %lo(thrown_gil_text)
    addu $at, $at, $a1
    sb $v0, 0x0($at)
    ori $v0, $zero, 0xFF
    lui $at, %hi(thrown_gil_text)
    addiu $at, $at, %lo(thrown_gil_text)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    jr $ra
     nop

# @routine battle 800DC0FC DrawBattleTextWindow
# WHAT IT DOES: Draws one of the three windows with a line of text: the name of an action, a help text or a message.
# HOW: The text is found first, for an action by its command and number. Its width is added up from the widths of the
#      letters, and it is written into the middle, letter by letter, 12 points each, from four parts of the font. The
#      pictures of the window's own list follow, then a cover when the text asks for it, and the ground in the colours
#      the player has chosen. What is hung in last is drawn first. In the Japanese release the name of an action has a
#      window of its own, elsewhere it uses that of the messages.
# Entry: the drawing list, the window, the command and the number for the name of an action, a value nobody reads.
# Exit: the packets.
.section .text.DrawBattleTextWindow, "ax", @progbits
.globl DrawBattleTextWindow
DrawBattleTextWindow:
    addiu $sp, $sp, -0x168
    sw $fp, 0x160($sp)
    addu $fp, $a0, $zero
    sh $a1, 0x118($sp)
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    sll $v0, $a1, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 3
    sw $ra, 0x164($sp)
    sw $s7, 0x15C($sp)
    sw $s6, 0x158($sp)
    sw $s5, 0x154($sp)
    sw $s4, 0x150($sp)
    sw $s3, 0x14C($sp)
    sw $s2, 0x148($sp)
    sw $s1, 0x144($sp)
    sw $s0, 0x140($sp)
    sb $zero, 0x130($sp)
    lui $at, %hi(battleWindows)
    addiu $at, $at, %lo(battleWindows)
    addu $at, $at, $v0
    lh $t0, 0x0($at)
    ori $s1, $zero, 0x7
    sw $t0, 0x120($sp)
    lui $at, %hi(D_800F23DE)
    addiu $at, $at, %lo(D_800F23DE)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    ori $v1, $zero, 0x17
    beq $a1, $v1, .L800DC260
     sw $v0, 0x128($sp)
    slti $v0, $a1, 0x18
    beq $v0, $zero, .L800DC1A0
     ori $v0, $zero, 0x16
    beq $a1, $v0, .L800DC1B4
     andi $a2, $a2, 0xFF
    j .L800DC270
     addu $a1, $s0, $zero
.L800DC1A0:
    ori $v0, $zero, 0x19
    beq $a1, $v0, .L800DC260
     addu $a1, $s0, $zero
    j .L800DC270
     nop
.L800DC1B4:
    sltiu $v0, $a2, 0x21
    beq $v0, $zero, .L800DC248
     sll $v0, $a2, 2
    lui $at, %hi(D_800A0E54)
    addiu $at, $at, %lo(D_800A0E54)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800DC1DC:
    addu $a0, $zero, $zero
    j .L800DC250
     andi $a1, $a3, 0xFFFF
.L800DC1E8:
    ori $a0, $zero, 0x6
    j .L800DC250
     andi $a1, $a3, 0xFFFF
.L800DC1F4:
    ori $a0, $zero, 0x4
    j .L800DC250
     andi $a1, $a3, 0xFFFF
.L800DC200:
    ori $a0, $zero, 0x3
    j .L800DC250
     andi $a1, $a3, 0xFFFF
.L800DC20C:
    ori $a0, $zero, 0x2
    j .L800DC250
     andi $a1, $a3, 0xFFFF
.L800DC218:
    ori $a0, $zero, 0x9
    j .L800DC250
     andi $a1, $a3, 0xFFFF
.L800DC224:
    jal WriteThrownGilText
     andi $a0, $a3, 0xFFFF
    lui $s0, %hi(thrown_gil_text)
    addiu $s0, $s0, %lo(thrown_gil_text)
    j .L800DC270
     addu $a1, $s0, $zero
.L800DC23C:
    ori $a0, $zero, 0x4
    j .L800DC250
     andi $a1, $a3, 0xFFFF
.L800DC248:
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
.L800DC250:
    jal GetKernelText
     ori $a2, $zero, 0x8
    j .L800DC268
     addu $s0, $v0, $zero
.L800DC260:
    lui $s0, %hi(window_text)
    lw $s0, %lo(window_text)($s0)
.L800DC268:
    nop
    addu $a1, $s0, $zero
.L800DC270:
    addu $s2, $zero, $zero
    addu $s7, $zero, $zero
    lui $a0, %hi(letter_widths)
    lw $a0, %lo(letter_widths)($a0)
.L800DC280:
    lbu $v1, 0x0($s0)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800DC348
     ori $v0, $zero, 0xFA
    bne $v1, $v0, .L800DC2B4
     ori $v0, $zero, 0xFB
    addiu $s0, $s0, 0x1
    lbu $v0, 0x0($s0)
    nop
    addu $v0, $v0, $a0
    lbu $v1, 0xE7($v0)
    j .L800DC320
     srl $v0, $v1, 5
.L800DC2B4:
    bne $v1, $v0, .L800DC2D8
     ori $v0, $zero, 0xFC
    addiu $s0, $s0, 0x1
    lbu $v0, 0x0($s0)
    nop
    addu $v0, $v0, $a0
    lbu $v1, 0x1B9($v0)
    j .L800DC320
     srl $v0, $v1, 5
.L800DC2D8:
    bne $v1, $v0, .L800DC2FC
     ori $v0, $zero, 0xF8
    addiu $s0, $s0, 0x1
    lbu $v0, 0x0($s0)
    nop
    addu $v0, $v0, $a0
    lbu $v1, 0x2A0($v0)
    j .L800DC320
     srl $v0, $v1, 5
.L800DC2FC:
    bne $v1, $v0, .L800DC314
     addu $v0, $a0, $v1
    ori $t1, $zero, 0x1
    sb $t1, 0x130($sp)
    j .L800DC32C
     addiu $s0, $s0, 0x1
.L800DC314:
    lbu $v1, 0x0($v0)
    nop
    srl $v0, $v1, 5
.L800DC320:
    addu $v0, $s2, $v0
    andi $v1, $v1, 0x1F
    addu $s2, $v0, $v1
.L800DC32C:
    addiu $v0, $s7, 0x1
    addu $s7, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L800DC280
     addiu $s0, $s0, 0x1
.L800DC348:
    addu $s0, $a1, $zero
    lhu $t0, 0x118($sp)
    addu $s7, $zero, $zero
    sll $v1, $t0, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800F23E0)
    addiu $at, $at, %lo(D_800F23E0)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addu $s6, $s1, $zero
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    srl $v0, $v0, 31
    addu $a0, $a0, $v0
    sra $a0, $a0, 1
    sll $v0, $s2, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    subu $s2, $a0, $v1
.L800DC3B0:
    lbu $v1, 0x0($s0)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800DC6D0
     ori $v0, $zero, 0xFA
    beq $v1, $v0, .L800DC3FC
     slti $v0, $v1, 0xFB
    beq $v0, $zero, .L800DC3E0
     ori $v0, $zero, 0xF8
    beq $v1, $v0, .L800DC598
     nop
    j .L800DC5A0
     nop
.L800DC3E0:
    ori $v0, $zero, 0xFB
    beq $v1, $v0, .L800DC488
     ori $v0, $zero, 0xFC
    beq $v1, $v0, .L800DC510
     ori $a0, $zero, 0x110
    j .L800DC5A0
     nop
.L800DC3FC:
    addiu $s0, $s0, 0x1
    lbu $a2, 0x0($s0)
    lui $t0, 0x8618
    ori $t0, $t0, 0x6187
    multu $a2, $t0
    ori $a0, $zero, 0x100
    addiu $a1, $s6, 0x1F0
    mfhi $v1
    subu $v0, $a2, $v1
    srl $v0, $v0, 1
    addu $v1, $v1, $v0
    srl $v1, $v1, 4
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    subu $a2, $a2, $v0
    andi $a2, $a2, 0xFF
    sll $v0, $a2, 1
    addu $v0, $v0, $a2
    sll $s5, $v0, 2
    andi $v1, $v1, 0xFF
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    jal GetClut
     addiu $s4, $v0, 0x84
    lbu $v1, 0x0($s0)
    lui $a0, %hi(letter_widths)
    lw $a0, %lo(letter_widths)($a0)
    nop
    addu $v1, $v1, $a0
    lbu $v1, 0xE7($v1)
    j .L800DC620
     addu $s3, $v0, $zero
.L800DC488:
    addiu $s0, $s0, 0x1
    lbu $a2, 0x0($s0)
    lui $t0, 0x8618
    ori $t0, $t0, 0x6187
    multu $a2, $t0
    ori $a0, $zero, 0x110
    addiu $a1, $s6, 0x1F0
    mfhi $v1
    subu $v0, $a2, $v1
    srl $v0, $v0, 1
    addu $v1, $v1, $v0
    srl $v1, $v1, 4
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    subu $a2, $a2, $v0
    andi $a2, $a2, 0xFF
    sll $v0, $a2, 1
    addu $v0, $v0, $a2
    sll $s5, $v0, 2
    andi $v1, $v1, 0xFF
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    jal GetClut
     sll $s4, $v0, 2
    lbu $v1, 0x0($s0)
    lui $a0, %hi(letter_widths)
    lw $a0, %lo(letter_widths)($a0)
    nop
    addu $v1, $v1, $a0
    lbu $v1, 0x1B9($v1)
    j .L800DC620
     addu $s3, $v0, $zero
.L800DC510:
    addiu $s0, $s0, 0x1
    lbu $a2, 0x0($s0)
    lui $t0, 0x8618
    ori $t0, $t0, 0x6187
    multu $a2, $t0
    addiu $a1, $s6, 0x1F0
    mfhi $v1
    subu $v0, $a2, $v1
    srl $v0, $v0, 1
    addu $v1, $v1, $v0
    srl $v1, $v1, 4
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    subu $a2, $a2, $v0
    andi $a2, $a2, 0xFF
    sll $v0, $a2, 1
    addu $v0, $v0, $a2
    sll $s5, $v0, 2
    andi $v1, $v1, 0xFF
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    jal GetClut
     addiu $s4, $v0, 0x84
    lbu $v1, 0x0($s0)
    lui $a0, %hi(letter_widths)
    lw $a0, %lo(letter_widths)($a0)
    nop
    addu $v1, $v1, $a0
    lbu $v1, 0x2A0($v1)
    j .L800DC620
     addu $s3, $v0, $zero
.L800DC598:
    j .L800DC6B4
     addiu $s0, $s0, 0x2
.L800DC5A0:
    lbu $a2, 0x0($s0)
    lui $t0, 0x8618
    ori $t0, $t0, 0x6187
    multu $a2, $t0
    ori $a0, $zero, 0x100
    addiu $a1, $s6, 0x1F0
    mfhi $v1
    subu $v0, $a2, $v1
    srl $v0, $v0, 1
    addu $v1, $v1, $v0
    srl $v1, $v1, 4
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    subu $a2, $a2, $v0
    andi $a2, $a2, 0xFF
    sll $v0, $a2, 1
    addu $v0, $v0, $a2
    sll $s5, $v0, 2
    andi $v1, $v1, 0xFF
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    jal GetClut
     sll $s4, $v0, 2
    lbu $a0, 0x0($s0)
    lui $v1, %hi(letter_widths)
    lw $v1, %lo(letter_widths)($v1)
    nop
    addu $v1, $v1, $a0
    lbu $v1, 0x0($v1)
    addu $s3, $v0, $zero
.L800DC620:
    srl $v0, $v1, 5
    addu $s2, $s2, $v0
    andi $v1, $v1, 0x1F
    andi $s1, $v1, 0xFF
    lui $a0, %hi(battle_packet_pointer)
    lw $a0, %lo(battle_packet_pointer)($a0)
    jal SetSprt
     addiu $s0, $s0, 0x1
    lui $a0, %hi(battle_packet_pointer)
    lw $a0, %lo(battle_packet_pointer)($a0)
    jal SetShadeTex
     ori $a1, $zero, 0x1
    addu $a0, $fp, $zero
    ori $t0, $zero, 0x6
    lw $t1, 0x120($sp)
    lui $v1, %hi(battle_packet_pointer)
    lw $v1, %lo(battle_packet_pointer)($v1)
    addu $v0, $s2, $t1
    sh $v0, 0x8($v1)
    sb $s5, 0xC($v1)
    lw $t1, 0x128($sp)
    lui $a1, %hi(battle_packet_pointer)
    lw $a1, %lo(battle_packet_pointer)($a1)
    addu $v0, $t0, $t1
    sh $v0, 0xA($v1)
    sb $s4, 0xD($a1)
    lui $a1, %hi(battle_packet_pointer)
    lw $a1, %lo(battle_packet_pointer)($a1)
    ori $v0, $zero, 0xC
    sh $v0, 0x10($a1)
    sh $v0, 0x12($a1)
    addiu $v0, $a1, 0x14
    sh $s3, 0xE($a1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal AddPrim
     addu $s2, $s2, $s1
.L800DC6B4:
    addiu $v0, $s7, 0x1
    addu $s7, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L800DC3B0
     nop
.L800DC6D0:
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0x3E
    lui $v1, %hi(window_letters_part)
    addiu $v1, $v1, %lo(window_letters_part)
    lui $a0, %hi(battle_packet_pointer)
    lw $a0, %lo(battle_packet_pointer)($a0)
    ori $v0, $zero, 0x100
    sh $zero, 0x0($v1)
    lui $at, %hi(D_800FAA82)
    sh $zero, %lo(D_800FAA82)($at)
    lui $at, %hi(D_800FAA84)
    sh $v0, %lo(D_800FAA84)($at)
    lui $at, %hi(D_800FAA86)
    sh $v0, %lo(D_800FAA86)($at)
    jal SetDrawMode
     sw $v1, 0x10($sp)
    lui $a1, %hi(battle_packet_pointer)
    lw $a1, %lo(battle_packet_pointer)($a1)
    nop
    addiu $v0, $a1, 0xC
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal AddPrim
     addu $a0, $fp, $zero
    lhu $t0, 0x118($sp)
    nop
    sll $v1, $t0, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800F2470)
    addiu $at, $at, %lo(D_800F2470)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    lui $a0, %hi(window_picture_reader)
    addiu $a0, $a0, %lo(window_picture_reader)
    addiu $v0, $v1, 0x2
    sw $v0, 0x0($a0)
    lh $v0, 0x0($v1)
    addu $s7, $zero, $zero
    blez $v0, .L800DCB48
     addu $s1, $v0, $zero
    addu $s0, $a0, $zero
.L800DC78C:
    lw $v0, 0x0($s0)
    nop
    addiu $v1, $v0, 0x1
    sw $v1, 0x0($s0)
    lbu $v1, 0x0($v0)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800DC8BC
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800DC7C4
     nop
    beq $v1, $zero, .L800DC7D8
     nop
    j .L800DCAC4
     addu $a1, $zero, $zero
.L800DC7C4:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800DC9A0
     nop
    j .L800DCAC4
     addu $a1, $zero, $zero
.L800DC7D8:
    lui $a0, %hi(battle_packet_pointer)
    lw $a0, %lo(battle_packet_pointer)($a0)
    jal SetSprt8
     nop
    lui $a0, %hi(battle_packet_pointer)
    lw $a0, %lo(battle_packet_pointer)($a0)
    jal SetShadeTex
     ori $a1, $zero, 0x1
    lw $v1, 0x0($s0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($s0)
    lbu $a1, 0x0($v1)
    ori $a0, $zero, 0x100
    jal GetClut
     addiu $a1, $a1, 0x1E0
    lui $a0, %hi(battle_packet_pointer)
    lw $a0, %lo(battle_packet_pointer)($a0)
    nop
    sh $v0, 0xE($a0)
    lw $v1, 0x0($s0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($s0)
    lbu $v0, 0x0($v1)
    nop
    sb $v0, 0xC($a0)
    lw $a0, 0x0($s0)
    lui $v1, %hi(battle_packet_pointer)
    lw $v1, %lo(battle_packet_pointer)($v1)
    addiu $v0, $a0, 0x1
    sw $v0, 0x0($s0)
    lbu $v0, 0x0($a0)
    nop
    sb $v0, 0xD($v1)
    lw $v1, 0x0($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0x0($s0)
    lhu $v0, 0x0($v1)
    lw $t1, 0x120($sp)
    lui $a1, %hi(battle_packet_pointer)
    lw $a1, %lo(battle_packet_pointer)($a1)
    addu $v0, $v0, $t1
    sh $v0, 0x8($a1)
    lw $v1, 0x0($s0)
    addu $a0, $fp, $zero
    addiu $v0, $v1, 0x2
    sw $v0, 0x0($s0)
    lhu $v1, 0x0($v1)
    lw $t0, 0x128($sp)
    addiu $v0, $a1, 0x10
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    addu $v1, $v1, $t0
    j .L800DCAB8
     sh $v1, 0xA($a1)
.L800DC8BC:
    lui $a0, %hi(battle_packet_pointer)
    lw $a0, %lo(battle_packet_pointer)($a0)
    jal SetSprt16
     nop
    lui $a0, %hi(battle_packet_pointer)
    lw $a0, %lo(battle_packet_pointer)($a0)
    jal SetShadeTex
     ori $a1, $zero, 0x1
    lw $v1, 0x0($s0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($s0)
    lbu $a1, 0x0($v1)
    ori $a0, $zero, 0x100
    jal GetClut
     addiu $a1, $a1, 0x1E0
    lui $a0, %hi(battle_packet_pointer)
    lw $a0, %lo(battle_packet_pointer)($a0)
    nop
    sh $v0, 0xE($a0)
    lw $v1, 0x0($s0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($s0)
    lbu $v0, 0x0($v1)
    nop
    sb $v0, 0xC($a0)
    lw $a0, 0x0($s0)
    lui $v1, %hi(battle_packet_pointer)
    lw $v1, %lo(battle_packet_pointer)($v1)
    addiu $v0, $a0, 0x1
    sw $v0, 0x0($s0)
    lbu $v0, 0x0($a0)
    nop
    sb $v0, 0xD($v1)
    lw $v1, 0x0($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0x0($s0)
    lhu $v0, 0x0($v1)
    lw $t1, 0x120($sp)
    lui $a1, %hi(battle_packet_pointer)
    lw $a1, %lo(battle_packet_pointer)($a1)
    addu $v0, $v0, $t1
    sh $v0, 0x8($a1)
    lw $v1, 0x0($s0)
    addu $a0, $fp, $zero
    addiu $v0, $v1, 0x2
    sw $v0, 0x0($s0)
    lhu $v1, 0x0($v1)
    lw $t0, 0x128($sp)
    addiu $v0, $a1, 0x10
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    addu $v1, $v1, $t0
    j .L800DCAB8
     sh $v1, 0xA($a1)
.L800DC9A0:
    lui $a0, %hi(battle_packet_pointer)
    lw $a0, %lo(battle_packet_pointer)($a0)
    jal SetSprt
     nop
    lui $a0, %hi(battle_packet_pointer)
    lw $a0, %lo(battle_packet_pointer)($a0)
    jal SetShadeTex
     ori $a1, $zero, 0x1
    lw $v1, 0x0($s0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($s0)
    lbu $a1, 0x0($v1)
    ori $a0, $zero, 0x100
    jal GetClut
     addiu $a1, $a1, 0x1E0
    lui $a0, %hi(battle_packet_pointer)
    lw $a0, %lo(battle_packet_pointer)($a0)
    nop
    sh $v0, 0xE($a0)
    lw $v1, 0x0($s0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($s0)
    lbu $v0, 0x0($v1)
    nop
    sb $v0, 0xC($a0)
    lw $a0, 0x0($s0)
    lui $v1, %hi(battle_packet_pointer)
    lw $v1, %lo(battle_packet_pointer)($v1)
    addiu $v0, $a0, 0x1
    sw $v0, 0x0($s0)
    lbu $v0, 0x0($a0)
    nop
    sb $v0, 0xD($v1)
    lw $v1, 0x0($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0x0($s0)
    lhu $v0, 0x0($v1)
    lw $t1, 0x120($sp)
    lui $a1, %hi(battle_packet_pointer)
    lw $a1, %lo(battle_packet_pointer)($a1)
    addu $v0, $v0, $t1
    sh $v0, 0x8($a1)
    lw $v1, 0x0($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0x0($s0)
    lhu $v0, 0x0($v1)
    lw $t0, 0x128($sp)
    nop
    addu $v0, $v0, $t0
    sh $v0, 0xA($a1)
    lw $v1, 0x0($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0x0($s0)
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x10($a1)
    lw $v1, 0x0($s0)
    addu $a0, $fp, $zero
    addiu $v0, $v1, 0x2
    sw $v0, 0x0($s0)
    lhu $v1, 0x0($v1)
    addiu $v0, $a1, 0x14
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    sh $v1, 0x12($a1)
.L800DCAB8:
    jal AddPrim
     nop
    addu $a1, $zero, $zero
.L800DCAC4:
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0x3F
    lui $v1, %hi(window_frames_part)
    addiu $v1, $v1, %lo(window_frames_part)
    lui $a0, %hi(battle_packet_pointer)
    lw $a0, %lo(battle_packet_pointer)($a0)
    ori $v0, $zero, 0x100
    sh $zero, 0x0($v1)
    lui $at, %hi(D_800FAA7A)
    sh $zero, %lo(D_800FAA7A)($at)
    lui $at, %hi(D_800FAA7C)
    sh $v0, %lo(D_800FAA7C)($at)
    lui $at, %hi(D_800FAA7E)
    sh $v0, %lo(D_800FAA7E)($at)
    jal SetDrawMode
     sw $v1, 0x10($sp)
    lui $a1, %hi(battle_packet_pointer)
    lw $a1, %lo(battle_packet_pointer)($a1)
    nop
    addiu $v0, $a1, 0xC
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal AddPrim
     addu $a0, $fp, $zero
    addiu $v1, $s7, 0x1
    addu $s7, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $s1, 16
    sra $v0, $v0, 16
    slt $v1, $v1, $v0
    bne $v1, $zero, .L800DC78C
     nop
.L800DCB48:
    lhu $t1, 0x118($sp)
    nop
    sll $v1, $t1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $s0, $v0, 3
    lui $at, %hi(D_800F23E0)
    addiu $at, $at, %lo(D_800F23E0)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    lui $at, %hi(D_800F23E2)
    addiu $at, $at, %lo(D_800F23E2)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    addiu $s1, $v0, -0x5
    lbu $v0, 0x130($sp)
    nop
    beq $v0, $zero, .L800DCCC0
     addiu $s2, $v1, -0x6
    lui $a0, %hi(battle_packet_pointer)
    lw $a0, %lo(battle_packet_pointer)($a0)
    jal SetTile
     nop
    lui $a0, %hi(battle_packet_pointer)
    lw $a0, %lo(battle_packet_pointer)($a0)
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    lw $t0, 0x120($sp)
    lui $a0, %hi(battle_packet_pointer)
    lw $a0, %lo(battle_packet_pointer)($a0)
    addiu $v0, $t0, 0x3
    sh $v0, 0x8($a0)
    lw $t1, 0x128($sp)
    nop
    addiu $v0, $t1, 0x3
    sh $v0, 0xA($a0)
    lui $at, %hi(D_800F23E0)
    addiu $at, $at, %lo(D_800F23E0)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x6
    sh $v0, 0xC($a0)
    lui $at, %hi(D_800F23E2)
    addiu $at, $at, %lo(D_800F23E2)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    ori $v0, $zero, 0x70
    sb $v0, 0x4($a0)
    lui $v0, %hi(battle_packet_pointer)
    lw $v0, %lo(battle_packet_pointer)($v0)
    addiu $v1, $v1, -0x6
    sh $v1, 0xE($a0)
    sb $zero, 0x5($v0)
    lui $v0, %hi(battle_packet_pointer)
    lw $v0, %lo(battle_packet_pointer)($v0)
    nop
    sb $zero, 0x6($v0)
    lui $a1, %hi(battle_packet_pointer)
    lw $a1, %lo(battle_packet_pointer)($a1)
    nop
    addiu $v0, $a1, 0x10
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal AddPrim
     addu $a0, $fp, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0x3F
    lui $v1, %hi(window_frames_part)
    addiu $v1, $v1, %lo(window_frames_part)
    lui $a0, %hi(battle_packet_pointer)
    lw $a0, %lo(battle_packet_pointer)($a0)
    ori $v0, $zero, 0x100
    sh $zero, 0x0($v1)
    lui $at, %hi(D_800FAA7A)
    sh $zero, %lo(D_800FAA7A)($at)
    lui $at, %hi(D_800FAA7C)
    sh $v0, %lo(D_800FAA7C)($at)
    lui $at, %hi(D_800FAA7E)
    sh $v0, %lo(D_800FAA7E)($at)
    jal SetDrawMode
     sw $v1, 0x10($sp)
    lui $a1, %hi(battle_packet_pointer)
    lw $a1, %lo(battle_packet_pointer)($a1)
    nop
    addiu $v0, $a1, 0xC
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal AddPrim
     addu $a0, $fp, $zero
.L800DCCC0:
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0x3F
    lui $s0, %hi(window_frames_part)
    addiu $s0, $s0, %lo(window_frames_part)
    lui $a0, %hi(battle_packet_pointer)
    lw $a0, %lo(battle_packet_pointer)($a0)
    ori $v0, $zero, 0x100
    sh $zero, 0x0($s0)
    lui $at, %hi(D_800FAA7A)
    sh $zero, %lo(D_800FAA7A)($at)
    lui $at, %hi(D_800FAA7C)
    sh $v0, %lo(D_800FAA7C)($at)
    lui $at, %hi(D_800FAA7E)
    sh $v0, %lo(D_800FAA7E)($at)
    jal SetDrawMode
     sw $s0, 0x10($sp)
    lui $a1, %hi(battle_packet_pointer)
    lw $a1, %lo(battle_packet_pointer)($a1)
    nop
    addiu $v0, $a1, 0xC
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal AddPrim
     addu $a0, $fp, $zero
    lui $a0, %hi(battle_packet_pointer)
    lw $a0, %lo(battle_packet_pointer)($a0)
    jal SetPolyG4
     nop
    lui $a0, %hi(battle_packet_pointer)
    lw $a0, %lo(battle_packet_pointer)($a0)
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    lw $t0, 0x120($sp)
    lui $v1, %hi(battle_packet_pointer)
    lw $v1, %lo(battle_packet_pointer)($v1)
    addiu $a1, $t0, 0x3
    sh $a1, 0x8($v1)
    lw $t1, 0x128($sp)
    nop
    addiu $v0, $t1, 0x3
    sh $v0, 0xA($v1)
    addu $a0, $s1, $t0
    addiu $a0, $a0, 0x3
    sh $a0, 0x10($v1)
    sh $v0, 0x12($v1)
    sh $a1, 0x18($v1)
    addu $v0, $s2, $t1
    addiu $v0, $v0, 0x3
    sh $v0, 0x1A($v1)
    sh $a0, 0x20($v1)
    sh $v0, 0x22($v1)
    lui $v0, %hi(window_colours)
    lbu $v0, %lo(window_colours)($v0)
    nop
    sb $v0, 0x4($v1)
    lui $v1, %hi(battle_packet_pointer)
    lw $v1, %lo(battle_packet_pointer)($v1)
    lui $v0, %hi(chosenWindowGreen)
    lbu $v0, %lo(chosenWindowGreen)($v0)
    nop
    sb $v0, 0x5($v1)
    lui $v1, %hi(battle_packet_pointer)
    lw $v1, %lo(battle_packet_pointer)($v1)
    lui $v0, %hi(chosenWindowBlue)
    lbu $v0, %lo(chosenWindowBlue)($v0)
    nop
    sb $v0, 0x6($v1)
    lui $v1, %hi(battle_packet_pointer)
    lw $v1, %lo(battle_packet_pointer)($v1)
    lui $v0, %hi(D_80049043)
    lbu $v0, %lo(D_80049043)($v0)
    nop
    sb $v0, 0xC($v1)
    lui $v1, %hi(battle_packet_pointer)
    lw $v1, %lo(battle_packet_pointer)($v1)
    lui $v0, %hi(D_80049044)
    lbu $v0, %lo(D_80049044)($v0)
    nop
    sb $v0, 0xD($v1)
    lui $v1, %hi(battle_packet_pointer)
    lw $v1, %lo(battle_packet_pointer)($v1)
    lui $v0, %hi(D_80049045)
    lbu $v0, %lo(D_80049045)($v0)
    nop
    sb $v0, 0xE($v1)
    lui $v1, %hi(battle_packet_pointer)
    lw $v1, %lo(battle_packet_pointer)($v1)
    lui $v0, %hi(D_80049046)
    lbu $v0, %lo(D_80049046)($v0)
    nop
    sb $v0, 0x14($v1)
    lui $v1, %hi(battle_packet_pointer)
    lw $v1, %lo(battle_packet_pointer)($v1)
    lui $v0, %hi(D_80049047)
    lbu $v0, %lo(D_80049047)($v0)
    nop
    sb $v0, 0x15($v1)
    lui $v1, %hi(battle_packet_pointer)
    lw $v1, %lo(battle_packet_pointer)($v1)
    lui $v0, %hi(D_80049048)
    lbu $v0, %lo(D_80049048)($v0)
    nop
    sb $v0, 0x16($v1)
    lui $v1, %hi(battle_packet_pointer)
    lw $v1, %lo(battle_packet_pointer)($v1)
    lui $v0, %hi(D_80049049)
    lbu $v0, %lo(D_80049049)($v0)
    nop
    sb $v0, 0x1C($v1)
    lui $v1, %hi(battle_packet_pointer)
    lw $v1, %lo(battle_packet_pointer)($v1)
    lui $v0, %hi(D_8004904A)
    lbu $v0, %lo(D_8004904A)($v0)
    nop
    sb $v0, 0x1D($v1)
    lui $v1, %hi(battle_packet_pointer)
    lw $v1, %lo(battle_packet_pointer)($v1)
    lui $v0, %hi(D_8004904B)
    lbu $v0, %lo(D_8004904B)($v0)
    nop
    sb $v0, 0x1E($v1)
    lui $a1, %hi(battle_packet_pointer)
    lw $a1, %lo(battle_packet_pointer)($a1)
    nop
    addiu $v0, $a1, 0x24
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal AddPrim
     addu $a0, $fp, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0x1F
    ori $v0, $zero, 0x60
    sh $v0, -0x8($s0)
    ori $v0, $zero, 0xE0
    lui $at, %hi(D_800FAA72)
    sh $v0, %lo(D_800FAA72)($at)
    ori $v0, $zero, 0x20
    lui $a0, %hi(battle_packet_pointer)
    lw $a0, %lo(battle_packet_pointer)($a0)
    addiu $s0, $s0, -0x8
    lui $at, %hi(D_800FAA74)
    sh $v0, %lo(D_800FAA74)($at)
    lui $at, %hi(D_800FAA76)
    sh $v0, %lo(D_800FAA76)($at)
    jal SetDrawMode
     sw $s0, 0x10($sp)
    lui $a1, %hi(battle_packet_pointer)
    lw $a1, %lo(battle_packet_pointer)($a1)
    nop
    addiu $v0, $a1, 0xC
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal AddPrim
     addu $a0, $fp, $zero
    lw $ra, 0x164($sp)
    lw $fp, 0x160($sp)
    lw $s7, 0x15C($sp)
    lw $s6, 0x158($sp)
    lw $s5, 0x154($sp)
    lw $s4, 0x150($sp)
    lw $s3, 0x14C($sp)
    lw $s2, 0x148($sp)
    lw $s1, 0x144($sp)
    lw $s0, 0x140($sp)
    addiu $sp, $sp, 0x168
    jr $ra
     nop

# @table battle 800A0E54 D_800A0E54
.section .rodata.D_800A0E54, "a", @progbits
.globl D_800A0E54
D_800A0E54:
    .word .L800DC1DC
    .word .L800DC248
    .word .L800DC1DC
    .word .L800DC1E8
    .word .L800DC1F4
    .word .L800DC248
    .word .L800DC248
    .word .L800DC224
    .word .L800DC23C
    .word .L800DC248
    .word .L800DC248
    .word .L800DC248
    .word .L800DC248
    .word .L800DC20C
    .word .L800DC248
    .word .L800DC248
    .word .L800DC248
    .word .L800DC248
    .word .L800DC248
    .word .L800DC248
    .word .L800DC200
    .word .L800DC248
    .word .L800DC248
    .word .L800DC248
    .word .L800DC248
    .word .L800DC248
    .word .L800DC248
    .word .L800DC248
    .word .L800DC248
    .word .L800DC248
    .word .L800DC248
    .word .L800DC248
    .word .L800DC218

# @routine battle 800DCF64 AnnounceLimitReady
# WHAT IT DOES: Nothing. It is called when a member's limit is ready.
# HOW: Empty.
# Entry: the member. Exit: nothing.
.section .text.AnnounceLimitReady, "ax", @progbits
.globl AnnounceLimitReady
AnnounceLimitReady:
    jr $ra
     nop

# @routine battle 800DCF6C ShowBattleActionName
# WHAT IT DOES: Asks for the name of an action in the window at the top.
# HOW: Keeps the command and the number. The window is drawn for one picture only.
# Entry: the command, the number of what it uses. Exit: action_name_wanted, action_name_command and action_name_number.
.section .text.ShowBattleActionName, "ax", @progbits
.globl ShowBattleActionName
ShowBattleActionName:
    ori $v0, $zero, 0x1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    lui $at, %hi(action_name_wanted)
    sw $v0, %lo(action_name_wanted)($at)
    lui $at, %hi(action_name_command)
    sw $a0, %lo(action_name_command)($at)
    lui $at, %hi(action_name_number)
    sw $a1, %lo(action_name_number)($at)
    jr $ra
     nop

# @routine battle 800DCFA0 ShowBattleMessage
# WHAT IT DOES: Shows a battle message in the window at the top, or takes it away.
# HOW: It stays until the next call.
# Entry: the number of the message, -1 for none. Exit: battle_message_shown and battle_message_number.
.section .text.ShowBattleMessage, "ax", @progbits
.globl ShowBattleMessage
ShowBattleMessage:
    addu $v1, $a0, $zero
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    addiu $v0, $zero, -0x1
    bne $a0, $v0, .L800DCFC8
     ori $v0, $zero, 0x1
    lui $at, %hi(battle_message_shown)
    sb $zero, %lo(battle_message_shown)($at)
    j .L800DCFD8
     nop
.L800DCFC8:
    lui $at, %hi(battle_message_shown)
    sb $v0, %lo(battle_message_shown)($at)
    lui $at, %hi(battle_message_number)
    sh $v1, %lo(battle_message_number)($at)
.L800DCFD8:
    jr $ra
     nop
