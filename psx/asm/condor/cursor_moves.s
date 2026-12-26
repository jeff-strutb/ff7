# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine condor 800AB6B0 MoveFortCursor
# WHAT IT DOES: Moves the cursor that is in use with the arrow buttons.
# HOW: The target cursor is used while an order is aimed or something else goes on, except in a notice.
# Entry: the buttons. Exit: nothing.
.section .text.MoveFortCursor, "ax", @progbits
.globl MoveFortCursor
MoveFortCursor:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(fort_notice)
    lh $v0, %lo(fort_notice)($v0)
    lui $a1, %hi(fort_cursor)
    addiu $a1, $a1, %lo(fort_cursor)
    bne $v0, $zero, .L800AB6D4
     sw $ra, 0x10($sp)
    lui $a1, %hi(fort_target)
    addiu $a1, $a1, %lo(fort_target)
.L800AB6D4:
    lui $v1, %hi(fort_cursor_mode)
    lw $v1, %lo(fort_cursor_mode)($v1)
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L800AB704
     nop
    lui $v0, %hi(fort_state)
    lw $v0, %lo(fort_state)($v0)
    nop
    bne $v0, $zero, .L800AB704
     nop
    lui $a1, %hi(fort_cursor)
    addiu $a1, $a1, %lo(fort_cursor)
.L800AB704:
    jal MoveFortCursorPlace
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine condor 800AB71C MoveFortCursorPlace
# WHAT IT DOES: Moves a cursor one pixel, and the view with it when it can.
# HOW: A cursor in the middle of the screen moves the view and stays there. It leaves the middle only when the view has
#      come to the edge of the map, and then stops at the edge of the screen.
# Entry: the buttons and the cursor. Exit: the cursor's new place; the view and the camera are moved.
.section .text.MoveFortCursorPlace, "ax", @progbits
.globl MoveFortCursorPlace
MoveFortCursorPlace:
    addiu $sp, $sp, -0x8
    addu $a3, $a0, $zero
    lhu $v0, 0x0($a1)
    lui $v1, %hi(fort_view_x)
    lhu $v1, %lo(fort_view_x)($v1)
    lui $a0, %hi(fort_view_y)
    lhu $a0, %lo(fort_view_y)($a0)
    subu $v0, $v0, $v1
    sh $v0, 0x0($sp)
    lhu $v0, 0x2($a1)
    nop
    subu $v1, $v0, $a0
    andi $v0, $a3, 0x1000
    beq $v0, $zero, .L800AB7E8
     sh $v1, 0x2($sp)
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x69
    bne $v0, $zero, .L800AB774
     addu $a2, $zero, $zero
    j .L800AB7C0
     ori $a2, $zero, 0x1
.L800AB774:
    addiu $v0, $a0, -0x1
    lui $at, %hi(fort_view_y)
    sh $v0, %lo(fort_view_y)($at)
    lui $v1, %hi(fort_view_y)
    lhu $v1, %lo(fort_view_y)($v1)
    ori $v0, $zero, 0x8000
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L800AB7A8
     nop
    lui $at, %hi(fort_view_y)
    sh $zero, %lo(fort_view_y)($at)
    j .L800AB7C0
     ori $a2, $zero, 0x1
.L800AB7A8:
    lui $v1, %hi(D_8012C6F0)
    addiu $v1, $v1, %lo(D_8012C6F0)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($v1)
.L800AB7C0:
    beq $a2, $zero, .L800AB7EC
     andi $v0, $a3, 0x4000
    lhu $v0, 0x2($sp)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x2($sp)
    sll $v0, $v0, 16
    bgez $v0, .L800AB7EC
     andi $v0, $a3, 0x4000
    sh $zero, 0x2($sp)
.L800AB7E8:
    andi $v0, $a3, 0x4000
.L800AB7EC:
    beq $v0, $zero, .L800AB8A0
     andi $v0, $a3, 0x8000
    lh $v0, 0x2($sp)
    nop
    slti $v0, $v0, 0x68
    beq $v0, $zero, .L800AB810
     addu $a2, $zero, $zero
    j .L800AB868
     ori $a2, $zero, 0x1
.L800AB810:
    lui $v0, %hi(fort_view_y)
    lhu $v0, %lo(fort_view_y)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_view_y)
    sh $v0, %lo(fort_view_y)($at)
    lui $v0, %hi(fort_view_y)
    lhu $v0, %lo(fort_view_y)($v0)
    nop
    sltiu $v0, $v0, 0x325
    bne $v0, $zero, .L800AB850
     ori $v0, $zero, 0x324
    lui $at, %hi(fort_view_y)
    sh $v0, %lo(fort_view_y)($at)
    j .L800AB868
     ori $a2, $zero, 0x1
.L800AB850:
    lui $v1, %hi(D_8012C6F0)
    addiu $v1, $v1, %lo(D_8012C6F0)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, -0x1
    sw $v0, 0x0($v1)
.L800AB868:
    beq $a2, $zero, .L800AB8A0
     andi $v0, $a3, 0x8000
    lhu $v0, 0x2($sp)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xCC
    bne $v0, $zero, .L800AB8A0
     andi $v0, $a3, 0x8000
    ori $v0, $zero, 0xCC
    sh $v0, 0x2($sp)
    andi $v0, $a3, 0x8000
.L800AB8A0:
    beq $v0, $zero, .L800AB958
     andi $v0, $a3, 0x2000
    lh $v0, 0x0($sp)
    nop
    slti $v0, $v0, 0xA1
    bne $v0, $zero, .L800AB8C4
     addu $a2, $zero, $zero
    j .L800AB930
     ori $a2, $zero, 0x1
.L800AB8C4:
    lui $v0, %hi(fort_view_x)
    lhu $v0, %lo(fort_view_x)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(fort_view_x)
    sh $v0, %lo(fort_view_x)($at)
    lui $v1, %hi(fort_view_x)
    lhu $v1, %lo(fort_view_x)($v1)
    ori $v0, $zero, 0x8000
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L800AB918
     addiu $a0, $zero, -0x8
    ori $a2, $zero, 0x1
    lui $v0, %hi(fort_camera_place)
    addiu $v0, $v0, %lo(fort_camera_place)
    lw $v1, 0x0($v0)
    lui $at, %hi(fort_view_x)
    sh $zero, %lo(fort_view_x)($at)
    and $v1, $v1, $a0
    j .L800AB930
     sw $v1, 0x0($v0)
.L800AB918:
    lui $v1, %hi(fort_camera_place)
    addiu $v1, $v1, %lo(fort_camera_place)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($v1)
.L800AB930:
    beq $a2, $zero, .L800AB958
     andi $v0, $a3, 0x2000
    lhu $v0, 0x0($sp)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x0($sp)
    sll $v0, $v0, 16
    bgez $v0, .L800AB958
     andi $v0, $a3, 0x2000
    sh $zero, 0x0($sp)
.L800AB958:
    beq $v0, $zero, .L800ABA1C
     nop
    lh $v0, 0x0($sp)
    nop
    slti $v0, $v0, 0xA0
    beq $v0, $zero, .L800AB97C
     addu $a2, $zero, $zero
    j .L800AB9EC
     ori $a2, $zero, 0x1
.L800AB97C:
    lui $v0, %hi(fort_view_x)
    lhu $v0, %lo(fort_view_x)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_view_x)
    sh $v0, %lo(fort_view_x)($at)
    lui $v0, %hi(fort_view_x)
    lhu $v0, %lo(fort_view_x)($v0)
    nop
    sltiu $v0, $v0, 0xC1
    bne $v0, $zero, .L800AB9D4
     ori $v0, $zero, 0xC0
    ori $a2, $zero, 0x1
    lui $a0, %hi(fort_camera_place)
    addiu $a0, $a0, %lo(fort_camera_place)
    lui $at, %hi(fort_view_x)
    sh $v0, %lo(fort_view_x)($at)
    lw $v0, 0x0($a0)
    addiu $v1, $zero, -0x8
    and $v0, $v0, $v1
    j .L800AB9EC
     sw $v0, 0x0($a0)
.L800AB9D4:
    lui $v1, %hi(fort_camera_place)
    addiu $v1, $v1, %lo(fort_camera_place)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, -0x1
    sw $v0, 0x0($v1)
.L800AB9EC:
    beq $a2, $zero, .L800ABA1C
     nop
    lhu $v0, 0x0($sp)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x140
    bne $v0, $zero, .L800ABA1C
     ori $v0, $zero, 0x140
    sh $v0, 0x0($sp)
.L800ABA1C:
    lhu $v0, 0x0($sp)
    lui $v1, %hi(fort_view_x)
    lhu $v1, %lo(fort_view_x)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($a1)
    lhu $v0, 0x2($sp)
    lui $v1, %hi(fort_view_y)
    lhu $v1, %lo(fort_view_y)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x2($a1)
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine condor 800ABA58 ScrollFortView
# WHAT IT DOES: Moves the view one pixel with the arrow buttons.
# HOW: The view stops at the edges of the map. The camera goes the other way.
# Entry: the buttons. Exit: nothing.
.section .text.ScrollFortView, "ax", @progbits
.globl ScrollFortView
ScrollFortView:
    addu $a1, $a0, $zero
    andi $v0, $a1, 0x1000
    beq $v0, $zero, .L800ABAC4
     andi $v0, $a1, 0x4000
    lui $v0, %hi(fort_view_y)
    lhu $v0, %lo(fort_view_y)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(fort_view_y)
    sh $v0, %lo(fort_view_y)($at)
    lui $v1, %hi(fort_view_y)
    lhu $v1, %lo(fort_view_y)($v1)
    ori $v0, $zero, 0x8000
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L800ABAA8
     andi $v0, $a1, 0x4000
    lui $at, %hi(fort_view_y)
    sh $zero, %lo(fort_view_y)($at)
    j .L800ABAC4
     nop
.L800ABAA8:
    lui $v1, %hi(D_8012C6F0)
    addiu $v1, $v1, %lo(D_8012C6F0)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($v1)
    andi $v0, $a1, 0x4000
.L800ABAC4:
    beq $v0, $zero, .L800ABB28
     andi $v0, $a1, 0x8000
    lui $v0, %hi(fort_view_y)
    lhu $v0, %lo(fort_view_y)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_view_y)
    sh $v0, %lo(fort_view_y)($at)
    lui $v0, %hi(fort_view_y)
    lhu $v0, %lo(fort_view_y)($v0)
    nop
    sltiu $v0, $v0, 0x325
    bne $v0, $zero, .L800ABB0C
     ori $v0, $zero, 0x324
    lui $at, %hi(fort_view_y)
    sh $v0, %lo(fort_view_y)($at)
    j .L800ABB28
     andi $v0, $a1, 0x8000
.L800ABB0C:
    lui $v1, %hi(D_8012C6F0)
    addiu $v1, $v1, %lo(D_8012C6F0)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, -0x1
    sw $v0, 0x0($v1)
    andi $v0, $a1, 0x8000
.L800ABB28:
    beq $v0, $zero, .L800ABB9C
     andi $v0, $a1, 0x2000
    lui $v0, %hi(fort_view_x)
    lhu $v0, %lo(fort_view_x)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(fort_view_x)
    sh $v0, %lo(fort_view_x)($at)
    lui $v1, %hi(fort_view_x)
    lhu $v1, %lo(fort_view_x)($v1)
    ori $v0, $zero, 0x8000
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L800ABB80
     addiu $a0, $zero, -0x8
    lui $v0, %hi(fort_camera_place)
    addiu $v0, $v0, %lo(fort_camera_place)
    lw $v1, 0x0($v0)
    lui $at, %hi(fort_view_x)
    sh $zero, %lo(fort_view_x)($at)
    and $v1, $v1, $a0
    j .L800ABB98
     sw $v1, 0x0($v0)
.L800ABB80:
    lui $v1, %hi(fort_camera_place)
    addiu $v1, $v1, %lo(fort_camera_place)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($v1)
.L800ABB98:
    andi $v0, $a1, 0x2000
.L800ABB9C:
    beq $v0, $zero, .L800ABC10
     nop
    lui $v0, %hi(fort_view_x)
    lhu $v0, %lo(fort_view_x)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_view_x)
    sh $v0, %lo(fort_view_x)($at)
    lui $v0, %hi(fort_view_x)
    lhu $v0, %lo(fort_view_x)($v0)
    nop
    sltiu $v0, $v0, 0xC1
    bne $v0, $zero, .L800ABBF8
     ori $v0, $zero, 0xC0
    lui $a0, %hi(fort_camera_place)
    addiu $a0, $a0, %lo(fort_camera_place)
    lui $at, %hi(fort_view_x)
    sh $v0, %lo(fort_view_x)($at)
    lw $v0, 0x0($a0)
    addiu $v1, $zero, -0x8
    and $v0, $v0, $v1
    j .L800ABC10
     sw $v0, 0x0($a0)
.L800ABBF8:
    lui $v1, %hi(fort_camera_place)
    addiu $v1, $v1, %lo(fort_camera_place)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, -0x1
    sw $v0, 0x0($v1)
.L800ABC10:
    jr $ra
     nop
