# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine mgicmenu 801D0378 MemberHasFullHp
# WHAT IT DOES: Tells whether a member of the party has all his hit points.
# HOW: Compares them with the most he can have.
# Entry: the member. Exit: 1 if so, else 0.
.section .text.MemberHasFullHp, "ax", @progbits
.globl MemberHasFullHp
MemberHasFullHp:
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009CEAE)
    addiu $at, $at, %lo(D_8009CEAE)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $v1
    lh $v1, 0x0($at)
    nop
    xor $v0, $v0, $v1
    jr $ra
     sltiu $v0, $v0, 0x1

# @routine mgicmenu 801D03B4 MemberHasFullMp
# WHAT IT DOES: Tells whether a member of the party has all his magic points.
# HOW: Compares them with the most he can have. The records are taken four bytes on, so that the
#      fields for HP read the MP.
# Entry: the member. Exit: 1 if so, else 0.
.section .text.MemberHasFullMp, "ax", @progbits
.globl MemberHasFullMp
MemberHasFullMp:
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009CEB2)
    addiu $at, $at, %lo(D_8009CEB2)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    lui $at, %hi(D_8009CEB0)
    addiu $at, $at, %lo(D_8009CEB0)
    addu $at, $at, $v1
    lh $v1, 0x0($at)
    nop
    xor $v0, $v0, $v1
    jr $ra
     sltiu $v0, $v0, 0x1
