# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800B91CC ActorScreenPlacesUpdate
# WHAT IT DOES: Works out where on the screen each unit stands.
# HOW: Takes the middle part of the unit's model to the screen. With the fixed camera the party's place is taken
#      instead, 500 above the ground and with the unit's own turn, so that it does not shake with the model.
# Entry: nothing. Exit: nothing; the places are kept for the next picture.
.section .text.ActorScreenPlacesUpdate, "ax", @progbits
.globl ActorScreenPlacesUpdate
ActorScreenPlacesUpdate:
    addiu $sp, $sp, -0x40
    lui $v0, %hi(menu_settings)
    lhu $v0, %lo(menu_settings)($v0)
    ori $v1, $zero, 0x100
    sw $ra, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    andi $v0, $v0, 0x300
    bne $v0, $v1, .L800B942C
     sw $s0, 0x20($sp)
    addu $s3, $zero, $zero
    addu $s4, $zero, $zero
    lui $v0, %hi(D_80163EB8)
    addiu $v0, $v0, %lo(D_80163EB8)
    addiu $s2, $v0, -0x20
    addu $s5, $v0, $zero
    addu $s1, $zero, $zero
    addu $s0, $zero, $zero
.L800B9220:
    lui $at, %hi(D_80151E50)
    addiu $at, $at, %lo(D_80151E50)
    addu $at, $at, $s1
    lw $v0, 0x0($at)
    addu $a0, $s5, $zero
    lui $at, %hi(D_80163EC8)
    addiu $at, $at, %lo(D_80163EC8)
    addu $at, $at, $s0
    sw $v0, 0x0($at)
    lui $at, %hi(D_80151E48)
    addiu $at, $at, %lo(D_80151E48)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    addiu $v0, $zero, -0x1F4
    lui $at, %hi(D_80163EC2)
    addiu $at, $at, %lo(D_80163EC2)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lui $at, %hi(D_80163EC0)
    addiu $at, $at, %lo(D_80163EC0)
    addu $at, $at, $s0
    sh $v1, 0x0($at)
    lui $at, %hi(D_80151E4C)
    addiu $at, $at, %lo(D_80151E4C)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    addu $a1, $s2, $zero
    lui $at, %hi(D_80163EC4)
    addiu $at, $at, %lo(D_80163EC4)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lui $at, %hi(actor_stands)
    addiu $at, $at, %lo(actor_stands)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    addiu $s5, $s5, 0x34
    lui $at, %hi(D_80163EB8)
    addiu $at, $at, %lo(D_80163EB8)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    addiu $s3, $s3, 0x1
    lui $at, %hi(D_80163EBA)
    addiu $at, $at, %lo(D_80163EBA)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lui $at, %hi(D_80151E44)
    addiu $at, $at, %lo(D_80151E44)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_80163EBC)
    addiu $at, $at, %lo(D_80163EBC)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    jal RotMatrixYXZ
     addiu $s1, $s1, 0xB9C
    jal ApplyChildMatrix
     addu $a0, $s2, $zero
    lui $a0, %hi(no_offset)
    addiu $a0, $a0, %lo(no_offset)
    addiu $a1, $sp, 0x10
    addiu $a2, $sp, 0x14
    jal RotTransPers
     addiu $a3, $sp, 0x18
    addiu $s2, $s2, 0x34
    lhu $v0, 0x10($sp)
    lh $v1, 0x12($sp)
    addiu $s0, $s0, 0x34
    lui $at, %hi(D_80151AFC)
    addiu $at, $at, %lo(D_80151AFC)
    addu $at, $at, $s4
    sh $v0, 0x0($at)
    lui $at, %hi(D_80151AFE)
    addiu $at, $at, %lo(D_80151AFE)
    addu $at, $at, $s4
    sh $v1, 0x0($at)
    slti $v0, $s3, 0x3
    bne $v0, $zero, .L800B9220
     addiu $s4, $s4, 0x8
    ori $s3, $zero, 0x4
    ori $s2, $zero, 0x20
    lui $s1, %hi(D_80154B7B)
    addiu $s1, $s1, %lo(D_80154B7B)
    ori $s4, $zero, 0x2E70
.L800B9380:
    lui $s0, %hi(actor_part_nodes)
    addiu $s0, $s0, %lo(actor_part_nodes)
    addu $s0, $s4, $s0
    lbu $v0, 0x0($s1)
    addiu $s4, $s4, 0xB9C
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    jal SetRotMatrix
     addu $a0, $s0, $a0
    lbu $v0, 0x0($s1)
    addiu $s3, $s3, 0x1
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    jal SetTransMatrix
     addu $a0, $s0, $a0
    lui $a0, %hi(no_offset)
    addiu $a0, $a0, %lo(no_offset)
    addiu $a1, $sp, 0x10
    addiu $a2, $sp, 0x14
    jal RotTransPers
     addiu $a3, $sp, 0x18
    lhu $v0, 0x10($sp)
    lh $v1, 0x12($sp)
    addiu $s1, $s1, 0xB9C
    lui $at, %hi(D_80151AFC)
    addiu $at, $at, %lo(D_80151AFC)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lui $at, %hi(D_80151AFE)
    addiu $at, $at, %lo(D_80151AFE)
    addu $at, $at, $s2
    sh $v1, 0x0($at)
    slti $v0, $s3, 0xA
    bne $v0, $zero, .L800B9380
     addiu $s2, $s2, 0x8
    j .L800B94E4
     nop
.L800B942C:
    addu $s3, $zero, $zero
    addu $s2, $zero, $zero
    lui $s1, %hi(actor_part_numbers)
    addiu $s1, $s1, %lo(actor_part_numbers)
    addu $s4, $zero, $zero
.L800B9440:
    lui $s0, %hi(actor_part_nodes)
    addiu $s0, $s0, %lo(actor_part_nodes)
    addu $s0, $s4, $s0
    lbu $v0, 0x0($s1)
    addiu $s4, $s4, 0xB9C
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    jal SetRotMatrix
     addu $a0, $s0, $a0
    lbu $v0, 0x0($s1)
    addiu $s3, $s3, 0x1
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    jal SetTransMatrix
     addu $a0, $s0, $a0
    lui $a0, %hi(no_offset)
    addiu $a0, $a0, %lo(no_offset)
    addiu $a1, $sp, 0x10
    addiu $a2, $sp, 0x14
    jal RotTransPers
     addiu $a3, $sp, 0x18
    lhu $v0, 0x10($sp)
    lh $v1, 0x12($sp)
    addiu $s1, $s1, 0xB9C
    lui $at, %hi(D_80151AFC)
    addiu $at, $at, %lo(D_80151AFC)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lui $at, %hi(D_80151AFE)
    addiu $at, $at, %lo(D_80151AFE)
    addu $at, $at, $s2
    sh $v1, 0x0($at)
    slti $v0, $s3, 0xA
    bne $v0, $zero, .L800B9440
     addiu $s2, $s2, 0x8
.L800B94E4:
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

# @routine battle 800B950C PublishActorScreenPlaces
# WHAT IT DOES: Makes the units' places that were worked out last the ones that count.
# HOW: Copies them for all ten.
# Entry: nothing. Exit: nothing.
.section .text.PublishActorScreenPlaces, "ax", @progbits
.globl PublishActorScreenPlaces
PublishActorScreenPlaces:
    addu $a0, $zero, $zero
.L800B9510:
    lui $at, %hi(D_80151AFC)
    addiu $at, $at, %lo(D_80151AFC)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    lui $at, %hi(D_80151AFE)
    addiu $at, $at, %lo(D_80151AFE)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    lui $at, %hi(actorScreenPlaces)
    addiu $at, $at, %lo(actorScreenPlaces)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(D_80151AFA)
    addiu $at, $at, %lo(D_80151AFA)
    addu $at, $at, $a0
    sh $v1, 0x0($at)
    addiu $a0, $a0, 0x8
    slti $v0, $a0, 0x50
    bne $v0, $zero, .L800B9510
     nop
    jr $ra
     nop
