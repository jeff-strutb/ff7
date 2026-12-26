# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo 800A9DB4 InitFigurePage
# WHAT IT DOES: Makes the packet that sets the texture page with the figures.
# HOW: The page lies at 384, 256 in the video memory and has 16 colours. Drawing on the picture that is shown is
#      allowed. What draws figures copies this packet behind its own ones.
# Entry: nothing. Exit: figure_page_packet.
.section .text.InitFigurePage, "ax", @progbits
.globl InitFigurePage
InitFigurePage:
    addiu $sp, $sp, -0x20
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x180
    sw $ra, 0x18($sp)
    jal GetTPage
     ori $a3, $zero, 0x100
    lui $a0, %hi(figure_page_packet)
    addiu $a0, $a0, %lo(figure_page_packet)
    ori $a1, $zero, 0x1
    addu $a2, $zero, $zero
    andi $a3, $v0, 0xFFFF
    jal SetDrawMode
     sw $zero, 0x10($sp)
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo 800A9DFC AdvanceRaceTime
# WHAT IT DOES: Lets the race's clock run on by a sixtieth of a second.
# HOW: The time has a digit in four bits. 0.0167 seconds are added digit by digit. The tens of the seconds go to 5.
# Entry: the time. Exit: the new time.
.section .text.AdvanceRaceTime, "ax", @progbits
.globl AdvanceRaceTime
AdvanceRaceTime:
    andi $a2, $a1, 0xF
    addiu $v1, $a2, 0x7
    sltiu $v0, $v1, 0xA
    bne $v0, $zero, .L800A9E1C
     addiu $sp, $sp, -0x28
    addiu $v1, $a2, -0x3
    j .L800A9E20
     ori $a2, $zero, 0x7
.L800A9E1C:
    ori $a2, $zero, 0x6
.L800A9E20:
    addiu $v0, $zero, -0x10
    and $a1, $a1, $v0
    andi $v0, $v1, 0xF
    or $a1, $a1, $v0
    srl $v0, $a1, 4
    andi $v0, $v0, 0xF
    addu $v1, $v0, $a2
    sltiu $v0, $v1, 0xA
    bne $v0, $zero, .L800A9E50
     ori $a2, $zero, 0x1
    addiu $v1, $v1, -0xA
    ori $a2, $zero, 0x2
.L800A9E50:
    addiu $v0, $zero, -0xF1
    and $a1, $a1, $v0
    andi $v0, $v1, 0xF
    sll $v0, $v0, 4
    or $a1, $a1, $v0
    srl $v0, $a1, 8
    addiu $a3, $zero, -0xF01
    and $a1, $a1, $a3
    andi $v0, $v0, 0xF
    addu $v0, $v0, $a2
    andi $v0, $v0, 0xF
    sll $v0, $v0, 8
    or $a1, $a1, $v0
    srl $v1, $v0, 8
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L800A9FE4
     addiu $v0, $v1, -0xA
    and $a1, $a1, $a3
    andi $v0, $v0, 0xF
    sll $v0, $v0, 8
    or $a1, $a1, $v0
    lui $a2, 0xFFFF
    ori $a2, $a2, 0xFFF
    srl $v0, $a1, 12
    and $a1, $a1, $a2
    andi $v0, $v0, 0xF
    addiu $v0, $v0, 0x1
    andi $v0, $v0, 0xF
    sll $v0, $v0, 12
    or $a1, $a1, $v0
    srl $v1, $v0, 12
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L800A9FE4
     addiu $v0, $v1, -0xA
    and $a1, $a1, $a2
    andi $v0, $v0, 0xF
    sll $v0, $v0, 12
    or $a1, $a1, $v0
    lui $a2, 0xFFF0
    ori $a2, $a2, 0xFFFF
    srl $v0, $a1, 16
    and $a1, $a1, $a2
    andi $v0, $v0, 0xF
    addiu $v0, $v0, 0x1
    andi $v0, $v0, 0xF
    sll $v0, $v0, 16
    or $a1, $a1, $v0
    srl $v1, $v0, 16
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L800A9FE4
     addiu $v0, $v1, -0xA
    and $a1, $a1, $a2
    andi $v0, $v0, 0xF
    sll $v0, $v0, 16
    or $a1, $a1, $v0
    lui $a2, 0xFF0F
    ori $a2, $a2, 0xFFFF
    srl $v0, $a1, 20
    and $a1, $a1, $a2
    andi $v0, $v0, 0xF
    addiu $v0, $v0, 0x1
    andi $v0, $v0, 0xF
    sll $v0, $v0, 20
    or $a1, $a1, $v0
    srl $v1, $v0, 20
    slti $v0, $v1, 0x6
    bne $v0, $zero, .L800A9FE4
     addiu $v0, $v1, -0x6
    and $a1, $a1, $a2
    andi $v0, $v0, 0xF
    sll $v0, $v0, 20
    or $a1, $a1, $v0
    lui $a2, 0xF0FF
    ori $a2, $a2, 0xFFFF
    srl $v0, $a1, 24
    and $a1, $a1, $a2
    andi $v0, $v0, 0xF
    addiu $v0, $v0, 0x1
    andi $v0, $v0, 0xF
    sll $v0, $v0, 24
    or $a1, $a1, $v0
    srl $v1, $v0, 24
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L800A9FE4
     addiu $v0, $v1, -0xA
    and $a1, $a1, $a2
    andi $v0, $v0, 0xF
    sll $v0, $v0, 24
    or $a1, $a1, $v0
    lui $v1, 0xFFF
    ori $v1, $v1, 0xFFFF
    srl $v0, $a1, 28
    and $a1, $a1, $v1
    addiu $v0, $v0, 0x1
    sll $v0, $v0, 28
    or $a1, $a1, $v0
    srl $v0, $a1, 28
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L800A9FE4
     nop
    and $a1, $a1, $v1
.L800A9FE4:
    sw $a1, 0x0($a0)
    addu $v0, $a0, $zero
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine snobo 800A9FF8 DrawClockFigures
# WHAT IT DOES: Draws the race's clock.
# HOW: First the three marks between the digits, then six digits from the hundredths up to the tens of the minutes, each
#      at its own distance from the left edge. Last comes the packet that sets the page, which is drawn first.
# Entry: the time, the place on the screen. Exit: the packets are linked in.
.section .text.DrawClockFigures, "ax", @progbits
.globl DrawClockFigures
DrawClockFigures:
    addiu $sp, $sp, -0x30
    sw $s5, 0x24($sp)
    addu $s5, $a0, $zero
    sll $a2, $a2, 16
    sw $s1, 0x14($sp)
    lui $s1, %hi(snowboard_packet)
    lw $s1, %lo(snowboard_packet)($s1)
    andi $a1, $a1, 0xFFFF
    sw $s4, 0x20($sp)
    or $s4, $a2, $a1
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    sw $s3, 0x1C($sp)
    lui $s3, %hi(clock_mark_widths)
    addiu $s3, $s3, %lo(clock_mark_widths)
    sw $s2, 0x18($sp)
    lui $s2, %hi(clock_mark_pictures)
    addiu $s2, $s2, %lo(clock_mark_pictures)
    sw $ra, 0x28($sp)
    addu $a0, $s1, $zero
.L800AA048:
    addiu $s1, $s1, 0x14
    lw $a2, 0x0($s3)
    addiu $s3, $s3, 0x4
    lhu $a1, 0x0($s2)
    addiu $s2, $s2, 0x2
    sll $v0, $s0, 1
    lui $at, %hi(clock_mark_places)
    addu $at, $at, $v0
    lhu $a3, %lo(clock_mark_places)($at)
    addiu $s0, $s0, 0x1
    jal DrawRaceFigure
     addu $a3, $s4, $a3
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800AA048
     addu $a0, $s1, $zero
    addu $s0, $zero, $zero
    srl $s3, $s5, 8
    lui $s2, %hi(clock_digit_places)
    addiu $s2, $s2, %lo(clock_digit_places)
.L800AA094:
    addiu $s1, $s1, 0x14
    andi $a1, $s3, 0xF
    sll $a1, $a1, 3
    ori $a2, $zero, 0x8
    lh $a3, 0x0($s2)
    addiu $s2, $s2, 0x2
    addiu $s0, $s0, 0x1
    sra $s3, $s3, 4
    jal DrawRaceFigure
     addu $a3, $s4, $a3
    slti $v0, $s0, 0x6
    bne $v0, $zero, .L800AA094
     addu $a0, $s1, $zero
    lui $a1, %hi(figure_page_packet)
    addiu $a1, $a1, %lo(figure_page_packet)
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    lw $a0, 0x8($a1)
    sw $v0, 0x0($s1)
    sw $v1, 0x4($s1)
    sw $a0, 0x8($s1)
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    lui $a2, 0xFF00
    lui $a1, %hi(snowboard_order_table)
    lw $a1, %lo(snowboard_order_table)($a1)
    lw $v1, 0x0($s1)
    lw $v0, 0x4($a1)
    and $v1, $v1, $a2
    and $v0, $v0, $a0
    or $v1, $v1, $v0
    sw $v1, 0x0($s1)
    addiu $v1, $s1, 0xC
    lw $v0, 0x4($a1)
    and $a0, $s1, $a0
    lui $at, %hi(snowboard_packet)
    sw $v1, %lo(snowboard_packet)($at)
    and $v0, $v0, $a2
    or $v0, $v0, $a0
    sw $v0, 0x4($a1)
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

# @routine snobo 800AA15C DrawRaceFigure
# WHAT IT DOES: Draws one figure, 11 pixels high.
# HOW: The packet is written in whole words: a rectangle of any size in the picture's own colours, with the figures'
#      palette always the same. It goes into the ordering table one place behind the front.
# Entry: the packet, the place in the texture page, the width, the place on the screen. Exit: the packet is linked in.
.section .text.DrawRaceFigure, "ax", @progbits
.globl DrawRaceFigure
DrawRaceFigure:
    lui $t0, 0xFF
    ori $t0, $t0, 0xFFFF
    lui $v0, 0x400
    sw $v0, 0x0($a0)
    lui $v0, 0x6500
    sw $v0, 0x4($a0)
    lui $v0, 0x7840
    or $a1, $a1, $v0
    andi $a2, $a2, 0xFFFF
    lui $v0, 0xB
    sw $a1, 0xC($a0)
    lui $a1, %hi(snowboard_order_table)
    lw $a1, %lo(snowboard_order_table)($a1)
    lw $v1, 0x0($a0)
    or $a2, $a2, $v0
    sw $a2, 0x10($a0)
    lui $a2, 0xFF00
    sw $a3, 0x8($a0)
    lw $v0, 0x4($a1)
    and $v1, $v1, $a2
    and $v0, $v0, $t0
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    lw $v0, 0x4($a1)
    and $a0, $a0, $t0
    and $v0, $v0, $a2
    or $v0, $v0, $a0
    jr $ra
     sw $v0, 0x4($a1)

# @routine snobo 800AA1D0 DrawRaceSpeed
# WHAT IT DOES: Draws the speed, with the signs before and behind it.
# HOW: The speed has a digit in four bits. A digit in front is left out while it is 0, but the last one is always drawn.
# Entry: the speed, the place on the screen. Exit: the packets are linked in.
.section .text.DrawRaceSpeed, "ax", @progbits
.globl DrawRaceSpeed
DrawRaceSpeed:
    addu $t9, $a0, $zero
    sll $a2, $a2, 16
    andi $a1, $a1, 0xFFFF
    or $t8, $a2, $a1
    lui $t7, %hi(snowboard_packet)
    lw $t7, %lo(snowboard_packet)($t7)
    addu $a3, $zero, $zero
    ori $t1, $zero, 0x8
    andi $t3, $t9, 0xFFFF
    lui $t5, 0x400
    lui $t4, 0x6500
    lui $t0, 0xFF
    ori $t0, $t0, 0xFFFF
    lui $t2, 0xFF00
    addiu $a2, $t7, -0x14
.L800AA20C:
    srav $v0, $t3, $t1
    andi $v1, $v0, 0xF
    andi $v0, $a3, 0xFFFF
    bne $v0, $zero, .L800AA228
     addu $a1, $t7, $zero
    beq $v1, $zero, .L800AA294
     addiu $v0, $t1, -0x4
.L800AA228:
    addiu $a2, $a2, 0x14
    addiu $t7, $t7, 0x14
    lui $a0, 0xB
    ori $a0, $a0, 0x8
    sll $v0, $v1, 3
    lui $v1, 0x7840
    or $v0, $v0, $v1
    sw $t5, 0x0($a2)
    sw $a0, 0x10($a2)
    lui $a0, %hi(snowboard_order_table)
    lw $a0, %lo(snowboard_order_table)($a0)
    lw $v1, 0x0($a2)
    ori $a3, $zero, 0x1
    sw $t4, 0x4($a2)
    sw $t8, 0x8($a2)
    sw $v0, 0xC($a2)
    lw $v0, 0x4($a0)
    and $v1, $v1, $t2
    and $v0, $v0, $t0
    or $v1, $v1, $v0
    sw $v1, 0x0($a2)
    lw $v0, 0x4($a0)
    and $a1, $a1, $t0
    and $v0, $v0, $t2
    or $v0, $v0, $a1
    sw $v0, 0x4($a0)
    addiu $v0, $t1, -0x4
.L800AA294:
    addu $t1, $v0, $zero
    sll $v0, $v0, 16
    bgtz $v0, .L800AA20C
     addiu $t8, $t8, 0x8
    addu $a0, $t7, $zero
    addiu $t7, $t7, 0x14
    lui $a1, 0xB
    ori $a1, $a1, 0x8
    lui $a3, 0xFF
    ori $a3, $a3, 0xFFFF
    addu $a2, $t7, $zero
    addiu $t7, $t7, 0x14
    lui $t5, 0x7840
    ori $t5, $t5, 0xC00
    lui $t4, 0xB
    ori $t4, $t4, 0x1E
    lui $t6, 0x7840
    ori $t6, $t6, 0xC20
    lui $t2, 0x400
    lui $t1, 0x6500
    andi $v0, $t9, 0xF
    sll $v0, $v0, 3
    lui $v1, 0x7840
    or $v0, $v0, $v1
    lui $t0, 0xFF00
    lui $t3, 0xB
    sw $t2, 0x0($a0)
    sw $a1, 0x10($a0)
    lui $a1, %hi(snowboard_order_table)
    lw $a1, %lo(snowboard_order_table)($a1)
    lw $v1, 0x0($a0)
    ori $t3, $t3, 0x24
    sw $t1, 0x4($a0)
    sw $t8, 0x8($a0)
    sw $v0, 0xC($a0)
    lw $v0, 0x4($a1)
    and $v1, $v1, $t0
    and $v0, $v0, $a3
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    lw $v0, 0x4($a1)
    and $a0, $a0, $a3
    and $v0, $v0, $t0
    or $v0, $v0, $a0
    sw $v0, 0x4($a1)
    sw $t2, 0x0($a2)
    lui $a0, %hi(snowboard_order_table)
    lw $a0, %lo(snowboard_order_table)($a0)
    lw $v1, 0x0($a2)
    addiu $v0, $t8, 0xA
    sw $t1, 0x4($a2)
    sw $v0, 0x8($a2)
    sw $t5, 0xC($a2)
    sw $t4, 0x10($a2)
    lw $v0, 0x4($a0)
    and $v1, $v1, $t0
    and $v0, $v0, $a3
    or $v1, $v1, $v0
    sw $v1, 0x0($a2)
    lw $v0, 0x4($a0)
    and $a2, $a2, $a3
    and $v0, $v0, $t0
    or $v0, $v0, $a2
    sw $v0, 0x4($a0)
    addu $a0, $t7, $zero
    addiu $v0, $t8, -0x38
    sw $t2, 0x0($a0)
    lui $a1, %hi(snowboard_order_table)
    lw $a1, %lo(snowboard_order_table)($a1)
    lw $v1, 0x0($a0)
    addiu $t7, $t7, 0x14
    sw $t1, 0x4($a0)
    sw $v0, 0x8($a0)
    sw $t6, 0xC($a0)
    sw $t3, 0x10($a0)
    lw $v0, 0x4($a1)
    and $v1, $v1, $t0
    and $v0, $v0, $a3
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    lw $v0, 0x4($a1)
    and $a0, $a0, $a3
    and $v0, $v0, $t0
    or $v0, $v0, $a0
    sw $v0, 0x4($a1)
    lui $a1, %hi(figure_page_packet)
    addiu $a1, $a1, %lo(figure_page_packet)
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    lw $a0, 0x8($a1)
    sw $v0, 0x0($t7)
    sw $v1, 0x4($t7)
    sw $a0, 0x8($t7)
    lui $a0, %hi(snowboard_order_table)
    lw $a0, %lo(snowboard_order_table)($a0)
    lw $v1, 0x0($t7)
    lw $v0, 0x4($a0)
    and $v1, $v1, $t0
    and $v0, $v0, $a3
    or $v1, $v1, $v0
    sw $v1, 0x0($t7)
    addiu $v1, $t7, 0xC
    lw $v0, 0x4($a0)
    and $a3, $t7, $a3
    lui $at, %hi(snowboard_packet)
    sw $v1, %lo(snowboard_packet)($at)
    and $v0, $v0, $t0
    or $v0, $v0, $a3
    jr $ra
     sw $v0, 0x4($a0)

# @routine snobo 800AA44C DrawRacePause
# WHAT IT DOES: Darkens the picture and shows the word for a pause in the middle.
# HOW: The word gets brighter and darker again in 32 frames.
# Entry: nothing. Exit: the packets are linked in.
.section .text.DrawRacePause, "ax", @progbits
.globl DrawRacePause
DrawRacePause:
    lui $v0, %hi(snowboard_frame)
    lbu $v0, %lo(snowboard_frame)($v0)
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(snowboard_packet)
    lw $s0, %lo(snowboard_packet)($s0)
    andi $v1, $v0, 0x1F
    addu $a3, $v1, $zero
    sltiu $v0, $a3, 0x11
    bne $v0, $zero, .L800AA480
     sw $ra, 0x14($sp)
    ori $v0, $zero, 0x20
    subu $a3, $v0, $v1
.L800AA480:
    sll $v0, $a3, 1
    addiu $a3, $v0, 0x40
    lui $t2, 0xFFFA
    ori $t2, $t2, 0xFFE5
    lui $t1, 0x7840
    ori $t1, $t1, 0xC44
    lui $t0, 0xD
    ori $t0, $t0, 0x36
    addu $a1, $s0, $zero
    lui $v0, 0x400
    andi $a3, $a3, 0xFF
    sll $v1, $a3, 16
    sw $v0, 0x0($s0)
    sll $v0, $a3, 8
    lui $a2, 0x6400
    or $v0, $v0, $a2
    or $v1, $v1, $v0
    lui $a0, %hi(snowboard_order_table)
    lw $a0, %lo(snowboard_order_table)($a0)
    or $v1, $v1, $a3
    sw $v1, 0x4($s0)
    sw $t2, 0x8($s0)
    sw $t1, 0xC($s0)
    sw $t0, 0x10($s0)
    jal AddPrim
     addiu $s0, $s0, 0x14
    lui $a2, 0xFF88
    ori $a2, $a2, 0xFF60
    lui $v1, 0xF0
    ori $v1, $v1, 0x140
    addu $a1, $s0, $zero
    lui $v0, 0x300
    sw $v0, 0x0($s0)
    lui $a0, %hi(snowboard_order_table)
    lw $a0, %lo(snowboard_order_table)($a0)
    lui $v0, 0x6200
    sw $v0, 0x4($s0)
    sw $a2, 0x8($s0)
    sw $v1, 0xC($s0)
    jal AddPrim
     addiu $s0, $s0, 0x10
    lui $a1, %hi(figure_page_packet)
    addiu $a1, $a1, %lo(figure_page_packet)
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    lw $a0, 0x8($a1)
    sw $v0, 0x0($s0)
    sw $v1, 0x4($s0)
    sw $a0, 0x8($s0)
    addu $a1, $s0, $zero
    lui $a0, %hi(snowboard_order_table)
    lw $a0, %lo(snowboard_order_table)($a0)
    jal AddPrim
     addiu $s0, $s0, 0xC
    lui $at, %hi(snowboard_packet)
    sw $s0, %lo(snowboard_packet)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800AA574 ConvertToDecimal
# WHAT IT DOES: Turns a number into one with a decimal digit in four bits, for the screen.
# HOW: Adds the entries of decimal_powers, the powers of two in that form, for the bits that are set.
# Entry: the number. Exit: its digits.
.section .text.ConvertToDecimal, "ax", @progbits
.globl ConvertToDecimal
ConvertToDecimal:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    addu $a0, $zero, $zero
    sw $s1, 0x14($sp)
    lui $s1, %hi(decimal_powers)
    addiu $s1, $s1, %lo(decimal_powers)
    andi $v0, $s0, 0xFFFF
    beq $v0, $zero, .L800AA5C8
     sw $ra, 0x18($sp)
.L800AA59C:
    andi $v0, $s0, 0x1
    beq $v0, $zero, .L800AA5BC
     andi $v0, $s0, 0xFFFF
    lhu $a1, 0x0($s1)
    jal AddDecimals
     andi $a0, $a0, 0xFFFF
    addu $a0, $v0, $zero
    andi $v0, $s0, 0xFFFF
.L800AA5BC:
    srl $s0, $v0, 1
    bne $s0, $zero, .L800AA59C
     addiu $s1, $s1, 0x2
.L800AA5C8:
    andi $v0, $a0, 0xFFFF
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo 800AA5E4 AddDecimals
# WHAT IT DOES: Adds two numbers that have a decimal digit in four bits.
# HOW: Goes through the four digits from the lowest up. A sum of ten or more loses ten and gives one to the next
#      digit; what is left over after the fourth is lost.
# Entry: the numbers. Exit: the sum.
.section .text.AddDecimals, "ax", @progbits
.globl AddDecimals
AddDecimals:
    addu $t0, $zero, $zero
    addu $a2, $zero, $zero
    addu $a3, $zero, $zero
    andi $a0, $a0, 0xFFFF
    andi $a1, $a1, 0xFFFF
    ori $t1, $zero, 0xFFF6
.L800AA5FC:
    sll $v0, $a3, 16
    sra $v0, $v0, 16
    srav $v1, $a0, $v0
    andi $v1, $v1, 0xF
    srav $v0, $a1, $v0
    andi $v0, $v0, 0xF
    addu $v1, $v1, $v0
    addu $a2, $a2, $v1
    addu $v1, $a2, $zero
    sltiu $v0, $v1, 0xA
    bne $v0, $zero, .L800AA638
     nop
    addu $v1, $a2, $t1
    j .L800AA63C
     ori $a2, $zero, 0x1
.L800AA638:
    addu $a2, $zero, $zero
.L800AA63C:
    andi $v0, $v1, 0xFFFF
    sllv $v0, $v0, $a3
    or $t0, $t0, $v0
    addiu $v0, $a3, 0x4
    addu $a3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xD
    bne $v0, $zero, .L800AA5FC
     nop
    jr $ra
     andi $v0, $t0, 0xFFFF
