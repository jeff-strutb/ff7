# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_sdust 801B0054 StartStardustRayAction
# WHAT IT DOES: Calls StartStardustRay, which starts the limit break Stardust Ray.
# HOW: Hands the data that belongs to it back to the battle.
# Entry: that of what it calls. Exit: the address of the data.
.section .text.StartStardustRayAction, "ax", @progbits
.globl StartStardustRayAction
StartStardustRayAction:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartStardustRay
     nop
    lui $v0, %hi(stardust_ray_battle_data)
    addiu $v0, $v0, %lo(stardust_ray_battle_data)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
