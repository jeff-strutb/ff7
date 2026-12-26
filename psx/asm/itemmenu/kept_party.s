# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine itemmenu 801D2F00 UnequipCharacter
# WHAT IT DOES: Puts the materia and the accessory of a character back into the stock.
# HOW: The weapon and the armor stay on.
# Entry: the character. Exit: nothing.
.section .text.UnequipCharacter, "ax", @progbits
.globl UnequipCharacter
UnequipCharacter:
    addiu $sp, $sp, -0x28
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    sw $s3, 0x1C($sp)
    addiu $s3, $zero, -0x1
    sll $v0, $s2, 5
    addu $v0, $v0, $s2
    sll $v0, $v0, 2
    lui $v1, %hi(D_8009C778)
    addiu $v1, $v1, %lo(D_8009C778)
    sw $s0, 0x10($sp)
    addu $s0, $v0, $v1
    sw $ra, 0x20($sp)
.L801D2F3C:
    lw $a0, 0x0($s0)
    nop
    beq $a0, $s3, .L801D2F58
     nop
    jal AddMateria
     nop
    sw $s3, 0x0($s0)
.L801D2F58:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x8
    bne $v0, $zero, .L801D2F3C
     addiu $s0, $s0, 0x4
    addu $s1, $zero, $zero
    addiu $s3, $zero, -0x1
    sll $v0, $s2, 5
    addu $v0, $v0, $s2
    sll $v0, $v0, 2
    lui $v1, %hi(D_8009C798)
    addiu $v1, $v1, %lo(D_8009C798)
    addu $s0, $v0, $v1
.L801D2F88:
    lw $a0, 0x0($s0)
    nop
    beq $a0, $s3, .L801D2FA4
     nop
    jal AddMateria
     nop
    sw $s3, 0x0($s0)
.L801D2FA4:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x8
    bne $v0, $zero, .L801D2F88
     addiu $s0, $s0, 0x4
    sll $v0, $s2, 5
    addu $v0, $v0, $s2
    sll $s0, $v0, 2
    lui $at, %hi(D_8009C756)
    addiu $at, $at, %lo(D_8009C756)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $a0, $v0, .L801D2FF8
     addiu $a0, $a0, 0x120
    jal AddItem
     ori $a0, $a0, 0x200
    ori $v0, $zero, 0xFF
    lui $at, %hi(D_8009C756)
    addiu $at, $at, %lo(D_8009C756)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
.L801D2FF8:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine itemmenu 801D3018 StorePartyForFlashback
# WHAT IT DOES: Keeps the party, one character's equipment and the first three pieces of materia in the
#               stock aside.
# HOW: The materia is taken away and the weapon becomes the first one. The members and the armor stay.
# Entry: the character. Exit: nothing.
.section .text.StorePartyForFlashback, "ax", @progbits
.globl StorePartyForFlashback
StorePartyForFlashback:
    addu $a3, $a0, $zero
    addu $a1, $zero, $zero
    lui $t1, %hi(D_8009D180)
    addiu $t1, $t1, %lo(D_8009D180)
    addu $v1, $t1, $zero
.L801D302C:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    addiu $a1, $a1, 0x1
    sb $v0, 0x0($v1)
    slti $v0, $a1, 0x3
    bne $v0, $zero, .L801D302C
     addiu $v1, $v1, 0x1
    addu $a1, $zero, $zero
    addiu $a2, $zero, -0x1
    sll $v0, $a3, 5
    addu $v0, $v0, $a3
    sll $v0, $v0, 2
    lui $at, %hi(D_8009C754)
    addiu $at, $at, %lo(D_8009C754)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    lui $a0, %hi(D_8009CE60)
    addiu $a0, $a0, %lo(D_8009CE60)
    sb $v1, 0x4($t1)
    lui $at, %hi(D_8009C755)
    addiu $at, $at, %lo(D_8009C755)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    addu $v1, $t1, $zero
    sb $v0, 0x5($t1)
.L801D3098:
    lw $v0, 0x0($a0)
    addiu $a1, $a1, 0x1
    sw $v0, 0x48($v1)
    sw $a2, 0x0($a0)
    addiu $a0, $a0, 0x4
    slti $v0, $a1, 0x3
    bne $v0, $zero, .L801D3098
     addiu $v1, $v1, 0x4
    addu $a1, $zero, $zero
    addiu $t0, $zero, -0x1
    sll $v0, $a3, 5
    addu $v0, $v0, $a3
    sll $v0, $v0, 2
    lui $a0, %hi(D_8009C778)
    addiu $a0, $a0, %lo(D_8009C778)
    addiu $v1, $a0, 0x20
    addu $a2, $v0, $v1
    addu $a0, $v0, $a0
    addu $v1, $t1, $zero
.L801D30E4:
    lw $v0, 0x0($a0)
    addiu $a1, $a1, 0x1
    sw $v0, 0x8($v1)
    sw $t0, 0x0($a0)
    lw $v0, 0x0($a2)
    addiu $a0, $a0, 0x4
    sw $v0, 0x28($v1)
    sw $t0, 0x0($a2)
    addiu $a2, $a2, 0x4
    slti $v0, $a1, 0x8
    bne $v0, $zero, .L801D30E4
     addiu $v1, $v1, 0x4
    sll $v0, $a3, 5
    addu $v0, $v0, $a3
    sll $v0, $v0, 2
    lui $at, %hi(D_8009C754)
    addiu $at, $at, %lo(D_8009C754)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    jr $ra
     nop

# @routine itemmenu 801D3138 RestorePartyAfterFlashback
# WHAT IT DOES: Gives back what StorePartyForFlashback kept.
# HOW: Writes over what is there now.
# Entry: the same character. Exit: nothing.
.section .text.RestorePartyAfterFlashback, "ax", @progbits
.globl RestorePartyAfterFlashback
RestorePartyAfterFlashback:
    addu $a1, $zero, $zero
    lui $t0, %hi(D_8009D180)
    addiu $t0, $t0, %lo(D_8009D180)
    addu $v1, $t0, $zero
.L801D3148:
    lbu $v0, 0x0($v1)
    nop
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $a1
    sb $v0, 0x0($at)
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x3
    bne $v0, $zero, .L801D3148
     addiu $v1, $v1, 0x1
    addu $a1, $zero, $zero
    lui $a3, %hi(D_8009CE60)
    addiu $a3, $a3, %lo(D_8009CE60)
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    lbu $v1, 0x4($t0)
    sll $v0, $v0, 2
    lui $at, %hi(D_8009C754)
    addiu $at, $at, %lo(D_8009C754)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lbu $v1, 0x5($t0)
    addu $a2, $t0, $zero
    lui $at, %hi(D_8009C755)
    addiu $at, $at, %lo(D_8009C755)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
.L801D31B4:
    lw $v0, 0x48($a2)
    addiu $a2, $a2, 0x4
    addiu $a1, $a1, 0x1
    sw $v0, 0x0($a3)
    slti $v0, $a1, 0x3
    bne $v0, $zero, .L801D31B4
     addiu $a3, $a3, 0x4
    addu $a1, $zero, $zero
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $a0, %hi(D_8009C778)
    addiu $a0, $a0, %lo(D_8009C778)
    addiu $v1, $a0, 0x20
    addu $a2, $v0, $v1
    addu $a0, $v0, $a0
    addu $v1, $t0, $zero
.L801D31F8:
    lw $v0, 0x8($v1)
    addiu $a1, $a1, 0x1
    sw $v0, 0x0($a0)
    addiu $a0, $a0, 0x4
    lw $v0, 0x28($v1)
    addiu $v1, $v1, 0x4
    sw $v0, 0x0($a2)
    slti $v0, $a1, 0x8
    bne $v0, $zero, .L801D31F8
     addiu $a2, $a2, 0x4
    jr $ra
     nop

# @routine itemmenu 801D3228 ItemMenuLoadPicture
# WHAT IT DOES: Puts the small picture at item_menu_picture into video memory.
# HOW: The picture goes to 1008, 288 and its palette to 272, 480.
# Entry: nothing. Exit: nothing.
.section .text.ItemMenuLoadPicture, "ax", @progbits
.globl ItemMenuLoadPicture
ItemMenuLoadPicture:
    addiu $sp, $sp, -0x20
    ori $v0, $zero, 0x1E0
    lui $a0, %hi(item_menu_picture)
    addiu $a0, $a0, %lo(item_menu_picture)
    ori $a1, $zero, 0x3F0
    ori $a2, $zero, 0x120
    ori $a3, $zero, 0x110
    sw $ra, 0x18($sp)
    jal PictureFileLoad
     sw $v0, 0x10($sp)
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
