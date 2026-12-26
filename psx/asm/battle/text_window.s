# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800DBF8C WriteThrownGilText
# WHAT IT DOES: Writes a sum of gil as a text, for the action of throwing coins.
# HOW: The sum comes in tens of gil: five digits without noughts in front, then a nought. The kernel's word for gil
#      follows, in the Japanese release two signs written here. The first number that divides is the greatest.
# Entry: the sum. Exit: the text at thrown_gil_text.
.section .text.WriteThrownGilText, "ax", @progbits
.globl WriteThrownGilText
WriteThrownGilText:
    addu $a1, $zero, $zero
    ori $t0, $zero, 0x1
    ori $t2, $zero, 0x10
    lui $a3, %hi(gil_divisors)
    addiu $a3, $a3, %lo(gil_divisors)
    addiu $t1, $a3, 0xA
.L800DBFA4:
    lhu $v0, 0x0($a3)
    nop
    div $zero, $a0, $v0
    bne $v0, $zero, .L800DBFBC
     nop
    break 7
.L800DBFBC:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800DBFD4
     lui $at, 0x8000
    bne $a0, $at, .L800DBFD4
     nop
    break 6
.L800DBFD4:
    mflo $a2
    nop
    bne $a2, $zero, .L800DC00C
     addu $v1, $a1, $zero
    andi $v0, $t0, 0xFF
    bne $v0, $zero, .L800DC02C
     addu $v0, $a1, $zero
    andi $v0, $v0, 0xFF
    lui $at, %hi(thrown_gil_text)
    addiu $at, $at, %lo(thrown_gil_text)
    addu $at, $at, $v0
    sb $t2, 0x0($at)
    j .L800DC02C
     addiu $a1, $a1, 0x1
.L800DC00C:
    addu $t0, $zero, $zero
    addiu $a1, $a1, 0x1
    andi $v1, $v1, 0xFF
    addiu $v0, $a2, 0x10
    lui $at, %hi(thrown_gil_text)
    addiu $at, $at, %lo(thrown_gil_text)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
.L800DC02C:
    lhu $v0, 0x0($a3)
    addiu $a3, $a3, 0x2
    div $zero, $a0, $v0
    bne $v0, $zero, .L800DC044
     nop
    break 7
.L800DC044:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800DC05C
     lui $at, 0x8000
    bne $a0, $at, .L800DC05C
     nop
    break 6
.L800DC05C:
    mfhi $a0
    slt $v0, $a3, $t1
    bne $v0, $zero, .L800DBFA4
     addu $v0, $a1, $zero
    addiu $a1, $a1, 0x1
    andi $v0, $v0, 0xFF
    ori $v1, $zero, 0x10
    lui $at, %hi(thrown_gil_text)
    addiu $at, $at, %lo(thrown_gil_text)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    addu $a0, $zero, $zero
.L800DC08C:
    addu $v0, $a1, $zero
    lui $at, %hi(gil_word)
    addiu $at, $at, %lo(gil_word)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    addiu $a0, $a0, 0x1
    andi $v0, $v0, 0xFF
    lui $at, %hi(thrown_gil_text)
    addiu $at, $at, %lo(thrown_gil_text)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    slti $v0, $a0, 0x5
    bne $v0, $zero, .L800DC08C
     addiu $a1, $a1, 0x1
    jr $ra
     nop

# @routine battle 800DC0CC DrawBattleTextWindow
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
    sh $a1, 0x118($sp)
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    sll $v0, $a1, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 3
    sw $ra, 0x164($sp)
    sw $fp, 0x160($sp)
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
    addu $fp, $a0, $zero
    sw $t0, 0x120($sp)
    lui $at, %hi(D_800F1E56)
    addiu $at, $at, %lo(D_800F1E56)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    sw $v0, 0x128($sp)
    ori $v0, $zero, 0x17
    beq $a1, $v0, .L800DC254
     ori $s1, $zero, 0x7
    slti $v0, $a1, 0x18
    beq $v0, $zero, .L800DC174
     ori $v0, $zero, 0x16
    beq $a1, $v0, .L800DC188
     ori $t1, $zero, 0x19
    j .L800DC264
     addu $a1, $s0, $zero
.L800DC174:
    ori $v0, $zero, 0x19
    beq $a1, $v0, .L800DC254
     addu $a1, $s0, $zero
    j .L800DC264
     nop
.L800DC188:
    lui $t0, %hi(D_800F2D2C)
    lh $t0, %lo(D_800F2D2C)($t0)
    andi $a2, $a2, 0xFF
    sh $t1, 0x118($sp)
    lui $t1, %hi(D_800F2D2E)
    lh $t1, %lo(D_800F2D2E)($t1)
    sltiu $v0, $a2, 0x21
    sw $t0, 0x120($sp)
    beq $v0, $zero, .L800DC23C
     sw $t1, 0x128($sp)
    sll $v0, $a2, 2
    lui $at, %hi(D_800A0E54)
    addiu $at, $at, %lo(D_800A0E54)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800DC1D0:
    addu $a0, $zero, $zero
    j .L800DC244
     andi $a1, $a3, 0xFFFF
.L800DC1DC:
    ori $a0, $zero, 0x6
    j .L800DC244
     andi $a1, $a3, 0xFFFF
.L800DC1E8:
    ori $a0, $zero, 0x4
    j .L800DC244
     andi $a1, $a3, 0xFFFF
.L800DC1F4:
    ori $a0, $zero, 0x3
    j .L800DC244
     andi $a1, $a3, 0xFFFF
.L800DC200:
    ori $a0, $zero, 0x2
    j .L800DC244
     andi $a1, $a3, 0xFFFF
.L800DC20C:
    ori $a0, $zero, 0x9
    j .L800DC244
     andi $a1, $a3, 0xFFFF
.L800DC218:
    jal WriteThrownGilText
     andi $a0, $a3, 0xFFFF
    lui $s0, %hi(thrown_gil_text)
    addiu $s0, $s0, %lo(thrown_gil_text)
    j .L800DC264
     addu $a1, $s0, $zero
.L800DC230:
    ori $a0, $zero, 0x4
    j .L800DC244
     andi $a1, $a3, 0xFFFF
.L800DC23C:
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
.L800DC244:
    jal GetKernelText
     ori $a2, $zero, 0x8
    j .L800DC25C
     addu $s0, $v0, $zero
.L800DC254:
    lui $s0, %hi(window_text)
    lw $s0, %lo(window_text)($s0)
.L800DC25C:
    nop
    addu $a1, $s0, $zero
.L800DC264:
    addu $s2, $zero, $zero
    addu $s7, $zero, $zero
    lui $a0, %hi(letter_widths)
    lw $a0, %lo(letter_widths)($a0)
.L800DC274:
    lbu $v1, 0x0($s0)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800DC33C
     ori $v0, $zero, 0xFA
    bne $v1, $v0, .L800DC2A8
     ori $v0, $zero, 0xFB
    addiu $s0, $s0, 0x1
    lbu $v0, 0x0($s0)
    nop
    addu $v0, $v0, $a0
    lbu $v1, 0xE7($v0)
    j .L800DC314
     srl $v0, $v1, 5
.L800DC2A8:
    bne $v1, $v0, .L800DC2CC
     ori $v0, $zero, 0xFC
    addiu $s0, $s0, 0x1
    lbu $v0, 0x0($s0)
    nop
    addu $v0, $v0, $a0
    lbu $v1, 0x1B9($v0)
    j .L800DC314
     srl $v0, $v1, 5
.L800DC2CC:
    bne $v1, $v0, .L800DC2F0
     ori $v0, $zero, 0xF8
    addiu $s0, $s0, 0x1
    lbu $v0, 0x0($s0)
    nop
    addu $v0, $v0, $a0
    lbu $v1, 0x2A0($v0)
    j .L800DC314
     srl $v0, $v1, 5
.L800DC2F0:
    bne $v1, $v0, .L800DC308
     addu $v0, $a0, $v1
    ori $t0, $zero, 0x1
    sb $t0, 0x130($sp)
    j .L800DC320
     addiu $s0, $s0, 0x1
.L800DC308:
    lbu $v1, 0x0($v0)
    nop
    srl $v0, $v1, 5
.L800DC314:
    addu $v0, $s2, $v0
    andi $v1, $v1, 0x1F
    addu $s2, $v0, $v1
.L800DC320:
    addiu $v0, $s7, 0x1
    addu $s7, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L800DC274
     addiu $s0, $s0, 0x1
.L800DC33C:
    addu $s0, $a1, $zero
    lhu $t1, 0x118($sp)
    addu $s7, $zero, $zero
    sll $v1, $t1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800F1E58)
    addiu $at, $at, %lo(D_800F1E58)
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
.L800DC3A4:
    lbu $v1, 0x0($s0)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800DC6C4
     ori $v0, $zero, 0xFA
    beq $v1, $v0, .L800DC3F0
     slti $v0, $v1, 0xFB
    beq $v0, $zero, .L800DC3D4
     ori $v0, $zero, 0xF8
    beq $v1, $v0, .L800DC58C
     nop
    j .L800DC594
     nop
.L800DC3D4:
    ori $v0, $zero, 0xFB
    beq $v1, $v0, .L800DC47C
     ori $v0, $zero, 0xFC
    beq $v1, $v0, .L800DC504
     ori $a0, $zero, 0x110
    j .L800DC594
     nop
.L800DC3F0:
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
    j .L800DC614
     addu $s3, $v0, $zero
.L800DC47C:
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
    j .L800DC614
     addu $s3, $v0, $zero
.L800DC504:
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
    j .L800DC614
     addu $s3, $v0, $zero
.L800DC58C:
    j .L800DC6A8
     addiu $s0, $s0, 0x2
.L800DC594:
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
.L800DC614:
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
.L800DC6A8:
    addiu $v0, $s7, 0x1
    addu $s7, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L800DC3A4
     nop
.L800DC6C4:
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0x3E
    lui $v1, %hi(window_letters_part)
    addiu $v1, $v1, %lo(window_letters_part)
    lui $a0, %hi(battle_packet_pointer)
    lw $a0, %lo(battle_packet_pointer)($a0)
    ori $v0, $zero, 0x100
    sh $zero, 0x0($v1)
    lui $at, %hi(D_800FA686)
    sh $zero, %lo(D_800FA686)($at)
    lui $at, %hi(D_800FA688)
    sh $v0, %lo(D_800FA688)($at)
    lui $at, %hi(D_800FA68A)
    sh $v0, %lo(D_800FA68A)($at)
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
    lui $at, %hi(D_800F1EE8)
    addiu $at, $at, %lo(D_800F1EE8)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    lui $a0, %hi(window_picture_reader)
    addiu $a0, $a0, %lo(window_picture_reader)
    addiu $v0, $v1, 0x2
    sw $v0, 0x0($a0)
    lh $v0, 0x0($v1)
    addu $s7, $zero, $zero
    blez $v0, .L800DCB3C
     addu $s1, $v0, $zero
    addu $s0, $a0, $zero
.L800DC780:
    lw $v0, 0x0($s0)
    nop
    addiu $v1, $v0, 0x1
    sw $v1, 0x0($s0)
    lbu $v1, 0x0($v0)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800DC8B0
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800DC7B8
     nop
    beq $v1, $zero, .L800DC7CC
     nop
    j .L800DCAB8
     addu $a1, $zero, $zero
.L800DC7B8:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800DC994
     nop
    j .L800DCAB8
     addu $a1, $zero, $zero
.L800DC7CC:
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
    j .L800DCAAC
     sh $v1, 0xA($a1)
.L800DC8B0:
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
    j .L800DCAAC
     sh $v1, 0xA($a1)
.L800DC994:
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
.L800DCAAC:
    jal AddPrim
     nop
    addu $a1, $zero, $zero
.L800DCAB8:
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0x3F
    lui $v1, %hi(window_frames_part)
    addiu $v1, $v1, %lo(window_frames_part)
    lui $a0, %hi(battle_packet_pointer)
    lw $a0, %lo(battle_packet_pointer)($a0)
    ori $v0, $zero, 0x100
    sh $zero, 0x0($v1)
    lui $at, %hi(D_800FA67E)
    sh $zero, %lo(D_800FA67E)($at)
    lui $at, %hi(D_800FA680)
    sh $v0, %lo(D_800FA680)($at)
    lui $at, %hi(D_800FA682)
    sh $v0, %lo(D_800FA682)($at)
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
    bne $v1, $zero, .L800DC780
     nop
.L800DCB3C:
    lhu $t1, 0x118($sp)
    nop
    sll $v1, $t1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $s0, $v0, 3
    lui $at, %hi(D_800F1E58)
    addiu $at, $at, %lo(D_800F1E58)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    lui $at, %hi(D_800F1E5A)
    addiu $at, $at, %lo(D_800F1E5A)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    addiu $s1, $v0, -0x5
    lbu $v0, 0x130($sp)
    nop
    beq $v0, $zero, .L800DCCB4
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
    lui $at, %hi(D_800F1E58)
    addiu $at, $at, %lo(D_800F1E58)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x6
    sh $v0, 0xC($a0)
    lui $at, %hi(D_800F1E5A)
    addiu $at, $at, %lo(D_800F1E5A)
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
    lui $at, %hi(D_800FA67E)
    sh $zero, %lo(D_800FA67E)($at)
    lui $at, %hi(D_800FA680)
    sh $v0, %lo(D_800FA680)($at)
    lui $at, %hi(D_800FA682)
    sh $v0, %lo(D_800FA682)($at)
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
.L800DCCB4:
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0x3F
    lui $s0, %hi(window_frames_part)
    addiu $s0, $s0, %lo(window_frames_part)
    lui $a0, %hi(battle_packet_pointer)
    lw $a0, %lo(battle_packet_pointer)($a0)
    ori $v0, $zero, 0x100
    sh $zero, 0x0($s0)
    lui $at, %hi(D_800FA67E)
    sh $zero, %lo(D_800FA67E)($at)
    lui $at, %hi(D_800FA680)
    sh $v0, %lo(D_800FA680)($at)
    lui $at, %hi(D_800FA682)
    sh $v0, %lo(D_800FA682)($at)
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
    lui $v0, %hi(D_8004920B)
    lbu $v0, %lo(D_8004920B)($v0)
    nop
    sb $v0, 0xC($v1)
    lui $v1, %hi(battle_packet_pointer)
    lw $v1, %lo(battle_packet_pointer)($v1)
    lui $v0, %hi(D_8004920C)
    lbu $v0, %lo(D_8004920C)($v0)
    nop
    sb $v0, 0xD($v1)
    lui $v1, %hi(battle_packet_pointer)
    lw $v1, %lo(battle_packet_pointer)($v1)
    lui $v0, %hi(D_8004920D)
    lbu $v0, %lo(D_8004920D)($v0)
    nop
    sb $v0, 0xE($v1)
    lui $v1, %hi(battle_packet_pointer)
    lw $v1, %lo(battle_packet_pointer)($v1)
    lui $v0, %hi(D_8004920E)
    lbu $v0, %lo(D_8004920E)($v0)
    nop
    sb $v0, 0x14($v1)
    lui $v1, %hi(battle_packet_pointer)
    lw $v1, %lo(battle_packet_pointer)($v1)
    lui $v0, %hi(D_8004920F)
    lbu $v0, %lo(D_8004920F)($v0)
    nop
    sb $v0, 0x15($v1)
    lui $v1, %hi(battle_packet_pointer)
    lw $v1, %lo(battle_packet_pointer)($v1)
    lui $v0, %hi(D_80049210)
    lbu $v0, %lo(D_80049210)($v0)
    nop
    sb $v0, 0x16($v1)
    lui $v1, %hi(battle_packet_pointer)
    lw $v1, %lo(battle_packet_pointer)($v1)
    lui $v0, %hi(D_80049211)
    lbu $v0, %lo(D_80049211)($v0)
    nop
    sb $v0, 0x1C($v1)
    lui $v1, %hi(battle_packet_pointer)
    lw $v1, %lo(battle_packet_pointer)($v1)
    lui $v0, %hi(D_80049212)
    lbu $v0, %lo(D_80049212)($v0)
    nop
    sb $v0, 0x1D($v1)
    lui $v1, %hi(battle_packet_pointer)
    lw $v1, %lo(battle_packet_pointer)($v1)
    lui $v0, %hi(D_80049213)
    lbu $v0, %lo(D_80049213)($v0)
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
    lui $at, %hi(D_800FA676)
    sh $v0, %lo(D_800FA676)($at)
    ori $v0, $zero, 0x20
    lui $a0, %hi(battle_packet_pointer)
    lw $a0, %lo(battle_packet_pointer)($a0)
    addiu $s0, $s0, -0x8
    lui $at, %hi(D_800FA678)
    sh $v0, %lo(D_800FA678)($at)
    lui $at, %hi(D_800FA67A)
    sh $v0, %lo(D_800FA67A)($at)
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
    .word .L800DC1D0
    .word .L800DC23C
    .word .L800DC1D0
    .word .L800DC1DC
    .word .L800DC1E8
    .word .L800DC23C
    .word .L800DC23C
    .word .L800DC218
    .word .L800DC230
    .word .L800DC23C
    .word .L800DC23C
    .word .L800DC23C
    .word .L800DC23C
    .word .L800DC200
    .word .L800DC23C
    .word .L800DC23C
    .word .L800DC23C
    .word .L800DC23C
    .word .L800DC23C
    .word .L800DC23C
    .word .L800DC1F4
    .word .L800DC23C
    .word .L800DC23C
    .word .L800DC23C
    .word .L800DC23C
    .word .L800DC23C
    .word .L800DC23C
    .word .L800DC23C
    .word .L800DC23C
    .word .L800DC23C
    .word .L800DC23C
    .word .L800DC23C
    .word .L800DC20C

# @routine battle 800DCF58 AnnounceLimitReady
# WHAT IT DOES: Nothing. It is called when a member's limit is ready.
# HOW: Empty.
# Entry: the member. Exit: nothing.
.section .text.AnnounceLimitReady, "ax", @progbits
.globl AnnounceLimitReady
AnnounceLimitReady:
    jr $ra
     nop

# @routine battle 800DCF60 ShowBattleActionName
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

# @routine battle 800DCF94 ShowBattleMessage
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
    bne $a0, $v0, .L800DCFBC
     ori $v0, $zero, 0x1
    lui $at, %hi(battle_message_shown)
    sb $zero, %lo(battle_message_shown)($at)
    j .L800DCFCC
     nop
.L800DCFBC:
    lui $at, %hi(battle_message_shown)
    sb $v0, %lo(battle_message_shown)($at)
    lui $at, %hi(battle_message_number)
    sh $v1, %lo(battle_message_number)($at)
.L800DCFCC:
    jr $ra
     nop
