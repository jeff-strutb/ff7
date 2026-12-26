# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800D2530 ImageQueueNothing
# WHAT IT DOES: Nothing.
# HOW: It is empty.
# Entry: nothing. Exit: nothing. Nothing calls it.
.section .text.ImageQueueNothing, "ax", @progbits
.globl ImageQueueNothing
ImageQueueNothing:
    jr $ra
     nop

# @routine battle 800D2538 ImageQueueLoad
# WHAT IT DOES: Asks for a picture to be loaded into the picture memory.
# HOW: Adds a transfer to the list, which has no check for its end.
# Entry: the area, the picture. Both must stay until the list is worked off. Exit: nothing.
.section .text.ImageQueueLoad, "ax", @progbits
.globl ImageQueueLoad
ImageQueueLoad:
    lui $v0, %hi(image_queue_end)
    lw $v0, %lo(image_queue_end)($v0)
    nop
    sw $zero, 0x0($v0)
    sw $a0, 0x4($v0)
    sw $a1, 0x8($v0)
    addiu $v0, $v0, 0x14
    lui $at, %hi(image_queue_end)
    sw $v0, %lo(image_queue_end)($at)
    jr $ra
     nop

# @routine battle 800D2564 ImageQueueStore
# WHAT IT DOES: Asks for a part of the picture memory to be copied to the main memory.
# HOW: Adds a transfer to the list.
# Entry: the area, where it goes. Exit: nothing.
.section .text.ImageQueueStore, "ax", @progbits
.globl ImageQueueStore
ImageQueueStore:
    lui $v0, %hi(image_queue_end)
    lw $v0, %lo(image_queue_end)($v0)
    ori $v1, $zero, 0x1
    sw $v1, 0x0($v0)
    sw $a0, 0x4($v0)
    sw $a1, 0x8($v0)
    addiu $v0, $v0, 0x14
    lui $at, %hi(image_queue_end)
    sw $v0, %lo(image_queue_end)($at)
    jr $ra
     nop

# @routine battle 800D2590 ImageQueueMove
# WHAT IT DOES: Asks for a part of the picture memory to be copied to another place in it.
# HOW: Adds a transfer to the list.
# Entry: the area, the place it goes to. Exit: nothing. Nothing calls it.
.section .text.ImageQueueMove, "ax", @progbits
.globl ImageQueueMove
ImageQueueMove:
    lui $v0, %hi(image_queue_end)
    lw $v0, %lo(image_queue_end)($v0)
    ori $v1, $zero, 0x2
    sw $v1, 0x0($v0)
    sw $a0, 0x4($v0)
    sw $a1, 0xC($v0)
    sw $a2, 0x10($v0)
    addiu $v0, $v0, 0x14
    lui $at, %hi(image_queue_end)
    sw $v0, %lo(image_queue_end)($at)
    jr $ra
     nop

# @routine battle 800D25C0 ImageQueueClear
# WHAT IT DOES: Asks for a part of the picture memory to be cleared.
# HOW: Adds a transfer to the list.
# Entry: the area. Exit: nothing.
.section .text.ImageQueueClear, "ax", @progbits
.globl ImageQueueClear
ImageQueueClear:
    lui $v0, %hi(image_queue_end)
    lw $v0, %lo(image_queue_end)($v0)
    ori $v1, $zero, 0x3
    sw $v1, 0x0($v0)
    sw $a0, 0x4($v0)
    addiu $v0, $v0, 0x14
    lui $at, %hi(image_queue_end)
    sw $v0, %lo(image_queue_end)($at)
    jr $ra
     nop

# @routine battle 800D25E8 ImageQueueRun
# WHAT IT DOES: Carries out the transfers that were asked for since the last picture.
# HOW: Hands each one to Sony's library and empties the list.
# Entry: nothing. Exit: nothing.
.section .text.ImageQueueRun, "ax", @progbits
.globl ImageQueueRun
ImageQueueRun:
    lui $v0, %hi(image_queue_end)
    lw $v0, %lo(image_queue_end)($v0)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(image_queue)
    addiu $s1, $s1, %lo(image_queue)
    sw $ra, 0x18($sp)
    sltu $v0, $s1, $v0
    beq $v0, $zero, .L800D26D0
     sw $s0, 0x10($sp)
    addiu $s0, $s1, 0x4
.L800D2614:
    lw $v1, 0x0($s1)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800D2670
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800D263C
     nop
    beq $v1, $zero, .L800D2658
     nop
    j .L800D26B8
     addiu $s0, $s0, 0x14
.L800D263C:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800D2688
     ori $v0, $zero, 0x3
    beq $v1, $v0, .L800D26A4
     addu $a1, $zero, $zero
    j .L800D26B8
     addiu $s0, $s0, 0x14
.L800D2658:
    lw $a0, 0x0($s0)
    lw $a1, 0x4($s0)
    jal LoadImage
     addiu $s0, $s0, 0x14
    j .L800D26B8
     nop
.L800D2670:
    lw $a0, 0x0($s0)
    lw $a1, 0x4($s0)
    jal StoreImage
     addiu $s0, $s0, 0x14
    j .L800D26B8
     nop
.L800D2688:
    lw $a0, 0x0($s0)
    lw $a1, 0x8($s0)
    lw $a2, 0xC($s0)
    jal MoveImage
     addiu $s0, $s0, 0x14
    j .L800D26B8
     nop
.L800D26A4:
    lw $a0, 0x0($s0)
    addu $a2, $zero, $zero
    jal ClearImage
     addu $a3, $zero, $zero
    addiu $s0, $s0, 0x14
.L800D26B8:
    lui $v0, %hi(image_queue_end)
    lw $v0, %lo(image_queue_end)($v0)
    addiu $s1, $s1, 0x14
    sltu $v0, $s1, $v0
    bne $v0, $zero, .L800D2614
     nop
.L800D26D0:
    lui $v0, %hi(image_queue)
    addiu $v0, $v0, %lo(image_queue)
    lui $at, %hi(image_queue_end)
    sw $v0, %lo(image_queue_end)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800D26F8 ImageQueueReset
# WHAT IT DOES: Forgets the transfers that were asked for.
# HOW: Sets the list to its start.
# Entry: nothing. Exit: nothing. Nothing calls it.
.section .text.ImageQueueReset, "ax", @progbits
.globl ImageQueueReset
ImageQueueReset:
    lui $v0, %hi(image_queue)
    addiu $v0, $v0, %lo(image_queue)
    lui $at, %hi(image_queue_end)
    sw $v0, %lo(image_queue_end)($at)
    jr $ra
     nop

# @routine battle 800D2710 TimPaletteLoad
# WHAT IT DOES: Asks for the palette of a picture file to be loaded, away from its own place.
# HOW: Copies the area to one of eight records that are used in turn, because the transfer comes later, and moves it.
#      A palette can only begin at every sixteenth point.
# Entry: the file, how far to move it. Exit: nothing.
.section .text.TimPaletteLoad, "ax", @progbits
.globl TimPaletteLoad
TimPaletteLoad:
    addiu $sp, $sp, -0x38
    sw $s0, 0x28($sp)
    addu $s0, $a1, $zero
    sw $s1, 0x2C($sp)
    sw $ra, 0x30($sp)
    jal OpenTIM
     addu $s1, $a2, $zero
    jal ReadTIM
     addiu $a0, $sp, 0x10
    lw $t0, 0x14($sp)
    nop
    beq $t0, $zero, .L800D2810
     nop
    lw $v0, 0x18($sp)
    nop
    beq $v0, $zero, .L800D2810
     nop
    lui $v0, %hi(tim_palette_place)
    lw $v0, %lo(tim_palette_place)($v0)
    lui $a2, %hi(tim_palette_areas)
    addiu $a2, $a2, %lo(tim_palette_areas)
    sll $v0, $v0, 3
    addu $v0, $v0, $a2
    lwl $v1, 0x3($t0)
    lwr $v1, 0x0($t0)
    lwl $a0, 0x7($t0)
    lwr $a0, 0x4($t0)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    addiu $v1, $zero, -0x10
    lui $a0, %hi(tim_palette_place)
    lw $a0, %lo(tim_palette_place)($a0)
    and $v1, $s0, $v1
    sll $a0, $a0, 3
    lui $at, %hi(tim_palette_areas)
    addiu $at, $at, %lo(tim_palette_areas)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    lui $at, %hi(D_800F4F2A)
    addiu $at, $at, %lo(D_800F4F2A)
    addu $at, $at, $a0
    lhu $a1, 0x0($at)
    addu $v0, $v0, $v1
    addu $a1, $s1, $a1
    lui $at, %hi(tim_palette_areas)
    addiu $at, $at, %lo(tim_palette_areas)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(D_800F4F2A)
    addiu $at, $at, %lo(D_800F4F2A)
    addu $at, $at, $a0
    sh $a1, 0x0($at)
    lw $a1, 0x18($sp)
    jal ImageQueueLoad
     addu $a0, $a0, $a2
    lui $v0, %hi(tim_palette_place)
    lw $v0, %lo(tim_palette_place)($v0)
    nop
    addiu $v0, $v0, 0x1
    andi $v0, $v0, 0x7
    lui $at, %hi(tim_palette_place)
    sw $v0, %lo(tim_palette_place)($at)
.L800D2810:
    lw $ra, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine battle 800D2828 TimPictureLoad
# WHAT IT DOES: Asks for the picture of a picture file to be loaded some texture pages further on.
# HOW: Works out the page the file asks for and the one it goes to, and moves the area by the difference. The area is
#      copied as in TimPaletteLoad.
# Entry: the file, the number of pages. Exit: nothing.
.section .text.TimPictureLoad, "ax", @progbits
.globl TimPictureLoad
TimPictureLoad:
    addiu $sp, $sp, -0x30
    sw $s0, 0x28($sp)
    sw $ra, 0x2C($sp)
    jal OpenTIM
     addu $s0, $a1, $zero
    jal ReadTIM
     addiu $a0, $sp, 0x10
    lw $a3, 0x1C($sp)
    nop
    beq $a3, $zero, .L800D296C
     nop
    lw $v0, 0x20($sp)
    nop
    beq $v0, $zero, .L800D296C
     nop
    lui $v0, %hi(tim_picture_place)
    lw $v0, %lo(tim_picture_place)($v0)
    lui $t0, %hi(tim_picture_areas)
    addiu $t0, $t0, %lo(tim_picture_areas)
    sll $v0, $v0, 3
    addu $v0, $v0, $t0
    lwl $v1, 0x3($a3)
    lwr $v1, 0x0($a3)
    lwl $a0, 0x7($a3)
    lwr $a0, 0x4($a3)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    lui $a0, %hi(tim_picture_place)
    lw $a0, %lo(tim_picture_place)($a0)
    lw $v0, 0x1C($sp)
    sll $a0, $a0, 3
    lhu $a1, 0x2($v0)
    lhu $v0, 0x0($v0)
    lui $at, %hi(tim_picture_areas)
    addiu $at, $at, %lo(tim_picture_areas)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    andi $a1, $a1, 0x300
    srl $a1, $a1, 4
    andi $v0, $v0, 0x3FF
    srl $v0, $v0, 6
    or $a1, $a1, $v0
    addu $a2, $a1, $s0
    andi $a3, $a1, 0xF
    sll $a3, $a3, 6
    andi $v0, $a2, 0xF
    sll $v0, $v0, 6
    subu $v1, $v1, $a3
    addu $v0, $v0, $v1
    andi $v0, $v0, 0x3FF
    andi $a1, $a1, 0x30
    sll $a1, $a1, 4
    andi $a2, $a2, 0x30
    lui $at, %hi(tim_picture_areas)
    addiu $at, $at, %lo(tim_picture_areas)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(D_800F4F6A)
    addiu $at, $at, %lo(D_800F4F6A)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    sll $a2, $a2, 4
    subu $v0, $v0, $a1
    addu $a2, $a2, $v0
    andi $a2, $a2, 0x1FF
    lui $at, %hi(D_800F4F6A)
    addiu $at, $at, %lo(D_800F4F6A)
    addu $at, $at, $a0
    sh $a2, 0x0($at)
    lw $a1, 0x20($sp)
    jal ImageQueueLoad
     addu $a0, $a0, $t0
    lui $v0, %hi(tim_picture_place)
    lw $v0, %lo(tim_picture_place)($v0)
    nop
    addiu $v0, $v0, 0x1
    andi $v0, $v0, 0x7
    lui $at, %hi(tim_picture_place)
    sw $v0, %lo(tim_picture_place)($at)
.L800D296C:
    lw $ra, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine battle 800D2980 EffectTexturesLoad
# WHAT IT DOES: Asks for a picture file to be loaded, palette and picture, away from the places the file names.
# HOW: Hands the two halves on.
# Entry: the file, how many texture pages the picture moves, how far the palette moves. Exit: nothing.
.section .text.EffectTexturesLoad, "ax", @progbits
.globl EffectTexturesLoad
EffectTexturesLoad:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    sll $a1, $a2, 16
    sra $a1, $a1, 16
    sll $a2, $a3, 16
    sw $ra, 0x18($sp)
    jal TimPaletteLoad
     sra $a2, $a2, 16
    addu $a0, $s1, $zero
    sll $s0, $s0, 16
    jal TimPictureLoad
     sra $a1, $s0, 16
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
