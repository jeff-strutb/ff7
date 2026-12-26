# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800BC338 CreateFieldPointer
# WHAT IT DOES: Makes the pointing hand ready, without a place yet.
# HOW: Fills in what never changes in the packets of both buffers: no light, not mixed with what is behind, the
#      texture page and the palette.
# Entry: nothing. Exit: nothing.
.section .text.CreateFieldPointer, "ax", @progbits
.globl CreateFieldPointer
CreateFieldPointer:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x7FFF
    ori $v1, $zero, 0x9
    lui $at, %hi(pointerScreenX)
    sh $v0, %lo(pointerScreenX)($at)
    lui $at, %hi(pointerScreenY)
    sh $v0, %lo(pointerScreenY)($at)
    ori $v0, $zero, 0x2C
    lui $at, %hi(D_800E48FB)
    sb $v0, %lo(D_800E48FB)($at)
    lui $at, %hi(D_800E4923)
    sb $v0, %lo(D_800E4923)($at)
    lui $at, %hi(D_800E48FB)
    sb $v0, %lo(D_800E48FB)($at)
    lui $at, %hi(D_800E4923)
    sb $v0, %lo(D_800E4923)($at)
    ori $v0, $zero, 0x2D
    sw $ra, 0x10($sp)
    lui $at, %hi(pointer_buffer)
    sb $zero, %lo(pointer_buffer)($at)
    lui $at, %hi(D_800E48F7)
    sb $v1, %lo(D_800E48F7)($at)
    lui $at, %hi(D_800E491F)
    sb $v1, %lo(D_800E491F)($at)
    lui $at, %hi(D_800E48FB)
    sb $v0, %lo(D_800E48FB)($at)
    lui $at, %hi(D_800E4923)
    sb $v0, %lo(D_800E4923)($at)
    jal GetGraphType
     nop
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800BC3D4
     ori $v0, $zero, 0x2F
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800BC3D4
     ori $v0, $zero, 0x1F
    ori $v0, $zero, 0x2F
.L800BC3D4:
    lui $at, %hi(D_800E4932)
    sh $v0, %lo(D_800E4932)($at)
    lui $at, %hi(D_800E490A)
    sh $v0, %lo(D_800E490A)($at)
    ori $v0, $zero, 0x7850
    lui $at, %hi(D_800E492A)
    sh $v0, %lo(D_800E492A)($at)
    lui $at, %hi(D_800E4902)
    sh $v0, %lo(D_800E4902)($at)
    lui $at, %hi(D_800E48F8)
    sb $zero, %lo(D_800E48F8)($at)
    lui $at, %hi(D_800E4920)
    sb $zero, %lo(D_800E4920)($at)
    lui $at, %hi(D_800E48F9)
    sb $zero, %lo(D_800E48F9)($at)
    lui $at, %hi(D_800E4921)
    sb $zero, %lo(D_800E4921)($at)
    lui $at, %hi(D_800E48FA)
    sb $zero, %lo(D_800E48FA)($at)
    lui $at, %hi(D_800E4922)
    sb $zero, %lo(D_800E4922)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800BC438 UpdateFieldPointer
# WHAT IT DOES: Turns the pointing hand on or off by its button and draws it.
# HOW: With setting 1 the hand is shown while the player may move, with bit 1 always.
# Entry: the ordering table. Exit: nothing.
.section .text.UpdateFieldPointer, "ax", @progbits
.globl UpdateFieldPointer
UpdateFieldPointer:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $v0, 0x80($v0)
    nop
    andi $v0, $v0, 0x100
    beq $v0, $zero, .L800BC474
     nop
    lui $v1, %hi(pointerSetting)
    addiu $v1, $v1, %lo(pointerSetting)
    lbu $v0, 0x0($v1)
    nop
    xori $v0, $v0, 0x1
    sb $v0, 0x0($v1)
.L800BC474:
    lui $a1, %hi(pointerSetting)
    addiu $a1, $a1, %lo(pointerSetting)
    lbu $v1, 0x0($a1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800BC4A8
     nop
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lbu $v0, 0x32($v0)
    nop
    beq $v0, $zero, .L800BC4BC
     nop
.L800BC4A8:
    lbu $v0, 0x0($a1)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800BC4C4
     nop
.L800BC4BC:
    jal FieldPointerDraw
     nop
.L800BC4C4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800BC4D4 FieldPointerDraw
# WHAT IT DOES: Draws the pointing hand.
# HOW: Keeps its place on the screen. The hand is 16 pixels wide and high and hangs to the right of the place and above
#      it; near the right side it is turned over and hangs to the left, near the top it stands on its head below.
# Entry: the ordering table; the place is in pointerScreenX and pointerScreenY, and nothing is drawn while pointerHidden is set or
#        both are 32767. Exit: nothing.
.section .text.FieldPointerDraw, "ax", @progbits
.globl FieldPointerDraw
FieldPointerDraw:
    addiu $sp, $sp, -0x10
    lui $v0, %hi(pointerHidden)
    lbu $v0, %lo(pointerHidden)($v0)
    nop
    bne $v0, $zero, .L800BC9F0
     addu $t0, $a0, $zero
    lui $a0, %hi(pointerScreenX)
    lh $a0, %lo(pointerScreenX)($a0)
    ori $v0, $zero, 0x7FFF
    bne $a0, $v0, .L800BC514
     addu $v1, $a0, $zero
    lui $v0, %hi(pointerScreenY)
    lh $v0, %lo(pointerScreenY)($v0)
    nop
    beq $v0, $a0, .L800BC9F0
     nop
.L800BC514:
    slti $v0, $a0, 0x141
    bne $v0, $zero, .L800BC524
     addu $a2, $v1, $zero
    ori $a2, $zero, 0x140
.L800BC524:
    bgez $a0, .L800BC530
     nop
    addu $a2, $zero, $zero
.L800BC530:
    lui $v1, %hi(pointerScreenY)
    lh $v1, %lo(pointerScreenY)($v1)
    nop
    slti $v0, $v1, 0xE1
    bne $v0, $zero, .L800BC54C
     addu $a3, $v1, $zero
    ori $a3, $zero, 0xE0
.L800BC54C:
    bgez $v1, .L800BC558
     nop
    addu $a3, $zero, $zero
.L800BC558:
    lui $v0, %hi(pointer_buffer)
    lbu $v0, %lo(pointer_buffer)($v0)
    nop
    xori $v0, $v0, 0x1
    lui $at, %hi(pointer_buffer)
    sb $v0, %lo(pointer_buffer)($at)
    sll $v0, $a2, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x123
    bne $v0, $zero, .L800BC688
     ori $a1, $zero, 0x80
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    ori $a1, $zero, 0x8F
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800E4900)
    addiu $at, $at, %lo(D_800E4900)
    addu $at, $at, $v0
    sb $a1, 0x0($at)
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    ori $a0, $zero, 0x7F
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800E4908)
    addiu $at, $at, %lo(D_800E4908)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800E4910)
    addiu $at, $at, %lo(D_800E4910)
    addu $at, $at, $v0
    sb $a1, 0x0($at)
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800E4918)
    addiu $at, $at, %lo(D_800E4918)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addiu $v1, $a2, -0x10
    lui $at, %hi(D_800E48FC)
    addiu $at, $at, %lo(D_800E48FC)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_800E4904)
    addiu $at, $at, %lo(D_800E4904)
    addu $at, $at, $v0
    sh $a2, 0x0($at)
    lui $at, %hi(D_800E490C)
    addiu $at, $at, %lo(D_800E490C)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_800E4914)
    addiu $at, $at, %lo(D_800E4914)
    addu $at, $at, $v0
    sh $a2, 0x0($at)
    j .L800BC788
     sll $v0, $a3, 16
.L800BC688:
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800E4900)
    addiu $at, $at, %lo(D_800E4900)
    addu $at, $at, $v0
    sb $a1, 0x0($at)
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    ori $a0, $zero, 0x90
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800E4908)
    addiu $at, $at, %lo(D_800E4908)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800E4910)
    addiu $at, $at, %lo(D_800E4910)
    addu $at, $at, $v0
    sb $a1, 0x0($at)
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800E4918)
    addiu $at, $at, %lo(D_800E4918)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addiu $v1, $a2, 0x10
    lui $at, %hi(D_800E48FC)
    addiu $at, $at, %lo(D_800E48FC)
    addu $at, $at, $v0
    sh $a2, 0x0($at)
    lui $at, %hi(D_800E4904)
    addiu $at, $at, %lo(D_800E4904)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_800E490C)
    addiu $at, $at, %lo(D_800E490C)
    addu $at, $at, $v0
    sh $a2, 0x0($at)
    lui $at, %hi(D_800E4914)
    addiu $at, $at, %lo(D_800E4914)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    sll $v0, $a3, 16
.L800BC788:
    sra $v0, $v0, 16
    slti $v0, $v0, 0x11
    beq $v0, $zero, .L800BC89C
     ori $a0, $zero, 0x6F
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800E4901)
    addiu $at, $at, %lo(D_800E4901)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800E4909)
    addiu $at, $at, %lo(D_800E4909)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    ori $a0, $zero, 0x5F
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800E4911)
    addiu $at, $at, %lo(D_800E4911)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800E4919)
    addiu $at, $at, %lo(D_800E4919)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addiu $v1, $a3, 0x10
    lui $at, %hi(D_800E48FE)
    addiu $at, $at, %lo(D_800E48FE)
    addu $at, $at, $v0
    sh $a3, 0x0($at)
    lui $at, %hi(D_800E4906)
    addiu $at, $at, %lo(D_800E4906)
    addu $at, $at, $v0
    sh $a3, 0x0($at)
    lui $at, %hi(D_800E490E)
    addiu $at, $at, %lo(D_800E490E)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_800E4916)
    addiu $at, $at, %lo(D_800E4916)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800BC99C
     lui $a1, 0xFF
.L800BC89C:
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    ori $a0, $zero, 0x60
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800E4901)
    addiu $at, $at, %lo(D_800E4901)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800E4909)
    addiu $at, $at, %lo(D_800E4909)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    ori $a0, $zero, 0x70
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800E4911)
    addiu $at, $at, %lo(D_800E4911)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800E4919)
    addiu $at, $at, %lo(D_800E4919)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addiu $v1, $a3, -0x10
    lui $at, %hi(D_800E48FE)
    addiu $at, $at, %lo(D_800E48FE)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_800E4906)
    addiu $at, $at, %lo(D_800E4906)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_800E490E)
    addiu $at, $at, %lo(D_800E490E)
    addu $at, $at, $v0
    sh $a3, 0x0($at)
    lui $at, %hi(D_800E4916)
    addiu $at, $at, %lo(D_800E4916)
    addu $at, $at, $v0
    sh $a3, 0x0($at)
    lui $a1, 0xFF
.L800BC99C:
    ori $a1, $a1, 0xFFFF
    lui $a0, %hi(pointer_packets)
    addiu $a0, $a0, %lo(pointer_packets)
    lui $v0, %hi(pointer_buffer)
    lbu $v0, %lo(pointer_buffer)($v0)
    lui $a2, 0xFF00
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    lw $a0, 0x0($v1)
    lw $v0, 0x0($t0)
    and $a0, $a0, $a2
    and $v0, $v0, $a1
    or $a0, $a0, $v0
    sw $a0, 0x0($v1)
    lw $v0, 0x0($t0)
    and $v1, $v1, $a1
    and $v0, $v0, $a2
    or $v0, $v0, $v1
    sw $v0, 0x0($t0)
.L800BC9F0:
    addiu $sp, $sp, 0x10
    jr $ra
     nop
