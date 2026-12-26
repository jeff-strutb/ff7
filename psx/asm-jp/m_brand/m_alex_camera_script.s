# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_brand 801B0020 FuryBrandEntry
# WHAT IT DOES: Calls StartFuryBrand, which starts the limit break.
# HOW: The same few steps as AlexanderEntry of m_alex.
# Entry and exit: those of what it calls.
.section .text.FuryBrandEntry, "ax", @progbits
.globl FuryBrandEntry
FuryBrandEntry:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartFuryBrand
     nop
    lui $v0, %hi(fury_brand_battle_data)
    addiu $v0, $v0, %lo(fury_brand_battle_data)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
