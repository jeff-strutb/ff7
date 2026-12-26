# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine condor 800BA804 DrawFortMessage
# WHAT IT DOES: Draws the window of a message with its text.
# HOW: The window and the text are the same two pictures as those of the hiring, so their size and their place in the
#      texture are set each time. They stand at the height fort_message_y, not at the one given.
# Entry: the height at which the message comes to rest. Exit: fort_message_rest_y is that height.
.section .text.DrawFortMessage, "ax", @progbits
.globl DrawFortMessage
DrawFortMessage:
    addiu $sp, $sp, -0x50
    lui $a1, %hi(D_8010BD76)
    addiu $a1, $a1, %lo(D_8010BD76)
    addiu $t2, $a1, -0x6
    lui $v1, %hi(D_8010BD70)
    lhu $v1, %lo(D_8010BD70)($v1)
    addu $t1, $zero, $zero
    lui $at, %hi(fort_message_rest_y)
    sh $a0, %lo(fort_message_rest_y)($at)
    lui $a0, %hi(fort_view_x)
    lhu $a0, %lo(fort_view_x)($a0)
    ori $v0, $zero, 0x10
    lui $at, %hi(D_8010BD8E)
    sh $v0, %lo(D_8010BD8E)($at)
    lui $at, %hi(D_8010BD72)
    sh $v0, %lo(D_8010BD72)($at)
    ori $v0, $zero, 0x2
    lui $at, %hi(D_8010BD74)
    sh $v0, %lo(D_8010BD74)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_8010BD90)
    sh $v0, %lo(D_8010BD90)($at)
    lui $v0, %hi(D_80120C2C)
    addiu $v0, $v0, %lo(D_80120C2C)
    sw $ra, 0x48($sp)
    sll $v1, $v1, 4
    addu $t0, $v1, $v0
    addiu $v0, $v0, 0x69BC
    addu $a3, $v1, $v0
    lui $v1, %hi(fort_view_y)
    lhu $v1, %lo(fort_view_y)($v1)
    lui $v0, %hi(fort_message_y)
    lhu $v0, %lo(fort_message_y)($v0)
    addiu $a0, $a0, 0x20
    sh $a0, 0x0($a1)
    lui $at, %hi(D_8010BD92)
    sh $a0, %lo(D_8010BD92)($at)
    addu $v1, $v1, $v0
    addiu $v0, $v1, -0x8
    addiu $v1, $v1, 0x6
    lui $at, %hi(D_8010BD78)
    sh $v0, %lo(D_8010BD78)($at)
    lui $at, %hi(D_8010BD94)
    sh $v1, %lo(D_8010BD94)($at)
.L800BA8B4:
    lhu $v0, 0x2($t2)
    nop
    beq $v0, $zero, .L800BA908
     addu $v1, $zero, $zero
    addiu $a2, $t1, -0x78
    addiu $a1, $a3, 0xD
    addiu $a0, $t0, 0xD
.L800BA8D0:
    addu $v0, $v1, $zero
    sb $v0, -0x1($a1)
    sb $v0, -0x1($a0)
    sb $a2, 0x0($a1)
    sb $a2, 0x0($a0)
    addiu $a0, $a0, 0x10
    addiu $t0, $t0, 0x10
    addiu $a1, $a1, 0x10
    lhu $v0, 0x2($t2)
    addiu $v1, $v1, 0x10
    sll $v0, $v0, 4
    slt $v0, $v1, $v0
    bne $v0, $zero, .L800BA8D0
     addiu $a3, $a3, 0x10
.L800BA908:
    lhu $v0, 0x4($t2)
    addiu $t1, $t1, 0x10
    sll $v0, $v0, 4
    slt $v0, $t1, $v0
    bne $v0, $zero, .L800BA8B4
     nop
    lui $v0, %hi(D_8010BD8C)
    lhu $v0, %lo(D_8010BD8C)($v0)
    lui $v1, %hi(D_80120C2C)
    addiu $v1, $v1, %lo(D_80120C2C)
    sll $v0, $v0, 4
    addu $t1, $v0, $v1
    addiu $v1, $v1, 0x69BC
    addu $a3, $v0, $v1
    lui $v0, %hi(D_8010BD90)
    lhu $v0, %lo(D_8010BD90)($v0)
    lui $t2, %hi(D_8010BD8C)
    addiu $t2, $t2, %lo(D_8010BD8C)
    beq $v0, $zero, .L800BA9C4
     addu $t0, $zero, $zero
.L800BA958:
    lhu $v0, 0x2($t2)
    nop
    beq $v0, $zero, .L800BA9AC
     addu $v1, $zero, $zero
    addiu $a2, $t0, -0x20
    addiu $a1, $a3, 0xD
    addiu $a0, $t1, 0xD
.L800BA974:
    addu $v0, $v1, $zero
    sb $v0, -0x1($a1)
    sb $v0, -0x1($a0)
    sb $a2, 0x0($a1)
    sb $a2, 0x0($a0)
    addiu $a0, $a0, 0x10
    addiu $t1, $t1, 0x10
    addiu $a1, $a1, 0x10
    lhu $v0, 0x2($t2)
    addiu $v1, $v1, 0x10
    sll $v0, $v0, 4
    slt $v0, $v1, $v0
    bne $v0, $zero, .L800BA974
     addiu $a3, $a3, 0x10
.L800BA9AC:
    lhu $v0, 0x4($t2)
    addiu $t0, $t0, 0x10
    sll $v0, $v0, 4
    slt $v0, $t0, $v0
    bne $v0, $zero, .L800BA958
     nop
.L800BA9C4:
    lui $a1, %hi(D_8010BD8C)
    addiu $a1, $a1, %lo(D_8010BD8C)
    lui $a3, %hi(fort_current_buffer)
    lw $a3, %lo(fort_current_buffer)($a3)
    lui $a2, %hi(D_8010BD98)
    lw $a2, %lo(D_8010BD98)($a2)
    nop
    beq $a2, $zero, .L800BAA20
     addiu $a0, $a3, 0x70
    lui $v0, %hi(D_8010BD92)
    lhu $v0, %lo(D_8010BD92)($v0)
    lhu $v1, 0x0($a2)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_8010BD92)
    sh $v0, %lo(D_8010BD92)($at)
    lui $v0, %hi(D_8010BD94)
    lhu $v0, %lo(D_8010BD94)($v0)
    lhu $v1, 0x2($a2)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_8010BD94)
    sh $v0, %lo(D_8010BD94)($at)
.L800BAA20:
    addu $t2, $zero, $zero
    lhu $v0, 0x0($a1)
    lui $v1, %hi(D_8010BD90)
    lhu $v1, %lo(D_8010BD90)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800BAAF8
     addu $a3, $v0, $a3
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
.L800BAA5C:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800BAAE0
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800BAA70:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800BAA70
     addiu $a3, $a3, 0x10
.L800BAAE0:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800BAA5C
     nop
.L800BAAF8:
    jal AddPrim
     addiu $a1, $a1, 0x10
    lui $a1, %hi(D_8010BD70)
    addiu $a1, $a1, %lo(D_8010BD70)
    lui $a3, %hi(fort_current_buffer)
    lw $a3, %lo(fort_current_buffer)($a3)
    lui $a2, %hi(D_8010BD7C)
    lw $a2, %lo(D_8010BD7C)($a2)
    nop
    beq $a2, $zero, .L800BAB5C
     addiu $a0, $a3, 0x70
    lui $v0, %hi(D_8010BD76)
    lhu $v0, %lo(D_8010BD76)($v0)
    lhu $v1, 0x0($a2)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_8010BD76)
    sh $v0, %lo(D_8010BD76)($at)
    lui $v0, %hi(D_8010BD78)
    lhu $v0, %lo(D_8010BD78)($v0)
    lhu $v1, 0x2($a2)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_8010BD78)
    sh $v0, %lo(D_8010BD78)($at)
.L800BAB5C:
    addu $t2, $zero, $zero
    lhu $v0, 0x0($a1)
    lui $v1, %hi(D_8010BD74)
    lhu $v1, %lo(D_8010BD74)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800BAC34
     addu $a3, $v0, $a3
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
.L800BAB98:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800BAC1C
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800BABAC:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800BABAC
     addiu $a3, $a3, 0x10
.L800BAC1C:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800BAB98
     nop
.L800BAC34:
    jal AddPrim
     addiu $a1, $a1, 0x10
    lw $ra, 0x48($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine condor 800BAC4C DrawFortPictureAtHeight
# WHAT IT DOES: Draws a picture at a height of the screen.
# HOW: Sets the picture's height on the map from the view; its place from the left stays.
# Entry: the picture's number, the height. Exit: nothing.
.section .text.DrawFortPictureAtHeight, "ax", @progbits
.globl DrawFortPictureAtHeight
DrawFortPictureAtHeight:
    addiu $sp, $sp, -0x28
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(fort_view_y)
    lhu $v0, %lo(fort_view_y)($v0)
    andi $a0, $a0, 0xFFFF
    sw $ra, 0x20($sp)
    addu $v0, $v0, $a1
    lui $at, %hi(D_8010BB9C)
    addiu $at, $at, %lo(D_8010BB9C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(fort_pictures)
    addiu $v1, $v1, %lo(fort_pictures)
    addu $a1, $v0, $v1
    lui $v0, %hi(fort_current_buffer)
    lw $v0, %lo(fort_current_buffer)($v0)
    lw $a0, 0xC($a1)
    nop
    beq $a0, $zero, .L800BACE0
     addiu $t2, $v0, 0x70
    lhu $v0, 0x6($a1)
    lhu $v1, 0x0($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($a1)
    lhu $v0, 0x8($a1)
    lhu $v1, 0x2($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x8($a1)
.L800BACE0:
    addu $t1, $zero, $zero
    lhu $v0, 0x0($a1)
    lui $v1, %hi(fort_current_buffer)
    lw $v1, %lo(fort_current_buffer)($v1)
    lhu $a0, 0x4($a1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $a0, $zero, .L800BADBC
     addu $a2, $v0, $v1
    lui $t0, 0xFF
    ori $t0, $t0, 0xFFFF
    lui $t5, 0xFF00
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
.L800BAD20:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800BADA4
     addu $a0, $zero, $zero
    addiu $a3, $a2, 0xA
.L800BAD34:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a0
    subu $v0, $v0, $t4
    sh $v0, -0x2($a3)
    lhu $v0, 0x8($a1)
    addiu $a0, $a0, 0x10
    addu $v0, $v0, $t1
    subu $v0, $v0, $t3
    sh $v0, 0x0($a3)
    addiu $a3, $a3, 0x10
    lw $v0, 0x0($a2)
    lw $v1, 0x0($t2)
    and $v0, $v0, $t5
    and $v1, $v1, $t0
    or $v0, $v0, $v1
    sw $v0, 0x0($a2)
    lw $v0, 0x0($t2)
    and $v1, $a2, $t0
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($t2)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a0, $v0
    bne $v0, $zero, .L800BAD34
     addiu $a2, $a2, 0x10
.L800BADA4:
    lhu $v0, 0x4($a1)
    addiu $t1, $t1, 0x10
    sll $v0, $v0, 4
    slt $v0, $t1, $v0
    bne $v0, $zero, .L800BAD20
     nop
.L800BADBC:
    addu $a0, $t2, $zero
    jal AddPrim
     addiu $a1, $a1, 0x10
    lw $ra, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine condor 800BADD8 DrawFortPictureAt
# WHAT IT DOES: Draws a picture at a place of the screen.
# HOW: Sets the picture's place on the map from the view.
# Entry: the picture's number, the place. Exit: nothing.
.section .text.DrawFortPictureAt, "ax", @progbits
.globl DrawFortPictureAt
DrawFortPictureAt:
    addiu $sp, $sp, -0x28
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    sll $a3, $v0, 3
    subu $a3, $a3, $v0
    sll $a3, $a3, 2
    lui $v0, %hi(fort_view_x)
    lhu $v0, %lo(fort_view_x)($v0)
    lui $v1, %hi(fort_view_y)
    lhu $v1, %lo(fort_view_y)($v1)
    andi $a0, $a0, 0xFFFF
    sw $ra, 0x20($sp)
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    lui $at, %hi(D_8010BB9A)
    addiu $at, $at, %lo(D_8010BB9A)
    addu $at, $at, $a3
    sh $v0, 0x0($at)
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_8010BB9C)
    addiu $at, $at, %lo(D_8010BB9C)
    addu $at, $at, $a3
    sh $v1, 0x0($at)
    lui $v1, %hi(fort_pictures)
    addiu $v1, $v1, %lo(fort_pictures)
    addu $a1, $v0, $v1
    lui $v0, %hi(fort_current_buffer)
    lw $v0, %lo(fort_current_buffer)($v0)
    lw $a0, 0xC($a1)
    nop
    beq $a0, $zero, .L800BAE88
     addiu $t2, $v0, 0x70
    lhu $v0, 0x6($a1)
    lhu $v1, 0x0($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($a1)
    lhu $v0, 0x8($a1)
    lhu $v1, 0x2($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x8($a1)
.L800BAE88:
    addu $t1, $zero, $zero
    lhu $v0, 0x0($a1)
    lui $v1, %hi(fort_current_buffer)
    lw $v1, %lo(fort_current_buffer)($v1)
    lhu $a0, 0x4($a1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $a0, $zero, .L800BAF64
     addu $a2, $v0, $v1
    lui $t0, 0xFF
    ori $t0, $t0, 0xFFFF
    lui $t5, 0xFF00
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
.L800BAEC8:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800BAF4C
     addu $a0, $zero, $zero
    addiu $a3, $a2, 0xA
.L800BAEDC:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a0
    subu $v0, $v0, $t4
    sh $v0, -0x2($a3)
    lhu $v0, 0x8($a1)
    addiu $a0, $a0, 0x10
    addu $v0, $v0, $t1
    subu $v0, $v0, $t3
    sh $v0, 0x0($a3)
    addiu $a3, $a3, 0x10
    lw $v0, 0x0($a2)
    lw $v1, 0x0($t2)
    and $v0, $v0, $t5
    and $v1, $v1, $t0
    or $v0, $v0, $v1
    sw $v0, 0x0($a2)
    lw $v0, 0x0($t2)
    and $v1, $a2, $t0
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($t2)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a0, $v0
    bne $v0, $zero, .L800BAEDC
     addiu $a2, $a2, 0x10
.L800BAF4C:
    lhu $v0, 0x4($a1)
    addiu $t1, $t1, 0x10
    sll $v0, $v0, 4
    slt $v0, $t1, $v0
    bne $v0, $zero, .L800BAEC8
     nop
.L800BAF64:
    addu $a0, $t2, $zero
    jal AddPrim
     addiu $a1, $a1, 0x10
    lw $ra, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine condor 800BAF80 DrawFortButtonPrompt
# WHAT IT DOES: Draws the two blinking button prompts side by side.
# HOW: Every 16 frames the two pictures change between two parts of the texture, one the other way round.
# Entry: the height on the screen. Exit: nothing.
.section .text.DrawFortButtonPrompt, "ax", @progbits
.globl DrawFortButtonPrompt
DrawFortButtonPrompt:
    lui $v0, %hi(fort_blink_time)
    lhu $v0, %lo(fort_blink_time)($v0)
    addiu $sp, $sp, -0x78
    sw $s0, 0x70($sp)
    addu $s0, $a0, $zero
    srl $v0, $v0, 4
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800BB050
     sw $ra, 0x74($sp)
    lui $v0, %hi(D_8010BDE0)
    lhu $v0, %lo(D_8010BDE0)($v0)
    lui $v1, %hi(D_80120C2C)
    addiu $v1, $v1, %lo(D_80120C2C)
    sll $v0, $v0, 4
    addu $t1, $v0, $v1
    addiu $v1, $v1, 0x69BC
    addu $a3, $v0, $v1
    lui $v0, %hi(D_8010BDE4)
    lhu $v0, %lo(D_8010BDE4)($v0)
    lui $t2, %hi(D_8010BDE0)
    addiu $t2, $t2, %lo(D_8010BDE0)
    beq $v0, $zero, .L800BB0F4
     addu $t0, $zero, $zero
.L800BAFDC:
    lhu $v0, 0x2($t2)
    nop
    beq $v0, $zero, .L800BB030
     addu $v1, $zero, $zero
    addiu $a2, $t0, -0x58
    addiu $a1, $a3, 0xD
    addiu $a0, $t1, 0xD
.L800BAFF8:
    addiu $v0, $v1, -0x10
    sb $v0, -0x1($a1)
    sb $v0, -0x1($a0)
    sb $a2, 0x0($a1)
    sb $a2, 0x0($a0)
    addiu $a0, $a0, 0x10
    addiu $t1, $t1, 0x10
    addiu $a1, $a1, 0x10
    lhu $v0, 0x2($t2)
    addiu $v1, $v1, 0x10
    sll $v0, $v0, 4
    slt $v0, $v1, $v0
    bne $v0, $zero, .L800BAFF8
     addiu $a3, $a3, 0x10
.L800BB030:
    lhu $v0, 0x4($t2)
    addiu $t0, $t0, 0x10
    sll $v0, $v0, 4
    slt $v0, $t0, $v0
    beq $v0, $zero, .L800BB0F4
     nop
    j .L800BAFDC
     nop
.L800BB050:
    lui $v0, %hi(D_8010BDE0)
    lhu $v0, %lo(D_8010BDE0)($v0)
    lui $v1, %hi(D_80120C2C)
    addiu $v1, $v1, %lo(D_80120C2C)
    sll $v0, $v0, 4
    addu $t1, $v0, $v1
    addiu $v1, $v1, 0x69BC
    addu $a3, $v0, $v1
    lui $v0, %hi(D_8010BDE4)
    lhu $v0, %lo(D_8010BDE4)($v0)
    lui $t2, %hi(D_8010BDE0)
    addiu $t2, $t2, %lo(D_8010BDE0)
    beq $v0, $zero, .L800BB0F4
     addu $t0, $zero, $zero
.L800BB088:
    lhu $v0, 0x2($t2)
    nop
    beq $v0, $zero, .L800BB0DC
     addu $v1, $zero, $zero
    addiu $a2, $t0, -0x48
    addiu $a1, $a3, 0xD
    addiu $a0, $t1, 0xD
.L800BB0A4:
    addiu $v0, $v1, -0x10
    sb $v0, -0x1($a1)
    sb $v0, -0x1($a0)
    sb $a2, 0x0($a1)
    sb $a2, 0x0($a0)
    addiu $a0, $a0, 0x10
    addiu $t1, $t1, 0x10
    addiu $a1, $a1, 0x10
    lhu $v0, 0x2($t2)
    addiu $v1, $v1, 0x10
    sll $v0, $v0, 4
    slt $v0, $v1, $v0
    bne $v0, $zero, .L800BB0A4
     addiu $a3, $a3, 0x10
.L800BB0DC:
    lhu $v0, 0x4($t2)
    addiu $t0, $t0, 0x10
    sll $v0, $v0, 4
    slt $v0, $t0, $v0
    bne $v0, $zero, .L800BB088
     nop
.L800BB0F4:
    lui $v0, %hi(fort_blink_time)
    lhu $v0, %lo(fort_blink_time)($v0)
    nop
    srl $v0, $v0, 4
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800BB1BC
     nop
    lui $v0, %hi(D_8010C128)
    lhu $v0, %lo(D_8010C128)($v0)
    lui $v1, %hi(D_80120C2C)
    addiu $v1, $v1, %lo(D_80120C2C)
    sll $v0, $v0, 4
    addu $t1, $v0, $v1
    addiu $v1, $v1, 0x69BC
    addu $a3, $v0, $v1
    lui $v0, %hi(D_8010C12C)
    lhu $v0, %lo(D_8010C12C)($v0)
    lui $t2, %hi(D_8010C128)
    addiu $t2, $t2, %lo(D_8010C128)
    beq $v0, $zero, .L800BB260
     addu $t0, $zero, $zero
.L800BB148:
    lhu $v0, 0x2($t2)
    nop
    beq $v0, $zero, .L800BB19C
     addu $v1, $zero, $zero
    addiu $a2, $t0, -0x48
    addiu $a1, $a3, 0xD
    addiu $a0, $t1, 0xD
.L800BB164:
    addiu $v0, $v1, -0x20
    sb $v0, -0x1($a1)
    sb $v0, -0x1($a0)
    sb $a2, 0x0($a1)
    sb $a2, 0x0($a0)
    addiu $a0, $a0, 0x10
    addiu $t1, $t1, 0x10
    addiu $a1, $a1, 0x10
    lhu $v0, 0x2($t2)
    addiu $v1, $v1, 0x10
    sll $v0, $v0, 4
    slt $v0, $v1, $v0
    bne $v0, $zero, .L800BB164
     addiu $a3, $a3, 0x10
.L800BB19C:
    lhu $v0, 0x4($t2)
    addiu $t0, $t0, 0x10
    sll $v0, $v0, 4
    slt $v0, $t0, $v0
    beq $v0, $zero, .L800BB260
     nop
    j .L800BB148
     nop
.L800BB1BC:
    lui $v0, %hi(D_8010C128)
    lhu $v0, %lo(D_8010C128)($v0)
    lui $v1, %hi(D_80120C2C)
    addiu $v1, $v1, %lo(D_80120C2C)
    sll $v0, $v0, 4
    addu $t1, $v0, $v1
    addiu $v1, $v1, 0x69BC
    addu $a3, $v0, $v1
    lui $v0, %hi(D_8010C12C)
    lhu $v0, %lo(D_8010C12C)($v0)
    lui $t2, %hi(D_8010C128)
    addiu $t2, $t2, %lo(D_8010C128)
    beq $v0, $zero, .L800BB260
     addu $t0, $zero, $zero
.L800BB1F4:
    lhu $v0, 0x2($t2)
    nop
    beq $v0, $zero, .L800BB248
     addu $v1, $zero, $zero
    addiu $a2, $t0, -0x58
    addiu $a1, $a3, 0xD
    addiu $a0, $t1, 0xD
.L800BB210:
    addiu $v0, $v1, -0x20
    sb $v0, -0x1($a1)
    sb $v0, -0x1($a0)
    sb $a2, 0x0($a1)
    sb $a2, 0x0($a0)
    addiu $a0, $a0, 0x10
    addiu $t1, $t1, 0x10
    addiu $a1, $a1, 0x10
    lhu $v0, 0x2($t2)
    addiu $v1, $v1, 0x10
    sll $v0, $v0, 4
    slt $v0, $v1, $v0
    bne $v0, $zero, .L800BB210
     addiu $a3, $a3, 0x10
.L800BB248:
    lhu $v0, 0x4($t2)
    addiu $t0, $t0, 0x10
    sll $v0, $v0, 4
    slt $v0, $t0, $v0
    bne $v0, $zero, .L800BB1F4
     nop
.L800BB260:
    lui $a2, %hi(D_8010BDE6)
    addiu $a2, $a2, %lo(D_8010BDE6)
    addiu $a1, $a2, -0x6
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
    lui $t1, %hi(fort_current_buffer)
    lw $t1, %lo(fort_current_buffer)($t1)
    addiu $t0, $t4, 0x88
    addu $a3, $s0, $t3
    sh $t0, 0x0($a2)
    lui $v1, %hi(D_8010BDEC)
    lw $v1, %lo(D_8010BDEC)($v1)
    lui $at, %hi(D_8010BDE8)
    sh $a3, %lo(D_8010BDE8)($at)
    beq $v1, $zero, .L800BB2CC
     addiu $a0, $t1, 0x70
    lhu $v0, 0x0($v1)
    nop
    addu $v0, $t0, $v0
    sh $v0, 0x0($a2)
    lhu $v0, 0x2($v1)
    nop
    addu $v0, $a3, $v0
    lui $at, %hi(D_8010BDE8)
    sh $v0, %lo(D_8010BDE8)($at)
.L800BB2CC:
    addu $t2, $zero, $zero
    lhu $v0, -0x6($a2)
    lui $v1, %hi(D_8010BDE4)
    lhu $v1, %lo(D_8010BDE4)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800BB394
     addu $a3, $v0, $t1
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
.L800BB2F8:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800BB37C
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800BB30C:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800BB30C
     addiu $a3, $a3, 0x10
.L800BB37C:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800BB2F8
     nop
.L800BB394:
    jal AddPrim
     addiu $a1, $a1, 0x10
    lui $a2, %hi(D_8010C12E)
    addiu $a2, $a2, %lo(D_8010C12E)
    addiu $a1, $a2, -0x6
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
    lui $t1, %hi(fort_current_buffer)
    lw $t1, %lo(fort_current_buffer)($t1)
    addiu $t0, $t4, 0x98
    addu $a3, $s0, $t3
    sh $t0, 0x0($a2)
    lui $v1, %hi(D_8010C134)
    lw $v1, %lo(D_8010C134)($v1)
    lui $at, %hi(D_8010C130)
    sh $a3, %lo(D_8010C130)($at)
    beq $v1, $zero, .L800BB408
     addiu $a0, $t1, 0x70
    lhu $v0, 0x0($v1)
    nop
    addu $v0, $t0, $v0
    sh $v0, 0x0($a2)
    lhu $v0, 0x2($v1)
    nop
    addu $v0, $a3, $v0
    lui $at, %hi(D_8010C130)
    sh $v0, %lo(D_8010C130)($at)
.L800BB408:
    addu $t2, $zero, $zero
    lhu $v0, -0x6($a2)
    lui $v1, %hi(D_8010C12C)
    lhu $v1, %lo(D_8010C12C)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800BB4D0
     addu $a3, $v0, $t1
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
.L800BB434:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800BB4B8
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800BB448:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800BB448
     addiu $a3, $a3, 0x10
.L800BB4B8:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800BB434
     nop
.L800BB4D0:
    jal AddPrim
     addiu $a1, $a1, 0x10
    lw $ra, 0x74($sp)
    lw $s0, 0x70($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine condor 800BB4EC DrawFortStatus
# WHAT IT DOES: Draws the status of the battle over the map: the gauge at the left edge, the speed, a notice, the windows
#      of the hiring, the question and the message of the first part.
# HOW: The gauge shows how far the enemy has come, 0 to 96, with six pieces of 16; from 88 on a warning blinks and
#      sounds. The speed is shown by three marks that are dark or bright. A notice dims the map, shows its text and the
#      unit's name, and ends by itself after 480 frames.
# Entry: nothing. Exit: fort_notice and fort_paused are 0 when the notice ends.
.section .text.DrawFortStatus, "ax", @progbits
.globl DrawFortStatus
DrawFortStatus:
    addiu $sp, $sp, -0x208
    lui $v1, %hi(fort_phase)
    lw $v1, %lo(fort_phase)($v1)
    ori $v0, $zero, 0x1
    sw $ra, 0x204($sp)
    sw $s2, 0x200($sp)
    sw $s1, 0x1FC($sp)
    beq $v1, $v0, .L800BC1D4
     sw $s0, 0x1F8($sp)
    lui $v1, %hi(fort_state)
    lw $v1, %lo(fort_state)($v1)
    ori $v0, $zero, 0xE
    beq $v1, $v0, .L800BC1D4
     nop
    lui $v0, %hi(fort_enemy_advance)
    lw $v0, %lo(fort_enemy_advance)($v0)
    nop
    slti $v0, $v0, 0x58
    bne $v0, $zero, .L800BB6D4
     nop
    lui $v0, %hi(fort_outcome)
    lh $v0, %lo(fort_outcome)($v0)
    nop
    bne $v0, $zero, .L800BB6D4
     nop
    lui $v1, %hi(fort_warning_time)
    lw $v1, %lo(fort_warning_time)($v1)
    nop
    andi $v0, $v1, 0x8
    beq $v0, $zero, .L800BB6D4
     andi $v0, $v1, 0x7
    bne $v0, $zero, .L800BB598
     ori $v0, $zero, 0x28
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0xDE
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
.L800BB598:
    lui $a2, %hi(D_8010BEE2)
    addiu $a2, $a2, %lo(D_8010BEE2)
    addiu $a1, $a2, -0x6
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
    lui $t1, %hi(fort_current_buffer)
    lw $t1, %lo(fort_current_buffer)($t1)
    addiu $t0, $t4, 0xC
    addiu $a3, $t3, 0x53
    sh $t0, 0x0($a2)
    lui $v1, %hi(D_8010BEE8)
    lw $v1, %lo(D_8010BEE8)($v1)
    lui $at, %hi(D_8010BEE4)
    sh $a3, %lo(D_8010BEE4)($at)
    beq $v1, $zero, .L800BB604
     addiu $a0, $t1, 0x70
    lhu $v0, 0x0($v1)
    nop
    addu $v0, $t0, $v0
    sh $v0, 0x0($a2)
    lhu $v0, 0x2($v1)
    nop
    addu $v0, $a3, $v0
    lui $at, %hi(D_8010BEE4)
    sh $v0, %lo(D_8010BEE4)($at)
.L800BB604:
    addu $t2, $zero, $zero
    lhu $v0, -0x6($a2)
    lui $v1, %hi(D_8010BEE0)
    lhu $v1, %lo(D_8010BEE0)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800BB6CC
     addu $a3, $v0, $t1
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
.L800BB630:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800BB6B4
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800BB644:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800BB644
     addiu $a3, $a3, 0x10
.L800BB6B4:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800BB630
     nop
.L800BB6CC:
    jal AddPrim
     addiu $a1, $a1, 0x10
.L800BB6D4:
    lui $a2, %hi(D_8010BE8E)
    addiu $a2, $a2, %lo(D_8010BE8E)
    addiu $a1, $a2, -0x6
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
    lui $t1, %hi(fort_current_buffer)
    lw $t1, %lo(fort_current_buffer)($t1)
    addiu $t0, $t4, 0xC
    addiu $a3, $t3, 0x50
    sh $t0, 0x0($a2)
    lui $v1, %hi(D_8010BE94)
    lw $v1, %lo(D_8010BE94)($v1)
    lui $at, %hi(D_8010BE90)
    sh $a3, %lo(D_8010BE90)($at)
    beq $v1, $zero, .L800BB740
     addiu $a0, $t1, 0x70
    lhu $v0, 0x0($v1)
    nop
    addu $v0, $t0, $v0
    sh $v0, 0x0($a2)
    lhu $v0, 0x2($v1)
    nop
    addu $v0, $a3, $v0
    lui $at, %hi(D_8010BE90)
    sh $v0, %lo(D_8010BE90)($at)
.L800BB740:
    addu $t2, $zero, $zero
    lhu $v0, -0x6($a2)
    lui $v1, %hi(D_8010BE8C)
    lhu $v1, %lo(D_8010BE8C)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800BB808
     addu $a3, $v0, $t1
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
.L800BB76C:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800BB7F0
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800BB780:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800BB780
     addiu $a3, $a3, 0x10
.L800BB7F0:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800BB76C
     nop
.L800BB808:
    jal AddPrim
     addiu $a1, $a1, 0x10
    lui $a2, %hi(D_8010BEAA)
    addiu $a2, $a2, %lo(D_8010BEAA)
    addiu $a1, $a2, -0x6
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
    lui $t1, %hi(fort_current_buffer)
    lw $t1, %lo(fort_current_buffer)($t1)
    addiu $t0, $t4, 0x10
    addiu $a3, $t3, 0x42
    sh $t0, 0x0($a2)
    lui $v1, %hi(D_8010BEB0)
    lw $v1, %lo(D_8010BEB0)($v1)
    lui $at, %hi(D_8010BEAC)
    sh $a3, %lo(D_8010BEAC)($at)
    beq $v1, $zero, .L800BB87C
     addiu $a0, $t1, 0x70
    lhu $v0, 0x0($v1)
    nop
    addu $v0, $t0, $v0
    sh $v0, 0x0($a2)
    lhu $v0, 0x2($v1)
    nop
    addu $v0, $a3, $v0
    lui $at, %hi(D_8010BEAC)
    sh $v0, %lo(D_8010BEAC)($at)
.L800BB87C:
    addu $t2, $zero, $zero
    lhu $v0, -0x6($a2)
    lui $v1, %hi(D_8010BEA8)
    lhu $v1, %lo(D_8010BEA8)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800BB944
     addu $a3, $v0, $t1
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
.L800BB8A8:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800BB92C
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800BB8BC:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800BB8BC
     addiu $a3, $a3, 0x10
.L800BB92C:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800BB8A8
     nop
.L800BB944:
    jal AddPrim
     addiu $a1, $a1, 0x10
    lui $a2, %hi(D_8010BEC6)
    addiu $a2, $a2, %lo(D_8010BEC6)
    addiu $a1, $a2, -0x6
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
    lui $t1, %hi(fort_current_buffer)
    lw $t1, %lo(fort_current_buffer)($t1)
    addiu $t0, $t4, 0x10
    addiu $a3, $t3, 0xB5
    sh $t0, 0x0($a2)
    lui $v1, %hi(D_8010BECC)
    lw $v1, %lo(D_8010BECC)($v1)
    lui $at, %hi(D_8010BEC8)
    sh $a3, %lo(D_8010BEC8)($at)
    beq $v1, $zero, .L800BB9B8
     addiu $a0, $t1, 0x70
    lhu $v0, 0x0($v1)
    nop
    addu $v0, $t0, $v0
    sh $v0, 0x0($a2)
    lhu $v0, 0x2($v1)
    nop
    addu $v0, $a3, $v0
    lui $at, %hi(D_8010BEC8)
    sh $v0, %lo(D_8010BEC8)($at)
.L800BB9B8:
    addu $t2, $zero, $zero
    lhu $v0, -0x6($a2)
    lui $v1, %hi(D_8010BEC4)
    lhu $v1, %lo(D_8010BEC4)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800BBA80
     addu $a3, $v0, $t1
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
.L800BB9E4:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800BBA68
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800BB9F8:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800BB9F8
     addiu $a3, $a3, 0x10
.L800BBA68:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800BB9E4
     nop
.L800BBA80:
    jal AddPrim
     addiu $a1, $a1, 0x10
    lui $a0, %hi(D_8010BEFE)
    addiu $a0, $a0, %lo(D_8010BEFE)
    lui $s0, %hi(fort_enemy_advance)
    lhu $s0, %lo(fort_enemy_advance)($s0)
    lui $v0, %hi(fort_view_x)
    lhu $v0, %lo(fort_view_x)($v0)
    lui $v1, %hi(fort_enemy_advance)
    lh $v1, %lo(fort_enemy_advance)($v1)
    addiu $v0, $v0, 0xC
    sh $v0, 0x0($a0)
    lui $at, %hi(D_8010BF1A)
    sh $v0, %lo(D_8010BF1A)($at)
    lui $at, %hi(D_8010BF36)
    sh $v0, %lo(D_8010BF36)($at)
    lui $at, %hi(D_8010BF52)
    sh $v0, %lo(D_8010BF52)($at)
    lui $at, %hi(D_8010BF6E)
    sh $v0, %lo(D_8010BF6E)($at)
    lui $at, %hi(D_8010BF8A)
    sh $v0, %lo(D_8010BF8A)($at)
    slti $v0, $v1, 0x10
    bne $v0, $zero, .L800BBC58
     slti $v0, $v1, 0x2
    addu $t0, $zero, $zero
    lui $v0, %hi(D_8010BEF8)
    lhu $v0, %lo(D_8010BEF8)($v0)
    lui $v1, %hi(D_80120C2C)
    addiu $v1, $v1, %lo(D_80120C2C)
    sll $v0, $v0, 4
    addu $t1, $v0, $v1
    addiu $v1, $v1, 0x69BC
    addu $a3, $v0, $v1
    lui $v0, %hi(D_8010BEFC)
    lhu $v0, %lo(D_8010BEFC)($v0)
    nop
    beq $v0, $zero, .L800BBB8C
     addiu $t2, $a0, -0x6
.L800BBB1C:
    lhu $v0, 0x2($t2)
    nop
    beq $v0, $zero, .L800BBB74
     addu $v1, $zero, $zero
    addiu $a2, $t0, 0x20
    addiu $a1, $a3, 0xD
    addiu $a0, $t1, 0xD
.L800BBB38:
    addiu $v1, $v1, 0x10
    addu $v0, $v1, $zero
    sb $v0, -0x1($a1)
    sb $v0, -0x1($a0)
    sb $a2, 0x0($a1)
    sb $a2, 0x0($a0)
    addiu $a0, $a0, 0x10
    addiu $t1, $t1, 0x10
    addiu $a1, $a1, 0x10
    lhu $v0, 0x2($t2)
    nop
    sll $v0, $v0, 4
    slt $v0, $v1, $v0
    bne $v0, $zero, .L800BBB38
     addiu $a3, $a3, 0x10
.L800BBB74:
    lhu $v0, 0x4($t2)
    addiu $t0, $t0, 0x10
    sll $v0, $v0, 4
    slt $v0, $t0, $v0
    bne $v0, $zero, .L800BBB1C
     nop
.L800BBB8C:
    ori $a0, $zero, 0x1F
    jal DrawFortPictureAtHeight
     ori $a1, $zero, 0xA3
    lui $v0, %hi(D_8010BF84)
    lhu $v0, %lo(D_8010BF84)($v0)
    lui $v1, %hi(D_80120C2C)
    addiu $v1, $v1, %lo(D_80120C2C)
    sll $v0, $v0, 4
    addu $t1, $v0, $v1
    addiu $v1, $v1, 0x69BC
    addu $a3, $v0, $v1
    lui $v0, %hi(D_8010BF88)
    lhu $v0, %lo(D_8010BF88)($v0)
    lui $t2, %hi(D_8010BF84)
    addiu $t2, $t2, %lo(D_8010BF84)
    beq $v0, $zero, .L800BBC40
     addu $t0, $zero, $zero
.L800BBBD0:
    lhu $v0, 0x2($t2)
    nop
    beq $v0, $zero, .L800BBC28
     addu $v1, $zero, $zero
    addiu $a2, $t0, 0x10
    addiu $a1, $a3, 0xD
    addiu $a0, $t1, 0xD
.L800BBBEC:
    addiu $v1, $v1, 0x10
    addu $v0, $v1, $zero
    sb $v0, -0x1($a1)
    sb $v0, -0x1($a0)
    sb $a2, 0x0($a1)
    sb $a2, 0x0($a0)
    addiu $a0, $a0, 0x10
    addiu $t1, $t1, 0x10
    addiu $a1, $a1, 0x10
    lhu $v0, 0x2($t2)
    nop
    sll $v0, $v0, 4
    slt $v0, $v1, $v0
    bne $v0, $zero, .L800BBBEC
     addiu $a3, $a3, 0x10
.L800BBC28:
    lhu $v0, 0x4($t2)
    addiu $t0, $t0, 0x10
    sll $v0, $v0, 4
    slt $v0, $t0, $v0
    bne $v0, $zero, .L800BBBD0
     nop
.L800BBC40:
    ori $a0, $zero, 0x24
    ori $a1, $zero, 0xB3
    subu $a1, $a1, $s0
    sll $a1, $a1, 16
    j .L800BBDC8
     sra $a1, $a1, 16
.L800BBC58:
    bne $v0, $zero, .L800BBD14
     nop
    addu $t0, $zero, $zero
    lui $v0, %hi(D_8010BEF8)
    lhu $v0, %lo(D_8010BEF8)($v0)
    lui $v1, %hi(D_80120C2C)
    addiu $v1, $v1, %lo(D_80120C2C)
    sll $v0, $v0, 4
    addu $t1, $v0, $v1
    addiu $v1, $v1, 0x69BC
    addu $a3, $v0, $v1
    lui $v0, %hi(D_8010BEFC)
    lhu $v0, %lo(D_8010BEFC)($v0)
    nop
    beq $v0, $zero, .L800BBD08
     addiu $t2, $a0, -0x6
.L800BBC98:
    lhu $v0, 0x2($t2)
    nop
    beq $v0, $zero, .L800BBCF0
     addu $v1, $zero, $zero
    addiu $a2, $t0, 0x2F
    addiu $a1, $a3, 0xD
    addiu $a0, $t1, 0xD
.L800BBCB4:
    addiu $v1, $v1, 0x10
    addu $v0, $v1, $zero
    sb $v0, -0x1($a1)
    sb $v0, -0x1($a0)
    sb $a2, 0x0($a1)
    sb $a2, 0x0($a0)
    addiu $a0, $a0, 0x10
    addiu $t1, $t1, 0x10
    addiu $a1, $a1, 0x10
    lhu $v0, 0x2($t2)
    nop
    sll $v0, $v0, 4
    slt $v0, $v1, $v0
    bne $v0, $zero, .L800BBCB4
     addiu $a3, $a3, 0x10
.L800BBCF0:
    lhu $v0, 0x4($t2)
    addiu $t0, $t0, 0x10
    sll $v0, $v0, 4
    slt $v0, $t0, $v0
    bne $v0, $zero, .L800BBC98
     nop
.L800BBD08:
    ori $a0, $zero, 0x1F
    jal DrawFortPictureAtHeight
     ori $a1, $zero, 0xB2
.L800BBD14:
    lui $v0, %hi(D_8010BF84)
    lhu $v0, %lo(D_8010BF84)($v0)
    lui $v1, %hi(D_80120C2C)
    addiu $v1, $v1, %lo(D_80120C2C)
    sll $v0, $v0, 4
    addu $t1, $v0, $v1
    addiu $v1, $v1, 0x69BC
    addu $a3, $v0, $v1
    lui $v0, %hi(D_8010BF88)
    lhu $v0, %lo(D_8010BF88)($v0)
    lui $t2, %hi(D_8010BF84)
    addiu $t2, $t2, %lo(D_8010BF84)
    beq $v0, $zero, .L800BBDC0
     addu $t0, $zero, $zero
    addu $t3, $s0, $zero
.L800BBD50:
    lhu $v0, 0x2($t2)
    nop
    beq $v0, $zero, .L800BBDA8
     addu $v1, $zero, $zero
    addu $a2, $t3, $t0
    addiu $a1, $a3, 0xD
    addiu $a0, $t1, 0xD
.L800BBD6C:
    addiu $v1, $v1, 0x10
    addu $v0, $v1, $zero
    sb $v0, -0x1($a1)
    sb $v0, -0x1($a0)
    sb $a2, 0x0($a1)
    sb $a2, 0x0($a0)
    addiu $a0, $a0, 0x10
    addiu $t1, $t1, 0x10
    addiu $a1, $a1, 0x10
    lhu $v0, 0x2($t2)
    nop
    sll $v0, $v0, 4
    slt $v0, $v1, $v0
    bne $v0, $zero, .L800BBD6C
     addiu $a3, $a3, 0x10
.L800BBDA8:
    lhu $v0, 0x4($t2)
    addiu $t0, $t0, 0x10
    sll $v0, $v0, 4
    slt $v0, $t0, $v0
    bne $v0, $zero, .L800BBD50
     nop
.L800BBDC0:
    ori $a0, $zero, 0x24
    ori $a1, $zero, 0xA3
.L800BBDC8:
    jal DrawFortPictureAtHeight
     addiu $s0, $s0, -0x10
    sll $v0, $s0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L800BBE00
     addiu $v1, $s0, -0x10
    ori $a0, $zero, 0x20
    ori $a1, $zero, 0xB3
    subu $a1, $a1, $s0
    sll $a1, $a1, 16
    jal DrawFortPictureAtHeight
     sra $a1, $a1, 16
    addiu $v1, $s0, -0x10
.L800BBE00:
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L800BBE28
     ori $a0, $zero, 0x21
    ori $a1, $zero, 0xB3
    subu $a1, $a1, $v1
    sll $a1, $a1, 16
    jal DrawFortPictureAtHeight
     sra $a1, $a1, 16
.L800BBE28:
    addiu $v1, $s0, -0x20
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L800BBE54
     ori $a0, $zero, 0x22
    ori $a1, $zero, 0xB3
    subu $a1, $a1, $v1
    sll $a1, $a1, 16
    jal DrawFortPictureAtHeight
     sra $a1, $a1, 16
.L800BBE54:
    addiu $v1, $s0, -0x30
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L800BBE80
     ori $a0, $zero, 0x23
    ori $a1, $zero, 0xB3
    subu $a1, $a1, $v1
    sll $a1, $a1, 16
    jal DrawFortPictureAtHeight
     sra $a1, $a1, 16
.L800BBE80:
    lui $v0, %hi(fort_speed)
    lh $v0, %lo(fort_speed)($v0)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L800BBF10
     ori $a1, $zero, 0xF2
    lui $v1, %hi(D_8010C162)
    lhu $v1, %lo(D_8010C162)($v1)
    lui $v0, %hi(D_8010C164)
    lhu $v0, %lo(D_8010C164)($v0)
    nop
    mult $v1, $v0
    ori $a0, $zero, 0x380
    ori $a1, $zero, 0xF0
    lui $v1, %hi(D_8010C160)
    lhu $v1, %lo(D_8010C160)($v1)
    lui $v0, %hi(D_80120C2C)
    addiu $v0, $v0, %lo(D_80120C2C)
    sll $v1, $v1, 4
    addu $s1, $v1, $v0
    addiu $v0, $v0, 0x69BC
    mflo $s2
    jal GetClut
     addu $s0, $v1, $v0
    addu $v1, $zero, $zero
    blez $s2, .L800BBF7C
     addu $a0, $v0, $zero
.L800BBEEC:
    sh $a0, 0xE($s0)
    sh $a0, 0xE($s1)
    addiu $s1, $s1, 0x10
    addiu $v1, $v1, 0x1
    slt $v0, $v1, $s2
    bne $v0, $zero, .L800BBEEC
     addiu $s0, $s0, 0x10
    j .L800BBF7C
     nop
.L800BBF10:
    lui $v1, %hi(D_8010C162)
    lhu $v1, %lo(D_8010C162)($v1)
    lui $v0, %hi(D_8010C164)
    lhu $v0, %lo(D_8010C164)($v0)
    nop
    mult $v1, $v0
    ori $a0, $zero, 0x380
    lui $v1, %hi(D_8010C160)
    lhu $v1, %lo(D_8010C160)($v1)
    lui $v0, %hi(D_80120C2C)
    addiu $v0, $v0, %lo(D_80120C2C)
    sll $v1, $v1, 4
    addu $s1, $v1, $v0
    addiu $v0, $v0, 0x69BC
    mflo $s2
    jal GetClut
     addu $s0, $v1, $v0
    addu $v1, $zero, $zero
    blez $s2, .L800BBF7C
     addu $a0, $v0, $zero
.L800BBF60:
    sh $a0, 0xE($s0)
    sh $a0, 0xE($s1)
    addiu $s1, $s1, 0x10
    addiu $v1, $v1, 0x1
    slt $v0, $v1, $s2
    bne $v0, $zero, .L800BBF60
     addiu $s0, $s0, 0x10
.L800BBF7C:
    lui $v0, %hi(fort_speed)
    lh $v0, %lo(fort_speed)($v0)
    nop
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L800BC00C
     ori $a1, $zero, 0xF2
    lui $v1, %hi(D_8010C17E)
    lhu $v1, %lo(D_8010C17E)($v1)
    lui $v0, %hi(D_8010C180)
    lhu $v0, %lo(D_8010C180)($v0)
    nop
    mult $v1, $v0
    ori $a0, $zero, 0x380
    ori $a1, $zero, 0xF0
    lui $v1, %hi(D_8010C17C)
    lhu $v1, %lo(D_8010C17C)($v1)
    lui $v0, %hi(D_80120C2C)
    addiu $v0, $v0, %lo(D_80120C2C)
    sll $v1, $v1, 4
    addu $s1, $v1, $v0
    addiu $v0, $v0, 0x69BC
    mflo $s2
    jal GetClut
     addu $s0, $v1, $v0
    addu $v1, $zero, $zero
    blez $s2, .L800BC078
     addu $a0, $v0, $zero
.L800BBFE8:
    sh $a0, 0xE($s0)
    sh $a0, 0xE($s1)
    addiu $s1, $s1, 0x10
    addiu $v1, $v1, 0x1
    slt $v0, $v1, $s2
    bne $v0, $zero, .L800BBFE8
     addiu $s0, $s0, 0x10
    j .L800BC078
     nop
.L800BC00C:
    lui $v1, %hi(D_8010C17E)
    lhu $v1, %lo(D_8010C17E)($v1)
    lui $v0, %hi(D_8010C180)
    lhu $v0, %lo(D_8010C180)($v0)
    nop
    mult $v1, $v0
    ori $a0, $zero, 0x380
    lui $v1, %hi(D_8010C17C)
    lhu $v1, %lo(D_8010C17C)($v1)
    lui $v0, %hi(D_80120C2C)
    addiu $v0, $v0, %lo(D_80120C2C)
    sll $v1, $v1, 4
    addu $s1, $v1, $v0
    addiu $v0, $v0, 0x69BC
    mflo $s2
    jal GetClut
     addu $s0, $v1, $v0
    addu $v1, $zero, $zero
    blez $s2, .L800BC078
     addu $a0, $v0, $zero
.L800BC05C:
    sh $a0, 0xE($s0)
    sh $a0, 0xE($s1)
    addiu $s1, $s1, 0x10
    addiu $v1, $v1, 0x1
    slt $v0, $v1, $s2
    bne $v0, $zero, .L800BC05C
     addiu $s0, $s0, 0x10
.L800BC078:
    lui $v0, %hi(fort_speed)
    lh $v0, %lo(fort_speed)($v0)
    nop
    slti $v0, $v0, 0x4
    bne $v0, $zero, .L800BC108
     ori $a1, $zero, 0xF2
    lui $v1, %hi(D_8010C19A)
    lhu $v1, %lo(D_8010C19A)($v1)
    lui $v0, %hi(D_8010C19C)
    lhu $v0, %lo(D_8010C19C)($v0)
    nop
    mult $v1, $v0
    ori $a0, $zero, 0x380
    ori $a1, $zero, 0xF0
    lui $v1, %hi(D_8010C198)
    lhu $v1, %lo(D_8010C198)($v1)
    lui $v0, %hi(D_80120C2C)
    addiu $v0, $v0, %lo(D_80120C2C)
    sll $v1, $v1, 4
    addu $s1, $v1, $v0
    addiu $v0, $v0, 0x69BC
    mflo $s2
    jal GetClut
     addu $s0, $v1, $v0
    addu $v1, $zero, $zero
    blez $s2, .L800BC174
     addu $a0, $v0, $zero
.L800BC0E4:
    sh $a0, 0xE($s0)
    sh $a0, 0xE($s1)
    addiu $s1, $s1, 0x10
    addiu $v1, $v1, 0x1
    slt $v0, $v1, $s2
    bne $v0, $zero, .L800BC0E4
     addiu $s0, $s0, 0x10
    j .L800BC178
     ori $a0, $zero, 0x38
.L800BC108:
    lui $v1, %hi(D_8010C19A)
    lhu $v1, %lo(D_8010C19A)($v1)
    lui $v0, %hi(D_8010C19C)
    lhu $v0, %lo(D_8010C19C)($v0)
    nop
    mult $v1, $v0
    ori $a0, $zero, 0x380
    lui $v1, %hi(D_8010C198)
    lhu $v1, %lo(D_8010C198)($v1)
    lui $v0, %hi(D_80120C2C)
    addiu $v0, $v0, %lo(D_80120C2C)
    sll $v1, $v1, 4
    addu $s1, $v1, $v0
    addiu $v0, $v0, 0x69BC
    mflo $s2
    jal GetClut
     addu $s0, $v1, $v0
    addu $v1, $zero, $zero
    blez $s2, .L800BC174
     addu $a0, $v0, $zero
.L800BC158:
    sh $a0, 0xE($s0)
    sh $a0, 0xE($s1)
    addiu $s1, $s1, 0x10
    addiu $v1, $v1, 0x1
    slt $v0, $v1, $s2
    bne $v0, $zero, .L800BC158
     addiu $s0, $s0, 0x10
.L800BC174:
    ori $a0, $zero, 0x38
.L800BC178:
    ori $a1, $zero, 0x118
    jal DrawFortPictureAt
     ori $a2, $zero, 0x88
    ori $a0, $zero, 0x34
    ori $a1, $zero, 0x120
    jal DrawFortPictureAt
     ori $a2, $zero, 0xB0
    ori $a0, $zero, 0x35
    ori $a1, $zero, 0x120
    jal DrawFortPictureAt
     ori $a2, $zero, 0xA8
    ori $a0, $zero, 0x36
    ori $a1, $zero, 0x120
    jal DrawFortPictureAt
     ori $a2, $zero, 0xA0
    ori $a0, $zero, 0x37
    ori $a1, $zero, 0x120
    jal DrawFortPictureAt
     ori $a2, $zero, 0x98
    ori $a0, $zero, 0x39
    ori $a1, $zero, 0x118
    jal DrawFortPictureAt
     ori $a2, $zero, 0xB8
.L800BC1D4:
    lui $v0, %hi(fort_notice)
    lh $v0, %lo(fort_notice)($v0)
    nop
    beq $v0, $zero, .L800BC5C8
     nop
    lui $v0, %hi(fort_paused)
    lh $v0, %lo(fort_paused)($v0)
    nop
    bne $v0, $zero, .L800BC280
     addu $v1, $v0, $zero
    lui $a0, %hi(fort_draw_buffer)
    lw $a0, %lo(fort_draw_buffer)($a0)
    addiu $v0, $v1, 0x1
    lui $at, %hi(fort_paused)
    sh $v0, %lo(fort_paused)($at)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 4
    subu $v0, $v0, $a0
    sll $v1, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80121EF0)
    addiu $at, $at, %lo(D_80121EF0)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sltiu $v0, $v0, 0x51
    bne $v0, $zero, .L800BC258
     ori $v0, $zero, 0x3
    ori $v0, $zero, 0x1
.L800BC258:
    lui $at, %hi(last_fort_fade)
    sh $v0, %lo(last_fort_fade)($at)
    ori $v0, $zero, 0x2
    lui $at, %hi(fort_fade)
    sh $v0, %lo(fort_fade)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_fade_second_buffer)
    sh $v0, %lo(fort_fade_second_buffer)($at)
    lui $at, %hi(fort_fade_first_buffer)
    sh $v0, %lo(fort_fade_first_buffer)($at)
.L800BC280:
    lui $v1, %hi(fort_state)
    lw $v1, %lo(fort_state)($v1)
    ori $v0, $zero, 0x11
    beq $v1, $v0, .L800BC29C
     nop
    jal DrawFortButtonPrompt
     ori $a0, $zero, 0x3F
.L800BC29C:
    lui $t0, %hi(D_8010BDAE)
    addiu $t0, $t0, %lo(D_8010BDAE)
    addiu $a1, $t0, 0x16
    lui $t3, %hi(fort_view_x)
    lhu $t3, %lo(fort_view_x)($t3)
    lui $t5, %hi(fort_view_y)
    lhu $t5, %lo(fort_view_y)($t5)
    lui $v1, %hi(fort_message_y)
    lhu $v1, %lo(fort_message_y)($v1)
    lui $t1, %hi(fort_current_buffer)
    lw $t1, %lo(fort_current_buffer)($t1)
    addiu $a3, $t3, 0x20
    addu $v1, $t5, $v1
    addiu $v0, $v1, -0x18
    addiu $v1, $v1, -0x15
    sh $a3, 0x0($t0)
    lui $a2, %hi(D_8010BDD0)
    lw $a2, %lo(D_8010BDD0)($a2)
    lui $at, %hi(D_8010BDB0)
    sh $v0, %lo(D_8010BDB0)($at)
    lui $at, %hi(D_8010BDCA)
    sh $a3, %lo(D_8010BDCA)($at)
    lui $at, %hi(D_8010BDCC)
    sh $v1, %lo(D_8010BDCC)($at)
    beq $a2, $zero, .L800BC32C
     addiu $a0, $t1, 0x70
    lhu $v0, 0x0($a2)
    nop
    addu $v0, $a3, $v0
    lui $at, %hi(D_8010BDCA)
    sh $v0, %lo(D_8010BDCA)($at)
    lhu $v0, 0x2($a2)
    nop
    addu $v0, $v1, $v0
    lui $at, %hi(D_8010BDCC)
    sh $v0, %lo(D_8010BDCC)($at)
.L800BC32C:
    addu $t2, $zero, $zero
    lhu $v0, 0x16($t0)
    lui $v1, %hi(D_8010BDC8)
    lhu $v1, %lo(D_8010BDC8)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800BC3FC
     addu $a3, $v0, $t1
    addu $t4, $t3, $zero
    addu $t3, $t5, $zero
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
.L800BC360:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800BC3E4
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800BC374:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800BC374
     addiu $a3, $a3, 0x10
.L800BC3E4:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800BC360
     nop
.L800BC3FC:
    jal AddPrim
     addiu $a1, $a1, 0x10
    lui $a1, %hi(D_8010BDA8)
    addiu $a1, $a1, %lo(D_8010BDA8)
    lui $a3, %hi(fort_current_buffer)
    lw $a3, %lo(fort_current_buffer)($a3)
    lui $a2, %hi(D_8010BDB4)
    lw $a2, %lo(D_8010BDB4)($a2)
    nop
    beq $a2, $zero, .L800BC460
     addiu $a0, $a3, 0x70
    lui $v0, %hi(D_8010BDAE)
    lhu $v0, %lo(D_8010BDAE)($v0)
    lhu $v1, 0x0($a2)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_8010BDAE)
    sh $v0, %lo(D_8010BDAE)($at)
    lui $v0, %hi(D_8010BDB0)
    lhu $v0, %lo(D_8010BDB0)($v0)
    lhu $v1, 0x2($a2)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_8010BDB0)
    sh $v0, %lo(D_8010BDB0)($at)
.L800BC460:
    addu $t2, $zero, $zero
    lhu $v0, 0x0($a1)
    lui $v1, %hi(D_8010BDAC)
    lhu $v1, %lo(D_8010BDAC)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800BC538
     addu $a3, $v0, $a3
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
.L800BC49C:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800BC520
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800BC4B0:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800BC4B0
     addiu $a3, $a3, 0x10
.L800BC520:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800BC49C
     nop
.L800BC538:
    jal AddPrim
     addiu $a1, $a1, 0x10
    jal DrawFortMessage
     ori $a0, $zero, 0x30
    lui $v0, %hi(fort_state_time)
    lhu $v0, %lo(fort_state_time)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_state_time)
    sh $v0, %lo(fort_state_time)($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1E0
    bne $v0, $zero, .L800BC5C8
     ori $v0, $zero, 0x1
    lui $a1, %hi(chosen_fort_unit)
    lh $a1, %lo(chosen_fort_unit)($a1)
    lui $at, %hi(fort_fade)
    sh $v0, %lo(fort_fade)($at)
    lui $at, %hi(fort_fade_second_buffer)
    sh $v0, %lo(fort_fade_second_buffer)($at)
    lui $at, %hi(fort_fade_first_buffer)
    sh $v0, %lo(fort_fade_first_buffer)($at)
    sll $v0, $a1, 4
    subu $v0, $v0, $a1
    sll $v0, $v0, 3
    lui $at, %hi(D_800BE8C6)
    addiu $at, $at, %lo(D_800BE8C6)
    addu $at, $at, $v0
    lh $a0, 0x0($at)
    lui $at, %hi(fort_notice)
    sh $zero, %lo(fort_notice)($at)
    lui $at, %hi(fort_paused)
    sh $zero, %lo(fort_paused)($at)
    jal SetFortUnitTitle
     nop
.L800BC5C8:
    lui $a0, %hi(fort_state)
    lw $a0, %lo(fort_state)($a0)
    ori $s0, $zero, 0x7
    bne $a0, $s0, .L800BD4CC
     ori $v0, $zero, 0x1
    lui $a1, %hi(D_8010BD76)
    addiu $a1, $a1, %lo(D_8010BD76)
    addiu $t2, $a1, -0x6
    addu $t1, $zero, $zero
    ori $v0, $zero, 0x7
    lui $v1, %hi(D_8010BD70)
    lhu $v1, %lo(D_8010BD70)($v1)
    ori $a0, $zero, 0x2
    lui $at, %hi(D_8010BD72)
    sh $v0, %lo(D_8010BD72)($at)
    ori $v0, $zero, 0x5
    lui $at, %hi(D_8010BD8E)
    sh $v0, %lo(D_8010BD8E)($at)
    lui $v0, %hi(D_80120C2C)
    addiu $v0, $v0, %lo(D_80120C2C)
    lui $at, %hi(D_8010BD74)
    sh $a0, %lo(D_8010BD74)($at)
    lui $at, %hi(D_8010BD90)
    sh $a0, %lo(D_8010BD90)($at)
    sll $v1, $v1, 4
    addu $t0, $v1, $v0
    addiu $v0, $v0, 0x69BC
    addu $a3, $v1, $v0
    lui $v1, %hi(fort_view_x)
    lhu $v1, %lo(fort_view_x)($v1)
    lui $a0, %hi(fort_view_y)
    lhu $a0, %lo(fort_view_y)($a0)
    addiu $v0, $v1, 0x68
    sh $v0, 0x0($a1)
    addiu $v0, $a0, 0x10
    addiu $v1, $v1, 0x88
    addiu $a0, $a0, 0x15
    lui $at, %hi(D_8010BD78)
    sh $v0, %lo(D_8010BD78)($at)
    lui $at, %hi(D_8010BD92)
    sh $v1, %lo(D_8010BD92)($at)
    lui $at, %hi(D_8010BD94)
    sh $a0, %lo(D_8010BD94)($at)
.L800BC674:
    lhu $v0, 0x2($t2)
    nop
    beq $v0, $zero, .L800BC6C8
     addu $v1, $zero, $zero
    addiu $a2, $t1, -0x38
    addiu $a1, $a3, 0xD
    addiu $a0, $t0, 0xD
.L800BC690:
    addu $v0, $v1, $zero
    sb $v0, -0x1($a1)
    sb $v0, -0x1($a0)
    sb $a2, 0x0($a1)
    sb $a2, 0x0($a0)
    addiu $a0, $a0, 0x10
    addiu $t0, $t0, 0x10
    addiu $a1, $a1, 0x10
    lhu $v0, 0x2($t2)
    addiu $v1, $v1, 0x10
    sll $v0, $v0, 4
    slt $v0, $v1, $v0
    bne $v0, $zero, .L800BC690
     addiu $a3, $a3, 0x10
.L800BC6C8:
    lhu $v0, 0x4($t2)
    addiu $t1, $t1, 0x10
    sll $v0, $v0, 4
    slt $v0, $t1, $v0
    bne $v0, $zero, .L800BC674
     nop
    lui $v0, %hi(D_8010BD8C)
    lhu $v0, %lo(D_8010BD8C)($v0)
    lui $v1, %hi(D_80120C2C)
    addiu $v1, $v1, %lo(D_80120C2C)
    sll $v0, $v0, 4
    addu $t1, $v0, $v1
    addiu $v1, $v1, 0x69BC
    addu $a3, $v0, $v1
    lui $v0, %hi(D_8010BD90)
    lhu $v0, %lo(D_8010BD90)($v0)
    lui $t2, %hi(D_8010BD8C)
    addiu $t2, $t2, %lo(D_8010BD8C)
    beq $v0, $zero, .L800BC784
     addu $t0, $zero, $zero
.L800BC718:
    lhu $v0, 0x2($t2)
    nop
    beq $v0, $zero, .L800BC76C
     addu $v1, $zero, $zero
    addiu $a2, $t0, -0x40
    addiu $a1, $a3, 0xD
    addiu $a0, $t1, 0xD
.L800BC734:
    addiu $v0, $v1, -0x80
    sb $v0, -0x1($a1)
    sb $v0, -0x1($a0)
    sb $a2, 0x0($a1)
    sb $a2, 0x0($a0)
    addiu $a0, $a0, 0x10
    addiu $t1, $t1, 0x10
    addiu $a1, $a1, 0x10
    lhu $v0, 0x2($t2)
    addiu $v1, $v1, 0x10
    sll $v0, $v0, 4
    slt $v0, $v1, $v0
    bne $v0, $zero, .L800BC734
     addiu $a3, $a3, 0x10
.L800BC76C:
    lhu $v0, 0x4($t2)
    addiu $t0, $t0, 0x10
    sll $v0, $v0, 4
    slt $v0, $t0, $v0
    bne $v0, $zero, .L800BC718
     nop
.L800BC784:
    lui $a1, %hi(D_8010BD8C)
    addiu $a1, $a1, %lo(D_8010BD8C)
    lui $a3, %hi(fort_current_buffer)
    lw $a3, %lo(fort_current_buffer)($a3)
    lui $a2, %hi(D_8010BD98)
    lw $a2, %lo(D_8010BD98)($a2)
    nop
    beq $a2, $zero, .L800BC7E0
     addiu $a0, $a3, 0x70
    lui $v0, %hi(D_8010BD92)
    lhu $v0, %lo(D_8010BD92)($v0)
    lhu $v1, 0x0($a2)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_8010BD92)
    sh $v0, %lo(D_8010BD92)($at)
    lui $v0, %hi(D_8010BD94)
    lhu $v0, %lo(D_8010BD94)($v0)
    lhu $v1, 0x2($a2)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_8010BD94)
    sh $v0, %lo(D_8010BD94)($at)
.L800BC7E0:
    addu $t2, $zero, $zero
    lhu $v0, 0x0($a1)
    lui $v1, %hi(D_8010BD90)
    lhu $v1, %lo(D_8010BD90)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800BC8B8
     addu $a3, $v0, $a3
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
.L800BC81C:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800BC8A0
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800BC830:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800BC830
     addiu $a3, $a3, 0x10
.L800BC8A0:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800BC81C
     nop
.L800BC8B8:
    jal AddPrim
     addiu $a1, $a1, 0x10
    lui $a1, %hi(D_8010BD70)
    addiu $a1, $a1, %lo(D_8010BD70)
    lui $a3, %hi(fort_current_buffer)
    lw $a3, %lo(fort_current_buffer)($a3)
    lui $a2, %hi(D_8010BD7C)
    lw $a2, %lo(D_8010BD7C)($a2)
    nop
    beq $a2, $zero, .L800BC91C
     addiu $a0, $a3, 0x70
    lui $v0, %hi(D_8010BD76)
    lhu $v0, %lo(D_8010BD76)($v0)
    lhu $v1, 0x0($a2)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_8010BD76)
    sh $v0, %lo(D_8010BD76)($at)
    lui $v0, %hi(D_8010BD78)
    lhu $v0, %lo(D_8010BD78)($v0)
    lhu $v1, 0x2($a2)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_8010BD78)
    sh $v0, %lo(D_8010BD78)($at)
.L800BC91C:
    addu $t2, $zero, $zero
    lhu $v0, 0x0($a1)
    lui $v1, %hi(D_8010BD74)
    lhu $v1, %lo(D_8010BD74)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800BC9F4
     addu $a3, $v0, $a3
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
.L800BC958:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800BC9DC
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800BC96C:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800BC96C
     addiu $a3, $a3, 0x10
.L800BC9DC:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800BC958
     nop
.L800BC9F4:
    jal AddPrim
     addiu $a1, $a1, 0x10
    lui $a2, %hi(D_8010BDCA)
    addiu $a2, $a2, %lo(D_8010BDCA)
    addiu $a1, $a2, -0x6
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
    lui $t1, %hi(fort_current_buffer)
    lw $t1, %lo(fort_current_buffer)($t1)
    addiu $t0, $t4, 0x40
    addiu $a3, $t3, 0x8D
    sh $t0, 0x0($a2)
    lui $v1, %hi(D_8010BDD0)
    lw $v1, %lo(D_8010BDD0)($v1)
    lui $at, %hi(D_8010BDCC)
    sh $a3, %lo(D_8010BDCC)($at)
    beq $v1, $zero, .L800BCA68
     addiu $a0, $t1, 0x70
    lhu $v0, 0x0($v1)
    nop
    addu $v0, $t0, $v0
    sh $v0, 0x0($a2)
    lhu $v0, 0x2($v1)
    nop
    addu $v0, $a3, $v0
    lui $at, %hi(D_8010BDCC)
    sh $v0, %lo(D_8010BDCC)($at)
.L800BCA68:
    addu $t2, $zero, $zero
    lhu $v0, -0x6($a2)
    lui $v1, %hi(D_8010BDC8)
    lhu $v1, %lo(D_8010BDC8)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800BCB30
     addu $a3, $v0, $t1
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
.L800BCA94:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800BCB18
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800BCAA8:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800BCAA8
     addiu $a3, $a3, 0x10
.L800BCB18:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800BCA94
     nop
.L800BCB30:
    jal AddPrim
     addiu $a1, $a1, 0x10
    lui $a3, %hi(D_8010BFDE)
    addiu $a3, $a3, %lo(D_8010BFDE)
    addiu $a1, $a3, -0x6
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $v0, %hi(hire_health_shift)
    lhu $v0, %lo(hire_health_shift)($v0)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
    lui $t1, %hi(fort_current_buffer)
    lw $t1, %lo(fort_current_buffer)($t1)
    subu $v0, $t4, $v0
    addiu $t0, $v0, 0x84
    addiu $a2, $t3, 0x9F
    sh $t0, 0x0($a3)
    lui $v1, %hi(D_8010BFE4)
    lw $v1, %lo(D_8010BFE4)($v1)
    lui $at, %hi(D_8010BFE0)
    sh $a2, %lo(D_8010BFE0)($at)
    beq $v1, $zero, .L800BCBB0
     addiu $a0, $t1, 0x70
    lhu $v0, 0x0($v1)
    nop
    addu $v0, $t0, $v0
    sh $v0, 0x0($a3)
    lhu $v0, 0x2($v1)
    nop
    addu $v0, $a2, $v0
    lui $at, %hi(D_8010BFE0)
    sh $v0, %lo(D_8010BFE0)($at)
.L800BCBB0:
    addu $t2, $zero, $zero
    lhu $v0, -0x6($a3)
    lui $v1, %hi(D_8010BFDC)
    lhu $v1, %lo(D_8010BFDC)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800BCC78
     addu $a3, $v0, $t1
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
.L800BCBDC:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800BCC60
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800BCBF0:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800BCBF0
     addiu $a3, $a3, 0x10
.L800BCC60:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800BCBDC
     nop
.L800BCC78:
    jal AddPrim
     addiu $a1, $a1, 0x10
    lui $a3, %hi(D_8010BFFA)
    addiu $a3, $a3, %lo(D_8010BFFA)
    addiu $a1, $a3, -0x6
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $v0, %hi(hire_attack_shift)
    lhu $v0, %lo(hire_attack_shift)($v0)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
    lui $t1, %hi(fort_current_buffer)
    lw $t1, %lo(fort_current_buffer)($t1)
    subu $v0, $t4, $v0
    addiu $t0, $v0, 0x88
    addiu $a2, $t3, 0xAC
    sh $t0, 0x0($a3)
    lui $v1, %hi(D_8010C000)
    lw $v1, %lo(D_8010C000)($v1)
    lui $at, %hi(D_8010BFFC)
    sh $a2, %lo(D_8010BFFC)($at)
    beq $v1, $zero, .L800BCCF8
     addiu $a0, $t1, 0x70
    lhu $v0, 0x0($v1)
    nop
    addu $v0, $t0, $v0
    sh $v0, 0x0($a3)
    lhu $v0, 0x2($v1)
    nop
    addu $v0, $a2, $v0
    lui $at, %hi(D_8010BFFC)
    sh $v0, %lo(D_8010BFFC)($at)
.L800BCCF8:
    addu $t2, $zero, $zero
    lhu $v0, -0x6($a3)
    lui $v1, %hi(D_8010BFF8)
    lhu $v1, %lo(D_8010BFF8)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800BCDC0
     addu $a3, $v0, $t1
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
.L800BCD24:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800BCDA8
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800BCD38:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800BCD38
     addiu $a3, $a3, 0x10
.L800BCDA8:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800BCD24
     nop
.L800BCDC0:
    jal AddPrim
     addiu $a1, $a1, 0x10
    lui $a2, %hi(D_8010C016)
    addiu $a2, $a2, %lo(D_8010C016)
    addiu $a1, $a2, -0x6
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
    lui $t1, %hi(fort_current_buffer)
    lw $t1, %lo(fort_current_buffer)($t1)
    addiu $t0, $t4, 0x84
    addiu $a3, $t3, 0xB9
    sh $t0, 0x0($a2)
    lui $v1, %hi(D_8010C01C)
    lw $v1, %lo(D_8010C01C)($v1)
    lui $at, %hi(D_8010C018)
    sh $a3, %lo(D_8010C018)($at)
    beq $v1, $zero, .L800BCE34
     addiu $a0, $t1, 0x70
    lhu $v0, 0x0($v1)
    nop
    addu $v0, $t0, $v0
    sh $v0, 0x0($a2)
    lhu $v0, 0x2($v1)
    nop
    addu $v0, $a3, $v0
    lui $at, %hi(D_8010C018)
    sh $v0, %lo(D_8010C018)($at)
.L800BCE34:
    addu $t2, $zero, $zero
    lhu $v0, -0x6($a2)
    lui $v1, %hi(D_8010C014)
    lhu $v1, %lo(D_8010C014)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800BCEFC
     addu $a3, $v0, $t1
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
.L800BCE60:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800BCEE4
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800BCE74:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800BCE74
     addiu $a3, $a3, 0x10
.L800BCEE4:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800BCE60
     nop
.L800BCEFC:
    jal AddPrim
     addiu $a1, $a1, 0x10
    lui $a2, %hi(D_8010C0DA)
    addiu $a2, $a2, %lo(D_8010C0DA)
    addiu $a1, $a2, -0x6
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
    lui $t1, %hi(fort_current_buffer)
    lw $t1, %lo(fort_current_buffer)($t1)
    addiu $t0, $t4, 0xA6
    addiu $a3, $t3, 0xAA
    sh $t0, 0x0($a2)
    lui $v1, %hi(D_8010C0E0)
    lw $v1, %lo(D_8010C0E0)($v1)
    lui $at, %hi(D_8010C0DC)
    sh $a3, %lo(D_8010C0DC)($at)
    beq $v1, $zero, .L800BCF70
     addiu $a0, $t1, 0x70
    lhu $v0, 0x0($v1)
    nop
    addu $v0, $t0, $v0
    sh $v0, 0x0($a2)
    lhu $v0, 0x2($v1)
    nop
    addu $v0, $a3, $v0
    lui $at, %hi(D_8010C0DC)
    sh $v0, %lo(D_8010C0DC)($at)
.L800BCF70:
    addu $t2, $zero, $zero
    lhu $v0, -0x6($a2)
    lui $v1, %hi(D_8010C0D8)
    lhu $v1, %lo(D_8010C0D8)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800BD038
     addu $a3, $v0, $t1
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
.L800BCF9C:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800BD020
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800BCFB0:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800BCFB0
     addiu $a3, $a3, 0x10
.L800BD020:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800BCF9C
     nop
.L800BD038:
    jal AddPrim
     addiu $a1, $a1, 0x10
    lui $a2, %hi(D_8010BFA6)
    addiu $a2, $a2, %lo(D_8010BFA6)
    addiu $a1, $a2, -0x6
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
    lui $t1, %hi(fort_current_buffer)
    lw $t1, %lo(fort_current_buffer)($t1)
    addiu $t0, $t4, 0x40
    addiu $a3, $t3, 0x88
    sh $t0, 0x0($a2)
    lui $v1, %hi(D_8010BFAC)
    lw $v1, %lo(D_8010BFAC)($v1)
    lui $at, %hi(D_8010BFA8)
    sh $a3, %lo(D_8010BFA8)($at)
    beq $v1, $zero, .L800BD0AC
     addiu $a0, $t1, 0x70
    lhu $v0, 0x0($v1)
    nop
    addu $v0, $t0, $v0
    sh $v0, 0x0($a2)
    lhu $v0, 0x2($v1)
    nop
    addu $v0, $a3, $v0
    lui $at, %hi(D_8010BFA8)
    sh $v0, %lo(D_8010BFA8)($at)
.L800BD0AC:
    addu $t2, $zero, $zero
    lhu $v0, -0x6($a2)
    lui $v1, %hi(D_8010BFA4)
    lhu $v1, %lo(D_8010BFA4)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800BD174
     addu $a3, $v0, $t1
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
.L800BD0D8:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800BD15C
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800BD0EC:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800BD0EC
     addiu $a3, $a3, 0x10
.L800BD15C:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800BD0D8
     nop
.L800BD174:
    jal AddPrim
     addiu $a1, $a1, 0x10
    lui $a2, %hi(D_8010BFC2)
    addiu $a2, $a2, %lo(D_8010BFC2)
    addiu $a1, $a2, -0x6
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
    lui $t1, %hi(fort_current_buffer)
    lw $t1, %lo(fort_current_buffer)($t1)
    addiu $t0, $t4, 0x40
    addiu $a3, $t3, 0xA8
    sh $t0, 0x0($a2)
    lui $v1, %hi(D_8010BFC8)
    lw $v1, %lo(D_8010BFC8)($v1)
    lui $at, %hi(D_8010BFC4)
    sh $a3, %lo(D_8010BFC4)($at)
    beq $v1, $zero, .L800BD1E8
     addiu $a0, $t1, 0x70
    lhu $v0, 0x0($v1)
    nop
    addu $v0, $t0, $v0
    sh $v0, 0x0($a2)
    lhu $v0, 0x2($v1)
    nop
    addu $v0, $a3, $v0
    lui $at, %hi(D_8010BFC4)
    sh $v0, %lo(D_8010BFC4)($at)
.L800BD1E8:
    addu $t2, $zero, $zero
    lhu $v0, -0x6($a2)
    lui $v1, %hi(D_8010BFC0)
    lhu $v1, %lo(D_8010BFC0)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800BD2B0
     addu $a3, $v0, $t1
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
.L800BD214:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800BD298
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800BD228:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800BD228
     addiu $a3, $a3, 0x10
.L800BD298:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800BD214
     nop
.L800BD2B0:
    jal AddPrim
     addiu $a1, $a1, 0x10
    lui $v0, %hi(fort_blink_time)
    lhu $v0, %lo(fort_blink_time)($v0)
    ori $v1, $zero, 0x3
    srl $v0, $v0, 3
    andi $v0, $v0, 0x3
    bne $v0, $v1, .L800BD2D8
     addu $s0, $v0, $zero
    ori $s0, $zero, 0x1
.L800BD2D8:
    sll $v0, $s0, 5
    ori $a0, $v0, 0x10
    lui $v1, %hi(D_8010C1EC)
    lhu $v1, %lo(D_8010C1EC)($v1)
    lui $v0, %hi(D_80120C2C)
    addiu $v0, $v0, %lo(D_80120C2C)
    sll $v1, $v1, 4
    addu $t1, $v1, $v0
    addiu $v0, $v0, 0x69BC
    addu $v1, $v1, $v0
    lui $v0, %hi(D_8010C1F0)
    lhu $v0, %lo(D_8010C1F0)($v0)
    lui $t2, %hi(D_8010C1EC)
    addiu $t2, $t2, %lo(D_8010C1EC)
    beq $v0, $zero, .L800BD388
     addu $t0, $zero, $zero
    addu $t3, $a0, $zero
.L800BD31C:
    lhu $v0, 0x2($t2)
    nop
    beq $v0, $zero, .L800BD370
     addu $a0, $zero, $zero
    addu $a3, $t3, $t0
    addiu $a2, $v1, 0xD
    addiu $a1, $t1, 0xD
.L800BD338:
    addiu $v0, $a0, 0x60
    sb $v0, -0x1($a2)
    sb $v0, -0x1($a1)
    sb $a3, 0x0($a2)
    sb $a3, 0x0($a1)
    addiu $a1, $a1, 0x10
    addiu $t1, $t1, 0x10
    addiu $a2, $a2, 0x10
    lhu $v0, 0x2($t2)
    addiu $a0, $a0, 0x10
    sll $v0, $v0, 4
    slt $v0, $a0, $v0
    bne $v0, $zero, .L800BD338
     addiu $v1, $v1, 0x10
.L800BD370:
    lhu $v0, 0x4($t2)
    addiu $t0, $t0, 0x10
    sll $v0, $v0, 4
    slt $v0, $t0, $v0
    bne $v0, $zero, .L800BD31C
     nop
.L800BD388:
    lui $a2, %hi(D_8010C1F2)
    addiu $a2, $a2, %lo(D_8010C1F2)
    addiu $a1, $a2, -0x6
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
    lui $t1, %hi(fort_current_buffer)
    lw $t1, %lo(fort_current_buffer)($t1)
    addiu $t0, $t4, 0x90
    addiu $a3, $t3, 0x64
    sh $t0, 0x0($a2)
    lui $v1, %hi(D_8010C1F8)
    lw $v1, %lo(D_8010C1F8)($v1)
    lui $at, %hi(D_8010C1F4)
    sh $a3, %lo(D_8010C1F4)($at)
    beq $v1, $zero, .L800BD3F4
     addiu $a0, $t1, 0x70
    lhu $v0, 0x0($v1)
    nop
    addu $v0, $t0, $v0
    sh $v0, 0x0($a2)
    lhu $v0, 0x2($v1)
    nop
    addu $v0, $a3, $v0
    lui $at, %hi(D_8010C1F4)
    sh $v0, %lo(D_8010C1F4)($at)
.L800BD3F4:
    addu $t2, $zero, $zero
    lhu $v0, -0x6($a2)
    lui $v1, %hi(D_8010C1F0)
    lhu $v1, %lo(D_8010C1F0)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800BD4BC
     addu $a3, $v0, $t1
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
.L800BD420:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800BD4A4
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800BD434:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800BD434
     addiu $a3, $a3, 0x10
.L800BD4A4:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800BD420
     nop
.L800BD4BC:
    jal AddPrim
     addiu $a1, $a1, 0x10
    j .L800BDA08
     nop
.L800BD4CC:
    lui $v1, %hi(fort_phase)
    lw $v1, %lo(fort_phase)($v1)
    nop
    bne $v1, $v0, .L800BDA08
     ori $v0, $zero, 0xA
    bne $a0, $v0, .L800BD9BC
     addu $t2, $zero, $zero
    lui $a0, %hi(D_8010BC48)
    addiu $a0, $a0, %lo(D_8010BC48)
    lhu $v0, -0xC($a0)
    lui $v1, %hi(fort_current_buffer)
    lw $v1, %lo(fort_current_buffer)($v1)
    addiu $a1, $a0, -0xC
    sw $zero, 0x0($a0)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    addu $a2, $v0, $v1
    lui $v0, %hi(D_8010BC40)
    lhu $v0, %lo(D_8010BC40)($v0)
    nop
    beq $v0, $zero, .L800BD5DC
     addiu $t1, $v1, 0x70
    lui $t0, 0xFF
    ori $t0, $t0, 0xFFFF
    lui $t5, 0xFF00
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
.L800BD540:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800BD5C4
     addu $a0, $zero, $zero
    addiu $a3, $a2, 0xA
.L800BD554:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a0
    subu $v0, $v0, $t4
    sh $v0, -0x2($a3)
    lhu $v0, 0x8($a1)
    addiu $a0, $a0, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($a3)
    addiu $a3, $a3, 0x10
    lw $v0, 0x0($a2)
    lw $v1, 0x0($t1)
    and $v0, $v0, $t5
    and $v1, $v1, $t0
    or $v0, $v0, $v1
    sw $v0, 0x0($a2)
    lw $v0, 0x0($t1)
    and $v1, $a2, $t0
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($t1)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a0, $v0
    bne $v0, $zero, .L800BD554
     addiu $a2, $a2, 0x10
.L800BD5C4:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800BD540
     nop
.L800BD5DC:
    addu $a0, $t1, $zero
    jal AddPrim
     addiu $a1, $a1, 0x10
    lui $t2, %hi(D_8010BC48)
    addiu $t2, $t2, %lo(D_8010BC48)
    lui $v0, %hi(fort_window_place)
    addiu $v0, $v0, %lo(fort_window_place)
    lui $a2, %hi(fort_view_x)
    lhu $a2, %lo(fort_view_x)($a2)
    lui $t0, %hi(fort_view_y)
    lhu $t0, %lo(fort_view_y)($t0)
    lui $t3, %hi(fort_current_buffer)
    lw $t3, %lo(fort_current_buffer)($t3)
    addiu $a1, $t2, 0x3E4
    sw $v0, 0x0($t2)
    lui $v1, %hi(D_8010C038)
    lw $v1, %lo(D_8010C038)($v1)
    addiu $a3, $a2, 0x38
    addiu $t1, $t0, 0x4B
    addiu $v0, $a2, 0x40
    lui $at, %hi(D_8010C04E)
    sh $v0, %lo(D_8010C04E)($at)
    addiu $v0, $t0, 0x59
    lui $at, %hi(D_8010C032)
    sh $a3, %lo(D_8010C032)($at)
    lui $at, %hi(D_8010C034)
    sh $t1, %lo(D_8010C034)($at)
    lui $at, %hi(D_8010C050)
    sh $v0, %lo(D_8010C050)($at)
    beq $v1, $zero, .L800BD680
     addiu $a0, $t3, 0x70
    lhu $v0, 0x0($v1)
    nop
    addu $v0, $a3, $v0
    lui $at, %hi(D_8010C032)
    sh $v0, %lo(D_8010C032)($at)
    lhu $v0, 0x2($v1)
    nop
    addu $v0, $t1, $v0
    lui $at, %hi(D_8010C034)
    sh $v0, %lo(D_8010C034)($at)
.L800BD680:
    lhu $v0, 0x3E4($t2)
    addu $t2, $zero, $zero
    lui $v1, %hi(D_8010C030)
    lhu $v1, %lo(D_8010C030)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800BD750
     addu $a3, $v0, $t3
    addu $t4, $a2, $zero
    addu $t3, $t0, $zero
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
.L800BD6B4:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800BD738
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800BD6C8:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800BD6C8
     addiu $a3, $a3, 0x10
.L800BD738:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800BD6B4
     nop
.L800BD750:
    jal AddPrim
     addiu $a1, $a1, 0x10
    lui $a1, %hi(D_8010C048)
    addiu $a1, $a1, %lo(D_8010C048)
    lui $a3, %hi(fort_current_buffer)
    lw $a3, %lo(fort_current_buffer)($a3)
    lui $a2, %hi(D_8010C054)
    lw $a2, %lo(D_8010C054)($a2)
    nop
    beq $a2, $zero, .L800BD7B4
     addiu $a0, $a3, 0x70
    lui $v0, %hi(D_8010C04E)
    lhu $v0, %lo(D_8010C04E)($v0)
    lhu $v1, 0x0($a2)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_8010C04E)
    sh $v0, %lo(D_8010C04E)($at)
    lui $v0, %hi(D_8010C050)
    lhu $v0, %lo(D_8010C050)($v0)
    lhu $v1, 0x2($a2)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_8010C050)
    sh $v0, %lo(D_8010C050)($at)
.L800BD7B4:
    addu $t2, $zero, $zero
    lhu $v0, 0x0($a1)
    lui $v1, %hi(D_8010C04C)
    lhu $v1, %lo(D_8010C04C)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800BD88C
     addu $a3, $v0, $a3
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
.L800BD7F0:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800BD874
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800BD804:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800BD804
     addiu $a3, $a3, 0x10
.L800BD874:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800BD7F0
     nop
.L800BD88C:
    jal AddPrim
     addiu $a1, $a1, 0x10
    lui $v1, %hi(D_8010C0F6)
    addiu $v1, $v1, %lo(D_8010C0F6)
    addu $t2, $zero, $zero
    lhu $v0, -0x6($v1)
    lui $a0, %hi(fort_current_buffer)
    lw $a0, %lo(fort_current_buffer)($a0)
    lui $a2, %hi(fort_view_x)
    lhu $a2, %lo(fort_view_x)($a2)
    lui $a3, %hi(fort_view_y)
    lhu $a3, %lo(fort_view_y)($a3)
    addiu $a1, $v1, -0x6
    lui $at, %hi(D_8010C0FC)
    sw $zero, %lo(D_8010C0FC)($at)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    addu $t0, $v0, $a0
    addiu $v0, $a2, 0x1C
    sh $v0, 0x0($v1)
    addiu $v0, $a3, 0x40
    lui $at, %hi(D_8010C0F8)
    sh $v0, %lo(D_8010C0F8)($at)
    lui $v0, %hi(D_8010C0F4)
    lhu $v0, %lo(D_8010C0F4)($v0)
    nop
    beq $v0, $zero, .L800BD9AC
     addiu $a0, $a0, 0x70
    addu $t4, $a2, $zero
    addu $t3, $a3, $zero
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
.L800BD910:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800BD994
     addu $a2, $zero, $zero
    addiu $a3, $t0, 0xA
.L800BD924:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($a3)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($a3)
    addiu $a3, $a3, 0x10
    lw $v0, 0x0($t0)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($t0)
    lw $v0, 0x0($a0)
    and $v1, $t0, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800BD924
     addiu $t0, $t0, 0x10
.L800BD994:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800BD910
     nop
.L800BD9AC:
    jal AddPrim
     addiu $a1, $a1, 0x10
    j .L800BD9EC
     ori $a0, $zero, 0x30
.L800BD9BC:
    jal DrawFortButtonPrompt
     ori $a0, $zero, 0xC0
    lui $v0, %hi(fort_hire_request)
    lh $v0, %lo(fort_hire_request)($v0)
    nop
    beq $v0, $zero, .L800BD9EC
     ori $a0, $zero, 0xB0
    lui $v0, %hi(fort_state)
    lw $v0, %lo(fort_state)($v0)
    nop
    beq $v0, $s0, .L800BDA08
     nop
.L800BD9EC:
    jal DrawFortMessage
     nop
    lui $v0, %hi(fort_message_rest_y)
    lhu $v0, %lo(fort_message_rest_y)($v0)
    nop
    lui $at, %hi(fort_message_y)
    sh $v0, %lo(fort_message_y)($at)
.L800BDA08:
    lw $ra, 0x204($sp)
    lw $s2, 0x200($sp)
    lw $s1, 0x1FC($sp)
    lw $s0, 0x1F8($sp)
    addiu $sp, $sp, 0x208
    jr $ra
     nop
