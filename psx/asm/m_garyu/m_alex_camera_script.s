# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_garyu 801B0060 StartFinishingTouch
# WHAT IT DOES: Calls StartFinishingTouchTasks, which starts the first part of Finishing Touch.
# HOW: Hands the movements that the attack brings with it back to the battle.
# Entry: that of what it calls. Exit: the address of the movements' table.
.section .text.StartFinishingTouch, "ax", @progbits
.globl StartFinishingTouch
StartFinishingTouch:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartFinishingTouchTasks
     nop
    lui $v0, %hi(finishing_touch_movements)
    addiu $v0, $v0, %lo(finishing_touch_movements)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_garyu 801B0088 ContinueFinishingTouch
# WHAT IT DOES: Calls ResumeFinishingTouch, which lets the second part of Finishing Touch run.
# HOW: Hands the movements that the attack brings with it back to the battle.
# Entry: that of what it calls. Exit: the address of the movements' table.
.section .text.ContinueFinishingTouch, "ax", @progbits
.globl ContinueFinishingTouch
ContinueFinishingTouch:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal ResumeFinishingTouch
     nop
    lui $v0, %hi(finishing_touch_movements)
    addiu $v0, $v0, %lo(finishing_touch_movements)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
