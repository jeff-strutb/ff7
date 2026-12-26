# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800BB0F0 CreateFieldPointer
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
    lui $at, %hi(D_800D6A5F)
    sb $v0, %lo(D_800D6A5F)($at)
    lui $at, %hi(D_800D6A87)
    sb $v0, %lo(D_800D6A87)($at)
    lui $at, %hi(D_800D6A5F)
    sb $v0, %lo(D_800D6A5F)($at)
    lui $at, %hi(D_800D6A87)
    sb $v0, %lo(D_800D6A87)($at)
    ori $v0, $zero, 0x2D
    sw $ra, 0x10($sp)
    lui $at, %hi(pointer_buffer)
    sb $zero, %lo(pointer_buffer)($at)
    lui $at, %hi(D_800D6A5B)
    sb $v1, %lo(D_800D6A5B)($at)
    lui $at, %hi(D_800D6A83)
    sb $v1, %lo(D_800D6A83)($at)
    lui $at, %hi(D_800D6A5F)
    sb $v0, %lo(D_800D6A5F)($at)
    lui $at, %hi(D_800D6A87)
    sb $v0, %lo(D_800D6A87)($at)
    jal GetGraphType
     nop
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800BB18C
     ori $v0, $zero, 0x2F
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800BB18C
     ori $v0, $zero, 0x1F
    ori $v0, $zero, 0x2F
.L800BB18C:
    lui $at, %hi(D_800D6A96)
    sh $v0, %lo(D_800D6A96)($at)
    lui $at, %hi(D_800D6A6E)
    sh $v0, %lo(D_800D6A6E)($at)
    ori $v0, $zero, 0x7850
    lui $at, %hi(D_800D6A8E)
    sh $v0, %lo(D_800D6A8E)($at)
    lui $at, %hi(D_800D6A66)
    sh $v0, %lo(D_800D6A66)($at)
    lui $at, %hi(D_800D6A5C)
    sb $zero, %lo(D_800D6A5C)($at)
    lui $at, %hi(D_800D6A84)
    sb $zero, %lo(D_800D6A84)($at)
    lui $at, %hi(D_800D6A5D)
    sb $zero, %lo(D_800D6A5D)($at)
    lui $at, %hi(D_800D6A85)
    sb $zero, %lo(D_800D6A85)($at)
    lui $at, %hi(D_800D6A5E)
    sb $zero, %lo(D_800D6A5E)($at)
    lui $at, %hi(D_800D6A86)
    sb $zero, %lo(D_800D6A86)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800BB1F0 UpdateFieldPointer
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
    beq $v0, $zero, .L800BB22C
     nop
    lui $v1, %hi(pointerSetting)
    addiu $v1, $v1, %lo(pointerSetting)
    lbu $v0, 0x0($v1)
    nop
    xori $v0, $v0, 0x1
    sb $v0, 0x0($v1)
.L800BB22C:
    lui $a1, %hi(pointerSetting)
    addiu $a1, $a1, %lo(pointerSetting)
    lbu $v1, 0x0($a1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800BB260
     nop
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lbu $v0, 0x32($v0)
    nop
    beq $v0, $zero, .L800BB274
     nop
.L800BB260:
    lbu $v0, 0x0($a1)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800BB27C
     nop
.L800BB274:
    jal FieldPointerDraw
     nop
.L800BB27C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800BB28C FieldPointerDraw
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
    bne $v0, $zero, .L800BB7A8
     addu $t0, $a0, $zero
    lui $a0, %hi(pointerScreenX)
    lh $a0, %lo(pointerScreenX)($a0)
    ori $v0, $zero, 0x7FFF
    bne $a0, $v0, .L800BB2CC
     addu $v1, $a0, $zero
    lui $v0, %hi(pointerScreenY)
    lh $v0, %lo(pointerScreenY)($v0)
    nop
    beq $v0, $a0, .L800BB7A8
     nop
.L800BB2CC:
    slti $v0, $a0, 0x141
    bne $v0, $zero, .L800BB2DC
     addu $a2, $v1, $zero
    ori $a2, $zero, 0x140
.L800BB2DC:
    bgez $a0, .L800BB2E8
     nop
    addu $a2, $zero, $zero
.L800BB2E8:
    lui $v1, %hi(pointerScreenY)
    lh $v1, %lo(pointerScreenY)($v1)
    nop
    slti $v0, $v1, 0xE1
    bne $v0, $zero, .L800BB304
     addu $a3, $v1, $zero
    ori $a3, $zero, 0xE0
.L800BB304:
    bgez $v1, .L800BB310
     nop
    addu $a3, $zero, $zero
.L800BB310:
    lui $v0, %hi(pointer_buffer)
    lbu $v0, %lo(pointer_buffer)($v0)
    nop
    xori $v0, $v0, 0x1
    lui $at, %hi(pointer_buffer)
    sb $v0, %lo(pointer_buffer)($at)
    sll $v0, $a2, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x123
    bne $v0, $zero, .L800BB440
     ori $a1, $zero, 0x80
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    ori $a1, $zero, 0x8F
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800D6A64)
    addiu $at, $at, %lo(D_800D6A64)
    addu $at, $at, $v0
    sb $a1, 0x0($at)
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    ori $a0, $zero, 0x7F
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800D6A6C)
    addiu $at, $at, %lo(D_800D6A6C)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800D6A74)
    addiu $at, $at, %lo(D_800D6A74)
    addu $at, $at, $v0
    sb $a1, 0x0($at)
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800D6A7C)
    addiu $at, $at, %lo(D_800D6A7C)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addiu $v1, $a2, -0x10
    lui $at, %hi(D_800D6A60)
    addiu $at, $at, %lo(D_800D6A60)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_800D6A68)
    addiu $at, $at, %lo(D_800D6A68)
    addu $at, $at, $v0
    sh $a2, 0x0($at)
    lui $at, %hi(D_800D6A70)
    addiu $at, $at, %lo(D_800D6A70)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_800D6A78)
    addiu $at, $at, %lo(D_800D6A78)
    addu $at, $at, $v0
    sh $a2, 0x0($at)
    j .L800BB540
     sll $v0, $a3, 16
.L800BB440:
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800D6A64)
    addiu $at, $at, %lo(D_800D6A64)
    addu $at, $at, $v0
    sb $a1, 0x0($at)
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    ori $a0, $zero, 0x90
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800D6A6C)
    addiu $at, $at, %lo(D_800D6A6C)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800D6A74)
    addiu $at, $at, %lo(D_800D6A74)
    addu $at, $at, $v0
    sb $a1, 0x0($at)
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800D6A7C)
    addiu $at, $at, %lo(D_800D6A7C)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addiu $v1, $a2, 0x10
    lui $at, %hi(D_800D6A60)
    addiu $at, $at, %lo(D_800D6A60)
    addu $at, $at, $v0
    sh $a2, 0x0($at)
    lui $at, %hi(D_800D6A68)
    addiu $at, $at, %lo(D_800D6A68)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_800D6A70)
    addiu $at, $at, %lo(D_800D6A70)
    addu $at, $at, $v0
    sh $a2, 0x0($at)
    lui $at, %hi(D_800D6A78)
    addiu $at, $at, %lo(D_800D6A78)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    sll $v0, $a3, 16
.L800BB540:
    sra $v0, $v0, 16
    slti $v0, $v0, 0x11
    beq $v0, $zero, .L800BB654
     ori $a0, $zero, 0x6F
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800D6A65)
    addiu $at, $at, %lo(D_800D6A65)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800D6A6D)
    addiu $at, $at, %lo(D_800D6A6D)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    ori $a0, $zero, 0x5F
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800D6A75)
    addiu $at, $at, %lo(D_800D6A75)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800D6A7D)
    addiu $at, $at, %lo(D_800D6A7D)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addiu $v1, $a3, 0x10
    lui $at, %hi(D_800D6A62)
    addiu $at, $at, %lo(D_800D6A62)
    addu $at, $at, $v0
    sh $a3, 0x0($at)
    lui $at, %hi(D_800D6A6A)
    addiu $at, $at, %lo(D_800D6A6A)
    addu $at, $at, $v0
    sh $a3, 0x0($at)
    lui $at, %hi(D_800D6A72)
    addiu $at, $at, %lo(D_800D6A72)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_800D6A7A)
    addiu $at, $at, %lo(D_800D6A7A)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800BB754
     lui $a1, 0xFF
.L800BB654:
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    ori $a0, $zero, 0x60
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800D6A65)
    addiu $at, $at, %lo(D_800D6A65)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800D6A6D)
    addiu $at, $at, %lo(D_800D6A6D)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    ori $a0, $zero, 0x70
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800D6A75)
    addiu $at, $at, %lo(D_800D6A75)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800D6A7D)
    addiu $at, $at, %lo(D_800D6A7D)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    lui $v1, %hi(pointer_buffer)
    lbu $v1, %lo(pointer_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addiu $v1, $a3, -0x10
    lui $at, %hi(D_800D6A62)
    addiu $at, $at, %lo(D_800D6A62)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_800D6A6A)
    addiu $at, $at, %lo(D_800D6A6A)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_800D6A72)
    addiu $at, $at, %lo(D_800D6A72)
    addu $at, $at, $v0
    sh $a3, 0x0($at)
    lui $at, %hi(D_800D6A7A)
    addiu $at, $at, %lo(D_800D6A7A)
    addu $at, $at, $v0
    sh $a3, 0x0($at)
    lui $a1, 0xFF
.L800BB754:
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
.L800BB7A8:
    addiu $sp, $sp, 0x10
    jr $ra
     nop
