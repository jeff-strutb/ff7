# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800AB820 WriteTimeDigits
# WHAT IT DOES: Writes a time into a text as digits: minutes, seconds and thousandths, with a sign after every group.
# HOW: The time has a digit in four bits. The signs between the groups are in the text already.
# Entry: the text, the time, the letter that shows 0. Exit: seven letters of the text are set.
.section .text.WriteTimeDigits, "ax", @progbits
.globl WriteTimeDigits
WriteTimeDigits:
    srl $v0, $a1, 28
    addu $v0, $a2, $v0
    sb $v0, 0x0($a0)
    srl $v0, $a1, 24
    andi $v0, $v0, 0xF
    addu $v0, $a2, $v0
    sb $v0, 0x1($a0)
    srl $v0, $a1, 20
    andi $v0, $v0, 0xF
    addu $v0, $a2, $v0
    sb $v0, 0x3($a0)
    srl $v0, $a1, 16
    andi $v0, $v0, 0xF
    addu $v0, $a2, $v0
    sb $v0, 0x4($a0)
    srl $v0, $a1, 12
    andi $v0, $v0, 0xF
    addu $v0, $a2, $v0
    sb $v0, 0x6($a0)
    srl $v0, $a1, 8
    andi $v0, $v0, 0xF
    addu $v0, $a2, $v0
    srl $a1, $a1, 4
    andi $a1, $a1, 0xF
    addu $a2, $a2, $a1
    sb $v0, 0x7($a0)
    jr $ra
     sb $a2, 0x8($a0)

# @routine snobo2 800AB890 DrawRiderSpeed
# WHAT IT DOES: Draws the rider's speed.
# HOW: Writes three digits into the text. A 0 in front becomes a sign that shows nothing; the last digit stays.
# Entry: the speed with a digit in four bits, the place on the screen. Exit: the packets are linked in.
.section .text.DrawRiderSpeed, "ax", @progbits
.globl DrawRiderSpeed
DrawRiderSpeed:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    ori $a3, $zero, 0x1
    ori $t0, $zero, 0x8
    andi $a0, $a0, 0xFFFF
.L800AB8A4:
    sll $v0, $a3, 16
    sra $v0, $v0, 16
    srav $v1, $a0, $t0
    andi $v1, $v1, 0xF
    addiu $v1, $v1, 0x10
    lui $at, %hi(saucer_speed_text)
    addu $at, $at, $v0
    sb $v1, %lo(saucer_speed_text)($at)
    addiu $v0, $a3, 0x1
    addu $a3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x4
    bne $v0, $zero, .L800AB8A4
     addiu $t0, $t0, -0x4
    ori $a3, $zero, 0x1
    ori $t0, $zero, 0x10
    ori $a0, $zero, 0x40
    sll $v0, $a3, 16
.L800AB8F0:
    sra $v1, $v0, 16
    lui $at, %hi(saucer_speed_text)
    addu $at, $at, $v1
    lbu $v0, %lo(saucer_speed_text)($at)
    nop
    bne $v0, $t0, .L800AB930
     addiu $v0, $a3, 0x1
    lui $at, %hi(saucer_speed_text)
    addu $at, $at, $v1
    sb $a0, %lo(saucer_speed_text)($at)
    addu $a3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L800AB8F0
     sll $v0, $a3, 16
.L800AB930:
    lui $a3, 0x80
    ori $a3, $a3, 0x8080
    sll $a1, $a1, 16
    sll $a2, $a2, 16
    lui $a0, %hi(saucer_speed_text)
    addiu $a0, $a0, %lo(saucer_speed_text)
    sra $a1, $a1, 16
    jal DrawPanelText
     sra $a2, $a2, 16
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800AB964 DrawPanelMenu
# WHAT IT DOES: Draws a menu in a panel. The chosen line flashes and has a mark before it.
# HOW: The menu's entry gives the lines, the middle and the width. The lines are 12 pixels apart and grey; the chosen
#      one goes from brightness 96 to 128 and back, at a pace the menu sets. The mark stands 9 pixels before it. The
#      panel goes behind them, 32 pixels wider than the menu.
# Entry: the menu's number, the chosen line. Exit: the packets are linked in.
.section .text.DrawPanelMenu, "ax", @progbits
.globl DrawPanelMenu
DrawPanelMenu:
    addiu $sp, $sp, -0x38
    sw $s5, 0x2C($sp)
    sll $a0, $a0, 4
    lui $v1, %hi(saucer_frame)
    lh $v1, %lo(saucer_frame)($v1)
    lui $v0, %hi(saucer_menus)
    addiu $v0, $v0, %lo(saucer_menus)
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $v0
    sw $ra, 0x30($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s0, 0x18($sp)
    lh $v0, 0x8($s1)
    lh $s2, 0x2($s1)
    sllv $a3, $v1, $v0
    andi $a3, $a3, 0x1F
    lhu $v0, 0x6($s1)
    lh $v1, 0x0($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    subu $s4, $v1, $v0
    slti $v0, $a3, 0x11
    bne $v0, $zero, .L800AB9D4
     addu $s5, $a1, $zero
    ori $v0, $zero, 0x20
    subu $a3, $v0, $a3
.L800AB9D4:
    sll $v0, $a3, 1
    addiu $a3, $v0, 0x60
    addu $s0, $zero, $zero
    sll $v0, $a3, 16
    sll $v1, $a3, 8
    or $v0, $v0, $v1
    lh $v1, 0x4($s1)
    nop
    blez $v1, .L800ABA40
     or $s3, $a3, $v0
.L800AB9FC:
    lui $a3, 0x50
    ori $a3, $a3, 0x5050
    lw $v1, 0xC($s1)
    sll $v0, $s0, 2
    bne $s0, $s5, .L800ABA18
     addu $v0, $v0, $v1
    addu $a3, $s3, $zero
.L800ABA18:
    addu $a1, $s4, $zero
    addu $a2, $s2, $zero
    lw $a0, 0x0($v0)
    jal DrawPanelText
     addiu $s0, $s0, 0x1
    lh $v0, 0x4($s1)
    nop
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800AB9FC
     addiu $s2, $s2, 0xC
.L800ABA40:
    lui $a0, %hi(D_800A03C0)
    addiu $a0, $a0, %lo(D_800A03C0)
    addiu $a1, $s4, -0x9
    addu $a3, $s3, $zero
    sll $a2, $s5, 1
    addu $a2, $a2, $s5
    lh $v0, 0x2($s1)
    sll $a2, $a2, 2
    jal DrawPanelText
     addu $a2, $a2, $v0
    lh $v0, 0x6($s1)
    lui $a0, 0x1F80
    addiu $v0, $v0, 0x20
    subu $v0, $zero, $v0
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    lui $at, %hi(D_1F800080)
    sh $v0, %lo(D_1F800080)($at)
    lhu $v0, 0x2($s1)
    ori $a1, $zero, 0x100
    addiu $v0, $v0, -0x6
    lui $at, %hi(D_1F800082)
    sh $v0, %lo(D_1F800082)($at)
    lhu $v0, 0x6($s1)
    lui $a2, %hi(saucer_order_table)
    lw $a2, %lo(saucer_order_table)($a2)
    addiu $v0, $v0, 0x20
    lui $at, %hi(D_1F800084)
    sh $v0, %lo(D_1F800084)($at)
    lh $v1, 0x4($s1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addiu $v0, $v0, 0x8
    lui $at, %hi(D_1F800086)
    sh $v0, %lo(D_1F800086)($at)
    jal DrawPanelFrame
     addiu $a2, $a2, 0x4
    lw $ra, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine snobo2 800ABB08 DrawTimeAttackTitle
# WHAT IT DOES: Draws the flashing title of the ride against the clock.
# HOW: The brightness goes from 64 up to 192 and back once in 16 frames, by the count of frames. After the picture
#      comes the packet that sets its page; linked in later, it is drawn first.
# Entry: the frames since it came. Exit: the packets are linked in.
.section .text.DrawTimeAttackTitle, "ax", @progbits
.globl DrawTimeAttackTitle
DrawTimeAttackTitle:
    andi $t1, $a0, 0xF
    slti $v0, $t1, 0x9
    bne $v0, $zero, .L800ABB20
     lui $a1, 0xFFC8
    ori $v0, $zero, 0x10
    subu $t1, $v0, $t1
.L800ABB20:
    sll $v0, $t1, 4
    addiu $t1, $v0, 0x40
    ori $a1, $a1, 0xFFA2
    lui $a2, 0x31
    ori $a2, $a2, 0xBC
    lui $a3, 0xFF
    ori $a3, $a3, 0xFFFF
    lui $v0, 0x400
    lui $a0, %hi(saucer_packet)
    lw $a0, %lo(saucer_packet)($a0)
    sll $v1, $t1, 8
    sw $v0, 0x0($a0)
    sll $v0, $t1, 16
    or $v0, $v0, $v1
    or $v1, $t1, $v0
    lui $v0, 0x6600
    or $v0, $v1, $v0
    sw $a1, 0x8($a0)
    lui $a1, %hi(saucer_order_table)
    lw $a1, %lo(saucer_order_table)($a1)
    lw $v1, 0x0($a0)
    lui $t0, 0xE100
    sw $v0, 0x4($a0)
    lui $v0, 0x79C0
    sw $a2, 0x10($a0)
    lui $a2, 0xFF00
    sw $v0, 0xC($a0)
    lw $v0, 0x4($a1)
    and $v1, $v1, $a2
    and $v0, $v0, $a3
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    and $v1, $a0, $a3
    lw $v0, 0x4($a1)
    addiu $a0, $a0, 0x14
    and $v0, $v0, $a2
    or $v0, $v0, $v1
    sw $v0, 0x4($a1)
    lui $v0, 0x100
    sw $v0, 0x0($a0)
    lui $a1, %hi(saucer_order_table)
    lw $a1, %lo(saucer_order_table)($a1)
    lw $v1, 0x0($a0)
    ori $t0, $t0, 0x498
    sw $t0, 0x4($a0)
    lw $v0, 0x4($a1)
    and $v1, $v1, $a2
    and $v0, $v0, $a3
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    addiu $v1, $a0, 0x8
    lw $v0, 0x4($a1)
    and $a0, $a0, $a3
    lui $at, %hi(saucer_packet)
    sw $v1, %lo(saucer_packet)($at)
    and $v0, $v0, $a2
    or $v0, $v0, $a0
    jr $ra
     sw $v0, 0x4($a1)

# @routine snobo2 800ABC0C DrawNewRecordTitle
# WHAT IT DOES: Draws the flashing title for a new record.
# HOW: The brightness goes from 64 up to 192 and back once in 16 frames, by the count of frames. After the picture
#      comes the packet that sets its page; linked in later, it is drawn first.
# Entry: the frames since it came. Exit: the packets are linked in.
.section .text.DrawNewRecordTitle, "ax", @progbits
.globl DrawNewRecordTitle
DrawNewRecordTitle:
    andi $t2, $a0, 0xF
    slti $v0, $t2, 0x9
    bne $v0, $zero, .L800ABC24
     lui $t0, 0xFFCB
    ori $v0, $zero, 0x10
    subu $t2, $v0, $t2
.L800ABC24:
    sll $v0, $t2, 4
    addiu $t2, $v0, 0x40
    ori $t0, $t0, 0xFF92
    lui $a2, 0x79C0
    ori $a2, $a2, 0x3200
    lui $a1, 0x4A
    ori $a1, $a1, 0xE6
    lui $a3, 0xFF
    ori $a3, $a3, 0xFFFF
    lui $v0, 0x400
    lui $a0, %hi(saucer_packet)
    lw $a0, %lo(saucer_packet)($a0)
    sll $v1, $t2, 8
    sw $v0, 0x0($a0)
    sll $v0, $t2, 16
    or $v0, $v0, $v1
    or $v1, $t2, $v0
    lui $v0, 0x6600
    or $v0, $v1, $v0
    sw $a1, 0x10($a0)
    lui $a1, %hi(saucer_order_table)
    lw $a1, %lo(saucer_order_table)($a1)
    lw $v1, 0x0($a0)
    lui $t1, 0xE100
    sw $a2, 0xC($a0)
    lui $a2, 0xFF00
    sw $v0, 0x4($a0)
    sw $t0, 0x8($a0)
    lw $v0, 0x4($a1)
    and $v1, $v1, $a2
    and $v0, $v0, $a3
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    and $v1, $a0, $a3
    lw $v0, 0x4($a1)
    addiu $a0, $a0, 0x14
    and $v0, $v0, $a2
    or $v0, $v0, $v1
    sw $v0, 0x4($a1)
    lui $v0, 0x100
    sw $v0, 0x0($a0)
    lui $a1, %hi(saucer_order_table)
    lw $a1, %lo(saucer_order_table)($a1)
    lw $v1, 0x0($a0)
    ori $t1, $t1, 0x498
    sw $t1, 0x4($a0)
    lw $v0, 0x4($a1)
    and $v1, $v1, $a2
    and $v0, $v0, $a3
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    addiu $v1, $a0, 0x8
    lw $v0, 0x4($a1)
    and $a0, $a0, $a3
    lui $at, %hi(saucer_packet)
    sw $v1, %lo(saucer_packet)($at)
    and $v0, $v0, $a2
    or $v0, $v0, $a0
    jr $ra
     sw $v0, 0x4($a1)

# @routine snobo2 800ABD14 DrawBoostTitle
# WHAT IT DOES: Draws the flashing title of the balloon that lets the rider gain speed faster.
# HOW: The brightness goes from 64 up to 192 and back once in 16 frames, by the count of frames. After the picture
#      comes the packet that sets its page; linked in later, it is drawn first.
# Entry: the frames since it came. Exit: the packets are linked in.
.section .text.DrawBoostTitle, "ax", @progbits
.globl DrawBoostTitle
DrawBoostTitle:
    andi $t2, $a0, 0xF
    slti $v0, $t2, 0x9
    bne $v0, $zero, .L800ABD2C
     lui $t0, 0xFFC6
    ori $v0, $zero, 0x10
    subu $t2, $v0, $t2
.L800ABD2C:
    sll $v0, $t2, 4
    addiu $t2, $v0, 0x40
    ori $t0, $t0, 0xFFA6
    lui $a2, 0x7A40
    ori $a2, $a2, 0x8000
    lui $a1, 0x24
    ori $a1, $a1, 0xB4
    lui $a3, 0xFF
    ori $a3, $a3, 0xFFFF
    lui $v0, 0x400
    lui $a0, %hi(saucer_packet)
    lw $a0, %lo(saucer_packet)($a0)
    sll $v1, $t2, 8
    sw $v0, 0x0($a0)
    sll $v0, $t2, 16
    or $v0, $v0, $v1
    or $v1, $t2, $v0
    lui $v0, 0x6600
    or $v0, $v1, $v0
    sw $a1, 0x10($a0)
    lui $a1, %hi(saucer_order_table)
    lw $a1, %lo(saucer_order_table)($a1)
    lw $v1, 0x0($a0)
    lui $t1, 0xE100
    sw $a2, 0xC($a0)
    lui $a2, 0xFF00
    sw $v0, 0x4($a0)
    sw $t0, 0x8($a0)
    lw $v0, 0x4($a1)
    and $v1, $v1, $a2
    and $v0, $v0, $a3
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    and $v1, $a0, $a3
    lw $v0, 0x4($a1)
    addiu $a0, $a0, 0x14
    and $v0, $v0, $a2
    or $v0, $v0, $v1
    sw $v0, 0x4($a1)
    lui $v0, 0x100
    sw $v0, 0x0($a0)
    lui $a1, %hi(saucer_order_table)
    lw $a1, %lo(saucer_order_table)($a1)
    lw $v1, 0x0($a0)
    ori $t1, $t1, 0x498
    sw $t1, 0x4($a0)
    lw $v0, 0x4($a1)
    and $v1, $v1, $a2
    and $v0, $v0, $a3
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    addiu $v1, $a0, 0x8
    lw $v0, 0x4($a1)
    and $a0, $a0, $a3
    lui $at, %hi(saucer_packet)
    sw $v1, %lo(saucer_packet)($at)
    and $v0, $v0, $a2
    or $v0, $v0, $a0
    jr $ra
     sw $v0, 0x4($a1)

# @routine snobo2 800ABE1C DrawResultPicture
# WHAT IT DOES: Draws the picture that tells how good the ride was, or a word at the end of the race.
# HOW: A table has the place, the picture, the size and the page of each. After the picture comes the packet that
#      sets the page; linked in later, it is drawn first.
# Entry: the picture's number. Exit: the packets are linked in.
.section .text.DrawResultPicture, "ax", @progbits
.globl DrawResultPicture
DrawResultPicture:
    lui $v0, 0x400
    lui $a1, %hi(saucer_packet)
    lw $a1, %lo(saucer_packet)($a1)
    sll $a0, $a0, 4
    sw $v0, 0x0($a1)
    lui $v0, 0x6500
    sw $v0, 0x4($a1)
    lui $v0, %hi(saucer_result_pictures)
    addiu $v0, $v0, %lo(saucer_result_pictures)
    addu $a0, $a0, $v0
    lw $v0, 0x0($a0)
    lui $a2, %hi(saucer_order_table)
    lw $a2, %lo(saucer_order_table)($a2)
    lw $v1, 0x0($a1)
    lui $a3, 0xFF
    sw $v0, 0x8($a1)
    lw $v0, 0x4($a0)
    ori $a3, $a3, 0xFFFF
    sw $v0, 0xC($a1)
    lw $v0, 0x8($a0)
    lui $t0, 0xFF00
    sw $v0, 0x10($a1)
    lw $v0, 0x4($a2)
    and $v1, $v1, $t0
    and $v0, $v0, $a3
    or $v1, $v1, $v0
    sw $v1, 0x0($a1)
    and $v1, $a1, $a3
    lw $v0, 0x4($a2)
    addiu $a1, $a1, 0x14
    and $v0, $v0, $t0
    or $v0, $v0, $v1
    sw $v0, 0x4($a2)
    lui $v0, 0x100
    sw $v0, 0x0($a1)
    lw $v0, 0xC($a0)
    lui $a0, %hi(saucer_order_table)
    lw $a0, %lo(saucer_order_table)($a0)
    lw $v1, 0x0($a1)
    sw $v0, 0x4($a1)
    lw $v0, 0x4($a0)
    and $v1, $v1, $t0
    and $v0, $v0, $a3
    or $v1, $v1, $v0
    sw $v1, 0x0($a1)
    addiu $v1, $a1, 0x8
    lw $v0, 0x4($a0)
    and $a1, $a1, $a3
    lui $at, %hi(saucer_packet)
    sw $v1, %lo(saucer_packet)($at)
    and $v0, $v0, $t0
    or $v0, $v0, $a1
    jr $ra
     sw $v0, 0x4($a0)

# @routine snobo2 800ABEF4 DrawScorePanel
# WHAT IT DOES: Draws the panel with the points for technique, time and balloons, their sum and the course's best sum.
# HOW: The frame grows in 16 frames. Then a line more shows every 16 frames. The line of the sum flashes.
# Entry: the fast RAM, the frames since the panel began to open, the ordering table. Exit: the packets are linked in.
.section .text.DrawScorePanel, "ax", @progbits
.globl DrawScorePanel
DrawScorePanel:
    addiu $sp, $sp, -0x40
    sw $s3, 0x2C($sp)
    addu $s3, $a0, $zero
    sw $s4, 0x30($sp)
    addu $s4, $a1, $zero
    sw $s5, 0x34($sp)
    addu $s5, $a2, $zero
    slti $v0, $s4, 0x10
    sw $ra, 0x38($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    bne $v0, $zero, .L800AC114
     sw $s0, 0x20($sp)
    addiu $v0, $s4, -0x10
    sra $v0, $v0, 4
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($s3)
    slti $v0, $v0, 0x6
    bne $v0, $zero, .L800ABF4C
     addu $s2, $zero, $zero
    ori $v0, $zero, 0x5
    sw $v0, 0x0($s3)
.L800ABF4C:
    lw $v0, 0x0($s3)
    nop
    blez $v0, .L800AC038
     nop
    ori $t1, $zero, 0x40
    lui $t0, 0x6666
    ori $t0, $t0, 0x6667
    lui $a3, %hi(saucer_points)
    addiu $a3, $a3, %lo(saucer_points)
    lui $a2, %hi(saucer_score_line_points)
    addiu $a2, $a2, %lo(saucer_score_line_points)
.L800ABF78:
    lw $a1, 0x0($a2)
    slti $v0, $s2, 0x4
    bne $v0, $zero, .L800ABFA4
     nop
    lui $v0, %hi(saucer_course_number)
    lh $v0, %lo(saucer_course_number)($v0)
    lui $at, %hi(D_80106AC3)
    addu $at, $at, $v0
    lbu $a0, %lo(D_80106AC3)($at)
    j .L800ABFB0
     slti $v0, $a0, 0x64
.L800ABFA4:
    lh $a0, 0x0($a3)
    nop
    slti $v0, $a0, 0x64
.L800ABFB0:
    bne $v0, $zero, .L800ABFC8
     mult $a0, $t0
    lui $v0, 0x2F30
    ori $v0, $v0, 0x3031
    j .L800AC01C
     sw $v0, 0x0($a1)
.L800ABFC8:
    sra $v1, $a0, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v1, $v0, $v1
    beq $v1, $zero, .L800ABFEC
     sb $t1, 0x0($a1)
    addiu $v0, $v1, 0x30
    j .L800ABFF0
     sb $v0, 0x1($a1)
.L800ABFEC:
    sb $t1, 0x1($a1)
.L800ABFF0:
    mult $a0, $t0
    sra $v1, $a0, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v1, $v0, $v1
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $v1, $a0, $v0
    addiu $v0, $v1, 0x30
    sb $v0, 0x2($a1)
.L800AC01C:
    addiu $a3, $a3, 0x2
    lw $v0, 0x0($s3)
    addiu $s2, $s2, 0x1
    slt $v0, $s2, $v0
    bne $v0, $zero, .L800ABF78
     addiu $a2, $a2, 0x4
    lw $v0, 0x0($s3)
.L800AC038:
    nop
    blez $v0, .L800AC114
     addu $s2, $zero, $zero
    ori $v0, $zero, 0x3
.L800AC048:
    bne $s2, $v0, .L800AC094
     lui $v0, 0x78
    lui $a0, %hi(saucer_frame)
    lh $a0, %lo(saucer_frame)($a0)
    nop
    andi $a0, $a0, 0x1F
    slti $v0, $a0, 0x11
    bne $v0, $zero, .L800AC074
     sll $s1, $s2, 2
    ori $v0, $zero, 0x20
    subu $a0, $v0, $a0
.L800AC074:
    sll $v0, $a0, 1
    addiu $a0, $v0, 0x60
    sll $v0, $a0, 16
    sll $v1, $a0, 8
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    j .L800AC0A0
     sw $a0, 0x4($s3)
.L800AC094:
    ori $v0, $v0, 0x7878
    sw $v0, 0x4($s3)
    sll $s1, $s2, 2
.L800AC0A0:
    lui $v0, %hi(saucer_score_line_heights)
    addiu $v0, $v0, %lo(saucer_score_line_heights)
    sll $s0, $s2, 1
    addu $s0, $s0, $v0
    lui $at, %hi(saucer_score_line_names)
    addu $at, $at, $s1
    lw $a0, %lo(saucer_score_line_names)($at)
    lh $a2, 0x0($s0)
    lw $a3, 0x4($s3)
    jal DrawPanelText
     addiu $a1, $zero, -0x45
    lui $at, %hi(saucer_score_line_points)
    addu $at, $at, $s1
    lw $a0, %lo(saucer_score_line_points)($at)
    lh $a2, 0x0($s0)
    lw $a3, 0x4($s3)
    jal DrawPanelText
     addiu $a1, $zero, -0x7
    lui $a0, %hi(D_800A0418)
    addiu $a0, $a0, %lo(D_800A0418)
    lh $a2, 0x0($s0)
    lw $a3, 0x4($s3)
    jal DrawPanelText
     ori $a1, $zero, 0x2C
    lw $v0, 0x0($s3)
    addiu $s2, $s2, 0x1
    slt $v0, $s2, $v0
    bne $v0, $zero, .L800AC048
     ori $v0, $zero, 0x3
.L800AC114:
    sll $a1, $s4, 4
    addiu $v0, $zero, -0x4D
    sh $v0, 0x80($s3)
    addiu $v0, $zero, -0x36
    sh $v0, 0x82($s3)
    ori $v0, $zero, 0x99
    sh $v0, 0x84($s3)
    ori $v0, $zero, 0x4C
    sh $v0, 0x86($s3)
    slti $v0, $a1, 0x101
    bne $v0, $zero, .L800AC148
     nop
    ori $a1, $zero, 0x100
.L800AC148:
    beq $a1, $zero, .L800AC158
     addu $a0, $s3, $zero
    jal DrawPanelFrame
     addu $a2, $s5, $zero
.L800AC158:
    lw $ra, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine snobo2 800AC180 DrawRecordPanel
# WHAT IT DOES: Draws the panel with the five best times of a course. The new one flashes.
# HOW: The frame grows in 16 frames. Then a line more shows every four frames. A place without a time gets dashes.
# Entry: the course from 0 on, the new time's place in the list or 5, the frames since the panel began to open.
# Exit: the packets are linked in.
.section .text.DrawRecordPanel, "ax", @progbits
.globl DrawRecordPanel
DrawRecordPanel:
    addiu $sp, $sp, -0x40
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $s6, 0x30($sp)
    addu $s6, $a1, $zero
    sw $s7, 0x34($sp)
    addu $s7, $a2, $zero
    addiu $v0, $s7, -0x10
    sw $s4, 0x28($sp)
    sra $s4, $v0, 2
    slti $v0, $s4, 0x6
    sw $ra, 0x38($sp)
    sw $s5, 0x2C($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    bne $v0, $zero, .L800AC1C8
     sw $s0, 0x18($sp)
    ori $s4, $zero, 0x5
.L800AC1C8:
    blez $s4, .L800AC358
     sll $s0, $s7, 4
    lui $t0, %hi(saucer_frame)
    lh $t0, %lo(saucer_frame)($t0)
    nop
    andi $t0, $t0, 0x1F
    slti $v0, $t0, 0x11
    bne $v0, $zero, .L800AC1F4
     addiu $a1, $zero, -0x32
    ori $v0, $zero, 0x20
    subu $t0, $v0, $t0
.L800AC1F4:
    sll $v0, $t0, 1
    addiu $t0, $v0, 0x60
    lui $a0, %hi(D_800DF757)
    addiu $a0, $a0, %lo(D_800DF757)
    addiu $v0, $s1, 0x41
    sb $v0, 0x0($a0)
    addiu $a0, $a0, -0x7
    addiu $a2, $zero, -0x3A
    lui $a3, 0x78
    ori $a3, $a3, 0x7878
    sll $v0, $t0, 16
    sll $v1, $t0, 8
    or $v0, $v0, $v1
    jal DrawPanelText
     or $s5, $t0, $v0
    blez $s4, .L800AC354
     addu $s0, $zero, $zero
    addiu $s2, $zero, -0x2A
    lui $v1, %hi(saucer_ranked_times)
    addiu $v1, $v1, %lo(saucer_ranked_times)
    sll $v0, $s1, 2
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    addu $s3, $v0, $v1
.L800AC254:
    lui $s1, 0x78
    bne $s0, $s6, .L800AC264
     ori $s1, $s1, 0x7878
    addu $s1, $s5, $zero
.L800AC264:
    addiu $a1, $zero, -0x30
    addu $a2, $s2, $zero
    sll $v0, $s0, 2
    lui $at, %hi(saucer_rank_names)
    addu $at, $at, $v0
    lw $a0, %lo(saucer_rank_names)($at)
    jal DrawPanelText
     addu $a3, $s1, $zero
    lw $v1, 0x0($s3)
    nop
    beq $v1, $zero, .L800AC328
     srl $v0, $v1, 28
    lui $a0, %hi(saucer_ranked_time_text)
    addiu $a0, $a0, %lo(saucer_ranked_time_text)
    addiu $v0, $v0, 0x30
    lui $at, %hi(saucer_ranked_time_text)
    sb $v0, %lo(saucer_ranked_time_text)($at)
    srl $v0, $v1, 24
    andi $v0, $v0, 0xF
    addiu $v0, $v0, 0x30
    lui $at, %hi(D_800DF761)
    sb $v0, %lo(D_800DF761)($at)
    srl $v0, $v1, 20
    andi $v0, $v0, 0xF
    addiu $v0, $v0, 0x30
    lui $at, %hi(D_800DF763)
    sb $v0, %lo(D_800DF763)($at)
    srl $v0, $v1, 16
    andi $v0, $v0, 0xF
    addiu $v0, $v0, 0x30
    lui $at, %hi(D_800DF764)
    sb $v0, %lo(D_800DF764)($at)
    srl $v0, $v1, 12
    andi $v0, $v0, 0xF
    addiu $v0, $v0, 0x30
    lui $at, %hi(D_800DF766)
    sb $v0, %lo(D_800DF766)($at)
    srl $v0, $v1, 8
    andi $v0, $v0, 0xF
    addiu $v0, $v0, 0x30
    lui $at, %hi(D_800DF767)
    sb $v0, %lo(D_800DF767)($at)
    srl $v0, $v1, 4
    andi $v0, $v0, 0xF
    addiu $v0, $v0, 0x30
    lui $at, %hi(D_800DF768)
    sb $v0, %lo(D_800DF768)($at)
    j .L800AC334
     addiu $a1, $zero, -0x10
.L800AC328:
    lui $a0, %hi(saucer_empty_ranked_time_text)
    addiu $a0, $a0, %lo(saucer_empty_ranked_time_text)
    addiu $a1, $zero, -0x10
.L800AC334:
    addu $a2, $s2, $zero
    jal DrawPanelText
     addu $a3, $s1, $zero
    addiu $s2, $s2, 0xE
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $s4
    bne $v0, $zero, .L800AC254
     addiu $s3, $s3, 0x4
.L800AC354:
    sll $s0, $s7, 4
.L800AC358:
    addiu $v0, $zero, -0x3E
    lui $at, %hi(D_1F800080)
    sh $v0, %lo(D_1F800080)($at)
    addiu $v0, $zero, -0x40
    lui $at, %hi(D_1F800082)
    sh $v0, %lo(D_1F800082)($at)
    ori $v0, $zero, 0x7C
    lui $at, %hi(D_1F800084)
    sh $v0, %lo(D_1F800084)($at)
    ori $v0, $zero, 0x5C
    lui $at, %hi(D_1F800086)
    sh $v0, %lo(D_1F800086)($at)
    slti $v0, $s0, 0x101
    bne $v0, $zero, .L800AC398
     nop
    ori $s0, $zero, 0x100
.L800AC398:
    beq $s0, $zero, .L800AC3B4
     lui $a0, 0x1F80
    lui $a2, %hi(saucer_order_table)
    lw $a2, %lo(saucer_order_table)($a2)
    addu $a1, $s0, $zero
    jal DrawPanelFrame
     addiu $a2, $a2, 0x4
.L800AC3B4:
    lw $ra, 0x38($sp)
    lw $s7, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine snobo2 800AC3E4 DrawPanelText
# WHAT IT DOES: Draws a line of text.
# HOW: Each letter overlaps the one before it by a pixel. A blank is four pixels wide. Last comes the packet that sets
#      the page, which is drawn first.
# Entry: the text, the place on the screen, the colour. Exit: the packets are linked in.
.section .text.DrawPanelText, "ax", @progbits
.globl DrawPanelText
DrawPanelText:
    addu $t3, $a0, $zero
    addu $t2, $a1, $zero
    lbu $a0, 0x0($t3)
    lui $t0, %hi(saucer_packet)
    lw $t0, %lo(saucer_packet)($t0)
    beq $a0, $zero, .L800AC4C8
     addiu $t3, $t3, 0x1
    ori $t7, $zero, 0x20
    lui $t6, %hi(saucer_panel_glyphs)
    addiu $t6, $t6, %lo(saucer_panel_glyphs)
    lui $v0, 0x6400
    or $a3, $a3, $v0
    sll $a2, $a2, 16
    lui $t4, 0xFF
    ori $t4, $t4, 0xFFFF
    lui $t5, 0xFF00
    addiu $t1, $t0, 0x10
.L800AC428:
    andi $a0, $a0, 0xFF
    bne $a0, $t7, .L800AC43C
     lui $v0, 0x400
    j .L800AC4B8
     addiu $t2, $t2, 0x4
.L800AC43C:
    sw $v0, 0x0($t0)
    andi $v0, $t2, 0xFFFF
    or $v0, $a2, $v0
    addiu $a0, $a0, -0x10
    sll $a0, $a0, 3
    addu $a0, $a0, $t6
    sw $a3, -0xC($t1)
    sw $v0, -0x8($t1)
    lw $v0, 0x0($a0)
    lui $a1, %hi(saucer_order_table)
    lw $a1, %lo(saucer_order_table)($a1)
    sw $v0, -0x4($t1)
    lw $v0, 0x4($a0)
    nop
    sw $v0, 0x0($t1)
    addiu $t1, $t1, 0x14
    lw $v1, 0x0($t0)
    lw $v0, 0x4($a1)
    and $v1, $v1, $t5
    and $v0, $v0, $t4
    or $v1, $v1, $v0
    sw $v1, 0x0($t0)
    lw $v1, 0x4($a1)
    and $v0, $t0, $t4
    and $v1, $v1, $t5
    or $v1, $v1, $v0
    sw $v1, 0x4($a1)
    lbu $v0, 0x4($a0)
    addiu $t0, $t0, 0x14
    addu $v0, $t2, $v0
    addiu $t2, $v0, -0x1
.L800AC4B8:
    lbu $a0, 0x0($t3)
    nop
    bne $a0, $zero, .L800AC428
     addiu $t3, $t3, 0x1
.L800AC4C8:
    lui $a1, %hi(saucer_panel_draw_mode)
    addiu $a1, $a1, %lo(saucer_panel_draw_mode)
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    lw $a0, 0x8($a1)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    lui $a2, 0xFF00
    lui $a1, %hi(saucer_order_table)
    lw $a1, %lo(saucer_order_table)($a1)
    lw $v1, 0x0($t0)
    lw $v0, 0x4($a1)
    and $v1, $v1, $a2
    and $v0, $v0, $a0
    or $v1, $v1, $v0
    and $a0, $t0, $a0
    sw $v1, 0x0($t0)
    lw $v0, 0x4($a1)
    addiu $t0, $t0, 0xC
    lui $at, %hi(saucer_packet)
    sw $t0, %lo(saucer_packet)($at)
    and $v0, $v0, $a2
    or $v0, $v0, $a0
    jr $ra
     sw $v0, 0x4($a1)

# @routine snobo2 800AC538 DrawPanelFrame
# WHAT IT DOES: Draws the frame of a panel, which darkens what lies under it.
# HOW: Four bent lines and four dots are the light edge with its round corners, two bent lines and a dot the dark one
#      that gives it depth. The panel grows from its middle.
# Entry: the fast RAM with place and size, how far the panel has grown, up to 256, the ordering table.
# Exit: the packets are linked in. The values at 0 and 0x88 to 0x97 of the fast RAM are changed.
.section .text.DrawPanelFrame, "ax", @progbits
.globl DrawPanelFrame
DrawPanelFrame:
    addiu $sp, $sp, -0x68
    sw $s0, 0x40($sp)
    addu $s0, $a0, $zero
    addu $t1, $a1, $zero
    sw $fp, 0x60($sp)
    addu $fp, $a2, $zero
    sw $ra, 0x64($sp)
    sw $s7, 0x5C($sp)
    sw $s6, 0x58($sp)
    sw $s5, 0x54($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    lhu $a3, 0x84($s0)
    lui $t0, %hi(saucer_packet)
    lw $t0, %lo(saucer_packet)($t0)
    sll $a3, $a3, 16
    sra $v0, $a3, 16
    mult $v0, $t1
    lhu $s6, 0x80($s0)
    lui $v0, 0xE0
    ori $v0, $v0, 0xE0E0
    addu $a1, $t0, $zero
    sra $a3, $a3, 17
    lhu $t0, 0x86($s0)
    addu $s6, $s6, $a3
    sw $v0, 0x0($s0)
    sll $t0, $t0, 16
    sra $v0, $t0, 16
    sra $t0, $t0, 17
    mflo $v1
    sra $t2, $v1, 8
    sra $v1, $v1, 9
    subu $s6, $s6, $v1
    addu $t2, $s6, $t2
    addiu $t3, $t2, -0x1
    sh $s6, 0x10($sp)
    sh $s6, 0x88($s0)
    sw $t3, 0x30($sp)
    lhu $t3, 0x30($sp)
    mult $v0, $t1
    sw $t2, 0x28($sp)
    sh $t3, 0x18($sp)
    sh $t3, 0x90($s0)
    sh $t3, 0x8C($s0)
    addiu $t3, $s6, -0x1
    sw $t3, 0x38($sp)
    lhu $s2, 0x82($s0)
    lhu $t3, 0x38($sp)
    addu $s2, $s2, $t0
    sh $t3, 0x94($s0)
    mflo $v0
    sra $t2, $v0, 8
    sra $v0, $v0, 9
    subu $s2, $s2, $v0
    addiu $v0, $s2, -0x2
    addiu $s1, $s2, -0x1
    addu $s5, $s2, $t2
    sh $v0, 0x8E($s0)
    sh $v0, 0x8A($s0)
    sh $s1, 0x96($s0)
    jal DrawPanelLine
     sh $s1, 0x92($s0)
    addu $a0, $s0, $zero
    addu $a1, $v0, $zero
    addu $a2, $fp, $zero
    addiu $s4, $s5, -0x1
    lw $t3, 0x28($sp)
    lhu $s3, 0x28($sp)
    addu $s7, $s2, $zero
    sh $s1, 0x8A($s0)
    addiu $v1, $t3, 0x1
    sh $s3, 0x8C($s0)
    sh $s3, 0x88($s0)
    sh $v1, 0x94($s0)
    sh $v1, 0x90($s0)
    sh $s4, 0x20($sp)
    sh $s4, 0x92($s0)
    sh $s4, 0x8E($s0)
    jal DrawPanelLine
     sh $s7, 0x96($s0)
    addiu $v1, $s5, 0x1
    addu $a0, $s0, $zero
    addu $a1, $v0, $zero
    addu $a2, $fp, $zero
    sh $s3, 0x88($s0)
    sh $s6, 0x90($s0)
    sh $s6, 0x8C($s0)
    lhu $t3, 0x18($sp)
    addu $s1, $s5, $zero
    sh $s1, 0x8E($s0)
    sh $s1, 0x8A($s0)
    sh $v1, 0x96($s0)
    sh $v1, 0x92($s0)
    jal DrawPanelLine
     sh $t3, 0x94($s0)
    addiu $v1, $s6, -0x2
    addu $a0, $s0, $zero
    addu $a1, $v0, $zero
    addu $a2, $fp, $zero
    lhu $v0, 0x38($sp)
    sh $v1, 0x94($s0)
    sh $v1, 0x90($s0)
    sh $s1, 0x8A($s0)
    sh $s7, 0x92($s0)
    sh $s7, 0x8E($s0)
    sh $s4, 0x96($s0)
    sh $v0, 0x8C($s0)
    jal DrawPanelLine
     sh $v0, 0x88($s0)
    addu $a0, $s0, $zero
    addu $a1, $v0, $zero
    addu $a2, $fp, $zero
    sh $s6, 0x88($s0)
    jal DrawPanelDot
     sh $s7, 0x8A($s0)
    addu $a0, $s0, $zero
    addu $a1, $v0, $zero
    lhu $t3, 0x18($sp)
    addu $a2, $fp, $zero
    jal DrawPanelDot
     sh $t3, 0x88($s0)
    addu $a0, $s0, $zero
    addu $a1, $v0, $zero
    addu $a2, $fp, $zero
    jal DrawPanelDot
     sh $s4, 0x8A($s0)
    addu $a0, $s0, $zero
    addu $a1, $v0, $zero
    addu $a2, $fp, $zero
    jal DrawPanelDot
     sh $s6, 0x88($s0)
    lui $v1, 0x20
    ori $v1, $v1, 0x2020
    addu $a0, $s0, $zero
    addu $a1, $v0, $zero
    addu $a2, $fp, $zero
    addiu $s1, $s6, 0x1
    sw $v1, 0x0($s0)
    sh $s6, 0x8C($s0)
    sh $s6, 0x88($s0)
    sh $s1, 0x90($s0)
    lw $t3, 0x28($sp)
    addiu $s3, $s2, 0x1
    sh $s3, 0x8E($s0)
    sh $s7, 0x96($s0)
    sh $s7, 0x92($s0)
    addiu $v0, $t3, -0x2
    sh $v0, 0x94($s0)
    addiu $v0, $s5, -0x2
    jal DrawPanelLine
     sh $v0, 0x8A($s0)
    addiu $s5, $s5, 0x2
    addu $a0, $s0, $zero
    addu $a1, $v0, $zero
    addu $a2, $fp, $zero
    lw $t3, 0x28($sp)
    addiu $v0, $s6, 0x2
    addiu $v1, $t3, 0x2
    sh $v0, 0x88($s0)
    lhu $t3, 0x18($sp)
    addiu $v0, $s2, 0x2
    sh $t3, 0x8C($s0)
    sh $v1, 0x94($s0)
    sh $v1, 0x90($s0)
    sh $s5, 0x8E($s0)
    sh $s5, 0x8A($s0)
    sh $s4, 0x92($s0)
    jal DrawPanelLine
     sh $v0, 0x96($s0)
    addu $a0, $s0, $zero
    addu $a1, $v0, $zero
    addu $a2, $fp, $zero
    sh $s1, 0x88($a0)
    jal DrawPanelDot
     sh $s3, 0x8A($a0)
    addu $t0, $v0, $zero
    lui $v1, 0x6240
    ori $v1, $v1, 0x2020
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    lui $v0, 0x300
    sll $s2, $s2, 16
    sra $s2, $s2, 16
    andi $s1, $s1, 0xFFFF
    sll $s4, $s4, 16
    sra $s4, $s4, 16
    subu $s4, $s4, $s2
    lw $t3, 0x30($sp)
    sll $s4, $s4, 16
    subu $a1, $t3, $s6
    sw $v0, 0x0($t0)
    addiu $v0, $s2, 0x1
    sll $v0, $v0, 16
    or $v0, $v0, $s1
    sw $v0, 0x8($t0)
    andi $v0, $a1, 0xFFFF
    or $s4, $s4, $v0
    sw $v1, 0x4($t0)
    lw $v1, 0x0($t0)
    lui $a1, 0xFF00
    sw $s4, 0xC($t0)
    lw $v0, 0x0($fp)
    and $v1, $v1, $a1
    and $v0, $v0, $a0
    or $v1, $v1, $v0
    and $a0, $t0, $a0
    sw $v1, 0x0($t0)
    lw $v0, 0x0($fp)
    addiu $t0, $t0, 0x10
    lui $at, %hi(saucer_packet)
    sw $t0, %lo(saucer_packet)($at)
    and $v0, $v0, $a1
    or $v0, $v0, $a0
    sw $v0, 0x0($fp)
    lw $ra, 0x64($sp)
    lw $fp, 0x60($sp)
    lw $s7, 0x5C($sp)
    lw $s6, 0x58($sp)
    lw $s5, 0x54($sp)
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine snobo2 800AC8CC DrawPanelLine
# WHAT IT DOES: Draws a line through the four corners in the fast RAM.
# HOW: One packet of the kind that joins any number of corners, in one colour, closed by the word that ends such a
#      line.
# Entry: the fast RAM with corners and colour, the packet, the ordering table. Exit: the next packet.
.section .text.DrawPanelLine, "ax", @progbits
.globl DrawPanelLine
DrawPanelLine:
    lui $t0, 0x5555
    ori $t0, $t0, 0x5555
    lui $a3, 0xFF
    lui $v0, 0x600
    lui $v1, 0x4C00
    sw $v0, 0x0($a1)
    lw $v0, 0x0($a0)
    ori $a3, $a3, 0xFFFF
    or $v0, $v0, $v1
    sw $v0, 0x4($a1)
    lh $v0, 0x8A($a0)
    lhu $v1, 0x88($a0)
    sll $v0, $v0, 16
    or $v0, $v0, $v1
    sw $v0, 0x8($a1)
    lh $v0, 0x8E($a0)
    lhu $v1, 0x8C($a0)
    sll $v0, $v0, 16
    or $v0, $v0, $v1
    sw $v0, 0xC($a1)
    lh $v0, 0x92($a0)
    lhu $v1, 0x90($a0)
    sll $v0, $v0, 16
    or $v0, $v0, $v1
    sw $v0, 0x10($a1)
    lh $v0, 0x96($a0)
    lhu $v1, 0x94($a0)
    sll $v0, $v0, 16
    or $v0, $v0, $v1
    lw $v1, 0x0($a1)
    lui $a0, 0xFF00
    sw $t0, 0x18($a1)
    sw $v0, 0x14($a1)
    lw $v0, 0x0($a2)
    and $v1, $v1, $a0
    and $v0, $v0, $a3
    or $v1, $v1, $v0
    sw $v1, 0x0($a1)
    lw $v0, 0x0($a2)
    and $a3, $a1, $a3
    and $v0, $v0, $a0
    or $v0, $v0, $a3
    sw $v0, 0x0($a2)
    jr $ra
     addiu $v0, $a1, 0x1C

# @routine snobo2 800AC980 DrawPanelDot
# WHAT IT DOES: Draws a dot at the first corner in the fast RAM.
# HOW: One packet for a single pixel in the colour that is there.
# Entry: the fast RAM with corner and colour, the packet, the ordering table. Exit: the next packet.
.section .text.DrawPanelDot, "ax", @progbits
.globl DrawPanelDot
DrawPanelDot:
    lui $a3, 0xFF
    ori $a3, $a3, 0xFFFF
    lui $v0, 0x200
    sw $v0, 0x0($a1)
    lw $v0, 0x0($a0)
    lui $v1, 0x6800
    or $v0, $v0, $v1
    sw $v0, 0x4($a1)
    lh $v0, 0x8A($a0)
    lhu $v1, 0x88($a0)
    sll $v0, $v0, 16
    or $v0, $v0, $v1
    lw $v1, 0x0($a1)
    lui $a0, 0xFF00
    sw $v0, 0x8($a1)
    lw $v0, 0x0($a2)
    and $v1, $v1, $a0
    and $v0, $v0, $a3
    or $v1, $v1, $v0
    sw $v1, 0x0($a1)
    lw $v0, 0x0($a2)
    and $a3, $a1, $a3
    and $v0, $v0, $a0
    or $v0, $v0, $a3
    sw $v0, 0x0($a2)
    jr $ra
     addiu $v0, $a1, 0xC
